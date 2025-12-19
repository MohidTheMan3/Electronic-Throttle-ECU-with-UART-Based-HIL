#include "pwm.h"
#include <avr/io.h>

/*
 * Timer1 configuration notes:
 *
 * - 16-bit timer
 * - Fast PWM mode
 * - TOP value set via ICR1
 *
 * Datasheet references:
 * - Section: "16-bit Timer/Counter1"
 * - Table: "Waveform Generation Mode"
 * - Registers:
 *   - TCCR1A
 *   - TCCR1B
 *   - ICR1
 *   - OCR1A / OCR1B
 */

void pwm_init(uint16_t freq_hz)
{
    // OC1A = PB1 (Arduino pin 9)
    // OC1B = PB2 (Arduino pin 10)
    DDRB |= (1 << DDB1) | (1 << DDB2);

    // Fast PWM, TOP = ICR1
    TCCR1A = (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << WGM12);

    // Clear OC1A/OC1B on compare match, non-inverting mode
    TCCR1A |= (1 << COM1A1);

    // Prescaler = 64
    TCCR1B |= (1 << CS11) | (1 << CS10);

    uint16_t prescaler = 64;
    ICR1 = (F_CPU / (prescaler * freq_hz)) - 1;

    // Start with 0% duty
    OCR1A = 0;
    OCR1B = 0;
}


void pwm_set_duty(pwm_channel_t channel, uint8_t duty_percent)
{
    /*
     * TODO:
     * 1. Clamp duty_percent to 0–100
     *
     * 2. Convert duty to timer counts:
     *
     *    compare = (ICR1 * duty_percent) / 100
     *
     * 3. Write to:
     *    - OCR1A (channel A)
     *    - OCR1B (channel B)
     *
     * Reference:
     * - Datasheet → Output Compare Register
     */
}
