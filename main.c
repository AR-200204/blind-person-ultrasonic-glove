#include <avr/io.h>
#include <util/delay.h>

#define TRIG PD2
#define ECHO PD3
#define MOTOR PD5   // OC0B - PWM output
#define BUZZER PB1

#define MAX_DISTANCE 50
#define MIN_DISTANCE 2

#define MAX_DELAY 400
#define MIN_DELAY 40

void variableDelayMs(uint16_t ms)
{
    while (ms--)
    {
        _delay_ms(1);
    }
}

uint16_t measureDistance(void)
{
    uint32_t pulseWidth = 0;

    PORTD &= ~(1 << TRIG);
    _delay_us(2);
    PORTD |= (1 << TRIG);
    _delay_us(10);
    PORTD &= ~(1 << TRIG);

    uint16_t timeout = 30000;
    while (!(PIND & (1 << ECHO)))
    {
        if (--timeout == 0) return 0;
    }

    while (PIND & (1 << ECHO))
    {
        _delay_us(1);
        pulseWidth++;
        if (pulseWidth > 30000) break;
    }

    return (uint16_t)((pulseWidth * 343UL) / 20000UL);
}

void pwmInit(void)
{
    DDRD |= (1 << MOTOR);
    TCCR0A = (1 << WGM01) | (1 << WGM00) | (1 << COM0B1); // Fast PWM, non-inverting
    TCCR0B = (1 << CS01); // prescaler 8
    OCR0B = 0;
}

int main(void)
{
    DDRD |= (1 << TRIG);
    DDRD &= ~(1 << ECHO);
    DDRB |= (1 << BUZZER);
    pwmInit();

    while (1)
    {
        uint16_t distance = measureDistance();

        if (distance == 0 || distance > MAX_DISTANCE)
        {
            OCR0B = 0;
            PORTB &= ~(1 << BUZZER);
            _delay_ms(100);
        }
        else
        {
            if (distance < MIN_DISTANCE) distance = MIN_DISTANCE;

            // Motor: closer = higher duty cycle = stronger vibration
            uint8_t duty = 255 - (uint32_t)(distance - MIN_DISTANCE) * 255
                            / (MAX_DISTANCE - MIN_DISTANCE);
            OCR0B = duty;

            // Buzzer: closer = shorter pause = faster beeping
            uint16_t beepDelay = MIN_DELAY +
                (uint32_t)(distance - MIN_DISTANCE) * (MAX_DELAY - MIN_DELAY)
                / (MAX_DISTANCE - MIN_DISTANCE);

            PORTB |= (1 << BUZZER);
            _delay_ms(30);
            PORTB &= ~(1 << BUZZER);
            variableDelayMs(beepDelay);
        }
    }
}
