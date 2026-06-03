#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

ISR(INT0_vect)
{
	static uint8_t is_pressed = 0; // Flag that allows to keep track of the logical change of ISC00 pin, each time we press and release this bit is changed twice

	is_pressed = !is_pressed;
	if (is_pressed) // Turning on light only when button is pressed
		PORTB ^= (1 << PB0);
	_delay_ms(20); // To avoid bounce effect
}

int main(void)
{
	SREG |= (1 << 7); // Allow global interruptions
	EIMSK |= (1 << INT0); // Enable interrutpion for SW1
	EICRA |= (1 << ISC00); // Any logical change on INT0 generates an interrupt request
	DDRB |= (1 << PB0); // Setting Led D1 as output
	while (1) {}
	return (0);
};
