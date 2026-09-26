#include "config.h"
#include "weather.h"

static unsigned int g_history[CLOUD_HISTORY_COUNT];
static unsigned char g_history_count = 0;
static unsigned char g_history_pos = 0;

static unsigned int g_lux = 0;
static unsigned char g_lux_valid = 0;
static unsigned int g_reference = 0;

static unsigned char g_cloud_risk = 0;
static unsigned char g_cloud_hold_s = 0;

static unsigned int Weather_FindRecentMax(void)
{
    unsigned char i;
    unsigned int max_v = 0;

    for (i = 0; i < g_history_count; ++i)
    {
        if (g_history[i] > max_v)
        {
            max_v = g_history[i];
        }
    }

    return max_v;
}

void Weather_Init(void)
{
    unsigned char i;

    for (i = 0; i < CLOUD_HISTORY_COUNT; ++i)
    {
        g_history[i] = 0;
    }

    g_history_count = 0;
    g_history_pos = 0;
    g_lux = 0;
    g_lux_valid = 0;
    g_reference = 0;
    g_cloud_risk = 0;
    g_cloud_hold_s = 0;
}

void Weather_UpdateLux(unsigned int lux, unsigned char valid)
{
    unsigned long current_100;
    unsigned long threshold_scaled;

    if (!valid)
    {
        g_lux_valid = 0;
        return;
    }

    g_lux_valid = 1;
    g_lux = lux;

    /*
     * Use history BEFORE adding current sample.
     * This catches a rapid fall from recent brighter conditions.
     */
    g_reference = Weather_FindRecentMax();

    if ((g_history_count >= 3) &&
        (g_reference >= CLOUD_MIN_REFERENCE_LUX))
    {
        current_100 = (unsigned long)lux * 100UL;
        threshold_scaled =
            (unsigned long)g_reference *
            (unsigned long)(100U - CLOUD_DROP_PERCENT);

        if (current_100 <= threshold_scaled)
        {
            g_cloud_risk = 1;
            g_cloud_hold_s = CLOUD_HOLD_SECONDS;
        }
    }

    g_history[g_history_pos] = lux;
    ++g_history_pos;

    if (g_history_pos >= CLOUD_HISTORY_COUNT)
    {
        g_history_pos = 0;
    }

    if (g_history_count < CLOUD_HISTORY_COUNT)
    {
        ++g_history_count;
    }
}

void Weather_Task1s(void)
{
    if (g_cloud_hold_s > 0)
    {
        --g_cloud_hold_s;
    }
    else if (g_cloud_risk)
    {
        /*
         * Clear only after hold time and some light recovery.
         * This prevents rapid open-close oscillation.
         */
        if (g_lux_valid && (g_lux >= CLOUD_RECOVER_LUX))
        {
            g_cloud_risk = 0;
        }
    }
}

unsigned char Weather_CloudRisk(void)
{
    return g_cloud_risk;
}

unsigned int Weather_GetLux(void)
{
    return g_lux;
}

unsigned char Weather_LuxValid(void)
{
    return g_lux_valid;
}

unsigned int Weather_GetRecentReferenceLux(void)
{
    return g_reference;
}
