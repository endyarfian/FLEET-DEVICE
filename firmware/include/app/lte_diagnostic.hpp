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
        SEND_COMMAND,
        WAIT_RESPONSE,
        COMMAND_GAP,
        COMPLETE
    };

    void sendCurrentCommand();
    void collectResponse();
    void finishCurrentCommand();

    static constexpr size_t RESPONSE_CAPACITY = 768;
    static constexpr uint8_t COMMAND_COUNT = 7;
    char response_[RESPONSE_CAPACITY] = {};
    size_t responseLength_ = 0;
    uint8_t commandIndex_ = 0;
    uint32_t stateStartedAt_ = 0;
    State state_ = State::WAIT_START;
};

} // namespace fleet
