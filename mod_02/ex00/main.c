#include "avr/io.h"
#include "util/delay.h"
#include "avr/interrupt.h"

#define F_CPU 16000000UL
#define UART_BAUD 115200

void uart_tx(char c)
{
	while (!(UCSR0A & (1 << UDRE0))); // Wait for transmit buffer to be empty
	UDR0 = c; // Write the caracter on to buffer register
}

ISR(TIMER1_COMPA_vect)
{
	uart_tx('Z');
}

void uart_init(void)
{
	int	baudrate = F_CPU / (16 * (UART_BAUD + 1)); // Asynchronous normal mode (U2Xn = 0) formule

	UCSR0B = (1 << TXEN0); // Enable transmitter.

	UBRR0H = baudrate >> 8; // The UBRRnH contains the four most significant bits, and the UBRRnL contains the eight least significant bits of the USART baud rate.
	UBRR0L = baudrate;

	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);  // Set frame format: 8 data bits, no parity, 1 stop bit
}

void	set_interrupt_timer(void)
{
	SREG |= (1 << 7); // Enable global interrupts

	TCCR1A |= (1 << COM1A0) | (1 << WGM10) | (1 << WGM11);
	TCCR1B |= (1 << WGM12) | (1 << WGM13) | (1 << CS12); // Setting prescaler to 256
	OCR1A = F_CPU / 256; // OCR1A = F_cpu / (prescaler)
	TIMSK1 |= (1 << OCIE1A); // Output Compare A Match Interrupt Enable
}

int main(void)
{
	uart_init();
	set_interrupt_timer();

	while (1){}

	return (0);
}
