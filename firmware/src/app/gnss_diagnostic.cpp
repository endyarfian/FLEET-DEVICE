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
constexpr uint8_t MODEM_UART_RX_PIN = 5;
constexpr uint8_t MODEM_UART_TX_PIN = 4;
constexpr uint8_t MODEM_PWRKEY_PIN = 46;
constexpr uint32_t MODEM_BAUD = 115200;
constexpr uint32_t GNSS_STANDBY_SETTLE_MS = 1200;
constexpr uint32_t MODEM_AT_TIMEOUT_MS = 2000;
constexpr uint32_t MODEM_ATI_TIMEOUT_MS = 3500;

// Match LilyGO's official external-GPS example: count PPS on a hardware
// rising-edge interrupt rather than polling digitalRead() in the main loop.
volatile uint32_t gpsPpsInterruptCount = 0;

void IRAM_ATTR onGpsPpsRisingEdge() {
    ++gpsPpsInterruptCount;
}

bool isGga(const char* sentence) {
    return strstr(sentence, "GGA,") != nullptr;
}

bool isRmc(const char* sentence) {
    return strstr(sentence, "RMC,") != nullptr;
}

bool isGsa(const char* sentence) {
    return strstr(sentence, "GSA,") != nullptr;
}

const char* fixDimensionLabel(uint8_t dimension) {
    switch (dimension) {
        case 1: return "NO_FIX";
        case 2: return "2D";
        case 3: return "3D";
        default: return "UNKNOWN";
    }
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
    gpsPpsInterruptCount = 0;
    ppsCount_ = 0;
    attachInterrupt(digitalPinToInterrupt(GPS_PPS_PIN), onGpsPpsRisingEdge, RISING);

    Serial2.begin(GPS_BAUD, SERIAL_8N1, GPS_UART_RX_PIN, GPS_UART_TX_PIN);
    Serial2.setTimeout(10);

    lastStatusAt_ = millis();
    Serial.println("[GNSS] External Quectel L76K diagnostic started.");
    Serial.printf("[GNSS] UART=Serial2 RX=GPIO%u TX=GPIO%u baud=%lu\n",
                  GPS_UART_RX_PIN, GPS_UART_TX_PIN,
                  static_cast<unsigned long>(GPS_BAUD));
    Serial.println("[GNSS] GPIO0=HIGH (external shield awake); GPIO17=PPS input.");
    Serial.println("[GNSS] Modem DTR=LOW; power-save GPIO42=HIGH; PWRKEY/RESET untouched.");
    Serial.println("[GNSS] NMEA checksum and GGA/RMC fix validation enabled; GSA 2D/3D mode observed.");
    Serial.println("[GNSS] PPS counting uses GPIO17 rising-edge interrupt, matching LilyGO vendor example.");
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

void GnssDiagnostic::parseGsa(char* sentence) {
    char copy[128];
    strncpy(copy, sentence, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0';
    char* star = strchr(copy, '*');
    if (star) *star = '\0';

    char* fields[20] = {};
    const size_t count = splitCsvFields(copy, fields, 20);
    if (count < 3) return;

    const int dimension = atoi(fields[2]);
    fixDimension_ = dimension >= 1 && dimension <= 3
        ? static_cast<uint8_t>(dimension) : 0;
    ++gsaCount_;
    lastGsaAt_ = millis();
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
    else if (isGsa(sentence)) parseGsa(sentence);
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
    const bool gsaFresh = gsaCount_ > 0 &&
        static_cast<uint32_t>(now - lastGsaAt_) <= FIX_FRESHNESS_MS;
    const uint8_t ppsLevel = digitalRead(GPS_PPS_PIN) ? 1 : 0;

    Serial.printf("[GNSS][STATUS] sentences=%lu checksum_ok=%lu checksum_bad=%lu GGA=%lu RMC=%lu GSA=%lu GSA_DIM=%s GSA_FRESH=%s PPS=%lu PPS_LEVEL=%u\n",
                  static_cast<unsigned long>(sentencesSeen_),
                  static_cast<unsigned long>(checksumPass_),
                  static_cast<unsigned long>(checksumFail_),
                  static_cast<unsigned long>(ggaCount_),
                  static_cast<unsigned long>(rmcCount_),
                  static_cast<unsigned long>(gsaCount_),
                  fixDimensionLabel(fixDimension_),
                  gsaFresh ? "YES" : "NO",
                  static_cast<unsigned long>(ppsCount_),
                  ppsLevel);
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


bool GnssDiagnostic::readModemResponse(char* response, size_t capacity, uint32_t timeoutMs) {
    if (response == nullptr || capacity < 2) return false;
    size_t length = 0;
    response[0] = '\0';
    const uint32_t startedAt = millis();
    while (static_cast<uint32_t>(millis() - startedAt) < timeoutMs) {
        while (Serial1.available() && length < capacity - 1) {
            const int value = Serial1.read();
            if (value >= 0) {
                response[length++] = static_cast<char>(value);
                response[length] = '\0';
            }
        }
        if (strstr(response, "\nOK\r\n") != nullptr ||
            strstr(response, "\nERROR\r\n") != nullptr) break;
        delay(5);
    }
    return strstr(response, "OK") != nullptr;
}

void GnssDiagnostic::runModemAtTest(bool requestGnssStandby) {
    if (requestGnssStandby) {
        if (standbyAtTestRun_) {
            Serial.println("[GNSS-AT][INFO] One-shot standby test already ran; GPIO0 was restored HIGH.");
            return;
        }
        standbyAtTestRun_ = true;
        Serial.println();
        Serial.println("[GNSS-AT] Controlled GNSS standby + modem UART test starting.");
    } else {
        if (liveAtTestRun_) {
            Serial.println("[MODEM-AT][INFO] One-shot live-GNSS baseline test already ran.");
            return;
        }
        liveAtTestRun_ = true;
        Serial.println();
        Serial.println("[MODEM-AT] Live-GNSS baseline + modem UART test starting.");
    }

    Serial.println("[MODEM-AT][SAFETY] Do NOT power off or reset during this short test.");
    Serial.println("[MODEM-AT][SAFETY] GPIO21 remains LOW/OFF. No PWRKEY or RESET pulse.");

    if (requestGnssStandby) {
        digitalWrite(GPS_SHIELD_WAKE_PIN, LOW);
        Serial.println("[GNSS-AT] GPIO0=LOW; requesting L76K standby.");
        delay(GNSS_STANDBY_SETTLE_MS);
    } else {
        Serial.println("[MODEM-AT] GPIO0 remains HIGH; L76K stays awake for baseline.");
    }

    Serial1.begin(MODEM_BAUD, SERIAL_8N1, MODEM_UART_RX_PIN, MODEM_UART_TX_PIN);
    Serial1.setTimeout(10);
    while (Serial1.available()) (void)Serial1.read();

    Serial.println("[MODEM-AT][TX] AT");
    Serial1.print("AT\r\n");
    char response[512] = {};
    const bool atOk = readModemResponse(response, sizeof(response), MODEM_AT_TIMEOUT_MS);
    Serial.printf("[MODEM-AT][RX] %s\n", response[0] ? response : "<no response>");
    Serial.printf("[MODEM-AT][RESULT] AT: %s\n", atOk ? "PASS" : "FAIL");

    bool atiOk = false;
    if (atOk) {
        while (Serial1.available()) (void)Serial1.read();
        Serial.println("[MODEM-AT][TX] ATI");
        Serial1.print("ATI\r\n");
        memset(response, 0, sizeof(response));
        atiOk = readModemResponse(response, sizeof(response), MODEM_ATI_TIMEOUT_MS);
        Serial.printf("[MODEM-AT][RX] %s\n", response[0] ? response : "<no response>");
        Serial.printf("[MODEM-AT][RESULT] ATI: %s\n", atiOk ? "PASS" : "FAIL");
    } else {
        Serial.println("[MODEM-AT][SKIP] ATI skipped because AT did not return OK.");
    }

    Serial1.end();
    if (requestGnssStandby) {
        digitalWrite(GPS_SHIELD_WAKE_PIN, HIGH);
        Serial.println("[GNSS-AT] GPIO0=HIGH; external L76K wake requested again.");
        Serial.println("[GNSS-AT] Allow NMEA and a fresh outdoor fix to resume.");
    } else {
        Serial.println("[MODEM-AT] GPIO0 stayed HIGH; GNSS was not intentionally interrupted.");
    }
    Serial.printf("[MODEM-AT][SUMMARY] mode=%s AT=%s ATI=%s; no modem power-key/reset sequence used.\n",
                  requestGnssStandby ? "GNSS_STANDBY" : "GNSS_LIVE",
                  atOk ? "PASS" : "FAIL", atiOk ? "PASS" : (atOk ? "FAIL" : "NOT_RUN"));
}
void GnssDiagnostic::runModemAtWakeTest() {
    if (wakeAtTestRun_) {
        Serial.println("[MODEM-AT][INFO] One-shot PWRKEY wake test already ran; reboot required for another attempt.");
        return;
    }
    wakeAtTestRun_ = true;

    Serial.println();
    Serial.println("[MODEM-AT] One-shot vendor PWRKEY wake + live-GNSS UART test starting.");
    Serial.println("[MODEM-AT][SAFETY] Do NOT power off or reset during this test.");
    Serial.println("[MODEM-AT][SAFETY] GPIO0 stays HIGH; GNSS is not intentionally placed in standby.");
    Serial.println("[MODEM-AT][SAFETY] GPIO21 remains LOW/OFF. No RESET pulse; exactly one PWRKEY sequence.");

    Serial1.begin(MODEM_BAUD, SERIAL_8N1, MODEM_UART_RX_PIN, MODEM_UART_TX_PIN);
    Serial1.setTimeout(10);
    while (Serial1.available()) (void)Serial1.read();

    // Match the LilyGO vendor power-on sequence used in the earlier
    // successful modem prerequisite diagnostic. Do not repeat automatically.
    pinMode(MODEM_PWRKEY_PIN, OUTPUT);
    digitalWrite(MODEM_PWRKEY_PIN, LOW);
    delay(100);
    digitalWrite(MODEM_PWRKEY_PIN, HIGH);
    delay(100);
    digitalWrite(MODEM_PWRKEY_PIN, LOW);
    Serial.println("[MODEM-AT][PWRKEY] One vendor pulse sent; waiting 3000 ms.");
    delay(3000);

    bool atOk = false;
    char response[512] = {};
    for (uint8_t attempt = 1; attempt <= 10; ++attempt) {
        while (Serial1.available()) (void)Serial1.read();
        Serial.printf("[MODEM-AT][TX] AT attempt=%u/10\n", attempt);
        Serial1.print("AT\r\n");
        memset(response, 0, sizeof(response));
        atOk = readModemResponse(response, sizeof(response), 1500);
        Serial.printf("[MODEM-AT][RX] %s\n", response[0] ? response : "<no response>");
        if (atOk) {
            Serial.printf("[MODEM-AT][RESULT] AT: PASS on attempt %u\n", attempt);
            break;
        }
        if (attempt < 10) delay(300);
    }
    if (!atOk) Serial.println("[MODEM-AT][RESULT] AT: FAIL after one PWRKEY sequence and 10 bounded probes.");

    bool atiOk = false;
    if (atOk) {
        while (Serial1.available()) (void)Serial1.read();
        Serial.println("[MODEM-AT][TX] ATI");
        Serial1.print("ATI\r\n");
        memset(response, 0, sizeof(response));
        atiOk = readModemResponse(response, sizeof(response), MODEM_ATI_TIMEOUT_MS);
        Serial.printf("[MODEM-AT][RX] %s\n", response[0] ? response : "<no response>");
        Serial.printf("[MODEM-AT][RESULT] ATI: %s\n", atiOk ? "PASS" : "FAIL");
    } else {
        Serial.println("[MODEM-AT][SKIP] ATI skipped because AT did not return OK.");
    }

    Serial1.end();
    Serial.println("[MODEM-AT] GPIO0 remained HIGH; GNSS wake state unchanged.");
    Serial.printf("[MODEM-AT][SUMMARY] mode=GNSS_LIVE_PWRKEY_ONCE AT=%s ATI=%s; one PWRKEY sequence, no RESET.\n",
                  atOk ? "PASS" : "FAIL", atiOk ? "PASS" : (atOk ? "FAIL" : "NOT_RUN"));
}

void GnssDiagnostic::startStandbyObservation() {
    if (standbyObservationState_ != 0) {
        Serial.println("[GNSS-STANDBY][INFO] Observation already active or completed; reboot required to repeat.");
        return;
    }
    standbyObservationState_ = 1;
    standbyObservationStartedAt_ = millis();
    standbyPhaseStartedAt_ = standbyObservationStartedAt_;
    standbyPhaseStartSentences_ = sentencesSeen_;
    standbyPhaseStartChecksumPass_ = checksumPass_;
    standbyPhaseStartChecksumFail_ = checksumFail_;
    standbyPhaseStartPps_ = ppsCount_;
    standbyPhaseStartGga_ = ggaCount_;
    standbyPhaseStartRmc_ = rmcCount_;

    Serial.println();
    Serial.println("[GNSS-STANDBY] Non-blocking L76K output observation started.");
    Serial.println("[GNSS-STANDBY][SAFETY] GPIO21 remains LOW/OFF; no PWRKEY or RESET pulse.");
    Serial.println("[GNSS-STANDBY][SAFETY] Do NOT power off or reset until observation completes.");
    Serial.println("[GNSS-STANDBY] Phase 1/3: BASELINE, GPIO0=HIGH, duration=10s.");
}

void GnssDiagnostic::printStandbyPhase(const char* phase, uint32_t now) {
    Serial.printf("[GNSS-STANDBY][%s] duration_ms=%lu NMEA=%lu checksum_ok=%lu checksum_bad=%lu GGA=%lu RMC=%lu PPS=%lu\n",
                  phase,
                  static_cast<unsigned long>(now - standbyPhaseStartedAt_),
                  static_cast<unsigned long>(sentencesSeen_ - standbyPhaseStartSentences_),
                  static_cast<unsigned long>(checksumPass_ - standbyPhaseStartChecksumPass_),
                  static_cast<unsigned long>(checksumFail_ - standbyPhaseStartChecksumFail_),
                  static_cast<unsigned long>(ggaCount_ - standbyPhaseStartGga_),
                  static_cast<unsigned long>(rmcCount_ - standbyPhaseStartRmc_),
                  static_cast<unsigned long>(ppsCount_ - standbyPhaseStartPps_));
}

void GnssDiagnostic::updateStandbyObservation(uint32_t now) {
    if (standbyObservationState_ == 0 || standbyObservationState_ == 4) return;

    if (standbyObservationState_ == 1 &&
        static_cast<uint32_t>(now - standbyPhaseStartedAt_) >= 10000) {
        printStandbyPhase("BASELINE_GPIO0_HIGH", now);
        digitalWrite(GPS_SHIELD_WAKE_PIN, LOW);
        standbyObservationState_ = 2;
        standbyPhaseStartedAt_ = now;
        standbyPhaseStartSentences_ = sentencesSeen_;
        standbyPhaseStartChecksumPass_ = checksumPass_;
        standbyPhaseStartChecksumFail_ = checksumFail_;
        standbyPhaseStartPps_ = ppsCount_;
        standbyPhaseStartGga_ = ggaCount_;
        standbyPhaseStartRmc_ = rmcCount_;
        Serial.println("[GNSS-STANDBY] Phase 2/3: STANDBY_REQUEST, GPIO0=LOW, duration=10s.");
        Serial.println("[GNSS-STANDBY] NMEA and PPS parsing continue during this phase.");
        return;
    }

    if (standbyObservationState_ == 2 &&
        static_cast<uint32_t>(now - standbyPhaseStartedAt_) >= 10000) {
        printStandbyPhase("GPIO0_LOW_REQUEST", now);
        digitalWrite(GPS_SHIELD_WAKE_PIN, HIGH);
        standbyObservationState_ = 3;
        standbyPhaseStartedAt_ = now;
        standbyPhaseStartSentences_ = sentencesSeen_;
        standbyPhaseStartChecksumPass_ = checksumPass_;
        standbyPhaseStartChecksumFail_ = checksumFail_;
        standbyPhaseStartPps_ = ppsCount_;
        standbyPhaseStartGga_ = ggaCount_;
        standbyPhaseStartRmc_ = rmcCount_;
        Serial.println("[GNSS-STANDBY] Phase 3/3: WAKE_REQUEST, GPIO0=HIGH, duration=20s.");
        Serial.println("[GNSS-STANDBY] Waiting for NMEA/PPS activity to resume.");
        return;
    }

    if (standbyObservationState_ == 3 &&
        static_cast<uint32_t>(now - standbyPhaseStartedAt_) >= 20000) {
        printStandbyPhase("GPIO0_HIGH_WAKE", now);
        standbyObservationState_ = 4;
        Serial.println("[GNSS-STANDBY][SUMMARY] Observation complete; GPIO0 remains HIGH.");
        Serial.println("[GNSS-STANDBY][SUMMARY] Compare NMEA/PPS deltas across all three phases.");
        Serial.println("[GNSS-STANDBY][LIMIT] This observes output activity only; it does not measure current or prove low-power entry.");
    }
}

void GnssDiagnostic::update() {
    while (Serial.available()) {
        const char value = static_cast<char>(Serial.read());
        if (value == '\r') continue;
        if (value == '\n') {
            usbCommand_[usbCommandLength_] = '\0';
            if (strcmp(usbCommand_, "MODEM_AT_LIVE_TEST") == 0) {
                runModemAtTest(false);
            } else if (strcmp(usbCommand_, "MODEM_AT_WAKE_TEST") == 0) {
                runModemAtWakeTest();
            } else if (strcmp(usbCommand_, "GNSS_STANDBY_OBSERVE") == 0) {
                startStandbyObservation();
            } else if (strcmp(usbCommand_, "GNSS_AT_TEST") == 0) {
                runModemAtTest(true);
            } else if (usbCommandLength_ > 0) {
                Serial.printf("[COMMAND] Unknown command: %s\n", usbCommand_);
                Serial.println("[COMMAND] Supported: MODEM_AT_LIVE_TEST, MODEM_AT_WAKE_TEST, GNSS_AT_TEST, GNSS_STANDBY_OBSERVE");
            }
            usbCommandLength_ = 0;
        } else if (usbCommandLength_ < sizeof(usbCommand_) - 1) {
            usbCommand_[usbCommandLength_++] = value;
        } else {
            usbCommandLength_ = 0;
            Serial.println("[COMMAND] Input too long; discarded.");
        }
    }

    while (Serial2.available()) {
        const int value = Serial2.read();
        if (value >= 0) consumeByte(static_cast<char>(value));
    }

    // Read the ISR counter once per loop. A 32-bit aligned read is atomic on ESP32.
    ppsCount_ = gpsPpsInterruptCount;

    const uint32_t now = millis();
    updateStandbyObservation(now);
    if (static_cast<uint32_t>(now - lastStatusAt_) >= STATUS_INTERVAL_MS) {
        lastStatusAt_ = now;
        printStatus(now);
    }
}

} // namespace fleet
