#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stdbool.h>

#define UART_RX_BUFFER_SIZE 64

void uart_init(uint32_t baud);
bool uart_byte_available(void);
uint8_t uart_read_byte(void);
void uart_write_byte(uint8_t data);

#endif
