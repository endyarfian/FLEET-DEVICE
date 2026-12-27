#include "app/lte_operator_scan_diagnostic.hpp"

#include <cstring>

namespace fleet {
namespace {
constexpr uint8_t MODEM_RX_PIN = 5;
constexpr uint8_t MODEM_TX_PIN = 4;
constexpr uint8_t MODEM_DTR_PIN = 7;
constexpr uint8_t MODEM_POWER_SAVE_MODE_PIN = 42;
constexpr uint32_t MODEM_BAUD = 115200;
constexpr uint32_t STARTUP_SETTLE_MS = 1500;
constexpr uint32_t AT_TIMEOUT_MS = 1500;
constexpr uint32_t AT_GAP_MS = 300;
constexpr uint32_t OPERATOR_SCAN_TIMEOUT_MS = 75000;
constexpr uint32_t COMMAND_GAP_MS = 350;
}

void LteOperatorScanDiagnostic::begin() {
    pinMode(MODEM_POWER_SAVE_MODE_PIN, OUTPUT);
    digitalWrite(MODEM_POWER_SAVE_MODE_PIN, HIGH);
    pinMode(MODEM_DTR_PIN, OUTPUT);
    digitalWrite(MODEM_DTR_PIN, LOW);

    // Deliberately do not configure or pulse PWRKEY/RESET.
    Serial1.begin(MODEM_BAUD, SERIAL_8N1, MODEM_RX_PIN, MODEM_TX_PIN);
    Serial1.setTimeout(10);

    atProbeAttempts_ = 0;
    stateStartedAt_ = millis();
    state_ = State::STARTUP;

    Serial.println("[LTE-OPSCAN] Read-only operator availability scan.");
    Serial.printf("[LTE-OPSCAN] UART=Serial1 RX=GPIO%u TX=GPIO%u baud=%lu\n",
                  MODEM_RX_PIN, MODEM_TX_PIN, static_cast<unsigned long>(MODEM_BAUD));
    Serial.println("[LTE-OPSCAN] GPIO42=HIGH; GPIO7/DTR=LOW.");
    Serial.println("[LTE-OPSCAN] AT+COPS=? only; no operator selection/lock, deregistration, APN/PDP change, or data session.");
    Serial.println("[LTE-OPSCAN] AT preflight has no automatic PWRKEY fallback; no PWRKEY or RESET access.");
    Serial.println("[LTE-OPSCAN][NOTE] Network scan may take up to about 60 seconds and can temporarily affect service.");
    Serial.println("[SAFETY] GPIO21 RELAY_CTRL remains forced LOW/OFF.");
}

void LteOperatorScanDiagnostic::clearResponse() {
    memset(response_, 0, sizeof(response_));
    responseLength_ = 0;
}

void LteOperatorScanDiagnostic::collectResponse() {
    while (Serial1.available() && responseLength_ < sizeof(response_) - 1) {
        const int value = Serial1.read();
        if (value < 0) break;
        response_[responseLength_++] = static_cast<char>(value);
    }
    response_[responseLength_] = '\0';
}

void LteOperatorScanDiagnostic::sendScan() {
    while (Serial1.available()) (void)Serial1.read();
    clearResponse();
    Serial.println("[LTE-OPSCAN][TX] AT+COPS=?");
    Serial1.print("AT+COPS=?\r\n");
    stateStartedAt_ = millis();
    state_ = State::WAIT_SCAN;
}

void LteOperatorScanDiagnostic::finishScan() {
    Serial.println("[LTE-OPSCAN][RAW-BEGIN]");
    Serial.print(responseLength_ ? response_ : "<no response>\r\n");
    Serial.println("[LTE-OPSCAN][RAW-END]");

    const bool gotOk = strstr(response_, "\nOK\r\n") != nullptr ||
                       strcmp(response_, "OK") == 0;
    const bool gotError = strstr(response_, "\nERROR\r\n") != nullptr ||
                          strstr(response_, "+CME ERROR:") != nullptr;

    if (gotOk) {
        if (strstr(response_, "51010") != nullptr) {
            Serial.println("[LTE-OPSCAN][TELKOMSEL] PLMN 51010 FOUND in operator scan.");
            Serial.println("[LTE-OPSCAN][NEXT] Inspect the tuple status: 1=available, 2=current, 3=forbidden.");
        } else {
            Serial.println("[LTE-OPSCAN][TELKOMSEL] PLMN 51010 NOT FOUND in this scan result.");
            Serial.println("[LTE-OPSCAN][NOTE] Not found does not prove permanent unavailability; scan is location/time dependent.");
        }
        Serial.println("[LTE-OPSCAN][RESULT] Scan command completed with OK.");
        state_ = State::COMPLETE;
    } else if (gotError) {
        Serial.println("[LTE-OPSCAN][RESULT] MODEM_ERROR; inspect raw response above.");
        state_ = State::FAILED;
    } else {
        Serial.println("[LTE-OPSCAN][RESULT] TIMEOUT_OR_INCOMPLETE; inspect raw response above.");
        state_ = State::FAILED;
    }

    Serial.println("[LTE-OPSCAN][SAFETY] No operator selection was issued; GPIO21 remains LOW/OFF; no PWRKEY/RESET.");
}

void LteOperatorScanDiagnostic::update() {
    const uint32_t now = millis();
    switch (state_) {
    case State::STARTUP:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= STARTUP_SETTLE_MS) {
            state_ = State::SEND_AT;
        }
        break;

    case State::SEND_AT:
        while (Serial1.available()) (void)Serial1.read();
        clearResponse();
        Serial.printf("[LTE-OPSCAN][AT] Probe %u/%u\n",
                      static_cast<unsigned>(atProbeAttempts_ + 1),
                      static_cast<unsigned>(AT_PROBE_LIMIT));
        Serial1.print("AT\r\n");
        stateStartedAt_ = now;
        state_ = State::WAIT_AT;
        break;

    case State::WAIT_AT:
        collectResponse();
        if (strstr(response_, "\nOK\r\n") != nullptr || strcmp(response_, "OK") == 0) {
            Serial.println("[LTE-OPSCAN][AT] PASS; modem UART responsive.");
            stateStartedAt_ = now;
            state_ = State::SEND_SCAN;
        } else if (strstr(response_, "\nERROR\r\n") != nullptr ||
                   static_cast<uint32_t>(now - stateStartedAt_) >= AT_TIMEOUT_MS) {
            ++atProbeAttempts_;
            if (atProbeAttempts_ >= AT_PROBE_LIMIT) {
                Serial.println("[LTE-OPSCAN][FATAL] No AT response after 10 probes; stopping without PWRKEY/RESET.");
                Serial.println("[SAFETY] GPIO21 remains LOW/OFF.");
                state_ = State::FAILED;
            } else {
                stateStartedAt_ = now;
                state_ = State::AT_GAP;
            }
        }
        break;

    case State::AT_GAP:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= AT_GAP_MS) state_ = State::SEND_AT;
        break;

    case State::SEND_SCAN:
        if (static_cast<uint32_t>(now - stateStartedAt_) >= COMMAND_GAP_MS) sendScan();
        break;

    case State::WAIT_SCAN:
        collectResponse();
        if (strstr(response_, "\nOK\r\n") != nullptr ||
            strstr(response_, "\nERROR\r\n") != nullptr ||
            strstr(response_, "+CME ERROR:") != nullptr) {
            finishScan();
        } else if (static_cast<uint32_t>(now - stateStartedAt_) >= OPERATOR_SCAN_TIMEOUT_MS) {
            Serial.println("[LTE-OPSCAN][TIMEOUT] AT+COPS=? exceeded 75 seconds.");
            finishScan();
        }
        break;

    case State::COMPLETE:
    case State::FAILED:
        break;
    }
}

} // namespace fleet
