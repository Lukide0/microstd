#ifndef MICROSTD_CONCEPTS_H
#define MICROSTD_CONCEPTS_H

#include "microstd/int_types.h"
#include "microstd/types/traits.h"

namespace microstd {

/**
 * @brief Concept for types that are exactly the same.
 */
template <typename T, typename U>
concept same_as = types::are_same_v<T, U>;

/**
 * @brief Concept for types that are considered similar.
 */
template <typename T, typename U>
concept similar_as = types::are_similar_v<T, U>;

/**
 * @brief Concept for types that can be converted to another type.
 */
template <typename From, typename To>
concept convertible_to = types::is_convertible_v<From, To>;

/**
 * @brief Concept for unsigned integer types.
 */
template <typename T>
concept unsigned_type
    = similar_as<T, uint8_t> || similar_as<T, uint16_t> || similar_as<T, uint32_t> || similar_as<T, uint64_t>;

/**
 * @brief Concept for callable objects with a specific return type and arguments.
 *
 * @tparam F Callable type
 * @tparam Ret Expected return type
 * @tparam Args Argument types
 */
template <typename F, typename Ret, typename... Args>
concept callable = requires(F&& f, Args&&... args) {
    { f(forward<Args>(args)...) } -> same_as<Ret>;
};

}

#endif
