#include <avr/io.h>
#include <util/delay.h>

#define LED PB1  // P1: Digispark on-board LED

int main(void) {
    DDRB |= (1 << LED);
    for (;;) {
        PORTB ^= (1 << LED);  // toggle: 1 s on, 1 s off
        _delay_ms(1000);
    }
}
