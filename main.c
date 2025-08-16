#define F_CPU (16000000UL) // CPU Frequency
#define BAUD (9600) // Baud rate for serial console

#include <stdio.h>
#include <avr/io.h>
#include <util/delay.h>
#include <util/setbaud.h>

static int uart_putchar(char c, FILE *stream);
static FILE mystdout = FDEV_SETUP_STREAM(uart_putchar, NULL, _FDEV_SETUP_WRITE);

static int
uart_putchar(char c, FILE *stream)
{
	if (c == '\n')
		uart_putchar('\r', stream);

	loop_until_bit_is_set(UCSR0A, UDRE0);
	// NOTE: UDR => USART Data Register
	UDR0 = c;
	return 0;
}


void setup_serial()
{
    // Set baud rate using values from AVR libc,
    // calculated from F_CPU and BAUD
    // NOTE: UBBR => USART Baud Rate Register (H -> high byte, L -> low byte)
    UBRR0H = UBRRH_VALUE;
    UBRR0L = UBRRL_VALUE;

    // Enable receiver and transmitter
    // NOTE: UCSR => USART Control and Status Register
    // NOTE: (RX|TX)EN => Receive/Transmit Enable
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    // Set frame format: 8data, 2stop bit
    // NOTE: UCSZ => USART Character Size
    // NOTE: USBS0 => USART Stop Bit S0
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

int main(void)
{
	stdout = &mystdout;

	setup_serial();
	printf("Doing the stuff\n");
	
	// DDR[X] register: controls the PIN mode for the PINs on port [X]
	// PORT[X] register: controls the energy (HIGH, LOW) of the PINs on port [X]
	DDRB |= (1 << DDB5); // Set pin 13 as OUTPUT

	for (;;) {
		printf("Turning on...\n");
		PORTB |= (1 << PORTB5); // Set pin 13 as HIGH
		_delay_ms(1000);

		printf("Turning off...\n");
		PORTB &= ~(1 << PORTB5); // Set pin 13 as LOW
		_delay_ms(1000);
	}

	return 0;
}
