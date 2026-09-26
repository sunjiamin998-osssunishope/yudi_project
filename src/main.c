#include "config.h"
#include "delay.h"
#include "rain.h"
#include "key.h"
#include "motor.h"
#include "led.h"
#include "lcd1602.h"
#include "uart.h"

static void Debug_PrintStatus(void)
{
#if ENABLE_UART_DEBUG
    MotorState state = Motor_GetState();

    UART_SendString("RAIN=");
    UART_SendUInt(Rain_IsWet());
    UART_SendString(" MOTOR=");
    UART_SendUInt((unsigned int)state);
    UART_SendString("\r\n");
#endif
}

static unsigned char Display_GetState(unsigned char rain_stop_latched)
{
    MotorState state = Motor_GetState();

    if (Rain_IsWet())
    {
        if (rain_stop_latched)
        {
            if (state == MOTOR_STATE_OPENING)
            {
                return 10; /* manual override while rain auto mode is latched */
            }
            if (state == MOTOR_STATE_CLOSING)
            {
                return 11;
            }
            if (state == MOTOR_STATE_OPEN_LIMIT)
            {
                return 12;
            }
            if (state == MOTOR_STATE_CLOSE_LIMIT)
            {
                return 13;
            }
            if (state == MOTOR_STATE_FAULT_TIMEOUT)
            {
                return 3;
            }
            return 1; /* rain, S3 stopped and no manual command is active */
        }
        if (state == MOTOR_STATE_CLOSE_LIMIT)
        {
            return 2;
        }
        if (state == MOTOR_STATE_FAULT_TIMEOUT)
        {
            return 3;
        }
        return 4; /* rain, automatically closing */
    }

    if (state == MOTOR_STATE_OPENING)
    {
        return 5;
    }
    if (state == MOTOR_STATE_CLOSING)
    {
        return 6;
    }
    if (state == MOTOR_STATE_OPEN_LIMIT)
    {
        return 7;
    }
    if (state == MOTOR_STATE_CLOSE_LIMIT)
    {
        return 8;
    }
    if (state == MOTOR_STATE_FAULT_TIMEOUT)
    {
        return 9;
    }
    return 0; /* dry, idle/manual mode */
}

static void Display_Update(unsigned char *last_state,
                           unsigned char rain_stop_latched)
{
    unsigned char state = Display_GetState(rain_stop_latched);

    if (state == *last_state)
    {
        return;
    }
    *last_state = state;

    switch (state)
    {
    case 1:
        LCD1602_ShowText("Rainy!", "Stopped (S3)");
        break;
    case 2:
        LCD1602_ShowText("Rainy!", "Already closed");
        break;
    case 3:
        LCD1602_ShowText("Rainy!", "Motor fault");
        break;
    case 4:
        LCD1602_ShowText("Rainy!", "Closing!");
        break;
    case 5:
        LCD1602_ShowText("Sunny!", "Opening...");
        break;
    case 6:
        LCD1602_ShowText("Sunny!", "Closing...");
        break;
    case 7:
        LCD1602_ShowText("Sunny!", "Open limit");
        break;
    case 8:
        LCD1602_ShowText("Sunny!", "Close limit");
        break;
    case 9:
        LCD1602_ShowText("Sunny!", "Motor fault");
        break;
    case 10:
        LCD1602_ShowText("Rainy!", "Manual opening");
        break;
    case 11:
        LCD1602_ShowText("Rainy!", "Manual closing");
        break;
    case 12:
        LCD1602_ShowText("Rainy!", "Open limit");
        break;
    case 13:
        LCD1602_ShowText("Rainy!", "Close limit");
        break;
    default:
        LCD1602_ShowText("Sunny!", "S1 Fwd S2 Rev");
        break;
    }
}

void main(void)
{
    unsigned int tick10 = 0;
    unsigned int tick100 = 0;
    unsigned int tick1000 = 0;
    unsigned char rain_was_wet = 0;
    unsigned char rain_stop_latched = 0;
    unsigned char last_display_state = 0xFF;

    Delay_Init();
    UART_Init();
    Rain_Init();
    Key_Init();
    Motor_Init();
    LED_Init(); /* disabled: LCD owns P2.5..P2.7 */
    LCD1602_Init();
    LCD1602_ShowText("Smart Clothes", "Starting...");

    UART_SendString("\r\nSmart Clothes System START\r\n");
    for (;;)
    {
        unsigned char key;
        unsigned char rain_now_wet;

        Delay_ms(1);
        Rain_Task1ms();
        rain_now_wet = Rain_IsWet();

        /* Rain starts: automatically close unless the S3 stop latch is set. */
        if (!rain_was_wet && rain_now_wet)
        {
            if (!rain_stop_latched)
            {
                Motor_CommandCloseContinuous();
            }
        }

        /* Stable dry for 10ms releases the rain stop latch and stops motion. */
        if (rain_was_wet && !rain_now_wet)
        {
            rain_stop_latched = 0;
            Motor_Stop();
        }
        rain_was_wet = rain_now_wet;

        Motor_Task1ms();

        ++tick10;
        ++tick100;
        ++tick1000;

        if (tick10 >= 10U)
        {
            tick10 = 0;
            Key_Task10ms();
            key = Key_GetPressed();

            if (Rain_IsWet())
            {
                if (key == KEY_S3)
                {
                    rain_stop_latched = 1;
                    Motor_Stop();
                }
                else if (rain_stop_latched && key == KEY_S1)
                {
                    Motor_ClearFault();
                    Motor_CommandOpen();
                }
                else if (rain_stop_latched && key == KEY_S2)
                {
                    Motor_ClearFault();
                    Motor_CommandClose();
                }
                /* Before S3, rain auto-close has priority over manual S1/S2. */
            }
            else if (key == KEY_S1)
            {
                Motor_ClearFault();
                Motor_CommandOpen();
            }
            else if (key == KEY_S2)
            {
                Motor_ClearFault();
                Motor_CommandClose();
            }
            else if (key == KEY_S3)
            {
                Motor_Stop();
            }
        }

        Display_Update(&last_display_state, rain_stop_latched);

        if (tick100 >= 100U)
        {
            MotorState state;
            unsigned char running;
            unsigned char fault;

            tick100 = 0;
            state = Motor_GetState();
            running = ((state == MOTOR_STATE_OPENING) ||
                       (state == MOTOR_STATE_CLOSING)) ? 1 : 0;
            fault = (state == MOTOR_STATE_FAULT_TIMEOUT) ? 1 : 0;
            LED_Task100ms(Rain_IsWet(), 0, running, fault);
        }

        if (tick1000 >= 1000U)
        {
            tick1000 = 0;
            Debug_PrintStatus();
        }
    }
}
