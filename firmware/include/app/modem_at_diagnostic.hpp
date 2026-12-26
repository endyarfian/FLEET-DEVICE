#pragma once

#include <Arduino.h>

namespace fleet {

class ModemAtDiagnostic {
public:
    void begin();
    void update();

private:
    enum class State : uint8_t {
        WAIT_BEFORE_FIRST_AT,
        SEND_AT,
        WAIT_RESPONSE,
        GAP_BETWEEN_AT,
        PWRKEY_PREPARE,
        PWRKEY_PULSE,
        WAIT_AFTER_POWER_ON,
        SEND_POST_POWER_AT,
        SEND_ATI,
        SEND_SIMCOMATI,
        COMPLETE,
        FAILED
    };

    void sendCommand(const char* command, uint32_t timeoutMs);
    void collectResponse();
    bool responseIsOk() const;
    void finishCommand();

    State state_ = State::WAIT_BEFORE_FIRST_AT;
    uint32_t stateStartedAt_ = 0;
    uint32_t responseTimeoutMs_ = 1500;
    uint8_t probeAttempts_ = 0;
    bool powerKeyUsed_ = false;
    bool postPowerProbe_ = false;
    char activeCommand_[24] = {};
    char response_[1024] = {};
    size_t responseLength_ = 0;
};

} // namespace fleet
