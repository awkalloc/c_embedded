#include <avr/io.h>

# define F_CPU 16000000UL

int	main(void)
{
	DDRB |= (1 << PB1);	//Set led D2 as output

	TCCR1A |= (1 << COM1A1); // Clear OC1A/OC1B on compare match (set output to low level)

	TCCR1B |=  (1 << WGM13) | (1 << CS10) | (1 << CS12); // Mode 8: PWM, phase and frequency correct, prescaler set to 1024
	/*TOP value: nb of cycle before OC1A increase*/
	ICR1 = F_CPU / (2 * 1 * 1024); //ICR1 = F_cpu / (2 * desired_frequence * prescaler)
	
	OCR1A = ICR1 / 10; // To handle the duty cycle of 10%

	while (1){}

	return (0);
}