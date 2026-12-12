#pragma once
#include <cstring>
#include "minros/interfaces/msg_base.hpp"

/// @file range.hpp
/// @brief Range — alt/üst sınır çifti mesajı (std_msgs).

namespace minros::interfaces::std_msgs {

/// @brief İki float'lık aralık (`a`, `b`) — 8 byte, little-endian wire.
struct Range : MsgBase<Range> {

    friend struct MsgBase<Range>;

    static constexpr u8  SIZE      = 2u * sizeof(f32);  ///< a (4) + b (4) = 8 byte.
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x0C;   ///< std_msgs-yerel: RANGE.

    f32 a{0.0f};
    f32 b{0.0f};

private:
    void deserialize(const u8* buf) noexcept {
        a = utils::endian::load_le<f32>(buf);
        b = utils::endian::load_le<f32>(buf + sizeof(f32));
    }

    void serialize(u8* buf) const noexcept {
        utils::endian::store_le<f32>(buf,                 a);
        utils::endian::store_le<f32>(buf + sizeof(f32), b);
    }
};

static_assert(sizeof(Range) == Range::SIZE, "Range: beklenmedik padding!");

}  // namespace minros::interfaces::std_msgs
