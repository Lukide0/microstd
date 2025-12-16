#ifndef MICROSTD_MCU_DEV_AVR_ATMEGA328P_H
#define MICROSTD_MCU_DEV_AVR_ATMEGA328P_H

#include "microstd/int_types.h"
#include "microstd/mcu/adc/avr.h"
#include "microstd/mcu/reg.h"
#include "microstd/time/timer/avr/interrupt_manager.h"
#include "microstd/time/timer/avr/timer.h"
#include "microstd/time/timer/avr/timer_base.h"

#ifndef INTERRUPT_VECTOR
#    define INTERRUPT_VECTOR

#    define INT_RESET 0
#    define INT_INT0 1
#    define INT_INT1 2
#    define INT_PCINT0 3
#    define INT_PCINT1 4
#    define INT_PCINT2 5
#    define INT_WDT 6
#    define INT_TIMER2_COMPA 7
#    define INT_TIMER2_COMPB 8
#    define INT_TIMER2_OVF 9
#    define INT_TIMER1_CAPT 10
#    define INT_TIMER1_COMPA 11
#    define INT_TIMER1_COMPB 12
#    define INT_TIMER1_OVF 13
#    define INT_TIMER0_COMPA 14
#    define INT_TIMER0_COMPB 15
#    define INT_TIMER0_OVF 16
#    define INT_SPI0_STC 17
#    define INT_USART0_RX 18
#    define INT_USART0_UDRE 19
#    define INT_USART0_TX 20
#    define INT_ADC 21
#    define INT_EE_READY 22
#    define INT_ANALOG_COMP 23
#    define INT_TWI 24
#    define INT_SPM_READY 25

#endif

namespace microstd::mcu::dev::atmega328p {

// Pins ------------------------------------------------------------------------
namespace {
    using PINB = ReadRegister<0x03 + 0x20, uint8_t>;
    using PINC = ReadRegister<0x06 + 0x20, uint8_t>;
    using PIND = ReadRegister<0x09 + 0x20, uint8_t>;

    using PINB0 = PINB::RBit<0>;
    using PINB1 = PINB::RBit<1>;
    using PINB2 = PINB::RBit<2>;
    using PINB3 = PINB::RBit<3>;
    using PINB4 = PINB::RBit<4>;
    using PINB5 = PINB::RBit<5>;

    using PINC0 = PINC::RBit<0>;
    using PINC1 = PINC::RBit<1>;
    using PINC2 = PINC::RBit<2>;
    using PINC3 = PINC::RBit<3>;
    using PINC4 = PINC::RBit<4>;
    using PINC5 = PINC::RBit<5>;

    using PIND0 = PIND::RBit<0>;
    using PIND1 = PIND::RBit<1>;
    using PIND2 = PIND::RBit<2>;
    using PIND3 = PIND::RBit<3>;
    using PIND4 = PIND::RBit<4>;
    using PIND5 = PIND::RBit<5>;
    using PIND6 = PIND::RBit<6>;
    using PIND7 = PIND::RBit<7>;
}

// Ports -----------------------------------------------------------------------
namespace {
    using PORTB = Register<0x05 + 0x20, uint8_t>;
    using PORTC = Register<0x08 + 0x20, uint8_t>;
    using PORTD = Register<0x0B + 0x20, uint8_t>;

    using PORTB0 = PORTB::Bit<0>;
    using PORTB1 = PORTB::Bit<1>;
    using PORTB2 = PORTB::Bit<2>;
    using PORTB3 = PORTB::Bit<3>;
    using PORTB4 = PORTB::Bit<4>;
    using PORTB5 = PORTB::Bit<5>;

    using PORTC0 = PORTC::Bit<0>;
    using PORTC1 = PORTC::Bit<1>;
    using PORTC2 = PORTC::Bit<2>;
    using PORTC3 = PORTC::Bit<3>;
    using PORTC4 = PORTC::Bit<4>;
    using PORTC5 = PORTC::Bit<5>;

    using PORTD0 = PORTD::Bit<0>;
    using PORTD1 = PORTD::Bit<1>;
    using PORTD2 = PORTD::Bit<2>;
    using PORTD3 = PORTD::Bit<3>;
    using PORTD4 = PORTD::Bit<4>;
    using PORTD5 = PORTD::Bit<5>;
    using PORTD6 = PORTD::Bit<6>;
    using PORTD7 = PORTD::Bit<7>;
}

// Data direction registers ----------------------------------------------------
namespace {
    using DDRB = Register<0x04 + 0x20, uint8_t>;
    using DDRC = Register<0x07 + 0x20, uint8_t>;
    using DDRD = Register<0x0A + 0x20, uint8_t>;

    using DDRB0 = DDRB::Bit<0>;
    using DDRB1 = DDRB::Bit<1>;
    using DDRB2 = DDRB::Bit<2>;
    using DDRB3 = DDRB::Bit<3>;
    using DDRB4 = DDRB::Bit<4>;
    using DDRB5 = DDRB::Bit<5>;

    using DDRC0 = DDRC::Bit<0>;
    using DDRC1 = DDRC::Bit<1>;
    using DDRC2 = DDRC::Bit<2>;
    using DDRC3 = DDRC::Bit<3>;
    using DDRC4 = DDRC::Bit<4>;
    using DDRC5 = DDRC::Bit<5>;

    using DDRD0 = DDRD::Bit<0>;
    using DDRD1 = DDRD::Bit<1>;
    using DDRD2 = DDRD::Bit<2>;
    using DDRD3 = DDRD::Bit<3>;
    using DDRD4 = DDRD::Bit<4>;
    using DDRD5 = DDRD::Bit<5>;
    using DDRD6 = DDRD::Bit<6>;
    using DDRD7 = DDRD::Bit<7>;
}

// UART ------------------------------------------------------------------------
namespace {
    using UDR0 = Register<0xC6, uint8_t>;

    using UBRR0H = Register<0xC5, uint8_t>;
    using UBRR0L = Register<0xC4, uint8_t>;
    using UBRR0  = Register<0xC4, uint16_t>;

    using UCSR0C = Register<0xC2, uint8_t>;
    using UCSR0B = Register<0xC1, uint8_t>;
    using UCSR0A = Register<0xC0, uint8_t>;

    using UMSEL01 = UCSR0C::Bit<7>;
    using UMSEL00 = UCSR0C::Bit<6>;
    using UPM01   = UCSR0C::Bit<5>;
    using UPM00   = UCSR0C::Bit<4>;
    using USBS0   = UCSR0C::Bit<3>;
    using UCSZ01  = UCSR0C::Bit<2>;
    using UCSZ00  = UCSR0C::Bit<1>;
    using UCPOL0  = UCSR0C::Bit<0>;

    using RXCIE0 = UCSR0B::Bit<7>;
    using TXCIE0 = UCSR0B::Bit<6>;
    using UDRIE0 = UCSR0B::Bit<5>;
    using RXEN0  = UCSR0B::Bit<4>;
    using TXEN0  = UCSR0B::Bit<3>;

    using RXC0  = UCSR0A::RBit<7>;
    using TXC0  = UCSR0A::Bit<6>;
    using UDRE0 = UCSR0A::RBit<5>;
    using FE0   = UCSR0A::RBit<4>;
    using DOR0  = UCSR0A::RBit<3>;
    using UPE0  = UCSR0A::RBit<2>;
    using U2X0  = UCSR0A::Bit<1>;
    using MPCM0 = UCSR0A::Bit<0>;

}

// Pins interrupts -------------------------------------------------------------
namespace {
    using PCIFR = Register<0x1B + 0x20, uint8_t>;
    using EIFR  = Register<0x1C + 0x20, uint8_t>;
    using EIMSK = Register<0x1D + 0x20, uint8_t>;

    using PCICR = Register<0x68, uint8_t>;
    using EICRA = Register<0x69, uint8_t>;

    using PCMSK0 = Register<0x6B, uint8_t>;
    using PCMSK1 = Register<0x6C, uint8_t>;
    using PCMSK2 = Register<0x6D, uint8_t>;

    using PCIF2 = PCIFR::Bit<2>;
    using PCIF1 = PCIFR::Bit<1>;
    using PCIF0 = PCIFR::Bit<0>;

    using INTF1 = EIFR::Bit<1>;
    using INTF0 = EIFR::Bit<0>;

    using INT1 = EIMSK::Bit<1>;
    using INT0 = EIMSK::Bit<0>;

    using PCIE2 = PCICR::Bit<2>;
    using PCIE1 = PCICR::Bit<1>;
    using PCIE0 = PCICR::Bit<0>;

    using ICS11 = EICRA::Bit<3>;
    using ICS10 = EICRA::Bit<2>;
    using ICS01 = EICRA::Bit<1>;
    using ICS00 = EICRA::Bit<0>;

    using PCINT7 = PCMSK0::Bit<7>;
    using PCINT6 = PCMSK0::Bit<6>;
    using PCINT5 = PCMSK0::Bit<5>;
    using PCINT4 = PCMSK0::Bit<4>;
    using PCINT3 = PCMSK0::Bit<3>;
    using PCINT2 = PCMSK0::Bit<2>;
    using PCINT1 = PCMSK0::Bit<1>;
    using PCINT0 = PCMSK0::Bit<0>;

    using PCINT14 = PCMSK1::Bit<6>;
    using PCINT13 = PCMSK1::Bit<5>;
    using PCINT12 = PCMSK1::Bit<4>;
    using PCINT11 = PCMSK1::Bit<3>;
    using PCINT10 = PCMSK1::Bit<2>;
    using PCINT9  = PCMSK1::Bit<1>;
    using PCINT8  = PCMSK1::Bit<0>;

    using PCINT23 = PCMSK2::Bit<7>;
    using PCINT22 = PCMSK2::Bit<6>;
    using PCINT21 = PCMSK2::Bit<5>;
    using PCINT20 = PCMSK2::Bit<4>;
    using PCINT19 = PCMSK2::Bit<3>;
    using PCINT18 = PCMSK2::Bit<2>;
    using PCINT17 = PCMSK2::Bit<1>;
    using PCINT16 = PCMSK2::Bit<0>;
}

// GPIOR -----------------------------------------------------------------------
namespace {
    using GPIOR0 = Register<0x1E + 0x20, uint8_t>;
    using GPIOR1 = Register<0x2A + 0x20, uint8_t>;
    using GPIOR2 = Register<0x2B + 0x20, uint8_t>;
}

// EEPROM ----------------------------------------------------------------------
namespace {
    using EECR  = Register<0x1F + 0x20, uint8_t>;
    using EEDR  = Register<0x20 + 0x20, uint8_t>;
    using EEARL = Register<0x21 + 0x20, uint8_t>;
    using EEARH = Register<0x22 + 0x20, uint8_t>;

    using EEPM1 = EECR::Bit<5>;
    using EEPM0 = EECR::Bit<4>;
    using EERIE = EECR::Bit<3>;
    using EEMPE = EECR::Bit<2>;
    using EEPE  = EECR::Bit<1>;
    using EERE  = EECR::Bit<0>;
}

// SPI -------------------------------------------------------------------------
namespace {
    using SPCR0 = Register<0x2C + 0x20, uint8_t>;
    using SPSR0 = Register<0x2D + 0x20, uint8_t>;
    using SPDR0 = Register<0x2E + 0x20, uint8_t>;

    using SPIE0 = SPCR0::Bit<7>;
    using SPE0  = SPCR0::Bit<6>;
    using DORD0 = SPCR0::Bit<5>;
    using MSTR0 = SPCR0::Bit<4>;
    using CPOL0 = SPCR0::Bit<3>;
    using CPHA0 = SPCR0::Bit<2>;
    using SPR10 = SPCR0::Bit<1>;
    using SPR00 = SPCR0::Bit<0>;

    using SPIF0  = SPSR0::RBit<7>;
    using WCOL0  = SPSR0::RBit<6>;
    using SPI2X0 = SPSR0::Bit<0>;
}

// ADC -------------------------------------------------------------------------
namespace {
    using ACSR = Register<0x30 + 0x20, uint8_t>;

    using ADCL = ReadRegister<0x78, uint8_t>;
    using ADCH = ReadRegister<0x79, uint8_t>;
    using ADC  = ReadRegister<0x78, uint16_t>;

    using ADCSRA = Register<0x7A, uint8_t>;
    using ADCSRB = Register<0x7B, uint8_t>;
    using ADMUX  = Register<0x7C, uint8_t>;
    using DIDR0  = Register<0x7E, uint8_t>;
    using DIDR1  = Register<0x7F, uint8_t>;

    using ACD   = ACSR::Bit<7>;
    using ACBG  = ACSR::Bit<6>;
    using ACO   = ACSR::RBit<5>;
    using ACI   = ACSR::Bit<4>;
    using ACIE  = ACSR::Bit<3>;
    using ACIC  = ACSR::Bit<2>;
    using ACIS1 = ACSR::Bit<1>;
    using ACIS0 = ACSR::Bit<0>;

    using ADEN  = ADCSRA::Bit<7>;
    using ADSC  = ADCSRA::Bit<6>;
    using ADATE = ADCSRA::Bit<5>;
    using ADIF  = ADCSRA::Bit<4>;
    using ADIE  = ADCSRA::Bit<3>;
    using ADPS2 = ADCSRA::Bit<2>;
    using ADPS1 = ADCSRA::Bit<1>;
    using ADPS0 = ADCSRA::Bit<0>;

    using ACME  = ADCSRB::Bit<6>;
    using ADTS2 = ADCSRB::Bit<2>;
    using ADTS1 = ADCSRB::Bit<1>;
    using ADTS0 = ADCSRB::Bit<0>;

    using REFS1 = ADMUX::Bit<7>;
    using REFS0 = ADMUX::Bit<6>;
    using ADLAR = ADMUX::Bit<5>;
    using MUX3  = ADMUX::Bit<3>;
    using MUX2  = ADMUX::Bit<2>;
    using MUX1  = ADMUX::Bit<1>;
    using MUX0  = ADMUX::Bit<0>;

    using ADC5D = DIDR0::Bit<5>;
    using ADC4D = DIDR0::Bit<4>;
    using ADC3D = DIDR0::Bit<3>;
    using ADC2D = DIDR0::Bit<2>;
    using ADC1D = DIDR0::Bit<1>;
    using ADC0D = DIDR0::Bit<0>;

    using AIN1D = DIDR1::Bit<1>;
    using AIN0D = DIDR1::Bit<0>;

    using AnalogConverter
        = avr::AnalogConverter<ADMUX, REFS0, REFS1, ADLAR, ADCSRA, ADEN, ADSC, ADATE, ADIF, ADIE, ADC, ADCL, ADCH>;
}

// Control ---------------------------------------------------------------------
namespace {
    using SMCR   = Register<0x33 + 0x20, uint8_t>;
    using MCUSR  = Register<0x34 + 0x20, uint8_t>;
    using MCUCR  = Register<0x35 + 0x20, uint8_t>;
    using SPMCSR = Register<0x37 + 0x20, uint8_t>;
    using SREG   = Register<0x3F + 0x20, uint8_t>;
    using WDTCSR = Register<0x60, uint8_t>;
    using CLKPR  = Register<0x61, uint8_t>;
    using PRR0   = Register<0x64, uint8_t>;
    using OSCCAL = Register<0x66, uint8_t>;

    using SM2 = SMCR::Bit<3>;
    using SM1 = SMCR::Bit<2>;
    using SM0 = SMCR::Bit<1>;
    using SE  = SMCR::Bit<0>;

    using BODS  = MCUCR::RBit<6>;
    using BODSE = MCUCR::RBit<5>;
    using PUD   = MCUCR::Bit<4>;
    using IVSEL = MCUCR::Bit<1>;
    using IVCE  = MCUCR::Bit<0>;

    using WDRF  = MCUSR::Bit<3>;
    using BORF  = MCUSR::Bit<2>;
    using EXTRF = MCUSR::Bit<1>;
    using PORF  = MCUSR::Bit<0>;

    using SPMIE     = SPMCSR::Bit<7>;
    using RWWSB     = SPMCSR::RBit<6>;
    using RWWSRE    = SPMCSR::Bit<4>;
    using BLBSET    = SPMCSR::Bit<3>;
    using PGWRT     = SPMCSR::Bit<2>;
    using PGERS     = SPMCSR::Bit<1>;
    using SELFPRGEN = SPMCSR::Bit<0>;

    using CLKPCE = CLKPR::Bit<7>;
    using CLKPS3 = CLKPR::Bit<3>;
    using CLKPS2 = CLKPR::Bit<2>;
    using CLKPS1 = CLKPR::Bit<1>;
    using CLKPS0 = CLKPR::Bit<0>;

    using PRTWI    = PRR0::Bit<7>;
    using PRTIM2   = PRR0::Bit<6>;
    using PRTIM0   = PRR0::Bit<5>;
    using PRTIM1   = PRR0::Bit<3>;
    using PRSPI    = PRR0::Bit<2>;
    using PRUSART0 = PRR0::Bit<1>;
    using PRADC    = PRR0::Bit<0>;

    using WDIF = WDTCSR::Bit<7>;
    using WDIE = WDTCSR::Bit<6>;
    using WDP3 = WDTCSR::Bit<5>;
    using WDCE = WDTCSR::Bit<4>;
    using WDE  = WDTCSR::Bit<3>;
    using WDP2 = WDTCSR::Bit<2>;
    using WDP1 = WDTCSR::Bit<1>;
    using WDP0 = WDTCSR::Bit<0>;
}

// Stack -----------------------------------------------------------------------
namespace {
    using SPL = Register<0x3D + 0x20, uint8_t>;
    using SPH = Register<0x3E + 0x20, uint8_t>;

    using SP = Register<0x3D + 0x20, uint16_t>;
}

// 2-Wire ----------------------------------------------------------------------
namespace {
    using TWBR0  = Register<0xB8, uint8_t>;
    using TWSR0  = Register<0xB9, uint8_t>;
    using TWAR0  = Register<0xBA, uint8_t>;
    using TWDR0  = Register<0xBB, uint8_t>;
    using TWCR0  = Register<0xBC, uint8_t>;
    using TWAMR0 = Register<0xBD, uint8_t>;

    using TWS7  = TWSR0::RBit<7>;
    using TWS6  = TWSR0::RBit<6>;
    using TWS5  = TWSR0::RBit<5>;
    using TWS4  = TWSR0::RBit<4>;
    using TWS3  = TWSR0::RBit<3>;
    using TWPS1 = TWSR0::Bit<1>;
    using TWPS0 = TWSR0::Bit<0>;

    using TWA6  = TWAR0::Bit<7>;
    using TWA5  = TWAR0::Bit<6>;
    using TWA4  = TWAR0::Bit<5>;
    using TWA3  = TWAR0::Bit<4>;
    using TWA2  = TWAR0::Bit<3>;
    using TWA1  = TWAR0::Bit<2>;
    using TWA0  = TWAR0::Bit<1>;
    using TWGCE = TWAR0::Bit<0>;

    using TWINT = TWCR0::Bit<7>;
    using TWEA  = TWCR0::Bit<6>;
    using TWSTA = TWCR0::Bit<5>;
    using TWSTO = TWCR0::Bit<4>;
    using TWWC  = TWCR0::RBit<3>;
    using TWEN  = TWCR0::Bit<2>;
    using TWIE  = TWCR0::Bit<0>;
}

// Timers ----------------------------------------------------------------------
namespace {
    using GTCCR = Register<0x23 + 0x20, uint8_t>;

    using TSM     = GTCCR::Bit<7>;
    using PSRASY  = GTCCR::Bit<1>;
    using PSRSYNC = GTCCR::Bit<0>;

    // Timer0
    namespace {
        using TIFR0  = Register<0x15 + 0x20, uint8_t>;
        using TCCR0A = Register<0x24 + 0x20, uint8_t>;
        using TCCR0B = Register<0x25 + 0x20, uint8_t>;
        using TCNT0  = Register<0x26 + 0x20, uint8_t>;

        using OCR0A = Register<0x27 + 0x20, uint8_t>;
        using OCR0B = Register<0x28 + 0x20, uint8_t>;

        using TIMSK0 = Register<0x6E, uint8_t>;

        using OCF0B = TIFR0::Bit<2>;
        using OCF0A = TIFR0::Bit<1>;
        using TOV0  = TIFR0::Bit<0>;

        using COM0A1 = TCCR0A::Bit<7>;
        using COM0A0 = TCCR0A::Bit<6>;
        using COM0B1 = TCCR0A::Bit<5>;
        using COM0B0 = TCCR0A::Bit<4>;
        using WGM01  = TCCR0A::Bit<1>;
        using WGM00  = TCCR0A::Bit<0>;

        using FOC0A = TCCR0B::WBit<7>;
        using FOC0B = TCCR0B::WBit<6>;
        using WGM02 = TCCR0B::Bit<3>;
        using CS02  = TCCR0B::Bit<2>;
        using CS01  = TCCR0B::Bit<1>;
        using CS00  = TCCR0B::Bit<0>;

        using OCIE0B = TIMSK0::Bit<2>;
        using OCIE0A = TIMSK0::Bit<1>;
        using TOIE0  = TIMSK0::Bit<0>;

        using timer0_interrupt_manager = time::avr::basic_interupt_manager_t<
            uint8_t,
            TIFR0,
            TOV0,
            OCF0A,
            OCF0B,
            TIMSK0,
            TOIE0,
            OCIE0A,
            OCIE0B,
            TCNT0,
            OCR0A,
            OCR0B>;

        using timer0_internal_sources = time::avr::internal_sources_t<0, 1, 8, 64, 256, 1024>;

        class timer0_mode_setter {
        public:
            using PinMode         = time::avr::PinMode;
            using TimerMode       = time::avr::TimerMode;
            using ClockSourceType = time::avr::ClockSourceType;

        private:
            static consteval uint8_t convert_pin_a(PinMode mode) {
                switch (mode) {
                case PinMode::Disconnected:
                    return 0;

                case PinMode::ToggleOnMatch:
                    return COM0A0::bit;
                case PinMode::ClearOnMatch:
                    return COM0A1::bit;
                case PinMode::SetOnMatch:
                    return COM0A0::bit | COM0A1::bit;
                }
            }

            static consteval uint8_t convert_pin_b(PinMode mode) {
                switch (mode) {
                case PinMode::Disconnected:
                    return 0;
                case PinMode::ToggleOnMatch:
                    return COM0B0::bit;
                case PinMode::ClearOnMatch:
                    return COM0B1::bit;
                case PinMode::SetOnMatch:
                    return COM0B0::bit | COM0B1::bit;
                }
            }

            static consteval uint8_t convert_mode(TimerMode mode) {
                switch (mode) {
                case TimerMode::Normal:
                    return 0;
                case TimerMode::CTC:
                    return WGM01::bit;
                }
            }

        public:
            template <
                TimerMode Mode = TimerMode::Normal,
                PinMode PinA   = PinMode::Disconnected,
                PinMode PinB   = PinMode::Disconnected>
            static void set_mode() {
                // stop the timer
                TCCR0B::write(0);

                constexpr uint8_t value = convert_mode(Mode) | convert_pin_a(PinA) | convert_pin_b(PinB);
                TCCR0A::write(value);
            }

            template <time::avr::clock_source Source> static void set_clock() {
                // stop the timer
                TCCR0B::unset_bits<CS00, CS01, CS02>();

                switch (Source::type) {
                case ClockSourceType::Internal:
                    switch (Source::prescale) {
                    case 0:
                        break;
                    case 1:
                        TCCR0B::set_bits<CS00>();
                        break;
                    case 8:
                        TCCR0B::set_bits<CS01>();
                        break;
                    case 64:
                        TCCR0B::set_bits<CS01, CS00>();
                        break;
                    case 256:
                        TCCR0B::set_bits<CS02>();
                        break;
                    case 1024:
                        TCCR0B::set_bits<CS02, CS00>();
                        break;
                    }
                    break;
                case ClockSourceType::ExternalFalling:
                    TCCR0B::set_bits<CS02, CS01>();
                    break;
                case ClockSourceType::ExternalRising:
                    TCCR0B::set_bits<CS02, CS01, CS00>();
                    break;
                }
            }
        };

        using Timer0
            = time::avr::avr_timer_base<uint8_t, timer0_internal_sources, timer0_interrupt_manager, timer0_mode_setter>;
    }

    // Timer1
    namespace {
        using TIFR1  = Register<0x16 + 0x20, uint8_t>;
        using TCCR1A = Register<0x80, uint8_t>;
        using TCCR1B = Register<0x81, uint8_t>;
        using TCCR1C = Register<0x82, uint8_t>;

        using TCNT1L = Register<0x84, uint8_t>;
        using TCNT1H = Register<0x85, uint8_t>;
        using TCNT1  = Register<0x84, uint16_t>;

        using OCR1AL = Register<0x88, uint8_t>;
        using OCR1AH = Register<0x89, uint8_t>;
        using OCR1A  = Register<0x88, uint16_t>;

        using OCR1BL = Register<0x8A, uint8_t>;
        using OCR1BH = Register<0x8B, uint8_t>;
        using OCR1B  = Register<0x8A, uint16_t>;

        using ICR1L = Register<0x86, uint8_t>;
        using ICR1H = Register<0x87, uint8_t>;
        using ICR1  = Register<0x86, uint16_t>;

        using TIMSK1 = Register<0x6F, uint8_t>;

        using ICF1  = TIFR1::Bit<5>;
        using OCF1B = TIFR1::Bit<2>;
        using OCF1A = TIFR1::Bit<1>;
        using TOV1  = TIFR1::Bit<0>;

        using COM1A1 = TCCR1A::Bit<7>;
        using COM1A0 = TCCR1A::Bit<6>;
        using COM1B1 = TCCR1A::Bit<5>;
        using COM1B0 = TCCR1A::Bit<4>;
        using WGM11  = TCCR1A::Bit<1>;
        using WGM10  = TCCR1A::Bit<0>;

        using ICNC1 = TCCR1B::WBit<7>;
        using ICES1 = TCCR1B::WBit<6>;
        using WGM13 = TCCR1B::Bit<4>;
        using WGM12 = TCCR1B::Bit<3>;
        using CS12  = TCCR1B::Bit<2>;
        using CS11  = TCCR1B::Bit<1>;
        using CS10  = TCCR1B::Bit<0>;

        using FOC1A = TCCR1C::Bit<7>;
        using FOC1B = TCCR1C::Bit<6>;

        using ICIE1  = TIMSK1::Bit<5>;
        using OCIE1B = TIMSK1::Bit<2>;
        using OCIE1A = TIMSK1::Bit<1>;
        using TOIE1  = TIMSK1::Bit<0>;

        using timer1_interrupt_manager = time::avr::basic_interupt_manager_t<
            uint16_t,
            TIFR1,
            TOV1,
            OCF1A,
            OCF1B,
            TIMSK1,
            TOIE1,
            OCIE1A,
            OCIE1B,
            TCNT1,
            OCR1A,
            OCR1B>;

        using timer1_internal_sources = time::avr::internal_sources_t<0, 1, 8, 64, 256, 1024>;

        class timer1_mode_setter {
        public:
            using PinMode         = time::avr::PinMode;
            using TimerMode       = time::avr::TimerMode;
            using ClockSourceType = time::avr::ClockSourceType;

        private:
            static consteval uint8_t convert_pin_a(PinMode mode) {
                switch (mode) {
                case PinMode::Disconnected:
                    return 0;
                case PinMode::ToggleOnMatch:
                    return COM1A0::bit;
                case PinMode::ClearOnMatch:
                    return COM1A1::bit;
                case PinMode::SetOnMatch:
                    return COM1A0::bit | COM1A1::bit;
                }
            }

            static consteval uint8_t convert_pin_b(PinMode mode) {
                switch (mode) {
                case PinMode::Disconnected:
                    return 0;
                case PinMode::ToggleOnMatch:
                    return COM1B0::bit;
                case PinMode::ClearOnMatch:
                    return COM1B1::bit;
                case PinMode::SetOnMatch:
                    return COM1B0::bit | COM1B1::bit;
                }
            }

            static consteval uint8_t convert_mode(TimerMode mode) {
                switch (mode) {
                case TimerMode::Normal:
                    return 0;
                case TimerMode::CTC:
                    return WGM12::bit;
                }
            }

        public:
            template <
                TimerMode Mode = TimerMode::Normal,
                PinMode PinA   = PinMode::Disconnected,
                PinMode PinB   = PinMode::Disconnected>
            static void set_mode() {
                // stop the timer
                TCCR1B::write(convert_mode(Mode));

                constexpr uint8_t value = convert_pin_a(PinA) | convert_pin_b(PinB);
                TCCR1A::write(value);
            }

            template <time::avr::clock_source Source> static void set_clock() {

                // stop the timer
                TCCR1B::unset_bits<CS10, CS11, CS12>();

                switch (Source::type) {
                case ClockSourceType::Internal:
                    switch (Source::prescale) {
                    case 0:
                        break;
                    case 1:
                        TCCR1B::set_bits<CS10>();
                        break;
                    case 8:
                        TCCR1B::set_bits<CS11>();
                        break;
                    case 64:
                        TCCR1B::set_bits<CS11, CS10>();
                        break;
                    case 256:
                        TCCR1B::set_bits<CS12>();
                        break;
                    case 1024:
                        TCCR1B::set_bits<CS12, CS10>();
                        break;
                    }
                    break;
                case ClockSourceType::ExternalFalling:
                    TCCR1B::set_bits<CS12, CS11>();
                    break;
                case ClockSourceType::ExternalRising:
                    TCCR1B::set_bits<CS12, CS11, CS10>();
                    break;
                }
            }
        };

        using Timer1 = time::avr::
            avr_timer_base<uint16_t, timer1_internal_sources, timer1_interrupt_manager, timer1_mode_setter>;

    }

    // Timer2
    namespace {
        using TIFR2 = Register<0x17 + 0x20, uint8_t>;

        using TCCR2A = Register<0xB0, uint8_t>;
        using TCCR2B = Register<0xB1, uint8_t>;
        using TCNT2  = Register<0xB2, uint8_t>;

        using OCR2A = Register<0xB3, uint8_t>;
        using OCR2B = Register<0xB4, uint8_t>;

        using TIMSK2 = Register<0x70, uint8_t>;
        using ASSR   = Register<0xB6, uint8_t>;

        using OCF2B = TIFR2::Bit<2>;
        using OCF2A = TIFR2::Bit<1>;
        using TOV2  = TIFR2::Bit<0>;

        using COM2A1 = TCCR2A::Bit<7>;
        using COM2A0 = TCCR2A::Bit<6>;
        using COM2B1 = TCCR2A::Bit<5>;
        using COM2B0 = TCCR2A::Bit<4>;
        using WGM21  = TCCR2A::Bit<1>;
        using WGM20  = TCCR2A::Bit<0>;

        using FOC2A = TCCR2B::WBit<7>;
        using FOC2B = TCCR2B::WBit<6>;
        using WGM22 = TCCR2B::Bit<3>;
        using CS22  = TCCR2B::Bit<2>;
        using CS21  = TCCR2B::Bit<1>;
        using CS20  = TCCR2B::Bit<0>;

        using OCIE2B = TIMSK2::Bit<2>;
        using OCIE2A = TIMSK2::Bit<1>;
        using TOIE2  = TIMSK2::Bit<0>;

        using EXCLK   = ASSR::Bit<6>;
        using AS2     = ASSR::Bit<5>;
        using TCN2UB  = ASSR::RBit<4>;
        using OCR2AUB = ASSR::RBit<3>;
        using OCR2BUB = ASSR::RBit<2>;
        using TCR2AUB = ASSR::RBit<1>;
        using TCR2BUB = ASSR::RBit<0>;

    }
}

}

#endif
