#pragma once
#include <Arduino.h>

namespace fleet {

class LteOperatorScanDiagnostic {
public:
    void begin();
    void update();

private:
    enum class State : uint8_t {
        STARTUP, SEND_AT, WAIT_AT, AT_GAP, SEND_SCAN, WAIT_SCAN, COMPLETE, FAILED
    };

    void clearResponse();
    void collectResponse();
    void sendScan();
    void finishScan();

    static constexpr size_t RESPONSE_CAPACITY = 8192;
    static constexpr uint8_t AT_PROBE_LIMIT = 10;
    char response_[RESPONSE_CAPACITY] = {};
    size_t responseLength_ = 0;
    uint8_t atProbeAttempts_ = 0;
    uint32_t stateStartedAt_ = 0;
    State state_ = State::STARTUP;
};

} // namespace fleet
