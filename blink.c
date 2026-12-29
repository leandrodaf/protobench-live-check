// Blinks an LED on pin 8 twice a second. A button from pin 2 to ground holds it
// on, and shows on the board's own LED, on pin 13.
//
// avr-gcc -mmcu=atmega328p -DF_CPU=16000000UL -Os -o blink.elf blink.c
// avr-objcopy -O ihex blink.elf blink.hex

#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    DDRB = 1 << PB0 | 1 << PB5; // pins 8 and 13
    PORTD = 1 << PD2;           // pull-up on pin 2

    for (unsigned ms = 0;; ms = ms == 499 ? 0 : ms + 1) {
        if (PIND & 1 << PD2) {
            PORTB &= ~(1 << PB5);
            if (ms < 250) PORTB |= 1 << PB0;
            else PORTB &= ~(1 << PB0);
        } else {
            PORTB |= 1 << PB0 | 1 << PB5;
        }
        _delay_ms(1);
    }
}
