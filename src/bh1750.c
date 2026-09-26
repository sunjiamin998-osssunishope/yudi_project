#include "config.h"
#include "delay.h"
#include "i2c.h"
#include "bh1750.h"

#define BH1750_CMD_POWER_ON       0x01
#define BH1750_CMD_RESET          0x07
#define BH1750_CMD_CONT_H_RES     0x10

#define BH1750_WRITE_ADDR ((unsigned char)(BH1750_ADDR_7BIT << 1))
#define BH1750_READ_ADDR  ((unsigned char)((BH1750_ADDR_7BIT << 1) | 0x01))

static unsigned char BH1750_SendCommand(unsigned char cmd)
{
    unsigned char ok;

    I2C_Start();

    ok = I2C_WriteByte(BH1750_WRITE_ADDR);
    if (!ok)
    {
        I2C_Stop();
        return 0;
    }

    ok = I2C_WriteByte(cmd);
    I2C_Stop();

    return ok;
}

unsigned char BH1750_Init(void)
{
    I2C_Init();
    Delay_ms(5);

    if (!BH1750_SendCommand(BH1750_CMD_POWER_ON))
    {
        return 0;
    }

    Delay_ms(2);

    if (!BH1750_SendCommand(BH1750_CMD_RESET))
    {
        return 0;
    }

    if (!BH1750_SendCommand(BH1750_CMD_CONT_H_RES))
    {
        return 0;
    }

    /* High-resolution mode typical conversion time is about 120 ms. */
    Delay_ms(180);

    return 1;
}

unsigned char BH1750_ReadLux(unsigned int *lux)
{
    unsigned char msb;
    unsigned char lsb;
    unsigned int raw;

    if (lux == 0)
    {
        return 0;
    }

    I2C_Start();

    if (!I2C_WriteByte(BH1750_READ_ADDR))
    {
        I2C_Stop();
        return 0;
    }

    msb = I2C_ReadByte(1);
    lsb = I2C_ReadByte(0);

    I2C_Stop();

    raw = ((unsigned int)msb << 8) | lsb;

    /*
     * BH1750 default MTreg: lux = raw / 1.2
     * integer equivalent: raw * 5 / 6
     */
    *lux = (unsigned int)(((unsigned long)raw * 5UL) / 6UL);

    return 1;
}
