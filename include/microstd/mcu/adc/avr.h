#ifndef MICROSTD_MCU_ADC_AVR_H
#define MICROSTD_MCU_ADC_AVR_H

#include "microstd/concepts.h"
#include "microstd/int_types.h"
#include "microstd/mcu/reg.h"

namespace microstd::mcu::avr {

enum class RefVoltage {
    AREF,
    // AVcc with external capacitor at AREF pin
    AVCC,
    // internal 1.1V voltage reference with external capacitor at AREF pin
    INTERNAL,
};

enum class AdjustResult {
    Left,
    Right,
};

enum class Input : uint8_t {
    ADC0  = 0b0000,
    ADC1  = 0b0001,
    ADC2  = 0b0010,
    ADC3  = 0b0011,
    ADC4  = 0b0100,
    ADC5  = 0b0101,
    ADC6  = 0b0110,
    ADC7  = 0b0111,
    ADC8  = 0b1000,
    ADC9  = 0b1001,
    ADC10 = 0b1010,
    ADC11 = 0b1011,
    ADC12 = 0b1100,
    ADC13 = 0b1101,
    ADC14 = 0b1110,
    ADC15 = 0b1111,

    VBG = ADC14,
    GND = ADC15,
};

enum class Prescale : uint8_t {
    Prescale2   = 0b001,
    Prescale4   = 0b010,
    Prescale8   = 0b011,
    Prescale16  = 0b100,
    Prescale32  = 0b101,
    Prescale64  = 0b110,
    Prescale128 = 0b111,
};

template <
    is_register ADMUX,
    is_register_bit<ADMUX::address> REFS0,
    is_register_bit<ADMUX::address> REFS1,
    is_register_bit<ADMUX::address> ADLAR>
consteval uint8_t convert_to_value(RefVoltage ref, AdjustResult adjust, Input input) {
    uint8_t value = static_cast<uint8_t>(input) & 0b1111;

    switch (ref) {
    case RefVoltage::AREF:
        break;
    case RefVoltage::AVCC:
        value = REFS0::bit;
        break;
    case RefVoltage::INTERNAL:
        value = REFS0::bit | REFS1::bit;
        break;
    }

    switch (adjust) {
    case AdjustResult::Left:
        break;
    case AdjustResult::Right:
        value |= ADLAR::bit;
        break;
    }

    return value;
}

template <
    is_normal_register ADMUX,
    is_register_bit<ADMUX::address> REFS0,
    is_register_bit<ADMUX::address> REFS1,
    is_register_bit<ADMUX::address> ADLAR,
    is_normal_register ADCSRA,
    is_register_bit<ADCSRA::address> ADEN,
    is_register_bit<ADCSRA::address> ADSC,
    is_register_bit<ADCSRA::address> ADATE,
    is_register_bit<ADCSRA::address> ADIF,
    is_register_bit<ADCSRA::address> ADIE,
    is_readable_register ADC,
    is_readable_register ADCL,
    is_readable_register ADCH>
struct AnalogConverter {
    template <Input In, RefVoltage Ref, AdjustResult Adjust = AdjustResult::Left, Prescale Pres = Prescale::Prescale8>
    static void init() {
        ADMUX::write(convert_to_value<ADMUX, REFS0, REFS1, ADLAR>(Ref, Adjust, In));
        ADCSRA::write(static_cast<uint8_t>(Pres) & 0b111);
    }

    static uint16_t read() { return ADC::read(); }

    static uint8_t read_low() { return ADCL::read(); }

    static uint8_t read_hi() { return ADCH::read(); }

    static void enable_and_start() { ADCSRA::template set_bits<ADEN, ADSC>(); }

    static void start() { ADSC::set(); }

    static void disable() { ADEN::unset(); }

    static void enable_auto_trigger() { ADATE::set(); }

    static void disable_auto_trigger() { ADATE::unset(); }

    static void enable_interrupt() { ADIE::set(); }

    static void disable_interrupt() { ADIE::unset(); }

    static bool completed() { return (ADCSRA::read() & ADIF::bit) == ADIF::bit; }

    static void clear_flag() { ADIF::set(); }
};

template <typename T>
concept is_avr_adc = requires {
    T::template init<Input::ADC0, RefVoltage::AVCC, AdjustResult::Left, Prescale::Prescale8>();

    { T::enable_and_start() } -> same_as<void>;
    { T::start() } -> same_as<void>;
    { T::disable() } -> same_as<void>;
    { T::enable_auto_trigger() } -> same_as<void>;
    { T::disable_auto_trigger() } -> same_as<void>;
    { T::enable_interrupt() } -> same_as<void>;
    { T::disable_interrupt() } -> same_as<void>;
    { T::completed() } -> same_as<bool>;
    { T::clear_flag() } -> same_as<void>;

    { T::read() } -> same_as<uint16_t>;
    { T::read_low() } -> same_as<uint8_t>;
    { T::read_hi() } -> same_as<uint8_t>;
};

}

#endif
