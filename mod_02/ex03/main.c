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

void uart_init(void)
{
	int	baudrate = F_CPU / (16 * (UART_BAUD + 1)); // Asynchronous normal mode (U2Xn = 0) formule

	SREG |= (1 << 7); //Autorizes global interruptions

	UCSR0B = (1 << TXEN0) | (1 << RXEN0) | (1 << RXCIE0); // Enable transmitter, receiver and interruption receiver

	UBRR0H = baudrate >> 8; // The UBRRnH contains the four most significant bits, and the UBRRnL contains the eight least significant bits of the USART baud rate.
	UBRR0L = baudrate;

	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);  // Set frame format: 8 data bits, no parity, 1 stop bit
}

ISR(USART_RX_vect)
{
    char c = UDR0;
	
	if (c >= 'a' && c <= 'z')
		c -= 32;
	else if (c >= 'A' && c <= 'Z')
		c += 32;
	uart_tx(c);
}

int main(void)
{
	uart_init();

	while (1){}

	return (0);
}
