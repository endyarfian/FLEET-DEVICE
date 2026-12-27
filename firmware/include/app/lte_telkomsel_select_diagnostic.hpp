#pragma once
#include <Arduino.h>
namespace fleet {
class LteTelkomselSelectDiagnostic {
public:
    void begin();
    void update();
private:
    enum class State : uint8_t {
        STARTUP, SEND_AT, WAIT_AT, AT_GAP, SEND_SELECT, WAIT_SELECT,
        SELECT_SETTLE, SEND_COPS, WAIT_COPS, SEND_CEREG, WAIT_CEREG,
        POLL_GAP, SEND_AUTO, WAIT_AUTO, AUTO_SETTLE,
        SEND_AUTO_COPS, WAIT_AUTO_COPS, SEND_AUTO_CEREG, WAIT_AUTO_CEREG,
        COMPLETE, FAILED
    };
    void clearResponse();
    void collectResponse();
    void sendCommand(const char* command, State waitState);
    bool responseOk() const;
    bool responseError() const;
    void beginRollback(const char* reason);
    static constexpr size_t RESPONSE_CAPACITY = 2048;
    static constexpr uint8_t AT_PROBE_LIMIT = 10;
    char response_[RESPONSE_CAPACITY] = {};
    size_t responseLength_ = 0;
    uint8_t atProbeAttempts_ = 0;
    uint8_t pollAttempts_ = 0;
    bool telkomselSelected_ = false;
    bool epsRegistered_ = false;
    bool autoModeRestored_ = false;
    uint32_t stateStartedAt_ = 0;
    uint32_t selectionStartedAt_ = 0;
    State state_ = State::STARTUP;
};
}
