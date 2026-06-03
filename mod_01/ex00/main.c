#include <avr/io.h>

int main (void)
{
	DDRB |= (1 << PB1); // Setting led D2 (PB1) as output
	PORTB &= ~(1 << PB1); // Turning off led D2

    while(1)
    {
		for (long i = 0; i < 1200000; i++); //Creating a pause of 0.5s, led will blink at a frequence of 1Hz
		PORTB ^= (1 << PB1); //Using the bitwise XOR operation to toogle the state of the led
    }

    return(0);
}
