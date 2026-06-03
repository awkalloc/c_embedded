#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#define F_CPU 16000000UL
#define PRESCALER 256

int proportion = 1; // Global variable to handle duty cycle

ISR(TIMER0_COMPA_vect)
{
	if (OCR1A >= 255)
		proportion = -1; // When duty cycle is 100%, we decrease
	else if (OCR1A <= 0)
		proportion = 1; // When duty cycle is 0%, we increase
	OCR1A += proportion; // We handle duty cycle here
}

void set_timer()
{
	SREG |= (1 << 7); // Allow global interruptions

	// Timer 1
	TCCR1A |= (1 << COM1A1) | (1 << COM1B1); // Non-inverted
	TCCR1A |= (1 << WGM10) | (1 << WGM11); // Mode Fast PWM
	TCCR1B |= (1 << WGM12) | (1 << CS12); // Prescaler 256

	// Timer 0
	TCCR0A |= (1 << COM0A1) | (1 << COM0B1); // Non-inverted
	TCCR0A |= (1 << WGM00) | (1 << WGM01); // Mode Fast PWM
	TCCR0B |= (1 << WGM02) | (1 << CS02); // Prescaler 256

	TIMSK0 |= (1 << OCIE0A); // Enable interruption for Timer 0

	OCR0A = (F_CPU / PRESCALER) / 500; // Triggering interruptions each 1ms (1000 Hz)

	OCR1A = 0; // Initializing OCR1A at 0 for an initial duty cycle of 0%
}

int main(void)
{
	DDRB |= (1 << PB1); // Setting Led D1 as output
	set_timer();
	while (1){}
	return (0);
}
