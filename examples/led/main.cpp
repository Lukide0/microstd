#include <microstd/mcu/io.h>

#include <util/delay.h>

using namespace microstd::mcu;

int main() {

    io::DDRB5::set();
    io::PORTB5::unset();

    while (true) {
        io::PORTB5::set();

        _delay_ms(250);

        io::PORTB5::unset();

        _delay_ms(250);
    }
}
