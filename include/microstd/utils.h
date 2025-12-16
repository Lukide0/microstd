#ifndef MICROSTD_UTILS_H
#define MICROSTD_UTILS_H

#include "microstd/types/traits.h"

namespace microstd {

/**
 * @brief Cast an object to an rvalue reference, enabling move semantics.
 *
 * @tparam T Type of the argument
 * @param arg Object to move
 * @return Rvalue reference to the object
 */
template <typename T> constexpr types::remove_ref_t<T>&& move(T&& arg) {
    return static_cast<types::remove_ref_t<T>&&>(arg);
}

template <typename T> constexpr T* move(T* arg) { return arg; }

/**
 * @brief Cast an lvalue reference to a forwarding reference.
 *
 * @tparam T Target type
 * @param arg Lvalue reference
 * @return Forwarded reference
 */
template <typename T> constexpr T& forward(types::remove_ref_t<T>& arg) { return static_cast<T&>(arg); }

/**
 * @brief Cast an rvalue reference to a forwarding reference.
 *
 * @tparam T Target type
 * @param arg Rvalue reference
 * @return Forwarded reference
 */
template <typename T> constexpr T&& forward(types::remove_ref_t<T>&& arg) { return static_cast<T&&>(arg); }

}

#endif
