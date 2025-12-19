#include "uart.h"
#include <Arduino.h>

#ifndef LED_BUILTIN
#define LED_BUILTIN 13
#endif

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);
    uart_init(115200);
}

void loop() {
    // Send a byte
    uart_write_byte('A');

    // Wait for RX interrupt to capture it
    if (uart_byte_available()) {
        uint8_t b = uart_read_byte();
        // Toggle LED for visual confirmation
        if (b == 'A') {
            digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
        }
    }
}
