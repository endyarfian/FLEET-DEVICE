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

struct RawProbeSnapshot {
    static constexpr uint8_t BYTES_PER_READ = 12;
    uint8_t idleMiso = 0xFF;
    uint8_t st7789Rddid[BYTES_PER_READ]{};
    uint8_t st7789Status[BYTES_PER_READ]{};
    uint8_t st7789PowerMode[BYTES_PER_READ]{};
    uint8_t st7789Id1 = 0xFF;
    uint8_t st7789Id2 = 0xFF;
    uint8_t st7789Id3 = 0xFF;
    uint8_t ili9341DirectD3[BYTES_PER_READ]{};
    uint8_t ili9341D3Indexed[4]{};
};

RawProbeSnapshot rawProbe;

void readRegister(SPIClass& spi, uint8_t command, uint8_t* bytes) {
    digitalWrite(pins::TFT_CS, HIGH);
    delayMicroseconds(2);
    digitalWrite(pins::TFT_CS, LOW);
    digitalWrite(pins::TFT_DC, LOW);
    spi.transfer(command);
    digitalWrite(pins::TFT_DC, HIGH);
    delayMicroseconds(2);
    for (uint8_t i = 0; i < RawProbeSnapshot::BYTES_PER_READ; ++i) {
        bytes[i] = spi.transfer(0x00);
    }
    digitalWrite(pins::TFT_CS, HIGH);
}

void readIli9341DirectD3(SPIClass& spi, uint8_t* bytes) {
    readRegister(spi, 0xD3, bytes);
}

uint8_t readSingleByte(SPIClass& spi, uint8_t command) {
    digitalWrite(pins::TFT_CS, HIGH);
    delayMicroseconds(2);
    digitalWrite(pins::TFT_CS, LOW);
    digitalWrite(pins::TFT_DC, LOW);
    spi.transfer(command);
    digitalWrite(pins::TFT_DC, HIGH);
    delayMicroseconds(2);
    const uint8_t value = spi.transfer(0x00);
    digitalWrite(pins::TFT_CS, HIGH);
    return value;
}

uint8_t readIndexedByte(SPIClass& spi, uint8_t reg, uint8_t index) {
    // D9 index parameter is 0x10 + index; the selected register byte is read
    // in a separate CS transaction, matching indexed-read controller protocol.
    digitalWrite(pins::TFT_CS, HIGH);
    delayMicroseconds(2);
    digitalWrite(pins::TFT_CS, LOW);
    digitalWrite(pins::TFT_DC, LOW);
    spi.transfer(0xD9);
    digitalWrite(pins::TFT_DC, HIGH);
    spi.transfer(static_cast<uint8_t>(0x10 + index));
    digitalWrite(pins::TFT_CS, HIGH);

    delayMicroseconds(2);
    digitalWrite(pins::TFT_CS, LOW);
    digitalWrite(pins::TFT_DC, LOW);
    spi.transfer(reg);
    digitalWrite(pins::TFT_DC, HIGH);
    delayMicroseconds(2);
    const uint8_t value = spi.transfer(0x00);
    digitalWrite(pins::TFT_CS, HIGH);
    return value;
}

void runRawDiagnostics() {
    pinMode(pins::TFT_CS, OUTPUT);
    pinMode(pins::TFT_DC, OUTPUT);
    pinMode(pins::TFT_RST, OUTPUT);
    pinMode(pins::TFT_MISO, INPUT);
    digitalWrite(pins::TFT_CS, HIGH);
    digitalWrite(pins::TFT_DC, HIGH);
    rawProbe.idleMiso = static_cast<uint8_t>(digitalRead(pins::TFT_MISO));

    digitalWrite(pins::TFT_RST, HIGH);
    delay(5);
    digitalWrite(pins::TFT_RST, LOW);
    delay(20);
    digitalWrite(pins::TFT_RST, HIGH);
    delay(120);

    SPIClass probeSpi(FSPI);
    probeSpi.begin(pins::TFT_SCK, pins::TFT_MISO, pins::TFT_MOSI, pins::TFT_CS);
    probeSpi.beginTransaction(SPISettings(100000, MSBFIRST, SPI_MODE0));

    readRegister(probeSpi, 0x04, rawProbe.st7789Rddid);
    readRegister(probeSpi, 0x09, rawProbe.st7789Status);
    readRegister(probeSpi, 0x0A, rawProbe.st7789PowerMode);
    rawProbe.st7789Id1 = readSingleByte(probeSpi, 0xDA);
    rawProbe.st7789Id2 = readSingleByte(probeSpi, 0xDB);
    rawProbe.st7789Id3 = readSingleByte(probeSpi, 0xDC);

    readIli9341DirectD3(probeSpi, rawProbe.ili9341DirectD3);
    for (uint8_t index = 0; index < 4; ++index) {
        rawProbe.ili9341D3Indexed[index] = readIndexedByte(probeSpi, 0xD3, index);
    }

    probeSpi.endTransaction();
    digitalWrite(pins::TFT_CS, HIGH);
    digitalWrite(pins::TFT_DC, HIGH);
    probeSpi.end();
    Serial.println("[TFT][RAW-MATRIX] complete; evaluating controller signatures");
}

void printRawBytes(const char* label, const uint8_t* bytes) {
    Serial.print(label);
    for (uint8_t i = 0; i < RawProbeSnapshot::BYTES_PER_READ; ++i) {
        Serial.printf(" %02X", bytes[i]);
    }
    Serial.println();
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
    // Keep the existing direct GPIO37 behavior for this diagnostic build.
    pinMode(pins::TFT_BACKLIGHT, OUTPUT);
    digitalWrite(pins::TFT_BACKLIGHT, HIGH);
    backlightEnabled_ = true;
    Serial.printf("[TFT] Backlight GPIO%u: ON before raw SPI diagnostics\n",
                  pins::TFT_BACKLIGHT);
    Serial.printf("[TFT] SPI pins: CS=%u RST=%u DC=%u MOSI=%u SCK=%u MISO=%u\n",
                  pins::TFT_CS, pins::TFT_RST, pins::TFT_DC,
                  pins::TFT_MOSI, pins::TFT_SCK, pins::TFT_MISO);

    runRawDiagnostics();

    // Accept only the complete signatures physically observed on both modules.
    // Shared RDDST/RDDPM values are deliberately not used for identification.
    const bool st7789Match =
        rawProbe.st7789Id1 == 0x81 &&
        rawProbe.st7789Id2 == 0x81 &&
        rawProbe.st7789Id3 == 0xB3;

    const bool ili9341Match =
        rawProbe.ili9341D3Indexed[0] == 0x41 &&
        rawProbe.ili9341D3Indexed[1] == 0x00 &&
        rawProbe.ili9341D3Indexed[2] == 0x93 &&
        rawProbe.ili9341D3Indexed[3] == 0x41;

    if (st7789Match && !ili9341Match) {
        controllerName_ = "ST7789";
    } else if (ili9341Match && !st7789Match) {
        controllerName_ = "ILI9341";
    } else {
        // Both-match and no-match states fail closed.
        controllerName_ = "UNKNOWN";
    }

    Serial.printf("[TFT][IDENTIFY] st7789_match=%s ili9341_match=%s selected=%s\n",
                  st7789Match ? "YES" : "NO",
                  ili9341Match ? "YES" : "NO",
                  controllerName_);

    if (st7789Match == ili9341Match) {
        initialized_ = false;
        Serial.println("[TFT][INIT] skipped: controller signature is UNKNOWN or ambiguous");
        return false;
    }

    const TftController selectedController =
        st7789Match ? TftController::ST7789 : TftController::ILI9341;

    gfx_ = createDisplay(selectedController);
    if (gfx_ == nullptr) {
        initialized_ = false;
        Serial.println("[TFT][INIT] failed: display driver allocation returned null");
        return false;
    }

    Serial.printf("[TFT][INIT] controller=%s spi_hz=%lu\n",
                  controllerName_,
                  static_cast<unsigned long>(display::SPI_FREQUENCY_HZ));

    initialized_ = gfx_->begin(display::SPI_FREQUENCY_HZ);
    if (!initialized_) {
        Serial.println("[TFT][INIT] driver begin returned false");
        delete gfx_;
        gfx_ = nullptr;
        return false;
    }

    Serial.printf("[TFT][INIT] success controller=%s\n", controllerName_);
    return true;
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
    Serial.println("[TFT][BOOT-REPORT] ---- SPI register read matrix ----");
    Serial.printf("[TFT][MISO] idle_level=%u (sampled before SPI begin)\n",
                  rawProbe.idleMiso);
    printRawBytes("[TFT][MATRIX][100000Hz][ST7789_RDDID_04]", rawProbe.st7789Rddid);
    printRawBytes("[TFT][MATRIX][100000Hz][ST7789_RDDST_09]", rawProbe.st7789Status);
    printRawBytes("[TFT][MATRIX][100000Hz][ST7789_RDDPM_0A]", rawProbe.st7789PowerMode);
    Serial.printf("[TFT][MATRIX][100000Hz][ST7789_RDID_DA_DB_DC] %02X %02X %02X\n",
                  rawProbe.st7789Id1, rawProbe.st7789Id2, rawProbe.st7789Id3);
    printRawBytes("[TFT][MATRIX][100000Hz][ILI9341_DIRECT_D3]", rawProbe.ili9341DirectD3);
    Serial.printf("[TFT][MATRIX][100000Hz][ILI9341_D3_INDEXED_D9_10_TO_13] %02X %02X %02X %02X\n",
                  rawProbe.ili9341D3Indexed[0], rawProbe.ili9341D3Indexed[1],
                  rawProbe.ili9341D3Indexed[2], rawProbe.ili9341D3Indexed[3]);
    Serial.println("[TFT][MATRIX][ALIGNMENT] raw streams retained for diagnostics; controller match uses complete indexed ID signatures");
    Serial.printf("[TFT][RESULT] controller=%s init=%s backlight=%s mode=RUNTIME_INIT\n",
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
