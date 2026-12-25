#pragma once

#include <Arduino.h>

namespace fleet::display {

// Shared physical panel configuration for the two supported 240x320 modules.
inline constexpr int16_t WIDTH = 240;
inline constexpr int16_t HEIGHT = 320;
inline constexpr uint32_t SPI_FREQUENCY_HZ = 20000000;
inline constexpr uint32_t PROBE_SPI_FREQUENCY_HZ = 1000000;
inline constexpr uint8_t ROTATION = 0;

// ST7789 panel-specific defaults remain provisional for this module revision.
inline constexpr bool ST7789_IPS = false;
inline constexpr uint8_t X_OFFSET_1 = 0;
inline constexpr uint8_t Y_OFFSET_1 = 0;
inline constexpr uint8_t X_OFFSET_2 = 0;
inline constexpr uint8_t Y_OFFSET_2 = 0;

} // namespace fleet::display
