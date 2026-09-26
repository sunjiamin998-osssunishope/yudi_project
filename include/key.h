#ifndef __KEY_H__
#define __KEY_H__

#define KEY_NONE 0U
#define KEY_S1   1U
#define KEY_S2   2U
#define KEY_S3   3U

void Key_Init(void);
void Key_Task10ms(void);
unsigned char Key_GetPressed(void);

#endif
