#pragma once
#include <Arduino.h>
namespace fleet {
class TlsCapabilityDiagnostic {
public:
 void begin(); void update();
private:
 enum class State:uint8_t{START,AT_SEND,AT_WAIT,GAP,CMD_SEND,CMD_WAIT,DONE,FAILED};
 void clear(); void read(); void send(const char*,uint32_t);
 char buf_[2048]={}; size_t len_=0; uint8_t attempts_=0,index_=0;
 uint32_t started_=0,timeout_=0; State state_=State::START;
};
}