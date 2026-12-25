#include "app/display_manager.hpp"

#include <Arduino.h>
#include <SPI.h>
#include <Arduino_GFX_Library.h>

#include "config/display_config.hpp"
#include "config/pins.hpp"

namespace fleet {
namespace {

enum class TftController : uint8_t {
    Unknown,
    ST7789,
    ILI9341
};

struct St7789Id {
    uint8_t manufacturer;
    uint8_t version;
    uint8_t driver;
};

struct Ili9341Id {
    uint8_t id2;
    uint8_t id3;
};

struct ProbeSnapshot {
    St7789Id st7789First{};
    St7789Id st7789Second{};
    Ili9341Id ili9341First{};
    Ili9341Id ili9341Second{};
    bool st7789FirstValid = false;
    bool st7789SecondValid = false;
    bool ili9341FirstValid = false;
    bool ili9341SecondValid = false;
};

ProbeSnapshot probeSnapshot;

bool readSt7789Id(SPIClass& spi, St7789Id& id) {
    uint8_t response[4] = {0x00, 0x00, 0x00, 0x00};

    digitalWrite(pins::TFT_CS, LOW);
    digitalWrite(pins::TFT_DC, LOW);
    spi.transfer(0x04); // RDDID
    digitalWrite(pins::TFT_DC, HIGH);
    response[0] = spi.transfer(0x00); // dummy byte
    response[1] = spi.transfer(0x00);
    response[2] = spi.transfer(0x00);
    response[3] = spi.transfer(0x00);
    digitalWrite(pins::TFT_CS, HIGH);

    id = {response[1], response[2], response[3]};
    Serial.printf("[TFT][PROBE] ST7789 RDDID 04h: %02X %02X %02X (dummy %02X)\n",
                  id.manufacturer, id.version, id.driver, response[0]);

    // Common ST7789/ST7789V2 IDs. Some module variants use 0x81 instead of 0x85.
    const bool knownManufacturer = (id.manufacturer == 0x85 || id.manufacturer == 0x81);
    const bool knownDriver = (id.driver == 0x52 || id.driver == 0xB3);
    return knownManufacturer && knownDriver;
}

uint8_t readIli9341IndexedId(SPIClass& spi, uint8_t index) {
    // ILI9341 uses the 0xD9 index register to expose bytes from the 0xD3 ID register.
    digitalWrite(pins::TFT_CS, LOW);
    digitalWrite(pins::TFT_DC, LOW);
    spi.transfer(0xD9);
    digitalWrite(pins::TFT_DC, HIGH);
    spi.transfer(static_cast<uint8_t>(0x10 + index));
    digitalWrite(pins::TFT_DC, LOW);
    spi.transfer(0xD3);
    digitalWrite(pins::TFT_DC, HIGH);
    spi.transfer(0x00); // dummy
    const uint8_t value = spi.transfer(0x00);
    digitalWrite(pins::TFT_CS, HIGH);
    return value;
}

bool readIli9341Id(SPIClass& spi, Ili9341Id& id) {
    id.id2 = readIli9341IndexedId(spi, 2);
    id.id3 = readIli9341IndexedId(spi, 3);
    Serial.printf("[TFT][PROBE] ILI9341 D3h indexed ID: %02X %02X\n", id.id2, id.id3);
    return id.id2 == 0x93 && id.id3 == 0x41;
}

TftController detectController() {
    SPIClass probeSpi(FSPI);

    pinMode(pins::TFT_CS, OUTPUT);
    pinMode(pins::TFT_DC, OUTPUT);
    pinMode(pins::TFT_RST, OUTPUT);
    digitalWrite(pins::TFT_CS, HIGH);
    digitalWrite(pins::TFT_DC, HIGH);

    // Hardware reset before register probing.
    digitalWrite(pins::TFT_RST, HIGH);
    delay(5);
    digitalWrite(pins::TFT_RST, LOW);
    delay(20);
    digitalWrite(pins::TFT_RST, HIGH);
    delay(120);

    probeSpi.begin(pins::TFT_SCK, pins::TFT_MISO, pins::TFT_MOSI, pins::TFT_CS);
    probeSpi.beginTransaction(SPISettings(display::PROBE_SPI_FREQUENCY_HZ, MSBFIRST, SPI_MODE0));

    probeSnapshot = {};
    TftController detected = TftController::Unknown;

    // Repeat the positive signature check to reject unstable/noisy readback.
    const bool stFirst = readSt7789Id(probeSpi, probeSnapshot.st7789First);
    const bool stSecond = readSt7789Id(probeSpi, probeSnapshot.st7789Second);
    probeSnapshot.st7789FirstValid = stFirst;
    probeSnapshot.st7789SecondValid = stSecond;
    if (stFirst && stSecond &&
        probeSnapshot.st7789First.manufacturer == probeSnapshot.st7789Second.manufacturer &&
        probeSnapshot.st7789First.version == probeSnapshot.st7789Second.version &&
        probeSnapshot.st7789First.driver == probeSnapshot.st7789Second.driver) {
        detected = TftController::ST7789;
    } else {
        const bool iliFirst = readIli9341Id(probeSpi, probeSnapshot.ili9341First);
        const bool iliSecond = readIli9341Id(probeSpi, probeSnapshot.ili9341Second);
        probeSnapshot.ili9341FirstValid = iliFirst;
        probeSnapshot.ili9341SecondValid = iliSecond;
        if (iliFirst && iliSecond &&
            probeSnapshot.ili9341First.id2 == probeSnapshot.ili9341Second.id2 &&
            probeSnapshot.ili9341First.id3 == probeSnapshot.ili9341Second.id3) {
            detected = TftController::ILI9341;
        }
    }

    probeSpi.endTransaction();
    probeSpi.end();

    if (detected == TftController::ST7789) {
        Serial.println("[TFT][DETECT] Controller identified: ST7789");
    } else if (detected == TftController::ILI9341) {
        Serial.println("[TFT][DETECT] Controller identified: ILI9341");
    } else {
        Serial.println("[TFT][DETECT] UNKNOWN — no trusted controller ID; refusing to guess");
    }

    return detected;
}

Arduino_GFX* createDisplay(TftController controller) {
    auto* bus = new Arduino_ESP32SPI(
        pins::TFT_DC,
        pins::TFT_CS,
        pins::TFT_SCK,
        pins::TFT_MOSI,
        pins::TFT_MISO);

    if (controller == TftController::ST7789) {
        return new Arduino_ST7789(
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
    }

    if (controller == TftController::ILI9341) {
        return new Arduino_ILI9341(
            bus,
            pins::TFT_RST,
            display::ROTATION,
            false);
    }

    delete bus;
    return nullptr;
}

constexpr uint16_t COLOR_BLACK = 0x0000;
constexpr uint16_t COLOR_WHITE = 0xFFFF;
constexpr uint16_t COLOR_RED = 0xF800;
constexpr uint16_t COLOR_GREEN = 0x07E0;
constexpr uint16_t COLOR_BLUE = 0x001F;
constexpr uint16_t COLOR_YELLOW = 0xFFE0;
constexpr uint16_t COLOR_CYAN = 0x07FF;

} // namespace

bool DisplayManager::begin() {
    // GPIO37 is directly connected to the module LED pin per operator confirmation.
    // Enable it before probing so an UNKNOWN ID does not leave the panel dark.
    pinMode(pins::TFT_BACKLIGHT, OUTPUT);
    digitalWrite(pins::TFT_BACKLIGHT, HIGH);
    backlightEnabled_ = true;
    Serial.printf("[TFT] Backlight direct GPIO%u: ON before controller probe\n",
                  pins::TFT_BACKLIGHT);

    Serial.println("[TFT] Runtime controller detection started");
    Serial.printf("[TFT] Probe SPI=%lu Hz, CS=%u RST=%u DC=%u MOSI=%u SCK=%u MISO=%u\n",
                  static_cast<unsigned long>(display::PROBE_SPI_FREQUENCY_HZ),
                  pins::TFT_CS, pins::TFT_RST, pins::TFT_DC,
                  pins::TFT_MOSI, pins::TFT_SCK, pins::TFT_MISO);

    const TftController controller = detectController();
    if (controller == TftController::Unknown) {
        controllerName_ = "UNKNOWN";
        initialized_ = false;
        Serial.println("[TFT] Driver init skipped: controller UNKNOWN; backlight remains ON");
        return false;
    }

    controllerName_ = (controller == TftController::ST7789) ? "ST7789" : "ILI9341";
    gfx_ = createDisplay(controller);
    if (gfx_ == nullptr) {
        initialized_ = false;
        Serial.println("[TFT] ERROR: display driver allocation failed; backlight remains ON");
        return false;
    }

    Serial.printf("[TFT] Driver init starting: %s at %lu Hz; backlight remains ON\n",
                  controllerName_,
                  static_cast<unsigned long>(display::SPI_FREQUENCY_HZ));
    initialized_ = gfx_->begin(display::SPI_FREQUENCY_HZ);
    Serial.printf("[TFT] Driver init result: %s\n", initialized_ ? "SUCCESS" : "FAILED");
    Serial.printf("[TFT] Backlight GPIO%u: %s\n",
                  pins::TFT_BACKLIGHT, backlightEnabled_ ? "ON" : "OFF");
    return initialized_;
}

const char* DisplayManager::controllerName() const {
    return controllerName_;
}

bool DisplayManager::initialized() const {
    return initialized_;
}

bool DisplayManager::backlightEnabled() const {
    return backlightEnabled_;
}

void DisplayManager::printDiagnosticReport() const {
    Serial.println("[TFT][BOOT-REPORT] ---- cached controller probe ----");
    Serial.printf("[TFT][PROBE][ST7789] pass1=%s id=%02X %02X %02X; pass2=%s id=%02X %02X %02X\\n",
                  probeSnapshot.st7789FirstValid ? "MATCH" : "NO_MATCH",
                  probeSnapshot.st7789First.manufacturer,
                  probeSnapshot.st7789First.version,
                  probeSnapshot.st7789First.driver,
                  probeSnapshot.st7789SecondValid ? "MATCH" : "NO_MATCH",
                  probeSnapshot.st7789Second.manufacturer,
                  probeSnapshot.st7789Second.version,
                  probeSnapshot.st7789Second.driver);
    Serial.printf("[TFT][PROBE][ILI9341] pass1=%s id2=%02X id3=%02X; pass2=%s id2=%02X id3=%02X\\n",
                  probeSnapshot.ili9341FirstValid ? "MATCH" : "NO_MATCH",
                  probeSnapshot.ili9341First.id2,
                  probeSnapshot.ili9341First.id3,
                  probeSnapshot.ili9341SecondValid ? "MATCH" : "NO_MATCH",
                  probeSnapshot.ili9341Second.id2,
                  probeSnapshot.ili9341Second.id3);
    Serial.printf("[TFT][RESULT] controller=%s init=%s backlight=%s\\n",
                  controllerName(),
                  initialized() ? "OK" : "NOT_OK",
                  backlightEnabled() ? "ON" : "OFF");
}

void DisplayManager::renderDiagnosticPattern() {
    if (gfx_ == nullptr) return;

    gfx_->fillScreen(COLOR_BLACK);
    drawColorBars();
    drawCoordinateFrame();

    gfx_->setTextSize(2);
    gfx_->setTextColor(COLOR_WHITE, COLOR_BLACK);
    gfx_->setCursor(8, 8);
    gfx_->print("FLEET DEVICE");

    gfx_->setTextSize(1);
    gfx_->setCursor(8, 34);
    gfx_->print("STAGE 1 / ");
    gfx_->print(controllerName_);

    gfx_->setCursor(8, display::HEIGHT - 18);
    gfx_->print("240 x 320 SPI | RELAY OFF");
}

void DisplayManager::drawColorBars() {
    if (gfx_ == nullptr) return;

    constexpr int16_t top = 64;
    constexpr int16_t barHeight = 34;
    constexpr int16_t gap = 5;
    constexpr int16_t margin = 8;
    constexpr int16_t barWidth = display::WIDTH - (2 * margin);

    const uint16_t colors[] = {
        COLOR_RED, COLOR_GREEN, COLOR_BLUE, COLOR_WHITE, COLOR_YELLOW, COLOR_CYAN
    };

    for (uint8_t i = 0; i < sizeof(colors) / sizeof(colors[0]); ++i) {
        gfx_->fillRect(margin, top + i * (barHeight + gap), barWidth, barHeight, colors[i]);
    }
}

void DisplayManager::drawCoordinateFrame() {
    if (gfx_ == nullptr) return;

    gfx_->drawRect(0, 0, display::WIDTH, display::HEIGHT, COLOR_WHITE);
    gfx_->drawFastHLine(0, display::HEIGHT / 2, display::WIDTH, COLOR_WHITE);
    gfx_->drawFastVLine(display::WIDTH / 2, 0, display::HEIGHT, COLOR_WHITE);

    gfx_->fillRect(0, 0, 8, 8, COLOR_RED);
    gfx_->fillRect(display::WIDTH - 8, 0, 8, 8, COLOR_GREEN);
    gfx_->fillRect(0, display::HEIGHT - 8, 8, 8, COLOR_BLUE);
    gfx_->fillRect(display::WIDTH - 8, display::HEIGHT - 8, 8, 8, COLOR_WHITE);
}

} // namespace fleet
