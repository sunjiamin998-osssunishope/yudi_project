#ifndef __CONFIG_H__
#define __CONFIG_H__

/*
 * Smart Clothes Drying System - Competition Final
 * Target: STC89C52RC / 8051
 * Toolchain: SDCC (VS Code)
 *
 * IMPORTANT:
 * Puzhong A2 boards commonly use 11.0592 MHz.
 * If your crystal is different, change FOSC_HZ.
 */

#define FOSC_HZ                 11059200UL
#define UART_BAUD               9600UL

/* Feature switches */
#define ENABLE_UART_DEBUG       1
#define ENABLE_LED_STATUS       0 /* P2.5..P2.7 are used by LCD1602. */

/* Legacy weather-module parameters; not used by the default firmware build. */
#define SENSOR_PERIOD_MS        20U
#define LIGHT_PERIOD_MS         1000U

/* Motor */
#define MOTOR_STEP_INTERVAL_MS  3U
#define MOTOR_MAX_RUN_MS        30000U
#define LIMIT_DEBOUNCE_MS       5U

/* Rain DO must remain continuously active/inactive for this duration. */
#define RAIN_CONFIRM_MS         10U

/* Optional BH1750/weather module parameters; excluded from the default build. */
#define CLOUD_HISTORY_COUNT     8U
#define CLOUD_DROP_PERCENT      45U
#define CLOUD_MIN_REFERENCE_LUX 300U
#define CLOUD_HOLD_SECONDS      45U
#define CLOUD_RECOVER_LUX       250U

/* Optional weather-module parameter; excluded from the default build. */
#define MANUAL_OVERRIDE_MS      10000U

/* Optional BH1750 module address; excluded from the default build. */
#define BH1750_ADDR_7BIT        0x23U

#endif
