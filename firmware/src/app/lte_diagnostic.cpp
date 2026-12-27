#include "app/lte_diagnostic.hpp"

#include <cstring>

namespace fleet {
namespace {

constexpr uint8_t MODEM_RX_PIN = 5;
constexpr uint8_t MODEM_TX_PIN = 4;
constexpr uint8_t MODEM_DTR_PIN = 7;
constexpr uint8_t MODEM_PWRKEY_PIN = 46;
constexpr uint8_t MODEM_POWER_SAVE_MODE_PIN = 42;
constexpr uint32_t MODEM_BAUD = 115200;
constexpr uint32_t STARTUP_SETTLE_MS = 1500;
constexpr uint32_t AT_TIMEOUT_MS = 1500;
constexpr uint32_t COMMAND_TIMEOUT_MS = 5000;
constexpr uint32_t COMMAND_GAP_MS = 350;
constexpr uint32_t AT_GAP_MS = 300;
constexpr uint32_t PWRKEY_PREPARE_MS = 100;
constexpr uint32_t PWRKEY_PULSE_MS = 100;
constexpr uint32_t MODEM_BOOT_WAIT_MS = 3000;

// Read-only status queries only. No APN writes, operator selection, PDP activation,
 // socket opening, ping, or user-data transmission in this diagnostic revision.
constexpr const char* COMMANDS[] = {
    "AT+CPIN?",
    "AT+CFUN?",
    "AT+CSQ",
    "AT+COPS?",
    "AT+CEREG?",
    "AT+CREG?",
    "AT+CNMP?",
    "AT+CMNB?",
    "AT+CGATT?",
    "AT+CGPADDR=1",
    "AT+CGDCONT?"
};

} // namespace

void LteDiagnostic::begin() {
    pinMode(MODEM_POWER_SAVE_MODE_PIN, OUTPUT);
    digitalWrite(MODEM_POWER_SAVE_MODE_PIN, HIGH);
    pinMode(MODEM_DTR_PIN, OUTPUT);
    digitalWrite(MODEM_DTR_PIN, LOW);

    // Same board-specific inactive PWRKEY level used by the validated
    // stage-2-at-prereq firmware. Pulse once only after 10 failed AT probes.
    pinMode(MODEM_PWRKEY_PIN, OUTPUT);
    digitalWrite(MODEM_PWRKEY_PIN, LOW);

    Serial1.begin(MODEM_BAUD, SERIAL_8N1, MODEM_RX_PIN, MODEM_TX_PIN);
    Serial1.setTimeout(10);

    commandIndex_ = 0;
    atProbeAttempts_ = 0;
    powerKeyUsed_ = false;
    postPowerProbe_ = false;
    stateStartedAt_ = millis();
    state_ = State::WAIT_START;

    Serial.println("[LTE] Modem readiness preflight followed by read-only SIM/network queries.");
    Serial.printf("[LTE] UART=Serial1 RX=GPIO%u TX=GPIO%u baud=%lu\n",
                  MODEM_RX_PIN, MODEM_TX_PIN, static_cast<unsigned long>(MODEM_BAUD));
    Serial.println("[LTE] GPIO42=HIGH; GPIO7=DTR LOW; GPIO46=PWRKEY inactive LOW.");
    Serial.println("[LTE] AT preflight: max 10 probes; one PWRKEY pulse only if all fail.");
    Serial.println("[LTE] Read-only SIM/radio/network/PDP status only; no RESET, APN writes, operator lock, PDP activation, socket, ping, or GNSS pin changes.");
    Serial.println("[SAFETY] GPIO21 RELAY_CTRL remains forced LOW/OFF.");
}

void LteDiagnostic::sendAtProbe() {
    while (Serial1.available()) (void)Serial1.read();
    memset(response_, 0, sizeof(response_));
    responseLength_ = 0;
    Serial.printf("[LTE][AT-PREFLIGHT][TX] AT (%u/%u)\n",
                  static_cast<unsigned>(atProbeAttempts_ + 1),
                  static_cast<unsigned>(AT_PROBE_LIMIT));
    Serial1.print("AT\r\n");
    stateStartedAt_ = millis();
    state_ = State::WAIT_AT_RESPONSE;
}

void LteDiagnostic::sendCurrentCommand() {
    while (Serial1.available()) (void)Serial1.read();
    memset(response_, 0, sizeof(response_));
    responseLength_ = 0;
    Serial.printf("[LTE][TX][%u/%u] %s\n",
                  static_cast<unsigned>(commandIndex_ + 1),
                  static_cast<unsigned>(COMMAND_COUNT), COMMANDS[commandIndex_]);
    Serial1.print(COMMANDS[commandIndex_]);
    Serial1.print("\r\n");
    stateStartedAt_ = millis();
    state_ = State::WAIT_RESPONSE;
}

void LteDiagnostic::collectResponse() {
    while (Serial1.available() && responseLength_ < sizeof(response_) - 1) {
        const int value = Serial1.read();
        if (value < 0) break;
        response_[responseLength_++] = static_cast<char>(value);
    }
    response_[responseLength_] = '\0';
}

void LteDiagnostic::finishAtProbe() {
    Serial.printf("[LTE][AT-PREFLIGHT][RX] %s\n",
                  responseLength_ ? response_ : "<no response>");
    const bool gotOk = strstr(response_, "\nOK\r\n") != nullptr ||
                       strcmp(response_, "OK") == 0;
    if (gotOk) {
        Serial.println("[LTE][AT-PREFLIGHT] PASS; modem UART responsive.");
        commandIndex_ = 0;
        state_ = State::SEND_COMMAND;
        return;
    }

    ++atProbeAttempts_;
    Serial.printf("[LTE][AT-PREFLIGHT] no valid OK (%u/%u).\n",
                  static_cast<unsigned>(atProbeAttempts_),
                  static_cast<unsigned>(AT_PROBE_LIMIT));
    if (atProbeAttempts_ >= AT_PROBE_LIMIT) {
        if (!powerKeyUsed_ && !postPowerProbe_) {
            Serial.println("[LTE][MODEM-START] Initial probes exhausted; one vendor-defined PWRKEY pulse will be issued.");
            Serial.println("[LTE][MODEM-START][SAFETY] No RESET; PWRKEY will not be repeated.");
            stateStartedAt_ = millis();
            state_ = State::PWRKEY_PREPARE;
        } else {
            Serial.println("[LTE][FATAL] No AT response after one PWRKEY sequence; stopping without further power cycling.");
            state_ = State::FAILED;
        }
        return;
    }
    stateStartedAt_ = millis();
    state_ = State::AT_GAP;
}

void LteDiagnostic::finishCurrentCommand() {
    Serial.printf("[LTE][RX] %s\n", responseLength_ ? response_ : "<no response>");
    const bool gotOk = strstr(response_, "\nOK\r\n") != nullptr ||
                       strcmp(response_, "OK") == 0;
    const bool gotError = strstr(response_, "\nERROR\r\n") != nullptr;
    if (gotOk) {
        Serial.printf("[LTE][RESULT] %s: RESPONSE_OK\n", COMMANDS[commandIndex_]);
    } else if (gotError) {
        Serial.printf("[LTE][RESULT] %s: MODEM_ERROR\n", COMMANDS[commandIndex_]);
    } else {
        Serial.printf("[LTE][RESULT] %s: TIMEOUT_OR_INCOMPLETE\n", COMMANDS[commandIndex_]);
    }

    ++commandIndex_;
    if (commandIndex_ >= COMMAND_COUNT) {
        state_ = State::COMPLETE;
        Serial.println("[LTE][SUMMARY] Read-only query sequence complete.");
        Serial.println("[LTE][SUMMARY] Review SIM, radio function/mode, registration, attachment and PDP address before any data-session test.");
        Serial.println("[LTE][LIMIT] Read-only only: no PDP activation, socket, ping, or internet reachability test was performed.");
        Serial.println("[SAFETY] GPIO21 remains LOW/OFF; no RESET; PWRKEY used at most once.");
        return;
    }
    stateStartedAt_ = millis();
    state_ = State::COMMAND_GAP;
}

void LteDiagnostic::update() {
    const uint32_t now = millis();
    switch (state_) {
    case State::WAIT_START:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= STARTUP_SETTLE_MS) state_ = State::SEND_AT_PROBE;
        break;
    case State::SEND_AT_PROBE:
        sendAtProbe();
        break;
    case State::WAIT_AT_RESPONSE:
        collectResponse();
        if (strstr(response_, "\nOK\r\n") || strstr(response_, "\nERROR\r\n") ||
            static_cast<uint32_t>(now - stateStartedAt_) >= AT_TIMEOUT_MS) finishAtProbe();
        break;
    case State::AT_GAP:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= AT_GAP_MS) {
            state_ = postPowerProbe_ ? State::SEND_AT_PROBE : State::SEND_AT_PROBE;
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
            atProbeAttempts_ = 0;
            Serial.println("[LTE][MODEM-START] One PWRKEY pulse complete; waiting 3 seconds for modem startup.");
            stateStartedAt_ = now;
            state_ = State::WAIT_MODEM_BOOT;
        }
        break;
    case State::WAIT_MODEM_BOOT:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= MODEM_BOOT_WAIT_MS) state_ = State::SEND_AT_PROBE;
        break;
    case State::SEND_COMMAND:
        sendCurrentCommand();
        break;
    case State::WAIT_RESPONSE:
        collectResponse();
        if (strstr(response_, "\nOK\r\n") || strstr(response_, "\nERROR\r\n") ||
            static_cast<uint32_t>(now - stateStartedAt_) >= COMMAND_TIMEOUT_MS) finishCurrentCommand();
        break;
    case State::COMMAND_GAP:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= COMMAND_GAP_MS) state_ = State::SEND_COMMAND;
        break;
    case State::COMPLETE:
    case State::FAILED:
        break;
    }
}

} // namespace fleet
