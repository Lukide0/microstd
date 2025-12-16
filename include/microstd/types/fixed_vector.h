#ifndef MICROSTD_TYPES_FIXED_VECTOR_H
#define MICROSTD_TYPES_FIXED_VECTOR_H

#include "microstd/concepts.h"
#include "microstd/int_types.h"
#include "microstd/types/array.h"
#include "microstd/types/traits.h"

namespace microstd::types {

/**
 * @brief Fixed-capacity vector container.
 *
 * @note If the vector is full, calling `push_back` results in undefined behavior.
 *       You must ensure `size() < capacity()` before adding new elements.
 *
 * @tparam T Element type
 * @tparam MaxSize Maximum number of elements
 */
template <typename T, uint32_t MaxSize> class fixed_vector_t {
private:
    using data_t = array_t<T, MaxSize>;

public:
    using index_t = data_t::index_t; /**< Index type */

    /** @brief Default constructor */
    constexpr fixed_vector_t() = default;

    /** @brief Construct from a list of elements. */
    template <convertible_to<T> F, convertible_to<T>... Rest>
    consteval fixed_vector_t(F&& first, Rest&&... rest)
        requires(sizeof...(Rest) + 1 <= MaxSize)
        : m_data(static_cast<T>(forward<F>(first)), static_cast<T>(forward<Rest>(rest))...)
        , m_size(sizeof...(Rest) + 1) { }

    /** @brief Destructor for non-destructible types (defaulted) */
    ~fixed_vector_t()
        requires(!is_destructible_v<T>)
    = default;

    /** @brief Destructor for destructible types */
    ~fixed_vector_t()
        requires(is_destructible_v<T>)
    {
        for (index_t i = 0; i < m_size; ++i) {
            m_data[i].~T();
        }
    }

    /** @brief Get a const pointer to the underlying data */
    const T* data() const { return m_data.data(); }

    /** @brief Get a pointer to the underlying data */
    T* data() { return m_data; }

    /** @brief Access element by index */
    decltype(auto) operator[](index_t index) const { return m_data[index]; }

    /** @brief Access element by index */
    T& operator[](index_t index) { return m_data[index]; }

    /** @brief Access element by index */
    decltype(auto) at(index_t index) const { return m_data[index]; }

    /** @brief Access element by index */
    T& at(index_t index) { return m_data[index]; }

    /** @brief Append a copy of an element to the vector */
    void push_back(const T& value) { m_data[m_size++] = value; }

    /** @brief Append an element by moving it into the vector */
    void push_back(T&& value) { m_data[m_size++] = move(value); }

    /** @brief Remove the last element */
    void pop_back() {
        if (m_size == 0) {
            return;
        }

        if constexpr (is_destructible_v<T>) {
            m_data[m_size].~T();
        }

        m_size -= 1;
    }

    /** @brief Get the current number of elements */
    [[nodiscard]] index_t size() const { return m_size; }

    /** @brief Get the maximum capacity of the vector */
    [[nodiscard]] constexpr index_t capacity() const { return MaxSize; }

private:
    data_t m_data;
    index_t m_size = 0;
};

}

#endif
