#include <avr/io.h>

# define F_CPU 16000000UL

int	main(void)
{
	DDRB |= (1 << PB1);	//Set led D2 as output
	
	TCCR1A |= (1 << COM1A0) | (1 << WGM10) | (1 << WGM11); // COM1A0 = Toggle OC1A/OC1B on compare match.
	
	TCCR1B |=  (1 << WGM12)| (1 << WGM13) | (1 << CS10) | (1 << CS12); // Mode 15: fast PWM and prescaler set to 1024

	OCR1A = F_CPU / (2 * 1 * 1024); // TOP value: nb of cycle before OC1A increase; OCR1A = F_cpu / (2 * desired_frequence * prescaler)
	
	while (1){}

	return (0);
}