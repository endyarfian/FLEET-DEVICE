#pragma once
#include <Arduino.h>

namespace fleet {

class SslCfgSingleProbeDiagnostic {
public:
    void begin();
    void update();

private:
    enum class State : uint8_t {
        START,
        AT_SEND,
        AT_WAIT,
        CSSLCFG_SEND,
        CSSLCFG_WAIT,
        DONE,
        FAILED
    };

    void clearRx();
    void readRx();
    void printRaw(const char* label);

    static constexpr uint8_t MODEM_RX = 5;
    static constexpr uint8_t MODEM_TX = 4;
    static constexpr uint8_t MODEM_DTR = 7;
    static constexpr uint8_t MODEM_PS_CTRL = 42;
    static constexpr uint32_t AT_TIMEOUT_MS = 2500;
    static constexpr uint32_t CSSLCFG_TIMEOUT_MS = 15000;
    static constexpr size_t RX_BUFFER_SIZE = 4096;

    char rx_[RX_BUFFER_SIZE] = {};
    size_t rxLen_ = 0;
    uint8_t atAttempts_ = 0;
    uint32_t startedAt_ = 0;
    State state_ = State::START;
};

} // namespace fleet
