#ifndef MICROSTD_TIME_TIMER_AVR_TIMER_BASE_H
#define MICROSTD_TIME_TIMER_AVR_TIMER_BASE_H

#include "microstd/concepts.h"
#include "microstd/int_types.h"
#include "microstd/time/timer/avr/clock_source.h"
#include "microstd/time/timer/avr/interrupt_manager.h"
#include "microstd/time/timer/avr/timer.h"
#include "microstd/types/array.h"

namespace microstd::time::avr {

template <uint32_t... Sources> struct internal_sources_t {
    static constexpr auto values   = types::to_array<uint32_t>(Sources...);
    static constexpr uint32_t size = sizeof...(Sources);
};

template <typename T>
concept are_internal_sources = requires {
    T::values;
    T::size;

    { T::size } -> unsigned_type;
    { T::values } -> similar_as<types::array_t<uint32_t, T::size>>;
};

template <typename T>
concept is_mode_setter = requires {
    { T::set_mode() } -> same_as<void>;
    { T::template set_mode<TimerMode::Normal, PinMode::Disconnected, PinMode::Disconnected>() } -> same_as<void>;

    { T::template set_clock<ClockSourceNone>() } -> same_as<void>;
};

template <
    unsigned_type Data,
    are_internal_sources InternalSources,
    is_interrupt_manager<Data> IntManager,
    is_mode_setter ModeSetter>
struct avr_timer_base {
    using data_t                   = Data;
    static constexpr data_t bottom = 0;
    static constexpr data_t max    = integer_limits<data_t>::max;

    static constexpr auto internal_sources = InternalSources::values;

    static void disable_interrupts() { IntManager::disable_interrupts(); }

    static void clear_flags() { IntManager::clear_flags(); }

    static void enable_overflow_int() { IntManager::enable_overflow_int(); }

    static void disable_overflow_int() { IntManager::disable_overflow_int(); }

    static void enable_match_a_int() { IntManager::enable_match_a_int(); }

    static void disable_match_a_int() { IntManager::disable_match_a_int(); }

    static void enable_match_b_int() { IntManager::enable_match_b_int(); }

    static void disable_match_b_int() { IntManager::disable_match_b_int(); }

    static bool is_overflow_flag() { return IntManager::is_overflow_flag(); }

    static void clear_overflow_flag() { IntManager::clear_overflow_flag(); }

    static bool is_match_a_flag() { return IntManager::is_match_a_flag(); }

    static bool is_match_b_flag() { return IntManager::is_match_b_flag(); }

    static void clear_match_a_flag() { IntManager::clear_match_a_flag(); }

    static void clear_match_b_flag() { IntManager::clear_match_b_flag(); }

    static void set_value(data_t value) { IntManager::set_value(value); }

    static data_t get_value() { return IntManager::get_value(); }

    static void set_compare_a(data_t value) { IntManager::set_compare_a(value); }

    static void set_compare_b(data_t value) { IntManager::set_compare_b(value); }

    static data_t get_compare_a() { return IntManager::get_compare_a(); }

    static data_t get_compare_b() { return IntManager::get_compare_b(); }

    template <
        TimerMode Mode = TimerMode::Normal,
        PinMode PinA   = PinMode::Disconnected,
        PinMode PinB   = PinMode::Disconnected>
    static void set_mode() {
        ModeSetter::template set_mode<Mode, PinA, PinB>();
    }

    template <clock_source Source>
        requires(
            (Source::type == ClockSourceType::Internal && internal_sources.contains(Source::prescale))
            || Source::type != ClockSourceType::Internal
        )
    static void set_clock() {
        ModeSetter::template set_clock<Source>();
    }
};

}

#endif
