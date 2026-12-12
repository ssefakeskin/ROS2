#pragma once
#include <cstring>
#include "minros/interfaces/msg_base.hpp"

/// @file quaternion.hpp
/// @brief Quaternion — birim kuaterniyon mesajı (geometry_msgs).

namespace minros::interfaces::geometry_msgs {

/// @brief Birim kuaterniyon (x, y, z, w) — 16 byte, little-endian wire.
struct Quaternion : MsgBase<Quaternion> {

    friend struct MsgBase<Quaternion>;

    static constexpr u8  SIZE      = 4u * sizeof(f32);  ///< 16 byte.
    static constexpr u8  FAMILY_ID = 0x01;   ///< geometry_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x01;   ///< geometry_msgs-yerel: QUATERNION.

    f32 x{0.0f};
    f32 y{0.0f};
    f32 z{0.0f};
    f32 w{1.0f};

private:
    void deserialize(const u8* buf) noexcept {
        x = utils::endian::load_le<f32>(buf);
        y = utils::endian::load_le<f32>(buf +     sizeof(f32));
        z = utils::endian::load_le<f32>(buf + 2 * sizeof(f32));
        w = utils::endian::load_le<f32>(buf + 3 * sizeof(f32));
    }

    void serialize(u8* buf) const noexcept {
        utils::endian::store_le<f32>(buf,                 x);
        utils::endian::store_le<f32>(buf +     sizeof(f32), y);
        utils::endian::store_le<f32>(buf + 2 * sizeof(f32), z);
        utils::endian::store_le<f32>(buf + 3 * sizeof(f32), w);
    }
};

static_assert(sizeof(Quaternion) == Quaternion::SIZE, "Quaternion: beklenmedik padding!");

}  // namespace minros::interfaces::geometry_msgs
