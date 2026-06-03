#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define F_CPU 16000000UL
#define PRESCALER 1024

uint8_t is_pressed = 0;
int value = 0;

// Interruption for SW2
ISR(PCINT2_vect)
{
	_delay_ms(20);
	is_pressed = !is_pressed;

	if (is_pressed && value > 0)
		value--;
	PORTB = (value & 8) << 1 | (value & 7);
}

// Interruption for SW1
ISR(INT0_vect)
{
	_delay_ms(20);
	is_pressed = !is_pressed;

	if (is_pressed && value < 15)
		value++;
	PORTB = (value & 8) << 1 | (value & 7);
}

void set_timer()
{
	SREG |= (1 << 7); // Allow global interruptions
	EIMSK |= (1 << INT0); // Enable interrutpion for SW1
	EICRA |= (1 << ISC00); // Interruption request mode logical change for INT0 (SW1)

	PCMSK2 |= (1 << PCINT20); // Enable interrutpion for SW2
	PCICR |= (1 << PCIE2); // Interruption request mode logical change for INT20 (SW2)
}

int main(void)
{
	DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB4); // Setting Led D1, D2, D3 and D4 as output
	set_timer();
	while (1){}
	return (0);
}
