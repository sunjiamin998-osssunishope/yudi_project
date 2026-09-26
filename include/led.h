#ifndef __LED_H__
#define __LED_H__

void LED_Init(void);
void LED_Task100ms(
    unsigned char rain,
    unsigned char cloud,
    unsigned char motor_running,
    unsigned char fault);

#endif
