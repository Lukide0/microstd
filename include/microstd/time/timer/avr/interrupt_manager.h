#ifndef MICROSTD_TIME_TIMER_AVR_INTERRUPT_MANAGER_H
#define MICROSTD_TIME_TIMER_AVR_INTERRUPT_MANAGER_H

#include "microstd/concepts.h"
#include "microstd/mcu/reg.h"

namespace microstd::time::avr {

template <typename T, typename Data>
concept is_interrupt_manager = requires(Data data) {
    { T::clear_flags() } -> same_as<void>;
    { T::disable_interrupts() } -> same_as<void>;

    { T::enable_overflow_int() } -> same_as<void>;
    { T::disable_overflow_int() } -> same_as<void>;

    { T::is_overflow_flag() } -> same_as<bool>;
    { T::clear_overflow_flag() } -> same_as<void>;

    { T::enable_match_a_int() } -> same_as<void>;
    { T::disable_match_a_int() } -> same_as<void>;

    { T::is_match_a_flag() } -> same_as<bool>;
    { T::clear_match_a_flag() } -> same_as<void>;

    { T::enable_match_b_int() } -> same_as<void>;
    { T::disable_match_b_int() } -> same_as<void>;

    { T::is_match_b_flag() } -> same_as<bool>;
    { T::clear_match_b_flag() } -> same_as<void>;

    { T::set_value(data) } -> same_as<void>;
    { T::get_value() } -> same_as<Data>;

    { T::set_compare_a(data) } -> same_as<void>;
    { T::get_compare_a() } -> same_as<Data>;

    { T::set_compare_b(data) } -> same_as<void>;
    { T::get_compare_b() } -> same_as<Data>;
};

template <
    unsigned_type Data,
    mcu::is_register TIFR,
    mcu::is_register_bit<TIFR::address> TOV,
    mcu::is_register_bit<TIFR::address> OCFA,
    mcu::is_register_bit<TIFR::address> OCFB,
    mcu::is_register TIMSK,
    mcu::is_register_bit<TIMSK::address> TOIE,
    mcu::is_register_bit<TIMSK::address> OCIEA,
    mcu::is_register_bit<TIMSK::address> OCIEB,
    mcu::is_data_register<Data> TCNT,
    mcu::is_data_register<Data> OCRA,
    mcu::is_data_register<Data> OCRB>
struct basic_interupt_manager_t {
    using data_t = Data;

    static void clear_flags() { TIFR::template set_bits<TOV, OCFA, OCFB>(); }

    static void disable_interrupts() { TIMSK::template unset_bits<TOIE, OCIEA, OCIEB>(); }

    static void enable_overflow_int() { TOIE::set(); }

    static void disable_overflow_int() { TOIE::unset(); }

    static void enable_match_a_int() { OCIEA::set(); }

    static void disable_match_a_int() { OCIEA::unset(); }

    static void enable_match_b_int() { OCIEB::set(); }

    static void disable_match_b_int() { OCIEB::unset(); }

    static void set_value(data_t value) { TCNT::write(value); }

    static data_t get_value() { return TCNT::read(); }

    static void set_compare_a(data_t value) { OCRA::write(value); }

    static void set_compare_b(data_t value) { OCRB::write(value); }

    static data_t get_compare_a() { return OCRA::read(); }

    static data_t get_compare_b() { return OCRB::read(); }

    static bool is_overflow_flag() { return (TIFR::read() & TOV::bit) == TOV::bit; }

    static void clear_overflow_flag() { TIFR::template set_bits<TOV>(); }

    static bool is_match_a_flag() { return (TIFR::read() & OCFA::bit) == OCFA::bit; }

    static bool is_match_b_flag() { return (TIFR::read() & OCFB::bit) == OCFB::bit; }

    static void clear_match_a_flag() { TIFR::template set_bits<OCFA>(); }

    static void clear_match_b_flag() { TIFR::template set_bits<OCFB>(); }
};

}

#endif
