#ifndef MICROSTD_TYPES_ARRAY_H
#define MICROSTD_TYPES_ARRAY_H

#include "microstd/concepts.h"
#include "microstd/int_types.h"
#include "microstd/types/storage.h"
#include "microstd/types/traits.h"
#include "microstd/utils.h"

namespace microstd::types {

/**
 * @brief Fixed-size array container.
 *
 * @tparam T Element type
 * @tparam Size Number of elements
 */
template <typename T, uint32_t Size> class array_t {
public:
    using index_t                     = storage_t<Size - 1>; /**< Index type */
    static constexpr index_t elements = Size; /**< Number of elements */

    /** @brief Default constructor */
    constexpr array_t() = default;

    /**
     * @brief Construct array from exactly `Size` elements.
     */
    template <convertible_to<T>... U>
    constexpr array_t(U&&... u)
        requires(sizeof...(U) == Size)
        : m_data { static_cast<T>(forward<U>(u))... } { }

    /**
     * @brief Construct array from fewer than `Size` elements, remaining elements not initialized.
     */
    template <typename... U>
    consteval explicit array_t(U&&... u)
        requires(sizeof...(U) < Size)
        : m_data() {
        uint32_t i = 0;
        ((m_data[i++] = static_cast<T>(forward<U>(u))), ...);
    }

    /** @brief Get const pointer to underlying data */
    const T* data() const { return m_data; }

    /** @brief Get pointer to underlying data */
    T* data() { return m_data; }

    /** @brief Begin iterator */
    const T* begin() const { return data(); }

    /** @brief Begin iterator */
    T* begin() { return data(); }

    /** @brief End iterator */
    const T* end() const { return data() + Size + 1; }

    /** @brief End iterator */
    T* end() { return data() + Size + 1; }

    /** @brief Access element by index */
    constexpr decltype(auto) operator[](index_t index) const { return m_data[index]; }

    /** @brief Access element by index */
    T& operator[](index_t index) { return m_data[index]; }

    /** @brief Access element by index */
    constexpr decltype(auto) at(index_t index) const { return m_data[index]; }

    /** @brief Access element by index */
    T& at(index_t index) { return m_data[index]; }

    /** @brief Get the number of elements */
    [[nodiscard]] constexpr index_t size() const { return Size; }

    /**
     * @brief Check if the array contains a value.
     *
     * @param value Value to search
     * @return true if value exists in the array
     */
    consteval bool contains(T value) const {
        for (index_t i = 0; i < Size; ++i) {
            if (m_data[i] == value) {
                return true;
            }
        }

        return false;
    }

private:
    T m_data[Size];
};

/**
 * @brief Helper function to create a fixed-size array from arguments.
 * @return array_t with elements
 */
template <typename T, typename... Rest>
constexpr array_t<remove_ref_t<T>, sizeof...(Rest) + 1> to_array(T first, Rest... rest) {
    return array_t<remove_ref_t<T>, sizeof...(Rest) + 1>(first, rest...);
}

}

#endif
