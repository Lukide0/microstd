target_sources(${PROJECT_NAME} INTERFACE
    concepts.h
    int_types.h
    utils.h

    com/send.h

    mcu/adc/avr.h
    mcu/adc.h
    mcu/dev/avr/atmega328p.h
    mcu/io.h
    mcu/reg.h

    time/timer/avr/clock_source.h
    time/timer/avr/interrupt_manager.h
    time/timer/avr/timer_base.h
    time/timer/avr/timer.h
    time/timer/avr.h

    time/timer.h
    time/unit.h
    time/wait.h

    types/array.h
    types/conditional.h
    types/fixed_vector.h
    types/integer_sequence.h
    types/storage.h
    types/traits.h
    types/tuple.h
)
