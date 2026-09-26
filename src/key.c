#include <8051.h>
#include "key.h"

/* PuZhong A2 matrix keypad: first row is P1.7, columns are P1.3..P1.0.
 * S1=(P1.7,P1.3), S2=(P1.7,P1.2), S3=(P1.7,P1.1).
 */
#define KEY_DEBOUNCE_SAMPLES 2U

static unsigned char candidate = KEY_NONE;
static unsigned char stable_key = KEY_NONE;
static unsigned char debounce_count = 0;
static unsigned char key_event = KEY_NONE;

static unsigned char Key_ScanRaw(void)
{
    P1 = 0xFF;
    P1_3 = 0;
    if (P1_7 == 0)
    {
        P1 = 0xFF;
        return KEY_S1;
    }

    P1 = 0xFF;
    P1_2 = 0;
    if (P1_7 == 0)
    {
        P1 = 0xFF;
        return KEY_S2;
    }

    P1 = 0xFF;
    P1_1 = 0;
    if (P1_7 == 0)
    {
        P1 = 0xFF;
        return KEY_S3;
    }

    P1 = 0xFF;
    return KEY_NONE;
}

void Key_Init(void)
{
    P1 = 0xFF;
    candidate = KEY_NONE;
    stable_key = KEY_NONE;
    debounce_count = 0;
    key_event = KEY_NONE;
}

void Key_Task10ms(void)
{
    unsigned char raw = Key_ScanRaw();

    if (raw != candidate)
    {
        candidate = raw;
        debounce_count = 1;
        return;
    }

    if (debounce_count < KEY_DEBOUNCE_SAMPLES)
    {
        ++debounce_count;
    }

    if ((debounce_count >= KEY_DEBOUNCE_SAMPLES) &&
        (stable_key != candidate))
    {
        stable_key = candidate;
        if (stable_key != KEY_NONE)
        {
            key_event = stable_key;
        }
    }
}

unsigned char Key_GetPressed(void)
{
    unsigned char event = key_event;
    key_event = KEY_NONE;
    return event;
}
