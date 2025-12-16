#ifndef MICROSTD_TIME_WAIT_H
#define MICROSTD_TIME_WAIT_H

#include "microstd/concepts.h"
#include "microstd/time/timer/avr.h"
#include "microstd/time/timer/avr/timer.h"
#include "microstd/time/unit.h"

namespace microstd::time {

/**
 * @brief Concept for time units usable as wait durations.
 */
template <typename T>
concept wait_time_unit = time_unit<T> && (T::unit == TimeUnitType::Millisecond || T::unit == TimeUnitType::Microsecond);

/**
 * @brief Busy-wait for the specified duration using a timer.
 *
 * @tparam Timer Timer
 * @tparam Unit  Time unit used for the wait duration
 */
template <avr::is_avr_timer Timer, wait_time_unit Unit> static void wait() {
    using TimerCTC    = avr::AVRTimerCTC<Timer>;
    using ClockSource = avr::clock_source_for<Timer, Unit>;

    TimerCTC::init();
    TimerCTC::template start<ClockSource, Unit>();

    while (!TimerCTC::flag()) { }
}

/**
 * @brief Busy-wait for the specified duration while executing a callback.
 *
 * The provided callable is repeatedly invoked while waiting for the timer
 * to elapse.
 *
 * @tparam Timer Timer
 * @tparam Unit  Time unit used for the wait duration
 * @tparam while_waiting Callable executed during the wait
 */
template <avr::is_avr_timer Timer, wait_time_unit Unit> static void wait(callable<void> auto while_waiting) {
    using TimerCTC    = avr::AVRTimerCTC<Timer>;
    using ClockSource = avr::clock_source_for<Timer, Unit>;

    TimerCTC::init();
    TimerCTC::template start<ClockSource, Unit>();

    while (!TimerCTC::flag()) {
        while_waiting();
    }
}

/**
 * @brief Busy-wait until a condition is met or a timeout occurs.
 *
 * The wait ends either when the callable `condition` returns true or
 * the timeout expires.
 *
 * @tparam Timer Timer
 * @tparam Unit  Time unit for the timeout
 * @tparam condition Callable returning true to end the wait early
 * @return true if the condition was met before the timeout, false otherwise
 */
template <avr::is_avr_timer Timer, time_unit Unit> static bool wait_timeout_until(callable<bool> auto condition) {
    using TimerCTC    = avr::AVRTimerCTC<Timer>;
    using ClockSource = avr::clock_source_for<Timer, Unit>;

    TimerCTC::init();
    TimerCTC::template start<ClockSource, Unit>();

    do {
        if (condition()) {
            return true;
        }
    } while (!TimerCTC::flag());

    return false;
}

/**
 * @brief Busy-wait while a condition remains true, with a timeout.
 *
 * The wait ends either when the callable `condition` returns false or
 * the timeout expires.
 *
 * @tparam Timer Timer
 * @tparam Unit  Time unit for the timeout
 * @tparam condition Callable returning true to continue waiting
 * @return true if the condition became false before the timeout, false otherwise
 */
template <avr::is_avr_timer Timer, time_unit Unit> static bool wait_timeout_while(callable<bool> auto condition) {
    using TimerCTC    = avr::AVRTimerCTC<Timer>;
    using ClockSource = avr::clock_source_for<Timer, Unit>;

    TimerCTC::init();
    TimerCTC::template start<ClockSource, Unit>();

    do {
        if (!condition()) {
            return true;
        }
    } while (!TimerCTC::flag());

    return false;
}

/**
 * @brief Busy-wait until a condition is met or a timeout occurs, reporting elapsed count.
 *
 * The wait ends either when the callable `condition` returns true or
 * the timeout expires. The timer count at the end of the wait is stored
 * in `count`.
 *
 * @tparam Timer Timer
 * @tparam Unit  Time unit for the timeout
 * @tparam condition Callable returning true to end the wait early
 * @param[out] count Stores the timer count elapsed during the wait
 * @return true if the condition was met before the timeout, false otherwise
 */
template <avr::is_avr_timer Timer, time_unit Unit>
static bool wait_timeout_until(callable<bool> auto condition, typename Timer::data_t& count) {
    using TimerCTC    = avr::AVRTimerCTC<Timer>;
    using ClockSource = avr::clock_source_for<Timer, Unit>;

    TimerCTC::init();
    TimerCTC::template start<ClockSource, Unit>();

    do {
        if (condition()) {
            count = TimerCTC::count();
            return true;
        }
    } while (!TimerCTC::flag());

    return false;
}

/**
 * @brief Busy-wait while a condition remains true, with a timeout, reporting elapsed count.
 *
 * The wait ends either when the callable `condition` returns false or
 * the timeout expires. The timer count at the end of the wait is stored
 * in `count`.
 *
 * @tparam Timer Timer
 * @tparam Unit  Time unit for the timeout
 * @tparam condition Callable returning true to continue waiting
 * @param[out] count Stores the timer count elapsed during the wait
 * @return true if the condition became false before the timeout, false otherwise
 */
template <avr::is_avr_timer Timer, time_unit Unit>
static bool wait_timeout_while(callable<bool> auto condition, typename Timer::data_t& count) {
    using TimerCTC    = avr::AVRTimerCTC<Timer>;
    using ClockSource = avr::clock_source_for<Timer, Unit>;

    TimerCTC::init();
    TimerCTC::template start<ClockSource, Unit>();

    do {
        if (!condition()) {
            count = TimerCTC::count();
            return true;
        }
    } while (!TimerCTC::flag());

    return false;
}

/**
 * @brief Busy-wait until a condition becomes true.
 * @tparam condition Callable returning true to end the wait
 */
void wait_until(callable<bool> auto condition) {
    while (!condition()) { }
}

/**
 * @brief Busy-wait while a condition remains true.
 * @tparam condition Callable returning true to continue waiting
 */
void wait_while(callable<bool> auto condition) {
    while (condition()) { }
}

}

#endif
