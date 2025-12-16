#ifndef MICROSTD_MCU_ADC_H
#define MICROSTD_MCU_ADC_H

#include "microstd/concepts.h"
#include "microstd/int_types.h"
#include "microstd/mcu/adc/avr.h"

namespace microstd::mcu::adc {

/**
 * @brief Alias for a ADC (Analog-to-Digital Converter).
 */
template <avr::is_avr_adc ADC> using AnalogConverter = ADC;

/**
 * @brief Concept for types representing an ADC.
 */
template <typename T>
concept is_adc = requires {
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

/**
 * @brief Perform a single ADC conversion and return the full 16-bit result.
 * @return Conversion result
 */
template <is_adc ADC> uint16_t read_single() {
    ADC::enable_and_start();
    ADC::clear_flag();

    while (!ADC::completed()) { }

    return ADC::read();
}

/**
 * @brief Perform a single ADC conversion and return the low byte.
 * @return Low byte of conversion result
 */
template <is_adc ADC> uint8_t read_single_low() {
    ADC::enable_and_start();
    ADC::clear_flag();

    while (!ADC::completed()) { }

    return ADC::read_low();
}

/**
 * @brief Perform a single ADC conversion and return the high byte.
 * @return High byte of conversion result
 */
template <is_adc ADC> uint8_t read_single_hi() {
    ADC::enable_and_start();
    ADC::clear_flag();

    while (!ADC::completed()) { }

    return ADC::read_hi();
}

}

#endif
