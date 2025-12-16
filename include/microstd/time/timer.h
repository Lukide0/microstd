#ifndef MICROSTD_TIME_TIMER_H
#define MICROSTD_TIME_TIMER_H

#include "microstd/time/timer/avr/timer.h"
#include "timer/avr.h"

namespace microstd::time {

/**
 * @brief Alias for a timer in normal mode.
 */
template <avr::is_avr_timer Timer> using NormalTimer = avr::AVRTimerNormal<Timer>;

/**
 * @brief Alias for a timer in CTC (Clear Timer on Compare) mode.
 */
template <avr::is_avr_timer Timer> using CountTimer = avr::AVRTimerCTC<Timer>;

}

#endif
