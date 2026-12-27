#include "app/lte_diagnostic.hpp"

#include <cstring>

namespace fleet {
namespace {

constexpr uint8_t MODEM_RX_PIN = 5;               // ESP32 RX <- modem TX
constexpr uint8_t MODEM_TX_PIN = 4;               // ESP32 TX -> modem RX
constexpr uint8_t MODEM_DTR_PIN = 7;              // LOW keeps modem awake
constexpr uint8_t MODEM_POWER_SAVE_MODE_PIN = 42; // HIGH disables power-save
constexpr uint32_t MODEM_BAUD = 115200;
constexpr uint32_t STARTUP_SETTLE_MS = 1000;
constexpr uint32_t COMMAND_TIMEOUT_MS = 3000;
constexpr uint32_t COMMAND_GAP_MS = 350;

// Read-only status queries. Deliberately exclude operator selection,
// APN writes, PDP activation, SIM identifiers, PWRKEY, and modem RESET.
constexpr const char* COMMANDS[] = {
    "AT+CPIN?",
    "AT+CSQ",
    "AT+COPS?",
    "AT+CEREG?",
    "AT+CGREG?",
    "AT+CGATT?",
    "AT+CGDCONT?"
};

} // namespace

void LteDiagnostic::begin() {
    pinMode(MODEM_POWER_SAVE_MODE_PIN, OUTPUT);
    digitalWrite(MODEM_POWER_SAVE_MODE_PIN, HIGH);
    pinMode(MODEM_DTR_PIN, OUTPUT);
    digitalWrite(MODEM_DTR_PIN, LOW);

    // Do not touch PWRKEY, RESET, or the GNSS shield wake/strapping pin.
    Serial1.begin(MODEM_BAUD, SERIAL_8N1, MODEM_RX_PIN, MODEM_TX_PIN);
    Serial1.setTimeout(10);

    commandIndex_ = 0;
    stateStartedAt_ = millis();
    state_ = State::WAIT_START;

    Serial.println("[LTE] Read-only SIM and cellular registration diagnostic.");
    Serial.printf("[LTE] Modem UART=Serial1 RX=GPIO%u TX=GPIO%u baud=%lu\n",
                  MODEM_RX_PIN, MODEM_TX_PIN,
                  static_cast<unsigned long>(MODEM_BAUD));
    Serial.println("[LTE] GPIO42=HIGH (power-save disabled); GPIO7=DTR LOW.");
    Serial.println("[LTE] No APN changes, operator lock, data-session activation, PWRKEY, or RESET.");
    Serial.println("[LTE] Queries: CPIN, CSQ, COPS, CEREG, CGREG, CGATT, CGDCONT.");
    Serial.println("[SAFETY] GPIO21 RELAY_CTRL remains forced LOW/OFF.");
}

void LteDiagnostic::sendCurrentCommand() {
    while (Serial1.available()) (void)Serial1.read();
    memset(response_, 0, sizeof(response_));
    responseLength_ = 0;

    Serial.printf("[LTE][TX][%u/%u] %s\n",
                  static_cast<unsigned>(commandIndex_ + 1),
                  static_cast<unsigned>(COMMAND_COUNT),
                  COMMANDS[commandIndex_]);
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
        Serial.println("[LTE][SUMMARY] Interpret CPIN/CSQ/COPS/CEREG/CGREG/CGATT before any APN or operator changes.");
        Serial.println("[LTE][LIMIT] No packet-data session or internet connectivity was tested.");
        Serial.println("[SAFETY] GPIO21 remains LOW/OFF; PWRKEY and RESET were not used.");
        return;
    }

    stateStartedAt_ = millis();
    state_ = State::COMMAND_GAP;
}

void LteDiagnostic::update() {
    const uint32_t now = millis();

    switch (state_) {
    case State::WAIT_START:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= STARTUP_SETTLE_MS) {
            state_ = State::SEND_COMMAND;
        }
        break;

    case State::SEND_COMMAND:
        sendCurrentCommand();
        break;

    case State::WAIT_RESPONSE:
        collectResponse();
        if (strstr(response_, "\nOK\r\n") != nullptr ||
            strstr(response_, "\nERROR\r\n") != nullptr ||
            static_cast<uint32_t>(now - stateStartedAt_) >= COMMAND_TIMEOUT_MS) {
            finishCurrentCommand();
        }
        break;

    case State::COMMAND_GAP:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= COMMAND_GAP_MS) {
            state_ = State::SEND_COMMAND;
        }
        break;

    case State::COMPLETE:
        break;
    }
}

} // namespace fleet
