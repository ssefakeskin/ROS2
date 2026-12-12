#pragma once

#include <cstring>
#include <minros/utils/utils.hpp>
#include <minros/overlays/parameters/parameters_protocol.hpp>

/// @file params.hpp
/// @brief Parameters overlay — düğüm tarafı (registry + REQ/RES işleyici).
///
/// Düğümün parametrelerini host'a okunur/yazılır kılar. Bir kanal katmanı
/// (`ChannelT`: RawNode ya da reliability::Reliable) üzerinden çalışır;
/// PARAM_REQ'e abone olur, PARAM_RES'ten yanıt yollar. Core'a hiçbir şey eklemez.
///
/// Kayıtlar runtime'da @ref Server::register_param ile eklenir; registry
/// `Server` instance'ının kendi içinde sabit boyutlu (`MAX_PARAM`) bir dizide
/// yaşar (RAM). Bu, storage adresinin derleme-zamanı sabit olma zorunluluğunu
/// kaldırır: bir class kendi instance member'larını (örn. `&this->kp`)
/// constructor içinde register edebilir — constexpr/`.rodata` tablo bunu ifade
/// edemezdi (adres compile-time sabit ifade olmalıydı, yani yalnızca
/// global/static storage). Değer wire'da tipsiz, ham little-endian byte
/// bloğudur → serileştirme yok, zero-copy/`memcpy`.
///
/// `Server` bir tipin (`MsgT`) ne olduğunu hiç bilmez — yalnızca `Entry`
/// (id/size/flags/storage) görür; tıpkı `reliability::Reliable`'ın ham
/// byte'larla çalışıp tipli sarmalamayı `Node`'a bırakması gibi. Ham-byte
/// yolunun ön koşullarını (LE, trivially-copyable, padding-yok) tip-güvenli
/// doğrulayıp `Entry` kuran taraf `Node::register_param`'dır (bkz. node.hpp);
/// bu overlay'i Node'suz, doğrudan kuran standalone kullanım `Entry`'yi
/// kendisi oluşturmalıdır.
///
/// Protokolün tam gerekçesi, sınırları ve örnek akış: parameters-protocol.md.
/// @see minros::overlays::parameters::protocol

namespace minros {
namespace overlays {
namespace parameters {

/// @brief Tek parametre kaydı.
struct Entry {
    void* storage = nullptr;   ///< Gerçek değişken/mesaj (kopya yok, in-place).
    u8    id      = 0;
    u8    size    = 0;         ///< Tipin sabit SIZE'ı (== sizeof, padding yok).
    u8    flags   = 0;         ///< bit0: read-only (@ref FLAG_READ_ONLY).
};

constexpr u8 FLAG_READ_ONLY = 0x01;  ///< @ref Entry::flags bit0 — parametre salt-okunur.

/// @brief SET akışında event handler'a verilen faz.
enum class Event : u8 {
    BEFORE_SET = 0,   ///< Önerilen değer; handler `false` dönerse reddedilir (yazılmaz).
    AFTER_SET  = 1,   ///< Değer storage'a yazıldı; bildirim (dönüş yok sayılır).
};

/// @brief Parameters overlay — PARAM_REQ'e abone olur, PARAM_RES'ten yanıt yollar.
/// @tparam ChannelT  subscribe/publish sağlayan kanal katmanı (RawNode ya da Reliable).
/// @tparam MAX_PARAM Registry'nin taşıyabileceği azami parametre sayısı (Server
///                    instance'ının içinde bu boyutta bir dizi ayrılır).
template<class ChannelT, u8 MAX_PARAM>
class Server {
public:
    static_assert(MAX_PARAM > 0, "MAX_PARAM en az 1 olmalı");

    /// @brief Doğrulama + değişim-bildirimi callback'i (overlay başına tek).
    ///
    /// İmza `bool(u8 id, Event ev, const u8* bytes, u8 len)`; `bytes` LE ham
    /// değerdir. Değeri okumak için `reinterpret_cast` DEĞİL, `MsgT::from_bytes`
    /// kullan: `bytes` frame buffer'ına işaret eder, hizalı olma garantisi yoktur
    /// (Cortex-M0'da unaligned erişim fault verir); from_bytes memcpy tabanlı →
    /// hem hizalama hem endian güvenli. @ref Event::BEFORE_SET fazında `false`
    /// dönmek değişikliği reddeder.
    using EventHandler = utils::delegate<bool, u8, Event, const u8*, u8>;

    /// @brief PARAM_REQ'e abone olur; registry boş kurulur, @ref register_param ile doldurulur.
    explicit Server(ChannelT& ch, EventHandler on_event = {})
        : _ch(&ch), _on_event(on_event) {
        _ch->subscribe(protocol::PARAM_REQ_CHANNEL_ID, {&Server::req_thunk, this});
    }

    // this pointer'ı kanala kayıtlı → kopyalanamaz.
    Server(const Server&)            = delete;
    Server& operator=(const Server&) = delete;

    /// @brief Doğrulama/bildirim callback'ini ayarlar. @see EventHandler
    void set_event_handler(EventHandler h) { _on_event = h; }

    /// @brief Kayıt ekler — `Entry` (id/size/flags/storage) dışında hiçbir şey
    /// bilmez; tip güvenliği çağıran tarafın işi (bkz. `Node::register_param`).
    /// @return Registry doluysa (`MAX_PARAM` aşıldıysa) `false`.
    bool register_param(const Entry& e) {
        if (_count >= MAX_PARAM) return false;
        _table[_count++] = e;
        return true;
    }

private:
    const Entry* find(u8 id) const {
        for (u8 i = 0; i < _count; i++)
            if (_table[i].id == id) return &_table[i];
        return nullptr;
    }

    // VALUE: [OP][ID] head + storage payload'ı (zero-copy, logger deseni).
    void send_value(const Entry& e) {
        _head[0] = static_cast<u8>(protocol::OpCode::VALUE);
        _head[1] = e.id;
        _ch->publish(protocol::PARAM_RES_CHANNEL_ID, _head, 2,
                     static_cast<const u8*>(e.storage), e.size);
    }

    void send_err(u8 id, protocol::ErrCode code) {
        _head[0] = static_cast<u8>(protocol::OpCode::ERR);
        _head[1] = id;
        _head[2] = static_cast<u8>(code);
        _ch->publish(protocol::PARAM_RES_CHANNEL_ID, _head, 3);
    }

    void handle(const u8* p, u8 len) {
        if (len < 2) return;
        const auto   op = static_cast<protocol::OpCode>(p[0]);
        const u8     id = p[1];
        const Entry* e  = find(id);

        switch (op) {
        case protocol::OpCode::GET:
            if (!e) { send_err(id, protocol::ErrCode::UNKNOWN_ID); return; }
            send_value(*e);
            return;

        case protocol::OpCode::SET: {
            if (!e)                       { send_err(id, protocol::ErrCode::UNKNOWN_ID); return; }
            if (e->flags & FLAG_READ_ONLY){ send_err(id, protocol::ErrCode::READ_ONLY);  return; }
            const u8 vlen = static_cast<u8>(len - 2u);   // [OP][ID] sonrası
            if (vlen < e->size)           { send_err(id, protocol::ErrCode::BAD_LENGTH); return; }

            const u8* val = p + 2;
            if (_on_event.is_valid() &&
                !_on_event(id, Event::BEFORE_SET, val, e->size)) {
                send_err(id, protocol::ErrCode::REJECTED); return;
            }

            // Zero-copy commit: gelen wire byte'ları LE hedefte storage görüntüsü.
            memcpy(e->storage, val, e->size);

            if (_on_event.is_valid())
                _on_event(id, Event::AFTER_SET,
                          static_cast<const u8*>(e->storage), e->size);

            send_value(*e);   // onay
            return;
        }

        default:
            return;   // VALUE/ERR/bilinmeyen: düğümde yoksay
        }
    }

    // Kanal ChannelCallback imzası: fn(payload, len, ctx).
    static void req_thunk(u8* payload, u8 len, void* ctx) {
        static_cast<Server*>(ctx)->handle(payload, len);
    }

    ChannelT*    _ch       = nullptr;
    u8           _count    = 0;
    EventHandler _on_event{};
    u8           _head[3]{};            // giden VALUE/ERR öneki (reliability için kalıcı)
    Entry        _table[MAX_PARAM]{};
};

} // namespace parameters
} // namespace overlays
} // namespace minros
