#include <avr/io.h>

int main(void)
{
	DDRB, DDRD, PORTB, PORTD = 0; // Setting all registers to 0

	DDRB |= (1 << PB0);	 // Set PB0 as output (LED D1)
	DDRD &= ~(1 << PD2); // Set PD2 as input (SW1)
	PORTD |= (1 << PD2); // Enable pull-up resistor on PD2 (1 when not pressed, 0 when pressed, by default is activated)

	while (1)
	{
		if (!(PIND & (1 << PD2))) // If the switch is pressed
		{
			PORTB |= (1 << PB0); // Turns on
			while (!(PIND & (1 << PD2))); // To optimise
		}
		else
			PORTB &= ~(1 << PB0); // Turns off LED D1
	}

	return (0);
}