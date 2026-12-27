#pragma once
#include <Arduino.h>

namespace fleet {
class ModemRecoveryDiagnostic {
public:
    void begin();
    void update();

private:
    enum class State : uint8_t {
        STARTUP, SEND_INITIAL_AT, WAIT_INITIAL_AT, INITIAL_GAP,
        PWRKEY_PREPARE, PWRKEY_HIGH, MODEM_BOOT_WAIT,
        SEND_POST_AT, WAIT_POST_AT, POST_GAP, COMPLETE, FAILED
    };

    void sendAt(bool postPower);
    void collectResponse();
    void finishAt(bool postPower);
    bool responseIsOk() const;
    void clearResponse();

    static constexpr size_t RESPONSE_CAPACITY = 512;
    static constexpr uint8_t MAX_PROBES = 10;
    char response_[RESPONSE_CAPACITY] = {};
    size_t responseLength_ = 0;
    uint8_t initialAttempts_ = 0;
    uint8_t postAttempts_ = 0;
    uint32_t stateStartedAt_ = 0;
    State state_ = State::STARTUP;
};
}
