#include "app/modem_at_diagnostic.hpp"

#include <cstring>

namespace fleet {
namespace {
constexpr uint8_t MODEM_RX_PIN = 5; // ESP32 RX <- modem TX
constexpr uint8_t MODEM_TX_PIN = 4; // ESP32 TX -> modem RX
constexpr uint32_t MODEM_BAUD = 115200;
constexpr uint32_t INITIAL_SETTLE_MS = 1500;
constexpr uint32_t INTER_COMMAND_GAP_MS = 500;
constexpr uint32_t AT_TIMEOUT_MS = 2500;
constexpr uint32_t IDENTITY_TIMEOUT_MS = 6000;
}

void ModemAtDiagnostic::begin() {
    Serial1.begin(MODEM_BAUD, SERIAL_8N1, MODEM_RX_PIN, MODEM_TX_PIN);
    Serial1.setTimeout(10);
    stateStartedAt_ = millis();

    Serial.println("[MODEM] Passive AT diagnostic initialized");
    Serial.printf("[MODEM] UART=Serial1 RX=GPIO%u TX=GPIO%u baud=%lu\n",
                  MODEM_RX_PIN, MODEM_TX_PIN,
                  static_cast<unsigned long>(MODEM_BAUD));
    Serial.println("[MODEM] No PWRKEY, RESET, DTR, GPS, or modem power-control GPIO will be driven.");
    Serial.println("[MODEM] Waiting before first read-only AT probe...");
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
    if (!ok) {
        Serial.printf("[MODEM][RESULT] %s: NO VALID OK RESPONSE\n", activeCommand_);
        state_ = State::FAILED;
        return;
    }

    Serial.printf("[MODEM][RESULT] %s: PASS\n", activeCommand_);
    stateStartedAt_ = millis();

    if (strcmp(activeCommand_, "AT") == 0) {
        ++atSuccessCount_;
        if (atSuccessCount_ < 3) {
            state_ = State::GAP_BETWEEN_AT;
        } else {
            state_ = State::SEND_ATI;
        }
    } else if (strcmp(activeCommand_, "ATI") == 0) {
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
            state_ = State::SEND_AT;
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
