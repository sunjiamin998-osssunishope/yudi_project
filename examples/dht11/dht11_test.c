/*
 * Standalone DHT11 test for STC89C52RC / Puzhong A2.
 * DATA is connected to P2.5. Results are printed over UART at 9600 8N1.
 * Timing assumes the project's 11.0592 MHz, classic 12T configuration.
 */
#include <8051.h>

#include "config.h"
#include "delay.h"
#include "uart.h"

typedef unsigned char u8;

__sbit __at (0xA5) DHT11_DATA;
static u8 g_error_bit;

/* At 11.0592 MHz / 12, 1 timer tick is about 1.085 us. */
#define DHT_TIMEOUT_TICKS       1000U
#define DHT_TIMEOUT_RELOAD      (65536UL - DHT_TIMEOUT_TICKS)
#define DHT_ONE_THRESHOLD_TICKS  37U
#define DHT_SAMPLE_INTERVAL_MS   5000U

#define DHT_START_TIMEOUT() do { \
    TR0 = 0; \
    TF0 = 0; \
    TH0 = (unsigned char)(DHT_TIMEOUT_RELOAD >> 8); \
    TL0 = (unsigned char)DHT_TIMEOUT_RELOAD; \
    TR0 = 1; \
} while (0)

#define DHT_RESULT_OK                 0U
#define DHT_ERROR_IDLE_LOW            1U
#define DHT_ERROR_NO_RESPONSE         2U
#define DHT_ERROR_RESPONSE_LOW        3U
#define DHT_ERROR_RESPONSE_HIGH       4U
#define DHT_ERROR_DATA_RISE           5U
#define DHT_ERROR_DATA_FALL           6U
#define DHT_ERROR_CHECKSUM            7U
#define DHT_ERROR_START_DRIVE         8U

static void DHT_TimerStartTimeout(void)
{
    TR0 = 0;
    TF0 = 0;
    TH0 = (unsigned char)(DHT_TIMEOUT_RELOAD >> 8);
    TL0 = (unsigned char)DHT_TIMEOUT_RELOAD;
    TR0 = 1;
}

static void DHT_TimerStop(void)
{
    TR0 = 0;
    TF0 = 0;
}

/* Wait until DATA stops matching level. */
static u8 DHT_WaitWhile(u8 level)
{
    DHT_TimerStartTimeout();
    while (((DHT11_DATA ? 1 : 0) == level) && !TF0)
    {
        /* Keep the edge polling loop short; Timer0 supplies the timeout. */
    }
    DHT_TimerStop();
    return ((DHT11_DATA ? 1 : 0) != level) ? 1 : 0;
}

/* Return a specific protocol-stage error, or DHT_RESULT_OK on success. */
static u8 DHT_ReadFrame(u8 *humidity, u8 *temperature)
{
    __data u8 data[5];
    __data u8 *data_ptr;
    u8 i;
    u8 bit_index;
    unsigned int checksum;

    g_error_bit = 0;

    /* The bus should be released high before the host start signal. */
    DHT11_DATA = 1;
    Delay_ms(1);
    if (!DHT11_DATA)
    {
        return DHT_ERROR_IDLE_LOW;
    }

    /* DHT11 start signal: host pulls DATA low for at least 18 ms. */
    DHT11_DATA = 0;
    Delay_ms(20);
    if (DHT11_DATA)
    {
        DHT11_DATA = 1;
        return DHT_ERROR_START_DRIVE;
    }

    /* Release and listen immediately so the response edge cannot be missed. */
    DHT11_DATA = 1;

    /* Sensor response: low, then high, then the first data-bit low pulse. */
    if (!DHT_WaitWhile(1))
    {
        DHT11_DATA = 1;
        return DHT_ERROR_NO_RESPONSE;
    }
    if (!DHT_WaitWhile(0))
    {
        DHT11_DATA = 1;
        return DHT_ERROR_RESPONSE_LOW;
    }
    if (!DHT_WaitWhile(1))
    {
        DHT11_DATA = 1;
        return DHT_ERROR_RESPONSE_HIGH;
    }

    data_ptr = data;
    g_error_bit = 1;
    for (i = 0; i < 5; ++i)
    {
        *data_ptr = 0;

        for (bit_index = 0; bit_index < 8; ++bit_index)
        {
            /* Keep all timing-sensitive work in this loop: the DHT11 gives
               only about 50 us LOW between adjacent data pulses. */
            DHT_START_TIMEOUT();
            while (!DHT11_DATA && !TF0)
            {
                /* Wait for the rising edge of this bit. */
            }
            if (!DHT11_DATA)
            {
                DHT_TimerStop();
                DHT11_DATA = 1;
                return DHT_ERROR_DATA_RISE;
            }

            /* Measure the HIGH pulse directly: 0 is about 26-28 us,
               1 is about 70 us. The short inline path preserves bit timing. */
            TR0 = 0;
            TF0 = 0;
            TH0 = 0;
            TL0 = 0;
            TR0 = 1;
            while (DHT11_DATA && !TF0)
            {
                /* Stop at this bit's falling edge. */
            }
            TR0 = 0;
            if (DHT11_DATA)
            {
                TF0 = 0;
                DHT11_DATA = 1;
                return DHT_ERROR_DATA_FALL;
            }

            *data_ptr <<= 1;
            if (TL0 > DHT_ONE_THRESHOLD_TICKS)
            {
                *data_ptr |= 1;
            }
            TF0 = 0;
            ++g_error_bit;
        }
        ++data_ptr;
    }
    DHT11_DATA = 1;

    checksum = (unsigned int)data[0] + data[1] + data[2] + data[3];
    if ((u8)checksum != data[4])
    {
        return DHT_ERROR_CHECKSUM;
    }

    *humidity = data[0];
    *temperature = data[2];
    return DHT_RESULT_OK;
}

void main(void)
{
    u8 result;
    u8 humidity;
    u8 temperature;

    /* Release P2.5 so the quasi-bidirectional pin can be read. */
    DHT11_DATA = 1;
    Delay_Init();
    UART_Init();

    UART_SendString("DHT11_5S_INTERVAL_BUILD_8 on P2.5\r\n");
    UART_SendString("UART: 9600 baud, 8N1\r\n");
    UART_SendString("Waiting for sensor startup...\r\n");
    Delay_ms(1000);

    while (1)
    {
        result = DHT_ReadFrame(&humidity, &temperature);
        if (result == DHT_RESULT_OK)
        {
            UART_SendString("T=");
            UART_SendUInt(temperature);
            UART_SendString(" C  RH=");
            UART_SendUInt(humidity);
            UART_SendString(" %\r\n");
        }
        else if (result == DHT_ERROR_IDLE_LOW)
        {
            UART_SendString("DHT11 error: DATA line LOW at idle\r\n");
        }
        else if (result == DHT_ERROR_NO_RESPONSE)
        {
            UART_SendString("DHT11 error: no response, P2.5 stayed HIGH\r\n");
        }
        else if (result == DHT_ERROR_RESPONSE_LOW)
        {
            UART_SendString("DHT11 error: response LOW pulse timeout\r\n");
        }
        else if (result == DHT_ERROR_RESPONSE_HIGH)
        {
            UART_SendString("DHT11 error: response HIGH pulse timeout\r\n");
        }
        else if (result == DHT_ERROR_DATA_RISE)
        {
            UART_SendString("DHT11 error: bit ");
            UART_SendUInt(g_error_bit);
            UART_SendString(" stayed LOW (no rising edge)\r\n");
        }
        else if (result == DHT_ERROR_DATA_FALL)
        {
            UART_SendString("DHT11 error: bit ");
            UART_SendUInt(g_error_bit);
            UART_SendString(" stayed HIGH (no falling edge)\r\n");
        }
        else if (result == DHT_ERROR_CHECKSUM)
        {
            UART_SendString("DHT11 checksum error\r\n");
        }
        else if (result == DHT_ERROR_START_DRIVE)
        {
            UART_SendString("DHT11 error: P2.5 did not go LOW on start\r\n");
        }

        /* Leave margin above the DHT11's minimum inter-sample interval. */
        Delay_ms(DHT_SAMPLE_INTERVAL_MS);
    }
}
