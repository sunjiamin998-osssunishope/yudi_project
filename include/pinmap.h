#ifndef __PINMAP_H__
#define __PINMAP_H__

#include <8051.h>

/*
 * 8051 bit-addressable pin definitions for SDCC.
 *
 * P1           -> onboard matrix keypad
 * P1.7/P1.3    -> S1
 * P1.7/P1.2    -> S2
 * P1.7/P1.1    -> S3
 * P2.0..P2.3  -> ULN2003 IN1..IN4
 * P2.5        -> LCD1602 RW
 * P2.6        -> LCD1602 RS
 * P2.7        -> LCD1602 E
 * P3.2        -> Rain sensor DO (active low)
 * P3.3        -> OPEN limit switch (active low)
 * P3.4        -> CLOSE limit switch (active low)
 * P3.4        -> onboard 8x8 matrix 74HC595 SER (OE disabled by J24)
 * P3.5/P3.6   -> onboard 8x8 matrix 74HC595 RCLK/SRCLK (OE disabled by J24)
 * P3.0/P3.1  -> UART RX/TX
 */

__sbit __at (0xA5) PIN_LED_MOTOR;
__sbit __at (0xA6) PIN_LED_RAIN;
__sbit __at (0xA7) PIN_LED_RUN;

__sbit __at (0xB2) PIN_RAIN_DO;
__sbit __at (0xB3) PIN_LIMIT_OPEN;
__sbit __at (0xB4) PIN_LIMIT_CLOSE;
__sbit __at (0xB5) PIN_KEY_OPEN;
__sbit __at (0xB6) PIN_KEY_CLOSE;

#endif
