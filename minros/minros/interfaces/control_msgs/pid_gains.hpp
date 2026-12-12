#pragma once
#include <cstring>
#include "minros/interfaces/msg_base.hpp"

/// @file pid_gains.hpp
/// @brief PidGains — PID kontrolör katsayıları mesajı (control_msgs).

namespace minros::interfaces::control_msgs {

/// @brief PID kontrolör katsayıları (`kp`, `ki`, `kd`) — 12 byte, little-endian wire.
struct PidGains : MsgBase<PidGains> {

    friend struct MsgBase<PidGains>;

    static constexpr u8  SIZE      = 3u * sizeof(f32);  ///< kp (4) + ki (4) + kd (4) = 12 byte.
    static constexpr u8  FAMILY_ID = 0x02;   ///< control_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x00;   ///< control_msgs-yerel: PID_GAINS.

    f32 kp{0.0f};
    f32 ki{0.0f};
    f32 kd{0.0f};

private:
    void deserialize(const u8* buf) noexcept {
        kp = utils::endian::load_le<f32>(buf);
        ki = utils::endian::load_le<f32>(buf +     sizeof(f32));
        kd = utils::endian::load_le<f32>(buf + 2 * sizeof(f32));
    }

    void serialize(u8* buf) const noexcept {
        utils::endian::store_le<f32>(buf,                 kp);
        utils::endian::store_le<f32>(buf +     sizeof(f32), ki);
        utils::endian::store_le<f32>(buf + 2 * sizeof(f32), kd);
    }
};

static_assert(sizeof(PidGains) == PidGains::SIZE, "PidGains: beklenmedik padding!");

}  // namespace minros::interfaces::control_msgs
