#include "uart.h"
#include <avr/io.h>
#include <avr/interrupt.h>

/* ============================================================
 * RX Ring Buffer
 * ============================================================
 */

/* 
 * TODO:
 * - Define a static RX buffer
 * - Define head and tail indices
 *
 * Reference:
 * - General ring buffer concepts
 * - No MCU-specific doc needed here
 */


/* ============================================================
 * UART Initialization
 * ============================================================
 */
static volatile uint8_t rx_buffer[UART_RX_BUFFER_SIZE];
static volatile uint8_t rx_head = 0;
static volatile uint8_t rx_tail = 0;

void uart_init(uint32_t baud)
{
    uint32_t ubrr = (F_CPU  / (16UL * baud)) - 1;
    UBRR0H = (unsigned char)(ubrr>>8);
    UBRR0L = (unsigned char)ubrr;
    UCSR0B = (1<<RXEN0)|(1<<TXEN0);
    UCSR0C = (1<<UCSZ01)|(1<<UCSZ00);
    UCSR0B |= (1<<RXCIE0);
    sei();
}


/* ============================================================
 * UART RX Interrupt Service Routine
 * ============================================================
 */

/*
 * TODO:
 * - Define ISR for USART RX
 * - Read received byte from UDR0
 * - Push byte into ring buffer
 *
 * Reference:
 * - Datasheet → "USART Receive Complete Interrupt"
 * - Vector name: USART_RX_vect
 * - Register: UDR0
 */

ISR(USART_RX_vect)
{
    uint8_t byte = UDR0;
    uint8_t next = (rx_head + 1) % UART_RX_BUFFER_SIZE;
    if (next != rx_tail) {
        rx_buffer[rx_head] = byte;
        rx_head = next;
    }
    else {
       
    }
}


/* ============================================================
 * Public API
 * ============================================================
 */

bool uart_byte_available(void)
{
    if (rx_head != rx_tail) {
        return true;
    }
    else {
        return false;
    }
}

uint8_t uart_read_byte(void)
{
    if (uart_byte_available()) {
        uint8_t byte = rx_buffer[rx_tail];
        rx_tail = (rx_tail + 1) % UART_RX_BUFFER_SIZE;
        return byte;
    }
    else {
        return 0;
    }
}

void uart_write_byte(uint8_t data)
{
    while (!(UCSR0A & (1<<UDRE0)));
    UDR0 = data;
    
}
