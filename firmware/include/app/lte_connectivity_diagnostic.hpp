#pragma once
#include <Arduino.h>
namespace fleet { class LteConnectivityDiagnostic { public: void begin(); void update(); private:
enum class State:uint8_t{STARTUP,SEND_AT,WAIT_AT,AT_GAP,NET_QUERY,NET_ACK,DNS_GAP,DNS_WAIT,TCP_WAIT,CLOSE_WAIT,COMPLETE,FAILED};
void clear();void read();void send(const char*,State,uint32_t);bool dns();void fail(const char*);
char buf_[1536]={};size_t len_=0;char ip_[48]={};uint8_t attempts_=0;uint32_t started_=0,timeout_=0;State state_=State::STARTUP;};}