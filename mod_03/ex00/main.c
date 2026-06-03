#include "avr/io.h"
#include "avr/interrupt.h"

#define F_CPU 16000000UL
#define RED PD5
#define GREEN PD6
#define BLUE PD3

ISR(TIMER1_COMPA_vect)
{
	if (PIND & (1 << RED))
		PORTD = (1 << GREEN);
	else if (PIND & (1 << GREEN))
		PORTD = (1 << BLUE);
	else if (PIND & (1 << BLUE))
		PORTD = (1 << RED);
}

void	set_interrupt_timer(void)
{
	SREG |= (1 << 7); // authorize global interruptions
	TCCR1B |= (1 << WGM12) | (1 << CS12) | (1 << CS10); // CTC mode && prescaler set to 1024
	TIMSK1 |= (1 << OCIE1A); //To handle interrupt cycle
	OCR1A = F_CPU / 1024;
}

int	main(void)
{
	DDRD = (1 << RED) | (1 << GREEN) | (1 << BLUE); // Setting RGB leds as output
	PORTD = (1 << RED); // Turning on red led
	set_interrupt_timer();
	while (1){}
	return (0);
}
