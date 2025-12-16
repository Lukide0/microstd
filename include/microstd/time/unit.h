#ifndef MICROSTD_TIME_UNIT_H
#define MICROSTD_TIME_UNIT_H

#include "microstd/concepts.h"
#include "microstd/int_types.h"

namespace microstd::time {

/**
 * @brief Time unit enumeration.
 */
enum class TimeUnitType {
    Microsecond, /**< Microsecond unit */
    Millisecond, /**< Millisecond unit */
    Second, /**< Second unit */
    Minute, /**< Minute unit */
    Hour, /**< Hour unit */
};

/**
 * @brief Compile-time representation of a time unit and its value.
 *
 * @tparam Type  Time unit type
 * @tparam Value Unit value
 */
template <TimeUnitType Type, uint16_t Value> struct TimeUnit {
    static constexpr TimeUnitType unit = Type; /**< Time unit type */
    static constexpr uint16_t value    = Value; /**< Unit value */

    /**
     * @brief Get the number of units per second.
     *
     * @return Units per second, or 0 if not representable
     */
    static consteval uint64_t per_second() {
        switch (unit) {
        case TimeUnitType::Microsecond:
            return 1'000'000 / value;
        case TimeUnitType::Millisecond:
            return 1'000 / value;
        case TimeUnitType::Second:
            return 1;
        case TimeUnitType::Minute:
        case TimeUnitType::Hour:
            return 0;
        }
    }
};

/**
 * @brief Microsecond-based time unit.
 *
 * @tparam Value Unit value
 */
template <uint16_t Value> using Microseconds = TimeUnit<TimeUnitType::Microsecond, Value>;

/**
 * @brief Millisecond-based time unit.
 *
 * @tparam Value Unit value
 */
template <uint16_t Value> using Milliseconds = TimeUnit<TimeUnitType::Millisecond, Value>;

/**
 * @brief Second-based time unit.
 *
 * @tparam Value Unit value
 */
template <uint16_t Value> using Seconds = TimeUnit<TimeUnitType::Second, Value>;

/**
 * @brief Minute-based time unit.
 *
 * @tparam Value Unit value
 */
template <uint16_t Value> using Minutes = TimeUnit<TimeUnitType::Minute, Value>;

/**
 * @brief Hour-based time unit.
 *
 * @tparam Value Unit value
 */
template <uint16_t Value> using Hours = TimeUnit<TimeUnitType::Hour, Value>;

/**
 * @brief Concept defining a valid compile-time time unit.
 */
template <typename T>
concept time_unit = requires {
    T::unit;
    T::value;

    { T::unit } -> similar_as<TimeUnitType>;
    { T::value } -> similar_as<uint16_t>;
    { T::per_second() } -> similar_as<uint64_t>;
};

}

#endif
