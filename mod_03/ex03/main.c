#include "avr/io.h"
#include "util/delay.h"
#include "avr/interrupt.h"

#define PRESCALER 1024
#define BAUDRATE 115200
#define RED PD5
#define GREEN PD6
#define BLUE PD3

void uart_tx(char c)
{
	while (!(UCSR0A & (1 << UDRE0))); // Wait for transmit buffer to be empty
	UDR0 = c; // Write the caracter on to buffer register
}

char uart_rx(void)
{
	while (!(UCSR0A & (1 << RXC0))); // Wait to receive a bit
	return (UDR0);
}

void uart_printstr(const char* str)
{
	for (int i = 0; str[i] != '\0'; i++)
		uart_tx(str[i]);
}

void uart_init(void)
{
	int	baudrate = F_CPU / (16 * (BAUDRATE + 1)); // Asynchronous normal mode (U2Xn = 0) formule

	UCSR0B = (1 << TXEN0) | (1 << RXEN0); // Enable transmitter and receiver

	UBRR0H = baudrate >> 8; // The UBRRnH contains the four most significant bits, and the UBRRnL contains the eight least significant bits of the USART baud rate.
	UBRR0L = baudrate;

	UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);  // Set frame format: 8 data bits, no parity, 1 stop bit
}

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
	DDRD = (1 << RED) | (1 << GREEN) | (1 << BLUE); // Setting RGB leds as output
	
	OCR0B = r;  // PD5 (red)
    OCR0A = g;  // PD6 (green)
    OCR2B = b;  // PD3 (blue)
}

uint8_t	str_to_hex(char *buf)
{
	uint8_t nb;

	if (buf[0] >= '0' && buf[0] <= 'F')
        nb = (buf[0] - 48) * 16;
    if ((buf[0] >= '0' && buf[0] <= 'F') && (buf[1] >= '0' && buf[1] <= 'F'))
        return (nb + (buf[1] - 48));
	return (255);
}

void	parse_color(char *buffer)
{
	if (buffer[0] == '#')
	{
		uint8_t red = str_to_hex(buffer + 1);
		uint8_t	green = str_to_hex(buffer + 3);
		uint8_t blue = str_to_hex(buffer + 5);
		if (red == 255 || green == 255 || blue == 255)
			return (uart_printstr("\r\nYou have to input an hexadecimal value"));
		set_rgb(red, green, blue);
	}
	else
		uart_printstr("\r\nWrong format, color must start with '#'");
}

int	is_printable(char c)
{
	return (c >= 32 && c <= 126);
}

int main(void)
{
	char	c;
	char	buffer[127];
	init_rgb();
	uart_init();
	
	while (1)
	{
		for (int i = 0; i < 127; i++)
		{
			char c = uart_rx();
            if (is_printable(c)) // We stock in buffer only printable chars
            {
                buffer[i] = c;
                uart_tx(c);
            }
            else if (c == 127 && i > 0) // backspace
            {
                i--;
                buffer[i] = '\0';
                uart_printstr("\b \b");
                i--;
            }
            else if (c == '\r') //when user inputs a nl
            {
                buffer[i] = '\0';
                if (i == 7) // Checking if it has the correct format
                    parse_color(buffer);
                else
                    uart_printstr("\r\nWrong format, enter the color in format #RRGGBB");
                uart_printstr("\r\n");
                break;
            }
		}
	}
	return (0);
}
