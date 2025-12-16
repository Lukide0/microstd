#ifndef MICROSTD_TIME_TIMER_AVR_CLOCK_SOURCE_H
#define MICROSTD_TIME_TIMER_AVR_CLOCK_SOURCE_H

#include "microstd/concepts.h"
#include "microstd/int_types.h"
#include "microstd/time/unit.h"

namespace microstd::time::avr {

enum class ClockSourceType {
    Internal,
    ExternalFalling,
    ExternalRising,
};

template <uint16_t Prescale, ClockSourceType Type = ClockSourceType::Internal> struct ClockSource {
    static constexpr uint64_t prescale    = Prescale;
    static constexpr ClockSourceType type = Type;
};

using ClockSourceNone          = ClockSource<0>;
using ClockSourceNoPrescalling = ClockSource<1>;
using ClockSource8             = ClockSource<8>;
using ClockSource64            = ClockSource<64>;
using ClockSource256           = ClockSource<256>;
using ClockSource1024          = ClockSource<1024>;

template <uint16_t Prescale> using ClockSourceExternalFalling = ClockSource<Prescale, ClockSourceType::ExternalFalling>;
template <uint16_t Prescale> using ClockSourceExternalRising  = ClockSource<Prescale, ClockSourceType::ExternalRising>;

template <typename T>
concept clock_source = requires {
    T::prescale;
    T::type;
    { T::prescale } -> similar_as<uint64_t>;
    { T::type } -> similar_as<ClockSourceType>;
};

template <clock_source Source, time_unit Unit>
static consteval uint64_t count_to()
    requires(Unit::per_second() != 0 && Source::prescale != 0)
{
    const uint64_t per_second = Unit::per_second();
    const uint64_t divider    = static_cast<uint64_t>(Source::prescale) * per_second;

    return static_cast<uint64_t>(F_CPU) / divider;
}

}

#endif
