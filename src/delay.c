#include <8051.h>
#include "config.h"
#include "delay.h"

/*
 * Timer0 polling delay.
 * Assumes classic 8051 12T timer clock (FOSC / 12).
 * For 11.0592MHz, about 922 timer ticks per millisecond.
 */

#define T0_COUNTS_PER_MS  ((FOSC_HZ / 12UL) / 1000UL)
#define T0_RELOAD         (65536UL - T0_COUNTS_PER_MS)

void Delay_Init(void)
{
    TR0 = 0;
    TF0 = 0;

    /* Keep Timer1 settings, set Timer0 Mode 1 (16-bit). */
    TMOD = (TMOD & 0xF0) | 0x01;
}

void Delay_ms(unsigned int ms)
{
    while (ms--)
    {
        TR0 = 0;
        TF0 = 0;

        TH0 = (unsigned char)((T0_RELOAD >> 8) & 0xFF);
        TL0 = (unsigned char)(T0_RELOAD & 0xFF);

        TR0 = 1;
        while (!TF0)
        {
            /* polling */
        }

        TR0 = 0;
        TF0 = 0;
    }
}
