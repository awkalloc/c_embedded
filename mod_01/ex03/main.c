#include <avr/io.h>
#include <util/delay.h>

#define F_CPU 16000000UL


int main(void)
{
	DDRB |= (1 << PB1);					// Set led D2 as output
	DDRD &= ~((1 << PD2) | (1 << PD4)); // Setting SW1 and  SW2 as input
	int	duty;

	TCCR1A |= (1 << COM1A1); // Clear OC1A/OC1B on compare match (set output to low level)

	TCCR1B |= (1 << WGM13) | (1 << CS10) | (1 << CS12); // Mode 8: PWM, phase and frequency correct, prescaler set to 1024

	ICR1 = F_CPU / (2 * 1 * 1024); // OCR1A = F_cpu / (2 * desired_frequence * prescaler)

	OCR1A = ICR1 / 10;
	duty = ICR1 / 10;

	while (1)
	{
		if (!(PIND & (1 << PD2)) && (OCR1A < ICR1)) // SW1 is pressed
		{
			OCR1A += duty;
			while (!(PIND & (1 << PD2)));
		}
		if (!(PIND & (1 << PD4)) && (OCR1A > ICR1 / 10)) // SW2 is pressed
		{
			OCR1A -= duty;
			while (!(PIND & (1 << PD4)));
		}
		_delay_ms(20);
	}

	return (0);
}