/*
 * STC89C52RC / Puzhong A2 photoresistor module test.
 *
 * Connect module DO to P3.4. The module's comparator polarity can vary,
 * so this program reports the raw pin level without assuming bright/dark.
 */
#include <8051.h>

#include "delay.h"
#include "uart.h"

typedef unsigned char u8;

/* P3.4 is also the close-limit input in the main firmware. */
__sbit __at (0xB4) LIGHT_SENSOR_DO;

/* The board's discrete LED on P2.0 is active-low. */
__sbit __at (0xA0) STATUS_LED;

void main(void)
{
    u8 level;

    /* Release the quasi-bidirectional port pin so it can be read as input. */
    LIGHT_SENSOR_DO = 1;
    STATUS_LED = 1;

    Delay_Init();
    UART_Init();

    UART_SendString("Photoresistor DO test\r\n");
    UART_SendString("P3.4, 9600 baud, 8N1\r\n");
    UART_SendString("DO reports the raw comparator level.\r\n\r\n");

    while (1)
    {
        level = LIGHT_SENSOR_DO ? 1 : 0;

        UART_SendString("DO=");
        UART_SendChar(level ? '1' : '0');
        UART_SendString("\r\n");

        /* P2.0 lights when DO is low. */
        STATUS_LED = level ? 1 : 0;

        Delay_ms(500);
    }
}
