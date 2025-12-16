#ifndef MICROSTD_MCU_IO_H
#define MICROSTD_MCU_IO_H

#if defined(__AVR_ATmega328P__)
#    include "microstd/mcu/dev/avr/atmega328p.h"

namespace microstd::mcu {
namespace io = dev::atmega328p;
}

#else
#    error "Unsupported MCU"
#endif

#ifdef __AVR__

/**
 * @brief Macro to generate the name of an ISR vector.
 *
 * @param N Vector number
 */
#    define VECTOR(N) __vector_##N

/**
 * @brief Macro for defining a signal handler.
 *
 * @param N Vector number
 */
#    define SIGNAL(N) _SIGNAL(VECTOR(N))

/**
 * @brief Macro for defining an interrupt handler.
 *
 * @param N Vector number
 */
#    define INTERRUPT(N) _INTERRUPT(VECTOR(N))

#    define _SIGNAL(VEC)                                                 \
        extern "C" void VEC(void) __attribute__((__signal__, __used__)); \
        void VEC(void)

#    define _INTERRUPT(VEC)                                                 \
        extern "C" void VEC(void) __attribute__((__interrupt__, __used__)); \
        void VEC(void)

namespace microstd::mcu {

/**
 * @brief Enable global interrupts on the AVR.
 */
inline void enable_interrupts() { __asm__ __volatile__("sei"); }

/**
 * @brief Disable global interrupts on the AVR.
 */
inline void disable_interrupts() { __asm__ __volatile__("cli"); }

}
#endif

#endif
