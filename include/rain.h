#ifndef __RAIN_H__
#define __RAIN_H__

void Rain_Init(void);
void Rain_Task1ms(void);
unsigned char Rain_IsWet(void);
unsigned char Rain_RawWet(void);
unsigned char Rain_GetScore(void);

#endif
