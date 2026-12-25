#pragma once

#include <Arduino.h>

namespace fleet::pins {

// Main Board Rev 1.2D — schematic/netlist-derived mapping.
// See docs/HARDWARE_PIN_MAPPING.md. Not yet bench-verified.

// Vehicle-state sensing: active LOW optocoupler outputs.
inline constexpr uint8_t IGNITION_SENSE = 1;
inline constexpr uint8_t BYPASS_SENSE = 41;

// Starter relay driver command.
// LOW is the safe/inactive state. Do not activate during diagnostics.
inline constexpr uint8_t RELAY_CTRL = 21;

// Keypad: active LOW, each key shorts its input to logic GND.
inline constexpr uint8_t KEY_UP = 38;
inline constexpr uint8_t KEY_DOWN = 39;
inline constexpr uint8_t KEY_OK = 40;
inline constexpr uint8_t KEY_BACK = 47;

// Peripheral pins are recorded here for allocation consistency.
// They are not initialized by the diagnostic firmware.
inline constexpr uint8_t BUZZER = 9;
inline constexpr uint8_t FINGERPRINT_RX = 11; // ESP32 RX <- R503 TX
inline constexpr uint8_t FINGERPRINT_TX = 12; // ESP32 TX -> R503 RX
inline constexpr uint8_t FINGERPRINT_WAKE = 44;
inline constexpr uint8_t RTC_SDA = 2;
inline constexpr uint8_t RTC_SCL = 13;
inline constexpr uint8_t TFT_CS = 14;
inline constexpr uint8_t TFT_RST = 15;
inline constexpr uint8_t TFT_DC = 16;
inline constexpr uint8_t TFT_MOSI = 35;
inline constexpr uint8_t TFT_SCK = 36;
inline constexpr uint8_t TFT_BACKLIGHT = 37;
inline constexpr uint8_t TFT_MISO = 43;

// GPIO19/20 are reserved for native USB. Do not allocate them here.

} // namespace fleet::pins
