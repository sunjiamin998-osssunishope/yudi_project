#include "pinmap.h"
#include "i2c.h"

/*
 * Software I2C for BH1750.
 * 8051 quasi-bidirectional pins are released by writing 1.
 * Bus speed is intentionally low for reliability on breadboard wiring.
 */

static void I2C_Delay(void)
{
    volatile unsigned char i;
    for (i = 0; i < 12; ++i)
    {
        /* short delay */
    }
}

void I2C_Init(void)
{
    PIN_BH1750_SDA = 1;
    PIN_BH1750_SCL = 1;
}

void I2C_Start(void)
{
    PIN_BH1750_SDA = 1;
    PIN_BH1750_SCL = 1;
    I2C_Delay();

    PIN_BH1750_SDA = 0;
    I2C_Delay();

    PIN_BH1750_SCL = 0;
    I2C_Delay();
}

void I2C_Stop(void)
{
    PIN_BH1750_SDA = 0;
    PIN_BH1750_SCL = 1;
    I2C_Delay();

    PIN_BH1750_SDA = 1;
    I2C_Delay();
}

unsigned char I2C_WriteByte(unsigned char dat)
{
    unsigned char i;
    unsigned char ack;

    for (i = 0; i < 8; ++i)
    {
        PIN_BH1750_SDA = (dat & 0x80) ? 1 : 0;
        I2C_Delay();

        PIN_BH1750_SCL = 1;
        I2C_Delay();
        PIN_BH1750_SCL = 0;

        dat <<= 1;
    }

    /* Release SDA, then sample ACK. */
    PIN_BH1750_SDA = 1;
    I2C_Delay();

    PIN_BH1750_SCL = 1;
    I2C_Delay();
    ack = (PIN_BH1750_SDA == 0) ? 1 : 0;
    PIN_BH1750_SCL = 0;

    return ack;
}

unsigned char I2C_ReadByte(unsigned char ack)
{
    unsigned char i;
    unsigned char dat = 0;

    PIN_BH1750_SDA = 1;

    for (i = 0; i < 8; ++i)
    {
        dat <<= 1;

        PIN_BH1750_SCL = 1;
        I2C_Delay();

        if (PIN_BH1750_SDA)
        {
            dat |= 0x01;
        }

        PIN_BH1750_SCL = 0;
        I2C_Delay();
    }

    /* ACK=1 means pull SDA low; ACK=0 sends NACK. */
    PIN_BH1750_SDA = ack ? 0 : 1;
    I2C_Delay();

    PIN_BH1750_SCL = 1;
    I2C_Delay();
    PIN_BH1750_SCL = 0;

    PIN_BH1750_SDA = 1;

    return dat;
}
