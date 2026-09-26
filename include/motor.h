#ifndef __MOTOR_H__
#define __MOTOR_H__

typedef enum
{
    MOTOR_STATE_STOPPED = 0,
    MOTOR_STATE_OPENING,
    MOTOR_STATE_CLOSING,
    MOTOR_STATE_OPEN_LIMIT,
    MOTOR_STATE_CLOSE_LIMIT,
    MOTOR_STATE_FAULT_TIMEOUT
} MotorState;

void Motor_Init(void);
void Motor_Task1ms(void);

void Motor_CommandOpen(void);
void Motor_CommandClose(void);
void Motor_CommandCloseContinuous(void);
void Motor_Stop(void);
void Motor_ClearFault(void);

MotorState Motor_GetState(void);
unsigned char Motor_OpenLimitActive(void);
unsigned char Motor_CloseLimitActive(void);
unsigned int Motor_GetRunTimeMs(void);

#endif
