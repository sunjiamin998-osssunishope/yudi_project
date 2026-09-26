#ifndef __UART_H__
#define __UART_H__

void UART_Init(void);
void UART_SendChar(char c);
void UART_SendString(const char *s);
void UART_SendUInt(unsigned int value);
unsigned char UART_CharAvailable(void);
char UART_ReadChar(void);

#endif
