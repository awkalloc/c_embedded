#include <avr/io.h>

int main(void)
{
	DDRB, PORTB = 0; // Settings both registers to 0

	DDRB |= (1 << PB0); // Setting LED D1 as output (DDRB = 0000 0001)
	PORTB |= (1 << PB0); // Turning on LED D1 (PORTB = 0000 0001)

	while (1){}

	return (0);
}
