#include "app/modem_at_diagnostic.hpp"

#include <cstring>

namespace fleet {
namespace {
constexpr uint8_t MODEM_RX_PIN = 5;                 // ESP32 RX <- modem TX
constexpr uint8_t MODEM_TX_PIN = 4;                 // ESP32 TX -> modem RX
constexpr uint8_t MODEM_DTR_PIN = 7;                // LOW keeps modem awake
constexpr uint8_t MODEM_PWRKEY_PIN = 46;            // LilyGO Standard-series PWRKEY
constexpr uint8_t MODEM_POWER_SAVE_MODE_PIN = 42;   // HIGH disables power-save mode
constexpr uint32_t MODEM_BAUD = 115200;
constexpr uint32_t INITIAL_SETTLE_MS = 1500;
constexpr uint32_t INTER_COMMAND_GAP_MS = 300;
constexpr uint32_t AT_TIMEOUT_MS = 1500;
constexpr uint32_t IDENTITY_TIMEOUT_MS = 6000;
constexpr uint32_t PROBE_ATTEMPTS = 10;
constexpr uint32_t PWRKEY_PREPARE_MS = 100;
constexpr uint32_t PWRKEY_PULSE_MS = 100; // A7670 family, per LilyGO ATdebug
constexpr uint32_t MODEM_BOOT_WAIT_MS = 3000;
}

void ModemAtDiagnostic::begin() {
    Serial1.begin(MODEM_BAUD, SERIAL_8N1, MODEM_RX_PIN, MODEM_TX_PIN);
    Serial1.setTimeout(10);

    // LilyGO T-A7670X-S3 Standard board controls from the vendor's utilities.h.
    pinMode(MODEM_POWER_SAVE_MODE_PIN, OUTPUT);
    digitalWrite(MODEM_POWER_SAVE_MODE_PIN, HIGH); // 1 = power-save disabled

    pinMode(MODEM_DTR_PIN, OUTPUT);
    digitalWrite(MODEM_DTR_PIN, LOW); // keep modem awake

    pinMode(MODEM_PWRKEY_PIN, OUTPUT);
    digitalWrite(MODEM_PWRKEY_PIN, LOW); // inactive level; pulse only if AT probe fails

    stateStartedAt_ = millis();
    Serial.println("[MODEM] Stage 2 active modem power-up diagnostic");
    Serial.printf("[MODEM] UART=Serial1 RX=GPIO%u TX=GPIO%u baud=%lu\n",
                  MODEM_RX_PIN, MODEM_TX_PIN,
                  static_cast<unsigned long>(MODEM_BAUD));
    Serial.println("[MODEM] GPIO42=HIGH (power-save disabled); GPIO7=DTR LOW");
    Serial.println("[MODEM] GPIO46 PWRKEY will be pulsed ONCE only if initial AT probes fail.");
    Serial.println("[SAFETY] GPIO21 RELAY_CTRL remains forced LOW/OFF.");
}

void ModemAtDiagnostic::sendCommand(const char* command, uint32_t timeoutMs) {
    while (Serial1.available()) (void)Serial1.read();

    strncpy(activeCommand_, command, sizeof(activeCommand_) - 1);
    activeCommand_[sizeof(activeCommand_) - 1] = '\0';
    responseLength_ = 0;
    response_[0] = '\0';
    responseTimeoutMs_ = timeoutMs;

    Serial.printf("[MODEM][TX] %s\n", activeCommand_);
    Serial1.print(activeCommand_);
    Serial1.print("\r\n");

    stateStartedAt_ = millis();
    state_ = State::WAIT_RESPONSE;
}

bool ModemAtDiagnostic::responseIsOk() const {
    return strstr(response_, "OK") != nullptr;
}

void ModemAtDiagnostic::collectResponse() {
    while (Serial1.available() && responseLength_ < sizeof(response_) - 1) {
        const int value = Serial1.read();
        if (value < 0) break;
        response_[responseLength_++] = static_cast<char>(value);
    }
    response_[responseLength_] = '\0';
}

void ModemAtDiagnostic::finishCommand() {
    Serial.printf("[MODEM][RX] %s\n", responseLength_ ? response_ : "<no response>");
    const bool ok = responseIsOk();

    if (strcmp(activeCommand_, "AT") == 0) {
        if (ok) {
            Serial.println("[MODEM][RESULT] AT: PASS");
            state_ = State::SEND_ATI;
            return;
        }

        ++probeAttempts_;
        Serial.printf("[MODEM][RESULT] AT probe %u/%u: NO VALID OK RESPONSE\n",
                      probeAttempts_, PROBE_ATTEMPTS);
        if (probeAttempts_ >= PROBE_ATTEMPTS) {
            if (!powerKeyUsed_) {
                Serial.println("[MODEM] Initial AT probes exhausted; executing one vendor-defined PWRKEY power-on pulse.");
                digitalWrite(MODEM_PWRKEY_PIN, LOW);
                stateStartedAt_ = millis();
                state_ = State::PWRKEY_PREPARE;
            } else if (postPowerProbe_) {
                Serial.println("[MODEM][FATAL] No AT response after one PWRKEY sequence. No further power cycling will be attempted.");
                state_ = State::FAILED;
            }
            return;
        }
        stateStartedAt_ = millis();
        state_ = State::GAP_BETWEEN_AT;
        return;
    }

    if (!ok) {
        Serial.printf("[MODEM][RESULT] %s: NO VALID OK RESPONSE\n", activeCommand_);
        state_ = State::FAILED;
        return;
    }

    Serial.printf("[MODEM][RESULT] %s: PASS\n", activeCommand_);
    if (strcmp(activeCommand_, "ATI") == 0) {
        state_ = State::SEND_SIMCOMATI;
    } else {
        state_ = State::COMPLETE;
        Serial.println("[MODEM] Read-only identity probe sequence complete.");
        Serial.println("[MODEM] Save the complete ATI and AT+SIMCOMATI output for review.");
    }
}

void ModemAtDiagnostic::update() {
    const uint32_t now = millis();

    switch (state_) {
    case State::WAIT_BEFORE_FIRST_AT:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= INITIAL_SETTLE_MS) {
            state_ = State::SEND_AT;
        }
        break;

    case State::SEND_AT:
    case State::SEND_POST_POWER_AT:
        sendCommand("AT", AT_TIMEOUT_MS);
        break;

    case State::WAIT_RESPONSE:
        collectResponse();
        if (strstr(response_, "\nOK\r\n") || strstr(response_, "\nERROR\r\n") ||
            static_cast<uint32_t>(now - stateStartedAt_) >= responseTimeoutMs_) {
            finishCommand();
        }
        break;

    case State::GAP_BETWEEN_AT:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= INTER_COMMAND_GAP_MS) {
            state_ = postPowerProbe_ ? State::SEND_POST_POWER_AT : State::SEND_AT;
        }
        break;

    case State::PWRKEY_PREPARE:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= PWRKEY_PREPARE_MS) {
            digitalWrite(MODEM_PWRKEY_PIN, HIGH);
            stateStartedAt_ = now;
            state_ = State::PWRKEY_PULSE;
        }
        break;

    case State::PWRKEY_PULSE:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= PWRKEY_PULSE_MS) {
            digitalWrite(MODEM_PWRKEY_PIN, LOW);
            powerKeyUsed_ = true;
            postPowerProbe_ = true;
            probeAttempts_ = 0;
            Serial.println("[MODEM] PWRKEY pulse complete; waiting for modem boot.");
            stateStartedAt_ = now;
            state_ = State::WAIT_AFTER_POWER_ON;
        }
        break;

    case State::WAIT_AFTER_POWER_ON:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= MODEM_BOOT_WAIT_MS) {
            state_ = State::SEND_POST_POWER_AT;
        }
        break;

    case State::SEND_ATI:
        sendCommand("ATI", IDENTITY_TIMEOUT_MS);
        break;

    case State::SEND_SIMCOMATI:
        sendCommand("AT+SIMCOMATI", IDENTITY_TIMEOUT_MS);
        break;

    case State::COMPLETE:
    case State::FAILED:
        break;
    }
}

} // namespace fleet
