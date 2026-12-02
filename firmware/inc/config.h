#ifndef CONFIG_H
#define CONFIG_H
#include "core_registers.h" // for semver_t

#define LED_PIN (24)
#define HARP_CORE_LED_PIN (25)

// #define DEBUG /////////
// #define BME680_DEBUG

#define BME688_CS_PIN (20)
#define BME688_POCI_PIN (16)
#define BME688_PICO_PIN (19)
#define BME688_SCK_PIN (18)

#define HARP_SYNC_UART_ID (uart1)
#define HARP_SYNC_RX_PIN (5)

inline constexpr semver_t HW_VERSION = {1, 0, 0};
inline constexpr semver_t FW_VERSION = {0, 4, 0};

#define HARP_DEVICE_NAME "EnvironmentSensor"

#define ENV_SENSOR_DEVICE_ID (0x057D) // 1405

#endif // CONFIG_H
