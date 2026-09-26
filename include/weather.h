#ifndef __WEATHER_H__
#define __WEATHER_H__

void Weather_Init(void);
void Weather_UpdateLux(unsigned int lux, unsigned char valid);
void Weather_Task1s(void);

unsigned char Weather_CloudRisk(void);
unsigned int Weather_GetLux(void);
unsigned char Weather_LuxValid(void);
unsigned int Weather_GetRecentReferenceLux(void);

#endif
