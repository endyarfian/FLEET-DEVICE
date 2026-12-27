#pragma once

#include <Arduino.h>

namespace fleet {

class LteDiagnostic {
public:
    void begin();
    void update();

private:
    enum class State : uint8_t {
        WAIT_START,
        SEND_AT_PROBE,
        WAIT_AT_RESPONSE,
        AT_GAP,
        PWRKEY_PREPARE,
        PWRKEY_PULSE,
        WAIT_MODEM_BOOT,
        SEND_COMMAND,
        WAIT_RESPONSE,
        COMMAND_GAP,
        COMPLETE,
        FAILED
    };

    void sendAtProbe();
    void sendCurrentCommand();
    void collectResponse();
    void finishAtProbe();
    void finishCurrentCommand();

    static constexpr size_t RESPONSE_CAPACITY = 768;
    static constexpr uint8_t COMMAND_COUNT = 11;
    static constexpr uint8_t AT_PROBE_LIMIT = 10;
    char response_[RESPONSE_CAPACITY] = {};
    size_t responseLength_ = 0;
    uint8_t commandIndex_ = 0;
    uint8_t atProbeAttempts_ = 0;
    uint32_t stateStartedAt_ = 0;
    bool powerKeyUsed_ = false;
    bool postPowerProbe_ = false;
    State state_ = State::WAIT_START;
};

} // namespace fleet
