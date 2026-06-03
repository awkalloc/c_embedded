#include "avr/io.h"
#include "util/delay.h"
#include "avr/interrupt.h"

#define RED PD5
#define GREEN PD6
#define BLUE PD3

// Initializing Timer 0 and Timer 2
void init_rgb(void)
{
	/* Timer 0 */
    TCCR0A |= (1 << COM0B1) | (1 << COM0A1); // For PD6 and PD5
    TCCR0A |= (1 << WGM01) | (1 << WGM00); // Fast PWM mode
    TCCR0B |= (1 << CS02) | (1 << CS00); // Prescaler of 1024

    /* Timer 2 */
    TCCR2A |= (1 << COM2B1); // For PD3
    TCCR2A |= (1 << WGM21) | (1 << WGM20); // Fast PWM mode
    TCCR2B |= (1 << CS22) | (1 << CS21) | (1 << CS20); // Prescaler of 1024
}

void	set_rgb(uint8_t r, uint8_t g, uint8_t b)
{
	OCR0B = r;  // PD5 (red)
    OCR0A = g;  // PD6 (green)
    OCR2B = b;  // PD3 (blue)
}

void wheel(uint8_t pos)
{
	pos = 255 - pos;
	if (pos < 85)
	{
		set_rgb(255 - pos * 3, 0, pos * 3);
	}
	else if (pos < 170)
	{
		pos = pos - 85;
		set_rgb(0, pos * 3, 255 - pos * 3);
	}
	else
	{
		pos = pos - 170;
		set_rgb(pos * 3, 255 - pos * 3, 0);
	}
}

int main(void)
{
	DDRD = (1 << RED) | (1 << GREEN) | (1 << BLUE); // Setting RGB leds as output
	init_rgb();
	
	while (1)
	{
		for (int pos = 0; pos < 255; pos++)
		{
			wheel(pos);
			_delay_ms(20);
		}
		for (int pos = 255; pos >= 0; pos--)
		{
			wheel(pos);
			_delay_ms(20);
		}
	}
	return (0);
}
