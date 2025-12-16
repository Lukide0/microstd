#ifndef MICROSTD_TIME_TIMER_AVR_TIMER_H
#define MICROSTD_TIME_TIMER_AVR_TIMER_H

#include "microstd/concepts.h"
#include "microstd/time/timer/avr/clock_source.h"

namespace microstd::time::avr {

enum class TimerMode {
    Normal,
    CTC,
};

enum class PinMode {
    Disconnected,
    ToggleOnMatch,
    ClearOnMatch,
    SetOnMatch,
};

template <typename T>
concept is_avr_timer = requires {
    typename T::data_t;

    { T::bottom } -> convertible_to<typename T::data_t>;
    { T::max } -> convertible_to<typename T::data_t>;

    T::internal_sources;
    { T::internal_sources.contains(0) } -> same_as<bool>;

    { T::disable_interrupts() } -> same_as<void>;
    { T::clear_flags() } -> same_as<void>;

    { T::enable_overflow_int() } -> same_as<void>;
    { T::disable_overflow_int() } -> same_as<void>;
    { T::enable_match_a_int() } -> same_as<void>;
    { T::disable_match_a_int() } -> same_as<void>;
    { T::enable_match_b_int() } -> same_as<void>;
    { T::disable_match_b_int() } -> same_as<void>;

    { T::is_overflow_flag() } -> same_as<bool>;
    { T::clear_overflow_flag() } -> same_as<void>;
    { T::is_match_a_flag() } -> same_as<bool>;
    { T::is_match_b_flag() } -> same_as<bool>;
    { T::clear_match_a_flag() } -> same_as<void>;
    { T::clear_match_b_flag() } -> same_as<void>;

    { T::set_value(microstd::types::declval<typename T::data_t>()) } -> same_as<void>;
    { T::get_value() } -> same_as<typename T::data_t>;
    { T::set_compare_a(microstd::types::declval<typename T::data_t>()) } -> same_as<void>;
    { T::set_compare_b(microstd::types::declval<typename T::data_t>()) } -> same_as<void>;
    { T::get_compare_a() } -> same_as<typename T::data_t>;
    { T::get_compare_b() } -> same_as<typename T::data_t>;

    { T::template set_mode<TimerMode::Normal, PinMode::Disconnected, PinMode::Disconnected>() } -> same_as<void>;

    { T::template set_clock<ClockSourceNone>() } -> same_as<void>;
};

}

#endif
