#ifndef __ESP8266_H__
#define __ESP8266_H__

/*
 * Optional ESP8266-01 helper.
 * NOT compiled by default.
 *
 * IMPORTANT HARDWARE:
 * - ESP8266 is 3.3V only.
 * - Use a stable 3.3V regulator capable of high peak current.
 * - Do NOT power ESP-01 directly from a weak MCU 3.3V pin.
 * - STC89C52 TX is 5V; level-shift before ESP RX.
 * - ESP TX 3.3V is normally readable by the 8051 RX input.
 *
 * This module shares the single UART with debug output.
 */

void ESP8266_SendAT(const char *cmd);
void ESP8266_Reset(void);
void ESP8266_SetStationMode(void);
void ESP8266_JoinAP(const char *ssid, const char *password);

#endif
