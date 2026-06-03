#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	DDRB, DDRD, PORTB, PORTD = 0; // Setting all registers to 0
	int value = 0;

	DDRB |= ((1 << PB0) | (1 << PB1) | (1 << PB2) | (1 << PB4));
	DDRD &= ~((1 << PD2) | (1 << PD4));

	while (1)
	{
		if (!(PIND & (1 << PD2)) && (value < 15)) // If SW1 is pressed increase value
		{
			value++;
			while (!(PIND & (1 << PD2)));
		}
		if (!(PIND & (1 << PD4)) && (value > 0)) // If SW2 is pressed decrase value
		{
			value--;
			while (!(PIND & (1 << PD4)));
		}
		PORTB = (value & 7) | ((value & 8) << 1);
		_delay_ms(100); // To avoid bounce effect
	}
	return (0);
}
