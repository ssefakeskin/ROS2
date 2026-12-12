#pragma once
#include <cstring>
#include "minros/interfaces/msg_base.hpp"

/// @file pan_tilt.hpp
/// @brief PanTilt — pan/tilt açı çifti mesajı (geometry_msgs).

namespace minros::interfaces::geometry_msgs {

/// @brief Pan/tilt açı çifti (`pan`, `tilt`, radyan) — 8 byte, little-endian wire.
struct PanTilt : MsgBase<PanTilt> {

    friend struct MsgBase<PanTilt>;

    static constexpr u8  SIZE      = 2u * sizeof(f32);  ///< pan (4) + tilt (4) = 8 byte.
    static constexpr u8  FAMILY_ID = 0x01;   ///< geometry_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x03;   ///< geometry_msgs-yerel: PAN_TILT.

    f32 pan{0.0f};
    f32 tilt{0.0f};

private:
    void deserialize(const u8* buf) noexcept {
        pan  = utils::endian::load_le<f32>(buf);
        tilt = utils::endian::load_le<f32>(buf + sizeof(f32));
    }

    void serialize(u8* buf) const noexcept {
        utils::endian::store_le<f32>(buf,                 pan);
        utils::endian::store_le<f32>(buf + sizeof(f32), tilt);
    }
};

static_assert(sizeof(PanTilt) == PanTilt::SIZE, "PanTilt: beklenmedik padding!");

}  // namespace minros::interfaces::geometry_msgs
