#include <avr/io.h>
#include <util/delay.h>

#define OUT   PB4  // P4: OK signal output
#define MAINS PB3  // P3: EL817 collector, pulled LOW (half-wave pulses) while mains is present
#define LED   PB1  // P1: on-board LED, mirrors OUT

int main(void) {
    DDRB  |= (1 << OUT) | (1 << LED);  // P4 and LED outputs, LOW
    PORTB |= (1 << MAINS);  // P3 input with internal pull-up

    _delay_ms(1000);
    PORTB |= (1 << OUT) | (1 << LED);  // P4 HIGH, LED on

    // Mains present means P3 drops LOW every 20 ms; HIGH for 50 ms straight means mains is gone.
    uint8_t high_ms = 0;
    while (high_ms < 50) {
        if (PINB & (1 << MAINS))
            high_ms++;
        else
            high_ms = 0;
        _delay_ms(1);
    }

    PORTB &= ~((1 << OUT) | (1 << LED));  // P4 LOW, LED off, latched until power cycle
    for (;;)
        ;
}
