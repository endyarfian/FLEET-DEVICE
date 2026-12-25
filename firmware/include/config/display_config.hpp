#pragma once

#include <Arduino.h>

#include "config/pins.hpp"

#if defined(FLEET_TFT_CONTROLLER_ST7789) && defined(FLEET_TFT_CONTROLLER_ILI9341)
#error "Select exactly one TFT controller profile"
#elif !defined(FLEET_TFT_CONTROLLER_ST7789) && !defined(FLEET_TFT_CONTROLLER_ILI9341)
#error "No TFT controller selected. Define ST7789 or ILI9341 profile."
#endif

namespace fleet::display {

inline constexpr int16_t WIDTH = 240;
inline constexpr int16_t HEIGHT = 320;
inline constexpr uint32_t SPI_FREQUENCY_HZ = 20000000;
inline constexpr uint8_t ROTATION = 0;

// Panel-specific values are explicit profile settings. Confirm them against
// the physical module; offsets/inversion/color order may vary by vendor.
#if defined(FLEET_TFT_CONTROLLER_ST7789)
inline constexpr char CONTROLLER_NAME[] = "ST7789";
inline constexpr bool ST7789_IPS = true;
inline constexpr uint8_t X_OFFSET_1 = 0;
inline constexpr uint8_t Y_OFFSET_1 = 0;
inline constexpr uint8_t X_OFFSET_2 = 0;
inline constexpr uint8_t Y_OFFSET_2 = 0;
#else
inline constexpr char CONTROLLER_NAME[] = "ILI9341";
#endif

} // namespace fleet::display
