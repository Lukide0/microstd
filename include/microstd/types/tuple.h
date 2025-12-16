#ifndef MICROSTD_TYPES_TUPLE_H
#define MICROSTD_TYPES_TUPLE_H

#include "microstd/int_types.h"
#include "microstd/types/traits.h"

namespace microstd::types {

namespace __detail {
    template <uint32_t I, typename T> struct Leaf {
        using type = T;
        T value;
    };

    template <uint32_t I, typename... Types> struct TupleImpl;

    template <uint32_t I> struct TupleImpl<I> { };

    template <uint32_t I, typename T, typename... Tail>
    struct TupleImpl<I, T, Tail...> : public Leaf<I, T>, public TupleImpl<I + 1, Tail...> { };

    template <typename T, typename Tuple> struct tuple_contains;

    template <typename T, uint32_t I, typename... Types> struct tuple_contains<T, TupleImpl<I, Types...>> {
        static constexpr bool value = (are_same_v<T, Types> || ...);
    };

    template <uint32_t I, typename... Types> struct TupleElementImpl;

    template <typename T, typename... Tail> struct TupleElementImpl<0, T, Tail...> {
        using type = T;
    };

    template <uint32_t I, typename T, typename... Tail> struct TupleElementImpl<I, T, Tail...> {
        using type = typename TupleElementImpl<I - 1, Tail...>::type;
    };

    template <uint32_t I, typename T> struct TupleElement;

    template <uint32_t I, typename... Types> struct TupleElement<I, TupleImpl<0, Types...>> {
        using type = TupleElementImpl<I, Types...>::type;
    };
}

/**
 * @brief Alias for a tuple.
 *
 * @tparam Types Types to store in the tuple
 */
template <typename... Types> using tuple = __detail::TupleImpl<0, Types...>;

/**
 * @brief Access the I-th element of a tuple (lvalue).
 *
 * @tparam I Index of the element
 * @return Reference to the I-th element
 */
template <uint32_t I, typename T, typename... Tail> auto& tuple_get(__detail::TupleImpl<I, T, Tail...>& tuple) {
    return tuple.__detail::template Leaf<I, T>::value;
}

/**
 * @brief Access the I-th element of a tuple (const lvalue).
 *
 * @tparam I Index of the element
 * @return Const reference to the I-th element
 */
template <uint32_t I, typename T, typename... Tail>
const auto& tuple_get(const __detail::TupleImpl<I, T, Tail...>& tuple) {
    return tuple.__detail::template Leaf<I, T>::value;
}

/**
 * @brief Extract the type of the I-th element in a tuple.
 *
 * @tparam I Index
 * @tparam Tuple Tuple type
 */
template <uint32_t I, typename Tuple> using tuple_element_t = __detail::TupleElement<I, Tuple>::type;

/**
 * @brief Check if a tuple contains a type T.
 *
 * @tparam T Type to check
 * @tparam Tuple Tuple type
 */
template <typename T, typename Tuple> using tuple_contains = __detail::tuple_contains<T, Tuple>;

/** @brief Helper constant for `tuple_contains` */
template <typename T, typename Tuple> inline constexpr bool tuple_contains_v = tuple_contains<T, Tuple>::value;

}

#endif
