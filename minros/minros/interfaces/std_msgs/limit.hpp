#pragma once
#include <cstring>
#include "minros/interfaces/msg_base.hpp"

/// @file limit.hpp
/// @brief Limit — alt/üst sınır çifti mesajı (std_msgs).

namespace minros::interfaces::std_msgs {

/// @brief Alt/üst sınır çifti (`min`, `max`) — 8 byte, little-endian wire.
struct Limit : MsgBase<Limit> {

    friend struct MsgBase<Limit>;

    static constexpr u8  SIZE      = 2u * sizeof(f32);  ///< min (4) + max (4) = 8 byte.
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x0B;   ///< std_msgs-yerel: LIMIT.

    f32 min{0.0f};
    f32 max{0.0f};

private:
    void deserialize(const u8* buf) noexcept {
        min = utils::endian::load_le<f32>(buf);
        max = utils::endian::load_le<f32>(buf + sizeof(f32));
    }

    void serialize(u8* buf) const noexcept {
        utils::endian::store_le<f32>(buf,               min);
        utils::endian::store_le<f32>(buf + sizeof(f32), max);
    }
};

static_assert(sizeof(Limit) == Limit::SIZE, "Limit: beklenmedik padding!");

}  // namespace minros::interfaces::std_msgs
