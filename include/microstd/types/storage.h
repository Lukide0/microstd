#ifndef MICROSTD_TYPES_STORAGE_H
#define MICROSTD_TYPES_STORAGE_H

#include "microstd/int_types.h"
#include "microstd/types/conditional.h"

namespace microstd::types {

/**
 * @brief Select an unsigned integer type capable of storing values up to `Size`.
 *
 * Chooses the smallest type among `uint8_t`, `uint16_t`, `uint32_t`, or `uint64_t`
 * that can hold values from 0 to `Size`.
 *
 * @tparam Size Maximum value to store
 */
template <uint64_t Size> struct storage {
    // clang-format off
    using type = conditional_t<
        Size <= uint8_max,
        uint8_t,
        conditional_t<
            Size <= uint16_max,
            uint16_t,
            conditional_t<
                Size <= uint32_max,
                uint32_t,
                uint64_t>
            >
        >;
    // clang-format on
};

/** @brief Helper alias to get the appropriate storage type */
template <uint64_t Size> using storage_t = storage<Size>::type;

}

#endif
