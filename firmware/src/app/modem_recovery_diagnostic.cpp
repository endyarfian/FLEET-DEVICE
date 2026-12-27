#include "app/modem_recovery_diagnostic.hpp"
#include <cstring>

namespace fleet {
namespace {
constexpr uint8_t MODEM_RX_PIN = 5;
constexpr uint8_t MODEM_TX_PIN = 4;
constexpr uint8_t MODEM_DTR_PIN = 7;
constexpr uint8_t MODEM_PWRKEY_PIN = 46;
constexpr uint8_t MODEM_POWER_SAVE_PIN = 42;
constexpr uint8_t GNSS_SHIELD_WAKE_PIN = 0;
constexpr uint32_t MODEM_BAUD = 115200;
constexpr uint32_t STARTUP_SETTLE_MS = 1500;
constexpr uint32_t AT_TIMEOUT_MS = 1500;
constexpr uint32_t INTER_PROBE_GAP_MS = 300;
constexpr uint32_t PWRKEY_PREPARE_MS = 100;
constexpr uint32_t PWRKEY_HIGH_MS = 100;
constexpr uint32_t MODEM_BOOT_WAIT_MS = 3000;
}
void ModemRecoveryDiagnostic::begin() {
    // Keep the modem awake and restore the external GNSS shield wake request.
    pinMode(MODEM_POWER_SAVE_PIN, OUTPUT);
    digitalWrite(MODEM_POWER_SAVE_PIN, HIGH);
    pinMode(MODEM_DTR_PIN, OUTPUT);
    digitalWrite(MODEM_DTR_PIN, LOW);
    pinMode(GNSS_SHIELD_WAKE_PIN, OUTPUT);
    digitalWrite(GNSS_SHIELD_WAKE_PIN, HIGH);

    // LilyGO Standard-series PWRKEY idle level. A single pulse is deferred
    // until ten initial AT probes have failed.
    pinMode(MODEM_PWRKEY_PIN, OUTPUT);
    digitalWrite(MODEM_PWRKEY_PIN, LOW);

    Serial1.begin(MODEM_BAUD, SERIAL_8N1, MODEM_RX_PIN, MODEM_TX_PIN);
    Serial1.setTimeout(10);

    initialAttempts_ = 0;
    postAttempts_ = 0;
    stateStartedAt_ = millis();
    state_ = State::STARTUP;

    Serial.println("[MODEM-RECOVERY] Controlled A7670X recovery started.");
    Serial.println("[MODEM-RECOVERY] UART Serial1 RX=GPIO5 TX=GPIO4 115200.");
    Serial.println("[MODEM-RECOVERY] GPIO42=HIGH; GPIO7 DTR=LOW; GPIO0 shield wake=HIGH.");
    Serial.println("[MODEM-RECOVERY] Initial AT probes: maximum 10.");
    Serial.println("[MODEM-RECOVERY][WARNING] If all initial probes fail, one PWRKEY toggle pulse will be issued.");
    Serial.println("[MODEM-RECOVERY] After that pulse: 3s boot wait, then maximum 10 AT probes.");
    Serial.println("[MODEM-RECOVERY] No RESET, no second PWRKEY pulse, no operator/APN/PDP/TLS commands.");
    Serial.println("[SAFETY] GPIO21 RELAY_CTRL remains forced LOW/OFF.");
}
void ModemRecoveryDiagnostic::clearResponse() {
    memset(response_, 0, sizeof(response_));
    responseLength_ = 0;
}
void ModemRecoveryDiagnostic::collectResponse() {
    while (Serial1.available() && responseLength_ < sizeof(response_) - 1) {
        const int value = Serial1.read();
        if (value < 0) break;
        response_[responseLength_++] = static_cast<char>(value);
    }
    response_[responseLength_] = '\0';
}
bool ModemRecoveryDiagnostic::responseIsOk() const {
    return strstr(response_, "\nOK\r\n") != nullptr ||
           strcmp(response_, "OK") == 0 ||
           (responseLength_ >= 4 && strcmp(response_ + responseLength_ - 4, "OK\r\n") == 0);
}
void ModemRecoveryDiagnostic::sendAt(bool postPower) {
    while (Serial1.available()) (void)Serial1.read();
    clearResponse();
    if (postPower) {
        ++postAttempts_;
        Serial.printf("[MODEM-RECOVERY][POST-POWER] AT probe %u/%u\n",
                      unsigned(postAttempts_), unsigned(MAX_PROBES));
    } else {
        ++initialAttempts_;
        Serial.printf("[MODEM-RECOVERY][INITIAL] AT probe %u/%u\n",
                      unsigned(initialAttempts_), unsigned(MAX_PROBES));
    }
    Serial1.print("AT\r\n");
    stateStartedAt_ = millis();
    state_ = postPower ? State::WAIT_POST_AT : State::WAIT_INITIAL_AT;
}
void ModemRecoveryDiagnostic::finishAt(bool postPower) {
    Serial.printf("[MODEM-RECOVERY][RX] %s\n", responseLength_ ? response_ : "<no UART response>");
    if (responseIsOk()) {
        Serial.printf("[MODEM-RECOVERY][RESULT] %s AT PASS; modem responds.\n",
                      postPower ? "Post-PWRKEY" : "Initial");
        Serial.println("[MODEM-RECOVERY][LIMIT] This confirms AT responsiveness only; SIM, LTE, data, TLS and MQTT were not tested.");
        Serial.println("[SAFETY] GPIO0 remains HIGH; GPIO21 remains LOW/OFF; no RESET was sent.");
        state_ = State::COMPLETE;
        return;
    }

    Serial.printf("[MODEM-RECOVERY][RESULT] %s AT probe did not return OK.\n",
                  postPower ? "Post-PWRKEY" : "Initial");
    if (postPower) {
        if (postAttempts_ >= MAX_PROBES) {
            Serial.println("[MODEM-RECOVERY][FATAL] No AT response after the single PWRKEY pulse. Stopping; no further power cycling.");
            Serial.println("[SAFETY] GPIO0 remains HIGH; GPIO21 remains LOW/OFF; no RESET.");
            state_ = State::FAILED;
        } else {
            stateStartedAt_ = millis();
            state_ = State::POST_GAP;
        }
    } else if (initialAttempts_ >= MAX_PROBES) {
        Serial.println("[MODEM-RECOVERY] Initial AT attempts exhausted; starting the one authorized vendor PWRKEY sequence.");
        digitalWrite(MODEM_PWRKEY_PIN, LOW);
        stateStartedAt_ = millis();
        state_ = State::PWRKEY_PREPARE;
    } else {
        stateStartedAt_ = millis();
        state_ = State::INITIAL_GAP;
    }
}
void ModemRecoveryDiagnostic::update() {
    const uint32_t now = millis();
    switch (state_) {
    case State::STARTUP:
        if (now - stateStartedAt_ >= STARTUP_SETTLE_MS) sendAt(false);
        break;
    case State::SEND_INITIAL_AT:
        sendAt(false);
        break;
    case State::WAIT_INITIAL_AT:
        collectResponse();
        if (responseIsOk() || strstr(response_, "\nERROR\r\n") ||
            now - stateStartedAt_ >= AT_TIMEOUT_MS) finishAt(false);
        break;
    case State::INITIAL_GAP:
        if (now - stateStartedAt_ >= INTER_PROBE_GAP_MS) sendAt(false);
        break;
    case State::PWRKEY_PREPARE:
        if (now - stateStartedAt_ >= PWRKEY_PREPARE_MS) {
            digitalWrite(MODEM_PWRKEY_PIN, HIGH);
            Serial.println("[MODEM-RECOVERY][PWRKEY] HIGH phase started (100ms).");
            stateStartedAt_ = now;
            state_ = State::PWRKEY_HIGH;
        }
        break;
    case State::PWRKEY_HIGH:
        if (now - stateStartedAt_ >= PWRKEY_HIGH_MS) {
            digitalWrite(MODEM_PWRKEY_PIN, LOW);
            Serial.println("[MODEM-RECOVERY][PWRKEY] Single pulse complete; pin returned LOW.");
            stateStartedAt_ = now;
            state_ = State::MODEM_BOOT_WAIT;
        }
        break;
    case State::MODEM_BOOT_WAIT:
        if (now - stateStartedAt_ >= MODEM_BOOT_WAIT_MS) {
            Serial.println("[MODEM-RECOVERY] Boot wait complete; beginning bounded AT probes.");
            sendAt(true);
        }
        break;
    case State::SEND_POST_AT:
        sendAt(true);
        break;
    case State::WAIT_POST_AT:
        collectResponse();
        if (responseIsOk() || strstr(response_, "\nERROR\r\n") ||
            now - stateStartedAt_ >= AT_TIMEOUT_MS) finishAt(true);
        break;
    case State::POST_GAP:
        if (now - stateStartedAt_ >= INTER_PROBE_GAP_MS) sendAt(true);
        break;
    case State::COMPLETE:
    case State::FAILED:
        break;
    }
}
}
