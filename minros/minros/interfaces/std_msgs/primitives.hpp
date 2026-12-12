#pragma once
#include <cstring>
#include "minros/interfaces/msg_base.hpp"

/// @file primitives.hpp
/// @brief İlkel skaler mesaj tipleri (std_msgs): UInt8, Int8, Bool, UInt16,
///        Int16, UInt32, Int32, Float32, UInt64, Int64, Float64.

namespace minros::interfaces::std_msgs {

// ── UInt8 ────────────────────────────────────────────────── 1 byte ──

/// @brief 8-bit işaretsiz tamsayı mesajı — 1 byte.
struct UInt8 : MsgBase<UInt8> {
    friend struct MsgBase<UInt8>;
    static constexpr u8  SIZE      = sizeof(u8);
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x00;   ///< std_msgs-yerel: UINT8.
    u8 value{0};
private:
    void deserialize(const u8* buf) noexcept { value = buf[0]; }
    void serialize(u8* buf)   const noexcept { buf[0] = value; }
};

// ── Int8 ─────────────────────────────────────────────────── 1 byte ──

/// @brief 8-bit işaretli tamsayı mesajı — 1 byte.
struct Int8 : MsgBase<Int8> {
    friend struct MsgBase<Int8>;
    static constexpr u8  SIZE      = sizeof(i8);
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x01;   ///< std_msgs-yerel: INT8.
    i8 value{0};
private:
    void deserialize(const u8* buf) noexcept { value = static_cast<i8>(buf[0]); }
    void serialize(u8* buf)   const noexcept { buf[0] = static_cast<u8>(value); }
};

// ── Bool ─────────────────────────────────────────────────── 1 byte ──

/// @brief Boolean mesajı — 1 byte (0x00/0x01).
struct Bool : MsgBase<Bool> {
    friend struct MsgBase<Bool>;
    static constexpr u8  SIZE      = sizeof(u8);
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x02;   ///< std_msgs-yerel: BOOL.
    bool value{false};
private:
    void deserialize(const u8* buf) noexcept { value = buf[0] != 0; }
    void serialize(u8* buf)   const noexcept { buf[0] = value ? 1u : 0u; }
};

// ── UInt16 ───────────────────────────────────────────────── 2 byte ──

/// @brief 16-bit işaretsiz tamsayı mesajı — 2 byte, little-endian wire.
struct UInt16 : MsgBase<UInt16> {
    friend struct MsgBase<UInt16>;
    static constexpr u8  SIZE      = sizeof(u16);
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x03;   ///< std_msgs-yerel: UINT16.
    u16 value{0};
private:
    void deserialize(const u8* buf) noexcept { value = utils::endian::load_le<u16>(buf); }
    void serialize(u8* buf)   const noexcept { utils::endian::store_le<u16>(buf, value); }
};

// ── Int16 ────────────────────────────────────────────────── 2 byte ──

/// @brief 16-bit işaretli tamsayı mesajı — 2 byte, little-endian wire.
struct Int16 : MsgBase<Int16> {
    friend struct MsgBase<Int16>;
    static constexpr u8  SIZE      = sizeof(i16);
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x04;   ///< std_msgs-yerel: INT16.
    i16 value{0};
private:
    void deserialize(const u8* buf) noexcept { value = utils::endian::load_le<i16>(buf); }
    void serialize(u8* buf)   const noexcept { utils::endian::store_le<i16>(buf, value); }
};

// ── UInt32 ───────────────────────────────────────────────── 4 byte ──

/// @brief 32-bit işaretsiz tamsayı mesajı — 4 byte, little-endian wire.
struct UInt32 : MsgBase<UInt32> {
    friend struct MsgBase<UInt32>;
    static constexpr u8  SIZE      = sizeof(u32);
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x05;   ///< std_msgs-yerel: UINT32.
    u32 value{0};
private:
    void deserialize(const u8* buf) noexcept { value = utils::endian::load_le<u32>(buf); }
    void serialize(u8* buf)   const noexcept { utils::endian::store_le<u32>(buf, value); }
};

// ── Int32 ────────────────────────────────────────────────── 4 byte ──

/// @brief 32-bit işaretli tamsayı mesajı — 4 byte, little-endian wire.
struct Int32 : MsgBase<Int32> {
    friend struct MsgBase<Int32>;
    static constexpr u8  SIZE      = sizeof(i32);
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x06;   ///< std_msgs-yerel: INT32.
    i32 value{0};
private:
    void deserialize(const u8* buf) noexcept { value = utils::endian::load_le<i32>(buf); }
    void serialize(u8* buf)   const noexcept { utils::endian::store_le<i32>(buf, value); }
};

// ── Float32 ─────────────────────────────────────────────── 4 byte ──

/// @brief 32-bit float değer mesajı — 4 byte, little-endian wire.
struct Float32 : MsgBase<Float32> {
    friend struct MsgBase<Float32>;
    static constexpr u8  SIZE      = sizeof(f32);
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x07;   ///< std_msgs-yerel: FLOAT32.
    f32 value{0.0f};
private:
    void deserialize(const u8* buf) noexcept { value = utils::endian::load_le<f32>(buf); }
    void serialize(u8* buf)   const noexcept { utils::endian::store_le<f32>(buf, value); }
};

// ── UInt64 ───────────────────────────────────────────────── 8 byte ──

/// @brief 64-bit işaretsiz tamsayı mesajı — 8 byte, little-endian wire.
struct UInt64 : MsgBase<UInt64> {
    friend struct MsgBase<UInt64>;
    static constexpr u8  SIZE      = sizeof(u64);
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x08;   ///< std_msgs-yerel: UINT64.
    u64 value{0};
private:
    void deserialize(const u8* buf) noexcept { value = utils::endian::load_le<u64>(buf); }
    void serialize(u8* buf)   const noexcept { utils::endian::store_le<u64>(buf, value); }
};

// ── Int64 ────────────────────────────────────────────────── 8 byte ──

/// @brief 64-bit işaretli tamsayı mesajı — 8 byte, little-endian wire.
struct Int64 : MsgBase<Int64> {
    friend struct MsgBase<Int64>;
    static constexpr u8  SIZE      = sizeof(i64);
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x09;   ///< std_msgs-yerel: INT64.
    i64 value{0};
private:
    void deserialize(const u8* buf) noexcept { value = utils::endian::load_le<i64>(buf); }
    void serialize(u8* buf)   const noexcept { utils::endian::store_le<i64>(buf, value); }
};

// ── Float64 ─────────────────────────────────────────────── 8 byte ──

/// @brief 64-bit float değer mesajı — 8 byte, little-endian wire.
struct Float64 : MsgBase<Float64> {
    friend struct MsgBase<Float64>;
    static constexpr u8  SIZE      = sizeof(f64);
    static constexpr u8  FAMILY_ID = 0x00;   ///< std_msgs ailesi.
    static constexpr u8  TYPE_ID   = 0x0A;   ///< std_msgs-yerel: FLOAT64.
    f64 value{0.0};
private:
    void deserialize(const u8* buf) noexcept { value = utils::endian::load_le<f64>(buf); }
    void serialize(u8* buf)   const noexcept { utils::endian::store_le<f64>(buf, value); }
};

// ── static_assert'ler ────────────────────────────────────────────────

static_assert(sizeof(UInt8)   == UInt8::SIZE,   "UInt8: beklenmedik padding!");
static_assert(sizeof(Int8)    == Int8::SIZE,    "Int8: beklenmedik padding!");
static_assert(sizeof(Bool)    == Bool::SIZE,    "Bool: beklenmedik padding!");
static_assert(sizeof(UInt16)  == UInt16::SIZE,  "UInt16: beklenmedik padding!");
static_assert(sizeof(Int16)   == Int16::SIZE,   "Int16: beklenmedik padding!");
static_assert(sizeof(UInt32)  == UInt32::SIZE,  "UInt32: beklenmedik padding!");
static_assert(sizeof(Int32)   == Int32::SIZE,   "Int32: beklenmedik padding!");
static_assert(sizeof(Float32) == Float32::SIZE, "Float32: beklenmedik padding!");
static_assert(sizeof(UInt64)  == UInt64::SIZE,  "UInt64: beklenmedik padding!");
static_assert(sizeof(Int64)   == Int64::SIZE,   "Int64: beklenmedik padding!");
static_assert(sizeof(Float64) == Float64::SIZE, "Float64: beklenmedik padding!");

}  // namespace minros::interfaces::std_msgs
