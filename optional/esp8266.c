#include "delay.h"
#include "uart.h"
#include "esp8266.h"

void ESP8266_SendAT(const char *cmd)
{
    UART_SendString(cmd);
    UART_SendString("\r\n");
}

void ESP8266_Reset(void)
{
    ESP8266_SendAT("AT+RST");
    Delay_ms(2000);
}

void ESP8266_SetStationMode(void)
{
    ESP8266_SendAT("AT+CWMODE=1");
    Delay_ms(500);
}

void ESP8266_JoinAP(const char *ssid, const char *password)
{
    UART_SendString("AT+CWJAP=\"");
    UART_SendString(ssid);
    UART_SendString("\",\"");
    UART_SendString(password);
    UART_SendString("\"\r\n");

    /* Joining can take several seconds. */
    Delay_ms(8000);
}
