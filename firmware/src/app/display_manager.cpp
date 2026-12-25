#include "app/display_manager.hpp"

#include <Arduino.h>
#include <Arduino_GFX_Library.h>

#include "config/display_config.hpp"
#include "config/pins.hpp"

namespace fleet {
namespace {

Arduino_DataBus* createDisplayBus() {
    return new Arduino_ESP32SPI(
        pins::TFT_DC,
        pins::TFT_CS,
        pins::TFT_SCK,
        pins::TFT_MOSI,
        pins::TFT_MISO);
}

Arduino_DataBus* bus = createDisplayBus();

#if defined(FLEET_TFT_CONTROLLER_ST7789)
Arduino_GFX* gfx = new Arduino_ST7789(
    bus,
    pins::TFT_RST,
    display::ROTATION,
    display::ST7789_IPS,
    display::WIDTH,
    display::HEIGHT,
    display::X_OFFSET_1,
    display::Y_OFFSET_1,
    display::X_OFFSET_2,
    display::Y_OFFSET_2);
#else
Arduino_GFX* gfx = new Arduino_ILI9341(
    bus,
    pins::TFT_RST,
    display::ROTATION,
    false);
#endif

constexpr uint16_t COLOR_BLACK = 0x0000;
constexpr uint16_t COLOR_WHITE = 0xFFFF;
constexpr uint16_t COLOR_RED = 0xF800;
constexpr uint16_t COLOR_GREEN = 0x07E0;
constexpr uint16_t COLOR_BLUE = 0x001F;
constexpr uint16_t COLOR_YELLOW = 0xFFE0;
constexpr uint16_t COLOR_CYAN = 0x07FF;

} // namespace

bool DisplayManager::begin() {
    Serial.printf("[TFT] Controller=%s\n", display::CONTROLLER_NAME);
    Serial.printf("[TFT] Geometry=%dx%d, SPI=%lu Hz\n",
                  display::WIDTH, display::HEIGHT,
                  static_cast<unsigned long>(display::SPI_FREQUENCY_HZ));
    Serial.printf("[TFT] CS=%u RST=%u DC=%u MOSI=%u SCK=%u MISO=%u\n",
                  pins::TFT_CS, pins::TFT_RST, pins::TFT_DC,
                  pins::TFT_MOSI, pins::TFT_SCK, pins::TFT_MISO);
    // The carrier routes TFT_BL directly to the module's LED pin.
    // Keep it OFF during initialization; enable only after TFT init succeeds.
    digitalWrite(pins::TFT_BACKLIGHT, LOW);
    pinMode(pins::TFT_BACKLIGHT, OUTPUT);
    Serial.printf("[TFT] Backlight direct GPIO%u: OFF during init\\n", pins::TFT_BACKLIGHT);

    const bool initialized = gfx->begin(display::SPI_FREQUENCY_HZ);
    if (initialized) {
        digitalWrite(pins::TFT_BACKLIGHT, HIGH);
        Serial.printf("[TFT] Backlight GPIO%u: ON\\n", pins::TFT_BACKLIGHT);
    } else {
        digitalWrite(pins::TFT_BACKLIGHT, LOW);
        Serial.println("[TFT] Backlight remains OFF because display init failed");
    }
    return initialized;
}

void DisplayManager::renderDiagnosticPattern() {
    gfx->fillScreen(COLOR_BLACK);
    drawColorBars();
    drawCoordinateFrame();

    gfx->setTextSize(2);
    gfx->setTextColor(COLOR_WHITE, COLOR_BLACK);
    gfx->setCursor(8, 8);
    gfx->print("FLEET DEVICE");

    gfx->setTextSize(1);
    gfx->setCursor(8, 34);
    gfx->print("STAGE 1 / ");
    gfx->print(display::CONTROLLER_NAME);

    gfx->setCursor(8, display::HEIGHT - 18);
    gfx->print("240 x 320 SPI | RELAY OFF");
}

void DisplayManager::drawColorBars() {
    constexpr int16_t top = 64;
    constexpr int16_t barHeight = 34;
    constexpr int16_t gap = 5;
    constexpr int16_t margin = 8;
    constexpr int16_t barWidth = display::WIDTH - (2 * margin);

    const uint16_t colors[] = {
        COLOR_RED, COLOR_GREEN, COLOR_BLUE, COLOR_WHITE, COLOR_YELLOW, COLOR_CYAN
    };

    for (uint8_t i = 0; i < sizeof(colors) / sizeof(colors[0]); ++i) {
        gfx->fillRect(margin, top + i * (barHeight + gap), barWidth, barHeight, colors[i]);
    }
}

void DisplayManager::drawCoordinateFrame() {
    gfx->drawRect(0, 0, display::WIDTH, display::HEIGHT, COLOR_WHITE);
    gfx->drawFastHLine(0, display::HEIGHT / 2, display::WIDTH, COLOR_WHITE);
    gfx->drawFastVLine(display::WIDTH / 2, 0, display::HEIGHT, COLOR_WHITE);

    gfx->fillRect(0, 0, 8, 8, COLOR_RED);
    gfx->fillRect(display::WIDTH - 8, 0, 8, 8, COLOR_GREEN);
    gfx->fillRect(0, display::HEIGHT - 8, 8, 8, COLOR_BLUE);
    gfx->fillRect(display::WIDTH - 8, display::HEIGHT - 8, 8, 8, COLOR_WHITE);
}

} // namespace fleet
