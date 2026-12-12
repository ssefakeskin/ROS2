#pragma once
#include "minros/raw_node.hpp"
#include "minros/overlays/reliability/reliable.hpp"
#include "minros/overlays/logging/logger.hpp"
#include "minros/overlays/parameters/params.hpp"

#include <cstring>
#include <type_traits>


/// @file node.hpp
/// @brief Node — yüksek seviye tipli API (RawNode + reliability::Reliable sarmalayıcı).

namespace minros {

    /// @brief Yüksek seviye tipli düğüm (RawNode + reliability sarmalayıcı + logging + parameters).
    ///
    /// Parametreler runtime'da @ref register_param ile eklenir (bkz. @ref MAX_PARAMS);
    /// registry `Server` instance'ının içinde RAM'de yaşar, storage adresinin
    /// statik ömürlü olması gerekmez — bir class kendi instance member'ını
    /// constructor içinde register edebilir.
    ///
    /// @tparam MAX_SUBS       Maksimum abonelik sayısı (varsayılan 16).
    ///                        Dahili broker'a ACK + PARAM_REQ için +2 slot verilir.
    /// @tparam MAX_FRAME_DATA Frame DATA alanı maksimum uzunluğu (varsayılan 249).
    /// @tparam MAX_RELIABLE   Güvenilir publisher/subscriber başına maksimum kanal (varsayılan 8).
    /// @tparam MAX_PARAMS     Parametre registry'sinin azami giriş sayısı (varsayılan 8).
    ///
    /// @code
    /// minros::Node<> node;
    /// node.transport = { ... };
    ///
    /// // Publisher
    /// auto pub = node.create_publisher<Twist>(ch_id);
    /// pub.publish(msg);
    ///
    /// // Subscriber — callback doğrudan tipli mesaj alır
    /// node.create_subscription<Twist>(ch_id, {on_cmd, ctx});
    /// // fn imzası: void on_cmd(const Twist& msg, void* ctx)
    ///
    /// // Güvenilir publisher — buffer'ı Publisher kendi içinde tutar
    /// auto pub = node.create_publisher<Twist>(ch_id, /*reliable=*/true);
    /// if (!pub.publish(msg)) { /* önceki hâlâ uçuşta, sonra dene */ }
    ///
    /// // Güvenilir subscriber
    /// node.create_subscription<Twist>(ch_id, {on_cmd, ctx}, /*reliable=*/true);
    ///
    /// // Logging (best-effort, CH248) — yalnızca yayın, zero-buffer
    /// node.set_log_level(Node<>::LogLevel::INFO);   // DEBUG bastırılır
    /// node.log_info("motor started");
    /// node.log_error("imu timeout");
    /// // Log ALMAK için host tarafında logging::LogSink kullanılır (minrospy).
    ///
    /// // Parameters (best-effort, CH247 REQ / CH246 RES) — host get/set eder.
    /// static std_msgs::Float32 kp;
    /// node.register_param(5, &kp);
    /// node.register_param(6, &version, overlays::parameters::FLAG_READ_ONLY);
    /// node.set_param_event_handler({&on_param, nullptr});   // opsiyonel doğrulama/bildirim
    ///
    /// node.spin_once();   // loop() içinde
    /// @endcode
    template<u8 MAX_SUBS       = 16,
             u8 MAX_FRAME_DATA = core::wireframe::MAX_DATA_LEN,
             u8 MAX_RELIABLE   = 8,
             u8 MAX_PARAMS     = 8>
    class Node {
        static_assert(MAX_SUBS > 0,   "MAX_SUBS en az 1 olmalı");
        static_assert(MAX_SUBS < 254, "MAX_SUBS 254'ten küçük olmalı (ACK + PARAM_REQ için +2 slot)");

        // Dahili broker'da +2 slot: ACK kanalı (reliability) + PARAM_REQ (parameters).
        using NodeT     = RawNode<static_cast<u8>(MAX_SUBS + 2u), MAX_FRAME_DATA>;
        using ReliableT = overlays::reliability::Reliable<NodeT, MAX_RELIABLE, MAX_RELIABLE>;
        // Logger yalnızca PUBLISH eder (sink değil) → broker subscriber slotu
        // tüketmez ve zero-buffer'dır (NodeT* + Level). Log almak için host
        // tarafında logging::LogSink standalone kullanılır (minrospy Python sink).
        using LoggerT   = overlays::logging::Logger<NodeT, MAX_FRAME_DATA>;
        // Server, PARAM_REQ'e abone olur (1 broker slotu) ve PARAM_RES'ten yanıt
        // yollar. Node facade'ında best-effort'tur (node_ üzerinden); güvenilir
        // parametre isteyen standalone Server'ı reliability overlay'i üstüne kurar.
        // Registry boş kurulur, register_param() ile runtime'da doldurulur.
        using ServerT   = overlays::parameters::Server<NodeT, MAX_PARAMS>;

    public:
        /// @brief Log seviyeleri (@ref overlays::logging::Level takma adı).
        using LogLevel = overlays::logging::Level;

        /// @brief Parametre event fazları (@ref overlays::parameters::Event takma adı).
        using ParamEvent        = overlays::parameters::Event;
        /// @brief Parametre event handler imzası.
        using ParamEventHandler = typename ServerT::EventHandler;

        /// @brief Tipli callback: `delegate<void, const MsgT&>`.
        /// fn imzası: `void fn(const MsgT& msg, void* ctx)`.
        template<typename MsgT>
        using TypedCallback = utils::delegate<void, const MsgT&>;


        /// @brief `create_publisher<MsgT>()` tarafından döndürülen tipli yayıncı sarmalayıcısı.
        ///
        /// Reliable ise mesajı serileştirip kendi `buf_`'unda tutar (retransmit
        /// backing); `Reliable` bu buffer'ın pointer'ını tutar. Bu yüzden:
        /// @warning Kopyalanamaz (kopya farklı adres → dangling). Taşınabilir,
        ///          AMA yalnızca uçuşta mesaj YOKKEN (örn. setup'ta atama).
        template<typename MsgT>
        struct Publisher {
            Publisher() = default;

            Publisher(const Publisher&)            = delete;
            Publisher& operator=(const Publisher&) = delete;
            Publisher(Publisher&&)                 = default;
            Publisher& operator=(Publisher&&)      = default;

            /// @brief Mesajı yayınlar.
            /// @param msg Gönderilecek tipli mesaj.
            /// @return Reliable ise önceki mesaj hâlâ uçuştaysa (`can_send` false), ya da
            ///         `Publisher` geçersizse (`is_valid() == false`) `false` döner.
            bool publish(const MsgT& msg) {
                if (!hl_) return false;

                if (reliable_) {
                    if (!hl_->reliable_.can_send(ch_id_)) return false;  // uçuşta
                    msg.to_bytes(buf_);                                  // kalıcı backing
                    return hl_->reliable_.publish(ch_id_, buf_, MsgT::SIZE);
                }

                u8 buf[MsgT::SIZE];                                      // unreliable: stack yeterli
                msg.to_bytes(buf);
                return hl_->node_.publish(ch_id_, buf, MsgT::SIZE);
            }

            /// @brief `create_publisher()` başarıyla kanal kaydettiyse `true`.
            bool is_valid() const { return hl_ != nullptr; }

        private:
            friend class Node;
            Publisher(Node* hl, u8 id, bool reliable)
                : hl_(hl), ch_id_(id), reliable_(reliable) {}

            Node* hl_       = nullptr;
            u8      ch_id_    = 0;
            bool    reliable_ = false;
            u8      buf_[MsgT::SIZE]{};   // reliable retransmit için kalıcı backing
        };


        // ── Kurucu ───────────────────────────────────────────────────────
        Node() : transport(node_.transport), reliable_(node_), logger_(node_),
                 server_(node_) {}

        Node(const Node&)            = delete;
        Node& operator=(const Node&) = delete;


        // ── API ───────────────────────────────────────────────────────────

        /// @brief `node.transport = { ... };` ile doğrudan atama yapılan IO callback demeti.
        Transport& transport;

        /// @brief Ham node'u ve reliability timeout/retransmit mantığını ilerletir. Ana döngüde çağrılır.
        void spin_once() {
            node_.spin_once();
            reliable_.tick();
        }

        /// @brief Tipli yayıncı oluşturur.
        /// @tparam MsgT   Yayınlanacak mesaj tipi.
        /// @param ch_id   Kanal kimliği.
        /// @param reliable `true` ise güvenilir publisher kanalı kaydedilir.
        /// @return Kayıt başarısızsa (`reliable` istendi ama slot yoksa) geçersiz bir `Publisher`.
        template<typename MsgT>
        Publisher<MsgT> create_publisher(u8 ch_id, bool reliable = false) {
            if (reliable && !reliable_.register_pub(ch_id)) return {};
            return Publisher<MsgT>(this, ch_id, reliable);
        }

        /// @brief Tipli abonelik oluşturur.
        /// @tparam MsgT    Beklenen mesaj tipi.
        /// @param ch_id    Kanal kimliği.
        /// @param cb       Mesaj geldiğinde çağrılacak tipli callback.
        /// @param reliable `true` ise güvenilir subscriber olarak kaydedilir.
        /// @return `cb` geçersizse veya tipli abonelik slotu (`MAX_SUBS`) doluysa `false`.
        template<typename MsgT>
        bool create_subscription(u8 ch_id, TypedCallback<MsgT> cb, bool reliable = false) {
            if (!cb.is_valid())               return false;
            if (typed_sub_count_ >= MAX_SUBS) return false;

            TypedSubEntry& e = typed_subs_[typed_sub_count_++];
            e.dispatch = &TypedSubEntry::template make_dispatch<MsgT>;

            // Tipli fonksiyon pointer'ını void* olarak sakla.
            // sizeof(fn*) == sizeof(void*) tüm hedef platformlarda (ARM Cortex-M, ESP32, x86).
            auto fn = cb.raw_fn();
            memcpy(&e.fn, &fn, sizeof(e.fn));
            e.ctx = cb.raw_ctx();

            if (reliable)
                return reliable_.subscribe(ch_id, {&TypedSubEntry::raw_adapter, &e});
            return node_.subscribe(ch_id, {&TypedSubEntry::raw_adapter, &e});
        }


        // ── Logging (best-effort, CH248) ──────────────────────────────────
        //
        // Yalnızca yayın; zero-buffer. min_level altındaki çağrılar wire'a hiç
        // dokunmadan döner. String literal flash'ta kalır (memory-mapped flash
        // hedeflerinde kopya yok). Uzun mesaj otomatik parçalanır.

        /// @brief Eşik seviyesini ayarlar: bu seviyenin altındaki loglar bastırılır.
        void set_log_level(LogLevel level) { logger_.set_min_level(level); }

        /// @brief Ham byte log (binary-safe).
        /// @param level Log seviyesi.
        /// @param msg   Log verisi.
        /// @param len   `msg` uzunluğu.
        void log(LogLevel level, const u8* msg, u8 len) { logger_.log(level, msg, len); }

        /// @brief C-string kolaylığı: DEBUG seviyesinde log.
        void log_debug(const char* s) { logger_.debug(s); }
        /// @brief C-string kolaylığı: INFO seviyesinde log.
        void log_info (const char* s) { logger_.info(s);  }
        /// @brief C-string kolaylığı: WARN seviyesinde log.
        void log_warn (const char* s) { logger_.warn(s);  }
        /// @brief C-string kolaylığı: ERROR seviyesinde log.
        void log_error(const char* s) { logger_.error(s); }
        /// @brief C-string kolaylığı: FATAL seviyesinde log.
        void log_fatal(const char* s) { logger_.fatal(s); }


        // ── Parameters (get/set, CH247 REQ / CH246 RES) ───────────────────
        //
        // Registry runtime'da register_param() ile doldurulur ve ServerT
        // instance'ının içinde RAM'de yaşar (bkz. MAX_PARAMS). storage'ın
        // statik ömürlü olması gerekmez — bir class kendi instance member'ını
        // (örn. &this->kp) constructor'ında register edebilir. Host GET/SET
        // yaptıkça değişkenler doğrudan güncellenir. Best-effort'tur (bkz. ServerT).

        /// @brief Bir parametreyi runtime registry'sine ekler.
        ///
        /// `Server` overlay'i `MsgT`'den bihaberdir (yalnızca `Entry` görür);
        /// ham-byte yolunun ön koşullarını (LE, trivially-copyable,
        /// padding-yok) burada, `Node` seviyesinde tip-güvenli doğrularız —
        /// tıpkı `Publisher<MsgT>`'in serileştirmeyi kendi içinde yapıp
        /// `Reliable`'ı ham byte'larla beslemesi gibi.
        ///
        /// @code
        /// node.register_param(5, &kp);
        /// node.register_param(6, &version, overlays::parameters::FLAG_READ_ONLY);
        /// @endcode
        ///
        /// @param id      Wire'daki parametre kimliği.
        /// @param storage Depolamanın adresi.
        /// @param flags   0 (okunur/yazılır) ya da @ref overlays::parameters::FLAG_READ_ONLY.
        /// @return Registry doluysa (`MAX_PARAMS` aşıldıysa) `false`.
        template<typename MsgT>
        bool register_param(u8 id, MsgT* storage, u8 flags = 0) {
            static_assert(utils::endian::NATIVE_IS_LITTLE,
                          "parameters ham-byte yolu yalnızca little-endian hedeflerde geçerli");
            static_assert(std::is_trivially_copyable_v<MsgT>,
                          "param tipi trivially-copyable olmalı (memcpy semantiği)");
            static_assert(sizeof(MsgT) == static_cast<unsigned>(MsgT::SIZE),
                          "param tipinde padding var; wire byte'ları bellek görüntüsüyle eşleşmez");
            return server_.register_param(overlays::parameters::Entry{
                static_cast<void*>(storage), id, MsgT::SIZE, flags });
        }

        /// @brief Opsiyonel SET doğrulama (BEFORE_SET) + değişim bildirimi (AFTER_SET) handler'ı ayarlar.
        ///
        /// fn imzası: `bool(u8 id, ParamEvent ev, const u8* bytes, u8 len, void* ctx)`.
        ///
        /// @param h Event handler.
        void set_param_event_handler(ParamEventHandler h) {
            server_.set_event_handler(h);
        }

    private:
        // ── Tip silme (type erasure) — abonelik için ─────────────────────
        //
        // Her TypedSubEntry, MsgT tipini bilen bir dispatch fonksiyonu saklar.
        // Broker/Reliable: raw byte → raw_adapter → dispatch → deserialize → tipli callback.
        //
        struct TypedSubEntry {
            void (*dispatch)(const u8* payload, u8 len, void* fn, void* ctx) = nullptr;
            void* fn  = nullptr;
            void* ctx = nullptr;

            template<typename MsgT>
            static void make_dispatch(const u8* payload, u8 len, void* fn, void* ctx) {
                MsgT msg;
                if (!msg.from_bytes(payload, len)) return;
                void (*typed_fn)(const MsgT&, void*);
                memcpy(&typed_fn, &fn, sizeof(typed_fn));
                typed_fn(msg, ctx);
            }

            // RawNode/Reliable ChannelCallback imzası: fn(payload, len, ctx)
            static void raw_adapter(u8* payload, u8 len, void* self) {
                auto* e = static_cast<TypedSubEntry*>(self);
                if (e->dispatch) e->dispatch(payload, len, e->fn, e->ctx);
            }
        };

        NodeT         node_;
        ReliableT     reliable_;
        LoggerT       logger_;
        ServerT       server_;
        TypedSubEntry typed_subs_[MAX_SUBS]{};
        u8            typed_sub_count_ = 0;
    };

} // namespace minros
