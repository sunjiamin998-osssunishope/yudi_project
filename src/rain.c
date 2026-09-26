#include "config.h"
#include "pinmap.h"
#include "rain.h"

static unsigned char g_wet = 0;
static unsigned char g_wet_count = 0;
static unsigned char g_dry_count = 0;

void Rain_Init(void)
{
    PIN_RAIN_DO = 1; /* release quasi-bidirectional pin for input */
    g_wet = 0;
    g_wet_count = 0;
    g_dry_count = 0;
}

unsigned char Rain_RawWet(void)
{
    return (PIN_RAIN_DO == 0) ? 1 : 0;
}

void Rain_Task1ms(void)
{
    if (Rain_RawWet())
    {
        g_dry_count = 0;
        if (g_wet_count < RAIN_CONFIRM_MS)
        {
            ++g_wet_count;
        }
        if (g_wet_count >= RAIN_CONFIRM_MS)
        {
            g_wet = 1;
        }
    }
    else
    {
        g_wet_count = 0;
        if (g_dry_count < RAIN_CONFIRM_MS)
        {
            ++g_dry_count;
        }
        if (g_dry_count >= RAIN_CONFIRM_MS)
        {
            g_wet = 0;
        }
    }
}

unsigned char Rain_IsWet(void)
{
    return g_wet;
}

unsigned char Rain_GetScore(void)
{
    return g_wet_count;
}
