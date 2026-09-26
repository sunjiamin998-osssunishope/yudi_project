#ifndef __BH1750_H__
#define __BH1750_H__

unsigned char BH1750_Init(void);
unsigned char BH1750_ReadLux(unsigned int *lux);

#endif
