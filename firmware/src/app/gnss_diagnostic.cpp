#include "app/gnss_diagnostic.hpp"

#include <cstdlib>
#include <cstring>

namespace fleet {
namespace {

// LilyGO T-A7670X-S3 Standard external GPS shield example.
// Arduino HardwareSerial.begin() argument order is RX pin, then TX pin.
// Vendor example passes MODEM_GPS_TX_PIN (45) as RX and MODEM_GPS_RX_PIN (48) as TX.
constexpr uint8_t GPS_UART_RX_PIN = 45;
constexpr uint8_t GPS_UART_TX_PIN = 48;
constexpr uint8_t GPS_PPS_PIN = 17;
constexpr uint8_t GPS_SHIELD_WAKE_PIN = 0;
constexpr uint8_t MODEM_DTR_PIN = 7;
constexpr uint8_t MODEM_POWER_SAVE_MODE_PIN = 42;
constexpr uint32_t GPS_BAUD = 9600;
constexpr uint32_t STATUS_INTERVAL_MS = 5000;
constexpr uint32_t FIX_FRESHNESS_MS = 3000;

bool isGga(const char* sentence) {
    return strstr(sentence, "GGA,") != nullptr;
}

bool isRmc(const char* sentence) {
    return strstr(sentence, "RMC,") != nullptr;
}

// NMEA GGA quality 1-5 represent positioning fixes. Quality 6 is
// estimated/dead reckoning; 7 is manual and 8 is simulation.
bool isPositionFixQuality(int quality) {
    return quality >= 1 && quality <= 5;
}

const char* qualityLabel(uint8_t quality) {
    switch (quality) {
        case 0: return "INVALID_NO_FIX";
        case 1: return "GPS_FIX";
        case 2: return "DIFFERENTIAL_GPS";
        case 3: return "PPS_FIX";
        case 4: return "RTK_FIXED";
        case 5: return "RTK_FLOAT";
        case 6: return "ESTIMATED_DEAD_RECKONING";
        case 7: return "MANUAL";
        case 8: return "SIMULATION";
        default: return "UNKNOWN";
    }
}

size_t splitCsvFields(char* line, char* fields[], size_t capacity) {
    if (line == nullptr || fields == nullptr || capacity == 0) return 0;
    size_t count = 1;
    fields[0] = line;
    for (char* p = line; *p != '\0' && count < capacity; ++p) {
        if (*p == ',') {
            *p = '\0';
            fields[count++] = p + 1;
        }
    }
    return count;
}

} // namespace

void GnssDiagnostic::begin() {
    // Keep the modem awake and its supply capability enabled, matching the
    // already accepted modem prerequisite. Do not pulse PWRKEY or RESET.
    pinMode(MODEM_POWER_SAVE_MODE_PIN, OUTPUT);
    digitalWrite(MODEM_POWER_SAVE_MODE_PIN, HIGH);
    pinMode(MODEM_DTR_PIN, OUTPUT);
    digitalWrite(MODEM_DTR_PIN, LOW);

    // GPIO0 is a strapping pin: only configure it after ESP32 startup has
    // completed. The external L76K shield is active-high wake.
    pinMode(GPS_SHIELD_WAKE_PIN, OUTPUT);
    digitalWrite(GPS_SHIELD_WAKE_PIN, HIGH);

    pinMode(GPS_PPS_PIN, INPUT);
    previousPpsLevel_ = digitalRead(GPS_PPS_PIN);

    Serial2.begin(GPS_BAUD, SERIAL_8N1, GPS_UART_RX_PIN, GPS_UART_TX_PIN);
    Serial2.setTimeout(10);

    lastStatusAt_ = millis();
    Serial.println("[GNSS] External Quectel L76K diagnostic started.");
    Serial.printf("[GNSS] UART=Serial2 RX=GPIO%u TX=GPIO%u baud=%lu\n",
                  GPS_UART_RX_PIN, GPS_UART_TX_PIN,
                  static_cast<unsigned long>(GPS_BAUD));
    Serial.println("[GNSS] GPIO0=HIGH (external shield awake); GPIO17=PPS input.");
    Serial.println("[GNSS] Modem DTR=LOW; power-save GPIO42=HIGH; PWRKEY/RESET untouched.");
    Serial.println("[GNSS] NMEA checksum and GGA/RMC fix validation enabled.");
    Serial.println("[SAFETY] GPIO21 RELAY_CTRL remains forced LOW/OFF.");
}

bool GnssDiagnostic::validateChecksum(const char* sentence) const {
    if (sentence == nullptr || sentence[0] != '$') return false;
    const char* star = strchr(sentence, '*');
    if (star == nullptr || star[1] == '\0' || star[2] == '\0') return false;

    uint8_t checksum = 0;
    for (const char* p = sentence + 1; p < star; ++p) {
        checksum ^= static_cast<uint8_t>(*p);
    }

    char* end = nullptr;
    const unsigned long expected = strtoul(star + 1, &end, 16);
    if (end == star + 1) return false;
    return checksum == static_cast<uint8_t>(expected & 0xFF);
}

double GnssDiagnostic::parseCoordinate(const char* value, const char* hemisphere) {
    if (value == nullptr || hemisphere == nullptr || value[0] == '\0') return 0.0;
    const double raw = atof(value);
    const double degrees = static_cast<double>(static_cast<int>(raw / 100.0));
    const double minutes = raw - (degrees * 100.0);
    double result = degrees + (minutes / 60.0);
    if (hemisphere[0] == 'S' || hemisphere[0] == 'W') result = -result;
    return result;
}

void GnssDiagnostic::parseGga(char* sentence) {
    // Copy into a local token buffer because CSV tokenization modifies the local copy.
    char copy[128];
    strncpy(copy, sentence, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0';
    char* star = strchr(copy, '*');
    if (star) *star = '\0';

    char* fields[16] = {};
    const size_t count = splitCsvFields(copy, fields, 16);
    if (count < 10) return;

    ++ggaCount_;
    strncpy(utcTime_, fields[1], sizeof(utcTime_) - 1);
    const int quality = atoi(fields[6]);
    const int sats = atoi(fields[7]);
    const double lat = parseCoordinate(fields[2], fields[3]);
    const double lon = parseCoordinate(fields[4], fields[5]);

    fixQuality_ = quality >= 0 && quality <= 8 ? static_cast<uint8_t>(quality) : 0;
    satellites_ = sats >= 0 && sats <= 99 ? static_cast<uint8_t>(sats) : 0;
    ggaFix_ = isPositionFixQuality(quality) && fields[2][0] != '\0' && fields[4][0] != '\0' &&
              lat >= -90.0 && lat <= 90.0 && lon >= -180.0 && lon <= 180.0;
    if (ggaFix_) {
        latitude_ = lat;
        longitude_ = lon;
    }
    lastGgaAt_ = millis();
}

void GnssDiagnostic::parseRmc(char* sentence) {
    char copy[128];
    strncpy(copy, sentence, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0';
    char* star = strchr(copy, '*');
    if (star) *star = '\0';

    char* fields[16] = {};
    const size_t count = splitCsvFields(copy, fields, 16);
    if (count < 10) return;

    ++rmcCount_;
    strncpy(utcDate_, fields[9], sizeof(utcDate_) - 1);
    rmcActive_ = fields[2][0] == 'A';
    if (rmcActive_) lastActiveRmcAt_ = millis();
}

void GnssDiagnostic::processSentence(char* sentence) {
    ++sentencesSeen_;
    if (!validateChecksum(sentence)) {
        ++checksumFail_;
        return;
    }
    ++checksumPass_;

    if (isGga(sentence)) parseGga(sentence);
    else if (isRmc(sentence)) parseRmc(sentence);
}

void GnssDiagnostic::consumeByte(char value) {
    if (value == '\r') return;
    if (value == '\n') {
        if (lineLength_ > 0) {
            line_[lineLength_] = '\0';
            processSentence(line_);
            lineLength_ = 0;
        }
        return;
    }

    if (lineLength_ < sizeof(line_) - 1) {
        line_[lineLength_++] = value;
    } else {
        // Drop an overlength/corrupt line and resynchronize at the next LF.
        lineLength_ = 0;
    }
}

void GnssDiagnostic::printStatus(uint32_t now) {
    const bool ggaFresh = ggaFix_ &&
        static_cast<uint32_t>(now - lastGgaAt_) <= FIX_FRESHNESS_MS;
    const bool rmcFresh = rmcActive_ &&
        static_cast<uint32_t>(now - lastActiveRmcAt_) <= FIX_FRESHNESS_MS;
    const bool fix = ggaFresh && rmcFresh;

    Serial.printf("[GNSS][STATUS] sentences=%lu checksum_ok=%lu checksum_bad=%lu GGA=%lu RMC=%lu PPS=%lu\n",
                  static_cast<unsigned long>(sentencesSeen_),
                  static_cast<unsigned long>(checksumPass_),
                  static_cast<unsigned long>(checksumFail_),
                  static_cast<unsigned long>(ggaCount_),
                  static_cast<unsigned long>(rmcCount_),
                  static_cast<unsigned long>(ppsCount_));
    if (fix) {
        Serial.printf("[GNSS][FIX] VALID quality=%u satellites=%u lat=%.6f lon=%.6f UTC=%s date=%s\n",
                      fixQuality_, satellites_, latitude_, longitude_,
                      utcTime_, utcDate_);
    } else {
        Serial.printf("[GNSS][FIX] NO_FIX quality=%u(%s) gga=%s rmc=%s sats=%u\n",
                      fixQuality_, qualityLabel(fixQuality_),
                      ggaFresh ? "fresh" : "stale_or_invalid",
                      rmcFresh ? "active" : "inactive_or_stale",
                      satellites_);
    }
}

void GnssDiagnostic::update() {
    while (Serial2.available()) {
        const int value = Serial2.read();
        if (value >= 0) consumeByte(static_cast<char>(value));
    }

    const bool ppsLevel = digitalRead(GPS_PPS_PIN);
    if (ppsLevel && !previousPpsLevel_) ++ppsCount_;
    previousPpsLevel_ = ppsLevel;

    const uint32_t now = millis();
    if (static_cast<uint32_t>(now - lastStatusAt_) >= STATUS_INTERVAL_MS) {
        lastStatusAt_ = now;
        printStatus(now);
    }
}

} // namespace fleet
