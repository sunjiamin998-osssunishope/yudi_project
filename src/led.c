#include "config.h"
#include "pinmap.h"
#include "led.h"

static unsigned char blink = 0;

void LED_Init(void)
{
#if ENABLE_LED_STATUS
    PIN_LED_RUN = 1;
    PIN_LED_RAIN = 1;
    PIN_LED_MOTOR = 1;
#endif
}

void LED_Task100ms(
    unsigned char rain,
    unsigned char cloud,
    unsigned char motor_running,
    unsigned char fault)
{
#if ENABLE_LED_STATUS
    blink = !blink;

    /* Active-low LEDs. */
    PIN_LED_RAIN = (rain || cloud) ? 0 : 1;
    PIN_LED_MOTOR = motor_running ? 0 : 1;

    if (fault)
    {
        PIN_LED_RUN = blink ? 0 : 1;
    }
    else
    {
        PIN_LED_RUN = 0;
    }
#else
    (void)rain;
    (void)cloud;
    (void)motor_running;
    (void)fault;
#endif
}
