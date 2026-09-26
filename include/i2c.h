#ifndef __I2C_H__
#define __I2C_H__

void I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
unsigned char I2C_WriteByte(unsigned char dat);
unsigned char I2C_ReadByte(unsigned char ack);

#endif
