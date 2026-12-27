#include "app/ssl_cfg_single_probe_diagnostic.hpp"

#include <cstring>

namespace fleet {

void SslCfgSingleProbeDiagnostic::clearRx() {
    memset(rx_, 0, sizeof(rx_));
    rxLen_ = 0;
}

void SslCfgSingleProbeDiagnostic::readRx() {
    while (Serial1.available() && rxLen_ < sizeof(rx_) - 1) {
        const int value = Serial1.read();
        if (value < 0) break;
        rx_[rxLen_++] = static_cast<char>(value);
    }
    rx_[rxLen_] = '\0';
}

void SslCfgSingleProbeDiagnostic::printRaw(const char* label) {
    Serial.printf("[CSSLCFG-ONE][%s] %u byte(s)\n", label, static_cast<unsigned>(rxLen_));
    if (rxLen_ == 0) {
        Serial.println("[CSSLCFG-ONE][RAW] <no UART data received>");
        return;
    }
    Serial.println("[CSSLCFG-ONE][RAW-BEGIN]");
    Serial.write(reinterpret_cast<const uint8_t*>(rx_), rxLen_);
    if (rx_[rxLen_ - 1] != '\n') Serial.println();
    Serial.println("[CSSLCFG-ONE][RAW-END]");
}

void SslCfgSingleProbeDiagnostic::begin() {
    pinMode(MODEM_PS_CTRL, OUTPUT);
    digitalWrite(MODEM_PS_CTRL, HIGH);

    pinMode(MODEM_DTR, OUTPUT);
    digitalWrite(MODEM_DTR, LOW);

    Serial1.begin(115200, SERIAL_8N1, MODEM_RX, MODEM_TX);
    Serial1.setTimeout(10);

    clearRx();
    atAttempts_ = 0;
    startedAt_ = millis();
    state_ = State::START;

    Serial.println("[CSSLCFG-ONE] Isolated read-only probe: AT+CSSLCFG=? only.");
    Serial.println("[CSSLCFG-ONE] AT preflight only; then one CSSLCFG test command, 15 s timeout.");
    Serial.println("[CSSLCFG-ONE] No config writes, certificate operations, TLS socket, PWRKEY or RESET.");
    Serial.println("[SAFETY] GPIO42=HIGH; DTR GPIO7=LOW; GPIO21/RELAY_CTRL remains LOW/OFF.");
}

void SslCfgSingleProbeDiagnostic::update() {
    const uint32_t now = millis();

    switch (state_) {
    case State::START:
        if (static_cast<uint32_t>(now - startedAt_) >= 1000) {
            state_ = State::AT_SEND;
        }
        break;

    case State::AT_SEND:
        clearRx();
        ++atAttempts_;
        Serial.printf("[CSSLCFG-ONE][AT][TX] Probe %u/3: AT\n", atAttempts_);
        Serial1.print("AT\r\n");
        startedAt_ = now;
        state_ = State::AT_WAIT;
        break;

    case State::AT_WAIT:
        readRx();
        if (strstr(rx_, "\nOK") || strstr(rx_, "\r\nOK") ||
            (rxLen_ >= 2 && rx_[0] == 'O' && rx_[1] == 'K')) {
            Serial.println("[CSSLCFG-ONE][AT] PASS");
            state_ = State::CSSLCFG_SEND;
        } else if (strstr(rx_, "ERROR") ||
                   static_cast<uint32_t>(now - startedAt_) >= AT_TIMEOUT_MS) {
            if (atAttempts_ >= 3) {
                printRaw("AT-PREFLIGHT-RAW");
                Serial.println("[CSSLCFG-ONE][FATAL] AT preflight failed after 3 attempts; CSSLCFG was not sent.");
                Serial.println("[CSSLCFG-ONE][SAFETY] No PWRKEY/RESET; GPIO21 remains LOW/OFF.");
                state_ = State::FAILED;
            } else {
                startedAt_ = now;
                state_ = State::AT_SEND;
            }
        }
        break;

    case State::CSSLCFG_SEND:
        clearRx();
        Serial.println("[CSSLCFG-ONE][TX] AT+CSSLCFG=?");
        Serial1.print("AT+CSSLCFG=?\r\n");
        startedAt_ = now;
        state_ = State::CSSLCFG_WAIT;
        break;

    case State::CSSLCFG_WAIT:
        readRx();
        if (strstr(rx_, "\nOK") || strstr(rx_, "\r\nOK") ||
            (rxLen_ >= 2 && rx_[0] == 'O' && rx_[1] == 'K')) {
            printRaw("RESPONSE");
            Serial.println("[CSSLCFG-ONE][RESULT] MODEM_RETURNED_OK");
            Serial.println("[CSSLCFG-ONE][LIMIT] Command response only; no TLS handshake or certificate validation.");
            state_ = State::DONE;
        } else if (strstr(rx_, "ERROR")) {
            printRaw("RESPONSE");
            Serial.println("[CSSLCFG-ONE][RESULT] MODEM_RETURNED_ERROR");
            Serial.println("[CSSLCFG-ONE][STOP] Exactly one CSSLCFG command was sent; stopping.");
            state_ = State::FAILED;
        } else if (static_cast<uint32_t>(now - startedAt_) >= CSSLCFG_TIMEOUT_MS) {
            printRaw("TIMEOUT-PARTIAL-RESPONSE");
            Serial.println("[CSSLCFG-ONE][RESULT] TIMEOUT_AFTER_15000_MS");
            Serial.println("[CSSLCFG-ONE][STOP] Exactly one CSSLCFG command was sent; no further AT command will be sent.");
            Serial.println("[CSSLCFG-ONE][SAFETY] No PWRKEY/RESET; GPIO21 remains LOW/OFF.");
            state_ = State::FAILED;
        }
        break;

    case State::DONE:
    case State::FAILED:
        break;
    }
}

} // namespace fleet
