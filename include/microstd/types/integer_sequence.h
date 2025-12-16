#ifndef MICROSTD_TYPES_INTEGER_SEQUENCE_H
#define MICROSTD_TYPES_INTEGER_SEQUENCE_H

#include "microstd/int_types.h"

namespace microstd::types {

/**
 * @brief Compile-time sequence of integer values.
 * @tparam T Integer type
 * @tparam Ints Sequence of integer values
 */
template <typename T, T... Ints> class integer_sequence {
    static constexpr uint32_t size() { return sizeof...(Ints); }
};

template <uint32_t... I> using index_sequence = integer_sequence<uint32_t, I...>;

namespace __detail {

    template <typename T, T I, T End, T... Ints> struct make_integer_seq {
        using type = typename make_integer_seq<T, I + 1, End, Ints..., I>::type;
    };

    template <typename T, T Size, T... Ints> struct make_integer_seq<T, Size, Size, Ints...> {
        using type = integer_sequence<T, Ints...>;
    };
}

/**
 * @brief Generate a compile-time integer sequence from 0 to Size-1.
 *
 * @tparam T Integer type
 * @tparam Size Number of elements in the sequence
 */
template <typename T, T Size> using make_integer_sequence = __detail::make_integer_seq<T, 0, Size>::type;

/**
 * @brief Generate a compile-time index sequence (uint32_t) from 0 to Size-1.
 * @tparam Size Number of elements in the sequence
 */
template <uint32_t Size> using make_index_sequence = make_integer_sequence<uint32_t, Size>;

}

#endif
