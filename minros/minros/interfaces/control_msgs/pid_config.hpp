#pragma once
#include <cstring>
#include "minros/interfaces/msg_base.hpp"
#include "minros/interfaces/std_msgs/limit.hpp"
#include "pid_gains.hpp"

/// @file pid_config.hpp
/// @brief PidConfig — PID kontrolör tam konfigürasyonu mesajı (control_msgs).

namespace minros::interfaces::control_msgs {

/// @brief PID kontrolör konfigürasyonu (`gains`, `output_limit`,
///        `integral_limit`, `derivative_filter_coefficient`, `error_epsilon`)
///        — 36 byte, little-endian wire.
struct PidConfig : MsgBase<PidConfig> {

    friend struct MsgBase<PidConfig>;

    static constexpr u8  SIZE      = PidGains::SIZE + 2u * std_msgs::Limit::SIZE
                                    + 2u * sizeof(f32);  ///< gains (12) + output_limit (8) + integral_limit (8) + derivative_filter_coefficient (4) + error_epsilon (4) = 36 byte.
    static constexpr u8  FAMILY_ID = 0x02;   ///< control_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x01;   ///< control_msgs-yerel: PID_CONFIG.

    PidGains         gains;
    std_msgs::Limit  output_limit;
    std_msgs::Limit  integral_limit;
    f32              derivative_filter_coefficient{0.0f};
    f32              error_epsilon{0.0f};

private:
    void deserialize(const u8* buf) noexcept {
        (void)gains.from_bytes(buf, PidGains::SIZE);
        (void)output_limit.from_bytes(buf + PidGains::SIZE, std_msgs::Limit::SIZE);
        (void)integral_limit.from_bytes(buf + PidGains::SIZE + std_msgs::Limit::SIZE,
                                         std_msgs::Limit::SIZE);
        derivative_filter_coefficient = utils::endian::load_le<f32>(
            buf + PidGains::SIZE + 2u * std_msgs::Limit::SIZE);
        error_epsilon = utils::endian::load_le<f32>(
            buf + PidGains::SIZE + 2u * std_msgs::Limit::SIZE + sizeof(f32));
    }

    void serialize(u8* buf) const noexcept {
        gains.to_bytes(buf);
        output_limit.to_bytes(buf + PidGains::SIZE);
        integral_limit.to_bytes(buf + PidGains::SIZE + std_msgs::Limit::SIZE);
        utils::endian::store_le<f32>(buf + PidGains::SIZE + 2u * std_msgs::Limit::SIZE,
                                      derivative_filter_coefficient);
        utils::endian::store_le<f32>(
            buf + PidGains::SIZE + 2u * std_msgs::Limit::SIZE + sizeof(f32),
            error_epsilon);
    }
};

static_assert(sizeof(PidConfig) == PidConfig::SIZE, "PidConfig: beklenmedik padding!");

}  // namespace minros::interfaces::control_msgs
