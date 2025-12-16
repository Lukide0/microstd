#ifndef MICROSTD_TIMER_TIMER_AVR_H
#define MICROSTD_TIMER_TIMER_AVR_H

#include "microstd/time/timer/avr/clock_source.h"
#include "microstd/time/timer/avr/timer.h"
#include "microstd/time/unit.h"

namespace microstd::time::avr {

template <is_avr_timer Timer> struct AVRTimerNormal {
    template <PinMode PinA = PinMode::Disconnected, PinMode PinB = PinMode::Disconnected> static void init() {
        Timer::disable_interrupts();
        // NOTE: setting the mode also stops the timer
        Timer::template set_mode<TimerMode::Normal, PinA, PinB>();

        Timer::set_value(0);
        Timer::clear_flags();
    }

    static Timer::data_t count() { return Timer::get_value(); }

    static void enable_interrupt() { Timer::enable_overflow_int(); }

    static void disable_interrupt() { Timer::disable_overflow_int(); }

    static bool flag() { return Timer::is_overflow_flag(); }

    static void clear_flag() { Timer::clear_overflow_flag(); }

    template <clock_source Source> static void start() { Timer::template set_clock<Source>(); }

    static void stop() { Timer::template set_clock<ClockSourceNone>(); }

    static void reset() { Timer::set_value(0); }
};

template <is_avr_timer Timer> struct AVRTimerCTC {
    template <PinMode PinA = PinMode::Disconnected, PinMode PinB = PinMode::Disconnected> static void init() {
        Timer::disable_interrupts();
        // NOTE: setting the mode also stops the timer
        Timer::template set_mode<TimerMode::CTC, PinA, PinB>();

        Timer::set_value(0);
        Timer::clear_flags();
    }

    static Timer::data_t count() { return Timer::get_value(); }

    static bool flag() { return Timer::is_match_a_flag(); }

    static void clear_flag() { Timer::clear_match_a_flag(); }

    static void enable_interrupt() { Timer::enable_match_a_int(); }

    static void disable_interrupt() { Timer::disable_match_a_int(); }

    template <clock_source Source, time_unit Unit> static void start() {
        constexpr uint64_t time = count_to<Source, Unit>();
        static_assert(time <= Timer::max, "Time unit is too large");
        static_assert(time > 0, "Time unit is too small");

        Timer::set_compare_a(static_cast<typename Timer::data_t>(time));
        Timer::template set_clock<Source>();
    }

    static void stop() { Timer::template set_clock<ClockSourceNone>(); }

    static void reset() { Timer::set_value(0); }
};

namespace __detail {
    template <clock_source Source, time_unit Unit, is_avr_timer Timer> consteval bool valid_count_to() {
        constexpr uint64_t time = count_to<Source, Unit>();
        return time > 0 && time <= Timer::max;
    }
}

template <is_avr_timer Timer, time_unit Unit> struct clock_source_for {
    using type = void;
};

template <is_avr_timer Timer, time_unit Unit>
    requires(__detail::valid_count_to<ClockSourceNoPrescalling, Unit, Timer>())
struct clock_source_for<Timer, Unit> {
    using type = ClockSourceNoPrescalling;
};

template <is_avr_timer Timer, time_unit Unit>
    requires(__detail::valid_count_to<ClockSource8, Unit, Timer>())
struct clock_source_for<Timer, Unit> {
    using type = ClockSource8;
};

template <is_avr_timer Timer, time_unit Unit>
    requires(__detail::valid_count_to<ClockSource64, Unit, Timer>())
struct clock_source_for<Timer, Unit> {
    using type = ClockSource64;
};

template <is_avr_timer Timer, time_unit Unit>
    requires(__detail::valid_count_to<ClockSource256, Unit, Timer>())
struct clock_source_for<Timer, Unit> {
    using type = ClockSource256;
};

template <is_avr_timer Timer, time_unit Unit>
    requires(__detail::valid_count_to<ClockSource1024, Unit, Timer>())
struct clock_source_for<Timer, Unit> {
    using type = ClockSource1024;
};

template <is_avr_timer Timer, time_unit Unit> using clock_source_for_t = clock_source_for<Timer, Unit>::type;

}

#endif
