# 编译与烧录

## 环境

- Windows 10/11
- SDCC，并将 `sdcc.exe` 所在目录加入 PATH
- VS Code（可选）
- STC-ISP 或 stcgal 烧录工具

检查 SDCC：

```powershell
sdcc --version
```

## 编译

在工程根目录运行：

```powershell
powershell -ExecutionPolicy Bypass -File .\tools\build.ps1
```

也可以在 VS Code 使用 `Ctrl+Shift+B`，选择 `Build STC89C52 Firmware`。成功时生成：

```text
build/smart_clothes.hex
```

默认参与编译的文件由 `Makefile` 和 `tools/build.ps1` 中的源文件列表指定。BH1750/I2C/weather 与 ESP8266 扩展不属于当前默认固件。

## 使用 STC-ISP 烧录

1. 连接开发板 USB 数据线。
2. 在 STC-ISP 选择 `STC89C52RC` 和开发板对应的 COM 口。
3. 载入 `build/smart_clothes.hex`。
4. 点击下载/编程，然后按提示给开发板重新上电。
5. 等待下载成功提示后再操作开发板。

## 时钟与串口

当前 `include/config.h` 默认晶振为 11.0592 MHz，串口为 9600 baud。如果开发板晶振不同，修改 `FOSC_HZ` 后重新编译。串口终端使用 8N1。

## 常见问题

- **找不到 `sdcc`**：确认 SDCC 已加入 PATH，重启 VS Code 后再次编译。
- **烧录器找不到单片机**：选择正确 COM 口，在烧录器开始等待后再断电重上电；确认使用的是 USB 数据线。
- **雨天一上电就动作**：雨滴 DO 在连续 10 ms 低电平后会被识别为有雨；检查传感器阈值和 DO 空闲电平。
- **LCD 有字但数码管也亮**：确认使用本项目编译的 HEX；LCD 写入后程序会清零 P0。
- **8×8 点阵乱亮**：断电后检查 J24 OE 跳帽是否接到 VCC。
