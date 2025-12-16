#ifndef MICROSTD_INT_TYPES_H
#define MICROSTD_INT_TYPES_H

namespace microstd {

// 8-bit types
#ifdef __INT8_TYPE__

using int8_t  = __INT8_TYPE__;
using uint8_t = __UINT8_TYPE__;

#else

using int8_t  = char;
using uint8_t = unsigned char;

#endif

// 16-bit types
#ifdef __INT16_TYPE__

using int16_t  = __INT16_TYPE__;
using uint16_t = __UINT16_TYPE__;

#else

using int16_t  = short;
using uint16_t = unsigned short;

#endif

// 32-bit types
#ifdef __INT32_TYPE__

using int32_t  = __INT32_TYPE__;
using uint32_t = __UINT32_TYPE__;

#else

using int32_t  = short;
using uint32_t = unsigned short;

#endif

// 64-bit types
#ifdef __INT64_TYPE__

using int64_t  = __INT64_TYPE__;
using uint64_t = __UINT64_TYPE__;

#else

using int64_t  = short;
using uint64_t = unsigned short;

#endif

static_assert(sizeof(int8_t) == 1);
static_assert(sizeof(uint8_t) == 1);
static_assert(sizeof(int16_t) == 2);
static_assert(sizeof(uint16_t) == 2);
static_assert(sizeof(int32_t) == 4);
static_assert(sizeof(uint32_t) == 4);
static_assert(sizeof(int64_t) == 8);
static_assert(sizeof(uint64_t) == 8);

constexpr int8_t int8_min   = -128;
constexpr int8_t int8_max   = 127;
constexpr uint8_t uint8_max = 255;

constexpr int16_t int16_min   = -32768;
constexpr int16_t int16_max   = 32767;
constexpr uint16_t uint16_max = 65535;

constexpr int32_t int32_min   = -2147483648;
constexpr int32_t int32_max   = 2147483647;
constexpr uint32_t uint32_max = 4294967295U;

constexpr int64_t int64_min   = -9223372036854775807LL - 1;
constexpr int64_t int64_max   = 9223372036854775807LL;
constexpr uint64_t uint64_max = 18446744073709551615ULL;

template <typename T> struct integer_limits;

template <> struct integer_limits<int8_t> {
    static constexpr int8_t min = int8_min;
    static constexpr int8_t max = int8_max;
};

template <> struct integer_limits<uint8_t> {
    static constexpr uint8_t min = 0;
    static constexpr uint8_t max = uint8_max;
};

template <> struct integer_limits<int16_t> {
    static constexpr int16_t min = int16_min;
    static constexpr int16_t max = int16_max;
};

template <> struct integer_limits<uint16_t> {
    static constexpr uint16_t min = 0;
    static constexpr uint16_t max = uint16_max;
};

template <> struct integer_limits<int32_t> {
    static constexpr int32_t min = int32_min;
    static constexpr int32_t max = int32_max;
};

template <> struct integer_limits<uint32_t> {
    static constexpr uint32_t min = 0;
    static constexpr uint32_t max = uint32_max;
};

template <> struct integer_limits<int64_t> {
    static constexpr int64_t min = int64_min;
    static constexpr int64_t max = int64_max;
};

template <> struct integer_limits<uint64_t> {
    static constexpr uint64_t min = 0;
    static constexpr uint64_t max = uint64_max;
};

}

#endif
