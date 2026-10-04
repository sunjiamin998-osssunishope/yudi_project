# Photoresistor module test

This standalone firmware reads the module's digital comparator output on P3.4. It prints the raw level every 500 ms over the board's serial connection at 9600 baud, 8N1. The onboard P2.0 LED lights while DO is low.

Wire the module with the board powered off:

| Module | STC89C52 A2 board |
|---|---|
| VCC | +5 V |
| GND | GND |
| DO | P3.4 |
| AO | Leave disconnected |

Build from the project root:

```powershell
powershell -ExecutionPolicy Bypass -File .\tools\build_light_sensor.ps1
```

Load `build\light_sensor\light_sensor.hex` in STC-ISP and program the STC89C52RC. Open a serial terminal on the board's COM port with 9600 baud, 8 data bits, no parity, and 1 stop bit to watch `DO=0` / `DO=1` as you change the light or turn the module's trimmer. The firmware reports the raw level because comparator polarity varies between modules.

This is a standalone test image. P3.4 is also used by the main firmware as the close-limit input, so do not use this image to operate the clothes-rack motor. It also uses the board's P2.0 LED as an indicator.
