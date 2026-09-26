#include <8051.h>
#include "config.h"
#include "pinmap.h"
#include "motor.h"

/*
 * 28BYJ-48 + ULN2003
 * P2.0 -> IN1
 * P2.1 -> IN2
 * P2.2 -> IN3
 * P2.3 -> IN4
 *
 * Half-step sequence for smoother movement.
 */

static const unsigned char STEP_SEQ[8] =
{
    0x01, 0x03, 0x02, 0x06,
    0x04, 0x0C, 0x08, 0x09
};

static MotorState g_state = MOTOR_STATE_STOPPED;
static unsigned char g_target = 0; /* 0 stop, 1 open, 2 close */
static unsigned char g_continuous_close = 0;
static unsigned char g_step_index = 0;
static unsigned char g_step_tick = 0;
static unsigned int g_run_ms = 0;

static unsigned char g_open_limit_count = 0;
static unsigned char g_close_limit_count = 0;
static unsigned char g_open_limit = 0;
static unsigned char g_close_limit = 0;

static void Motor_WritePattern(unsigned char pattern)
{
    /* Preserve P2.4..P2.7; upper bits serve LCD1602/control. */
    P2 = (P2 & 0xF0) | (pattern & 0x0F);
}

static void Limits_Update1ms(void)
{
    if (PIN_LIMIT_OPEN == 0)
    {
        if (g_open_limit_count < LIMIT_DEBOUNCE_MS)
        {
            ++g_open_limit_count;
        }
    }
    else
    {
        g_open_limit_count = 0;
    }

    if (PIN_LIMIT_CLOSE == 0)
    {
        if (g_close_limit_count < LIMIT_DEBOUNCE_MS)
        {
            ++g_close_limit_count;
        }
    }
    else
    {
        g_close_limit_count = 0;
    }

    g_open_limit = (g_open_limit_count >= LIMIT_DEBOUNCE_MS) ? 1 : 0;
    g_close_limit = (g_close_limit_count >= LIMIT_DEBOUNCE_MS) ? 1 : 0;
}

void Motor_Init(void)
{
    PIN_LIMIT_OPEN = 1;
    PIN_LIMIT_CLOSE = 1;

    g_state = MOTOR_STATE_STOPPED;
    g_target = 0;
    g_continuous_close = 0;
    g_step_index = 0;
    g_step_tick = 0;
    g_run_ms = 0;

    g_open_limit_count = 0;
    g_close_limit_count = 0;
    g_open_limit = 0;
    g_close_limit = 0;

    Motor_WritePattern(0x00);
}

void Motor_Stop(void)
{
    g_target = 0;
    g_continuous_close = 0;
    g_run_ms = 0;
    g_step_tick = 0;

    if (g_state != MOTOR_STATE_FAULT_TIMEOUT &&
        g_state != MOTOR_STATE_OPEN_LIMIT &&
        g_state != MOTOR_STATE_CLOSE_LIMIT)
    {
        g_state = MOTOR_STATE_STOPPED;
    }

    Motor_WritePattern(0x00);
}

void Motor_ClearFault(void)
{
    if (g_state == MOTOR_STATE_FAULT_TIMEOUT)
    {
        g_state = MOTOR_STATE_STOPPED;
        g_target = 0;
        g_continuous_close = 0;
        g_run_ms = 0;
        Motor_WritePattern(0x00);
    }
}

void Motor_CommandOpen(void)
{
    g_continuous_close = 0;
    if (g_state == MOTOR_STATE_FAULT_TIMEOUT)
    {
        return;
    }

    if (g_open_limit)
    {
        g_target = 0;
        g_state = MOTOR_STATE_OPEN_LIMIT;
        Motor_WritePattern(0x00);
        return;
    }

    if (g_target != 1)
    {
        g_target = 1;
        g_run_ms = 0;
        g_step_tick = 0;
        g_state = MOTOR_STATE_OPENING;
    }
}

void Motor_CommandClose(void)
{
    g_continuous_close = 0;
    if (g_state == MOTOR_STATE_FAULT_TIMEOUT)
    {
        return;
    }

    if (g_close_limit)
    {
        g_target = 0;
        g_state = MOTOR_STATE_CLOSE_LIMIT;
        Motor_WritePattern(0x00);
        return;
    }

    if (g_target != 2)
    {
        g_target = 2;
        g_run_ms = 0;
        g_step_tick = 0;
        g_state = MOTOR_STATE_CLOSING;
    }
}

/* Rain mode: keep closing until an explicit stop command (S3). */
void Motor_CommandCloseContinuous(void)
{
    g_continuous_close = 1;
    g_target = 2;
    g_run_ms = 0;
    g_step_tick = 0;
    g_state = MOTOR_STATE_CLOSING;
}

void Motor_Task1ms(void)
{
    Limits_Update1ms();

    if ((g_state == MOTOR_STATE_FAULT_TIMEOUT) && !g_continuous_close)
    {
        Motor_WritePattern(0x00);
        return;
    }

    if ((g_target == 1) && g_open_limit)
    {
        g_target = 0;
        g_state = MOTOR_STATE_OPEN_LIMIT;
        g_run_ms = 0;
        Motor_WritePattern(0x00);
        return;
    }

    if ((g_target == 2) && g_close_limit && !g_continuous_close)
    {
        g_target = 0;
        g_state = MOTOR_STATE_CLOSE_LIMIT;
        g_run_ms = 0;
        Motor_WritePattern(0x00);
        return;
    }

    if (g_target == 0)
    {
        if (g_open_limit)
        {
            g_state = MOTOR_STATE_OPEN_LIMIT;
        }
        else if (g_close_limit)
        {
            g_state = MOTOR_STATE_CLOSE_LIMIT;
        }
        else if ((g_state == MOTOR_STATE_OPENING) ||
                 (g_state == MOTOR_STATE_CLOSING))
        {
            g_state = MOTOR_STATE_STOPPED;
        }

        Motor_WritePattern(0x00);
        return;
    }

    ++g_run_ms;

    if ((g_run_ms >= MOTOR_MAX_RUN_MS) && !g_continuous_close)
    {
        g_target = 0;
        g_state = MOTOR_STATE_FAULT_TIMEOUT;
        Motor_WritePattern(0x00);
        return;
    }

    ++g_step_tick;
    if (g_step_tick < MOTOR_STEP_INTERVAL_MS)
    {
        return;
    }
    g_step_tick = 0;

    if (g_target == 1)
    {
        /* OPEN direction */
        g_state = MOTOR_STATE_OPENING;
        g_step_index = (g_step_index + 1) & 0x07;
    }
    else
    {
        /* CLOSE direction */
        g_state = MOTOR_STATE_CLOSING;
        g_step_index = (g_step_index + 7) & 0x07;
    }

    Motor_WritePattern(STEP_SEQ[g_step_index]);
}

MotorState Motor_GetState(void)
{
    return g_state;
}

unsigned char Motor_OpenLimitActive(void)
{
    return g_open_limit;
}

unsigned char Motor_CloseLimitActive(void)
{
    return g_close_limit;
}

unsigned int Motor_GetRunTimeMs(void)
{
    return g_run_ms;
}
