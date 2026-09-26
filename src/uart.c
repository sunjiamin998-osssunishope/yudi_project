#include <8051.h>
#include "config.h"
#include "uart.h"

/*
 * UART mode 1, Timer1 mode 2.
 * Formula with SMOD=0:
 * TH1 = 256 - FOSC / (12 * 32 * baud)
 *
 * 11.0592 MHz / 9600 -> TH1 = 0xFD.
 */

#define UART_TH1_VALUE \
    (256UL - (FOSC_HZ / (12UL * 32UL * UART_BAUD)))

void UART_Init(void)
{
#if ENABLE_UART_DEBUG
    /* UART mode 1, REN enabled. */
    SCON = 0x50;

    /* Preserve Timer0 lower nibble; Timer1 Mode 2. */
    TMOD = (TMOD & 0x0F) | 0x20;

    PCON &= 0x7F; /* SMOD = 0 */

    TH1 = (unsigned char)UART_TH1_VALUE;
    TL1 = (unsigned char)UART_TH1_VALUE;

    TR1 = 1;
    TI = 0;
    RI = 0;
#endif
}

void UART_SendChar(char c)
{
#if ENABLE_UART_DEBUG
    SBUF = c;
    while (!TI)
    {
        /* wait */
    }
    TI = 0;
#else
    (void)c;
#endif
}

void UART_SendString(const char *s)
{
#if ENABLE_UART_DEBUG
    while (*s)
    {
        UART_SendChar(*s++);
    }
#else
    (void)s;
#endif
}

void UART_SendUInt(unsigned int value)
{
#if ENABLE_UART_DEBUG
    char buf[6];
    unsigned char i = 0;

    if (value == 0)
    {
        UART_SendChar('0');
        return;
    }

    while ((value > 0) && (i < sizeof(buf)))
    {
        buf[i++] = (char)('0' + (value % 10));
        value /= 10;
    }

    while (i > 0)
    {
        UART_SendChar(buf[--i]);
    }
#else
    (void)value;
#endif
}

unsigned char UART_CharAvailable(void)
{
#if ENABLE_UART_DEBUG
    return RI ? 1 : 0;
#else
    return 0;
#endif
}

char UART_ReadChar(void)
{
#if ENABLE_UART_DEBUG
    char c;

    while (!RI)
    {
        /* wait */
    }

    c = SBUF;
    RI = 0;
    return c;
#else
    return 0;
#endif
}
