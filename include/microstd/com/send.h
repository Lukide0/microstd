#ifndef MICROSTD_COM_SEND_H
#define MICROSTD_COM_SEND_H

#include "microstd/concepts.h"
#include "microstd/int_types.h"
#include "microstd/types/array.h"
#include "microstd/types/fixed_vector.h"

namespace microstd::com {

/**
 * @brief Concept for types that provide a `send` method.
 */
template <typename T>
concept sender = requires(uint8_t data) {
    { T::send(data) };
};

/**
 * @brief Utility for sending data using a sender type.
 *
 * Provides methods to send integers, C-strings, byte arrays, and fixed-size arrays.
 */
template <sender Sender> struct Send {
    /** @brief Send a single byte */
    static void u8(uint8_t data) { Sender::send(data); }

    /** @brief Send a 16-bit integer (big-endian) */
    static void u16(uint16_t data) {
        u8(data >> 8);
        u8(data & uint8_max);
    }

    /** @brief Send a 32-bit integer (big-endian) */
    static void u32(uint32_t data) {
        u16(data >> 16);
        u16(data & uint16_max);
    }

    /** @brief Send a 64-bit integer (big-endian) */
    static void u64(uint64_t data) {
        u32<Sender>(data >> 32);
        u32<Sender>(data & uint32_max);
    }

    /** @brief Send a null-terminated C-string (without the null) */
    static void c_str(const char* c_str) {
        while (*c_str != '\0') {
            u8(*c_str);
            ++c_str;
        }
    }

    /** @brief Send a null-terminated C-string including the terminating null */
    static void terminated_c_str(const char* c_str) {
        while (*c_str != '\0') {
            u8(*c_str);
            ++c_str;
        }

        u8('\0');
    }

    /** @brief Send a sequence of bytes */
    static void bytes(const uint8_t* bytes, uint16_t size) {
        for (; size > 0; --size) {
            u8(*bytes);
            ++bytes;
        }
    }

    /** @brief Send a string as bytes */
    static void str(const char* str, uint16_t size) { bytes(reinterpret_cast<const uint8_t*>(str), size); }

    /** @brief Send a fixed-size array of bytes */
    template <uint16_t Size> static void bytes(const types::array_t<uint8_t, Size>& array) {
        bytes(array.data(), array.size());
    }

    /** @brief Send a fixed-capacity vector of bytes */
    template <uint16_t MaxSize> static void bytes(const types::fixed_vector_t<uint8_t, MaxSize>& vector) {
        bytes(vector.data(), vector.size());
    }
};

}

#endif
