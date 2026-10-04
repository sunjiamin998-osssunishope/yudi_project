# DHT11 test

Standalone test firmware for a three-pin DHT11 module connected to P2.5.
It prints integer temperature and relative humidity readings over the board's
UART at 9600 baud, 8N1. Readings are attempted every 5 seconds.

| DHT11 module | STC89C52 A2 board |
|---|---|
| VCC | 5 V |
| DATA | P2.5 / P25 |
| GND | GND |

Build from the project root:

```powershell
powershell -ExecutionPolicy Bypass -File .\tools\build_dht11.ps1
```

Load `build\dht11\dht11_test.hex` in STC-ISP and program the STC89C52RC.
Open a serial terminal on the board's COM port at 9600 baud, 8 data bits,
no parity, and 1 stop bit. The program reports temperature and humidity, or
prints the protocol stage that timed out, or a checksum error if it cannot
read a valid frame.

This is a standalone test image. P2.5 is used by the main firmware as LCD1602
RW, so do not use this image to operate the clothes-rack firmware. The code
assumes the project's 11.0592 MHz classic 12T timing configuration. A module
with three pins normally includes the DATA pull-up; if yours does not, add a
4.7 kOhm to 5.1 kOhm pull-up from DATA to 5 V.
