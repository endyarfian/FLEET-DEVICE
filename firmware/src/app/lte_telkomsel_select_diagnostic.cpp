#include "app/lte_telkomsel_select_diagnostic.hpp"
#include <cstring>
#include <cstdio>

namespace fleet {
namespace {
constexpr uint8_t MODEM_RX_PIN=5, MODEM_TX_PIN=4, MODEM_DTR_PIN=7, MODEM_POWER_SAVE_MODE_PIN=42;
constexpr uint32_t MODEM_BAUD=115200, STARTUP_MS=1500, AT_TIMEOUT_MS=1500, AT_GAP_MS=300;
constexpr uint32_t SELECT_TIMEOUT_MS=180000, REGISTRATION_WINDOW_MS=120000;
constexpr uint32_t QUERY_TIMEOUT_MS=6000, POLL_INTERVAL_MS=10000, AUTO_TIMEOUT_MS=60000, AUTO_SETTLE_MS=3000;
}
void LteTelkomselSelectDiagnostic::begin() {
    pinMode(MODEM_POWER_SAVE_MODE_PIN,OUTPUT); digitalWrite(MODEM_POWER_SAVE_MODE_PIN,HIGH);
    pinMode(MODEM_DTR_PIN,OUTPUT); digitalWrite(MODEM_DTR_PIN,LOW);
    // This diagnostic never configures or pulses PWRKEY/RESET.
    Serial1.begin(MODEM_BAUD,SERIAL_8N1,MODEM_RX_PIN,MODEM_TX_PIN); Serial1.setTimeout(10);
    atProbeAttempts_=0; pollAttempts_=0; telkomselSelected_=false; epsRegistered_=false; autoModeRestored_=false;
    stateStartedAt_=millis(); state_=State::STARTUP;
    Serial.println("[LTE-TSEL] Controlled manual operator-selection diagnostic.");
    Serial.println("[LTE-TSEL] Target PLMN 51010 (Telkomsel); command: AT+COPS=1,2,\"51010\".");
    Serial.println("[LTE-TSEL] No access-technology restriction; modem may select available Telkomsel RAT.");
    Serial.println("[LTE-TSEL] If Telkomsel is not selected AND EPS registered within 120s, request AT+COPS=0 rollback.");
    Serial.println("[LTE-TSEL] No APN/PDP writes, no data sockets, no PWRKEY/RESET, no GNSS GPIO changes.");
    Serial.println("[LTE-TSEL][WARNING] Current XL/CMLink service may be interrupted.");
    Serial.println("[SAFETY] GPIO21 RELAY_CTRL remains forced LOW/OFF.");
}
void LteTelkomselSelectDiagnostic::clearResponse(){ memset(response_,0,sizeof(response_)); responseLength_=0; }
void LteTelkomselSelectDiagnostic::collectResponse(){
    while(Serial1.available() && responseLength_<sizeof(response_)-1){ int v=Serial1.read(); if(v<0) break; response_[responseLength_++]=static_cast<char>(v); }
    response_[responseLength_]='\0';
}
bool LteTelkomselSelectDiagnostic::responseOk() const {
    return strstr(response_,"\nOK\r\n") || strcmp(response_,"OK")==0 ||
           (responseLength_>=4 && strcmp(response_+responseLength_-4,"OK\r\n")==0);
}
bool LteTelkomselSelectDiagnostic::responseError() const {
    return strstr(response_,"\nERROR\r\n") || strstr(response_,"+CME ERROR:") || strstr(response_,"+CMS ERROR:");
}
void LteTelkomselSelectDiagnostic::sendCommand(const char* command,State waitState){
    while(Serial1.available()) (void)Serial1.read();
    clearResponse(); Serial.printf("[LTE-TSEL][TX] %s\n",command);
    Serial1.print(command); Serial1.print("\r\n");
    stateStartedAt_=millis(); state_=waitState;
}
void LteTelkomselSelectDiagnostic::beginRollback(const char* reason){
    Serial.printf("[LTE-TSEL][ROLLBACK] %s\n",reason);
    state_=State::SEND_AUTO;
}
void LteTelkomselSelectDiagnostic::update(){
    const uint32_t now=millis();
    switch(state_){
    case State::STARTUP:
        if(now-stateStartedAt_>=STARTUP_MS) state_=State::SEND_AT;
        break;
    case State::SEND_AT:
        while(Serial1.available()) (void)Serial1.read();
        clearResponse(); Serial.printf("[LTE-TSEL][AT] Probe %u/%u\n",unsigned(atProbeAttempts_+1),unsigned(AT_PROBE_LIMIT));
        Serial1.print("AT\r\n"); stateStartedAt_=now; state_=State::WAIT_AT;
        break;
    case State::WAIT_AT:
        collectResponse();
        if(responseOk()){ Serial.println("[LTE-TSEL][AT] PASS."); state_=State::SEND_SELECT; }
        else if(responseError() || now-stateStartedAt_>=AT_TIMEOUT_MS){
            if(++atProbeAttempts_>=AT_PROBE_LIMIT){ Serial.println("[LTE-TSEL][FATAL] No AT response after 10 probes; selection not attempted. No PWRKEY/RESET."); state_=State::FAILED; }
            else { stateStartedAt_=now; state_=State::AT_GAP; }
        }
        break;
    case State::AT_GAP:
        if(now-stateStartedAt_>=AT_GAP_MS) state_=State::SEND_AT;
        break;
    case State::SEND_SELECT:
        sendCommand("AT+COPS=1,2,\"51010\"",State::WAIT_SELECT);
        Serial.println("[LTE-TSEL][SELECT] Waiting up to 180s for modem completion.");
        break;
    case State::WAIT_SELECT:
        collectResponse();
        if(responseOk()){
            Serial.println("[LTE-TSEL][SELECT] Modem accepted manual selection command.");
            selectionStartedAt_=now; pollAttempts_=0; stateStartedAt_=now; state_=State::SELECT_SETTLE;
        } else if(responseError()){
            Serial.println("[LTE-TSEL][SELECT][ERROR] Modem rejected selection; raw response:");
            Serial.print(response_); beginRollback("selection command returned modem error");
        } else if(now-stateStartedAt_>=SELECT_TIMEOUT_MS){
            Serial.println("[LTE-TSEL][SELECT][TIMEOUT] No terminal response within 180s; raw response:");
            Serial.print(response_); beginRollback("selection command timed out");
        }
        break;
    case State::SELECT_SETTLE:
        if(now-stateStartedAt_>=3000) state_=State::SEND_COPS;
        break;
    case State::SEND_COPS:
        sendCommand("AT+COPS?",State::WAIT_COPS); break;
    case State::WAIT_COPS:
        collectResponse();
        if(responseOk()){
            Serial.println("[LTE-TSEL][COPS][RAW-BEGIN]"); Serial.print(response_); Serial.println("[LTE-TSEL][COPS][RAW-END]");
            telkomselSelected_=(strstr(response_,"+COPS:") && strstr(response_,"51010"));
            Serial.printf("[LTE-TSEL][COPS] PLMN 51010 %s.\n",telkomselSelected_?"selected":"not confirmed");
            state_=State::SEND_CEREG;
        } else if(responseError() || now-stateStartedAt_>=QUERY_TIMEOUT_MS){
            Serial.println("[LTE-TSEL][COPS] Query failed/timed out."); telkomselSelected_=false; state_=State::SEND_CEREG;
        }
        break;
    case State::SEND_CEREG:
        sendCommand("AT+CEREG?",State::WAIT_CEREG); break;
    case State::WAIT_CEREG:
        collectResponse();
        if(responseOk()){
            Serial.println("[LTE-TSEL][CEREG][RAW-BEGIN]"); Serial.print(response_); Serial.println("[LTE-TSEL][CEREG][RAW-END]");
            unsigned mode=99,stat=99; const char* p=strstr(response_,"+CEREG:");
            if(p && sscanf(p,"+CEREG: %u,%u",&mode,&stat)==2) epsRegistered_=(stat==1 || stat==5);
            else epsRegistered_=false;
            Serial.printf("[LTE-TSEL][CEREG] EPS status=%u; %s.\n",stat,epsRegistered_?"registered":"not registered");
            if(telkomselSelected_ && epsRegistered_){
                Serial.println("[LTE-TSEL][RESULT] PASS — Telkomsel PLMN 51010 selected and EPS registered.");
                Serial.println("[LTE-TSEL][LIMIT] Packet attachment, PDP, DNS, internet, TLS and MQTT not tested.");
                Serial.println("[SAFETY] GPIO21 remains LOW/OFF; no PWRKEY/RESET."); state_=State::COMPLETE;
            } else if(now-selectionStartedAt_>=REGISTRATION_WINDOW_MS){
                beginRollback("Telkomsel not selected and EPS-registered within 120s");
            } else { stateStartedAt_=now; state_=State::POLL_GAP; }
        } else if(responseError() || now-stateStartedAt_>=QUERY_TIMEOUT_MS){
            if(now-selectionStartedAt_>=REGISTRATION_WINDOW_MS) beginRollback("CEREG query failed until registration timeout");
            else { stateStartedAt_=now; state_=State::POLL_GAP; }
        }
        break;
    case State::POLL_GAP:
        if(now-stateStartedAt_>=POLL_INTERVAL_MS) state_=State::SEND_COPS;
        break;
    case State::SEND_AUTO:
        sendCommand("AT+COPS=0",State::WAIT_AUTO);
        Serial.println("[LTE-TSEL][ROLLBACK] Requesting automatic operator selection."); break;
    case State::WAIT_AUTO:
        collectResponse();
        if(responseOk()){
            autoModeRestored_=true; Serial.println("[LTE-TSEL][ROLLBACK] AT+COPS=0 accepted.");
            stateStartedAt_=now; state_=State::AUTO_SETTLE;
        } else if(responseError() || now-stateStartedAt_>=AUTO_TIMEOUT_MS){
            Serial.println("[LTE-TSEL][ROLLBACK][ERROR] Automatic selection not confirmed; raw response:");
            Serial.print(response_); state_=State::FAILED;
        }
        break;
    case State::AUTO_SETTLE:
        if(now-stateStartedAt_>=AUTO_SETTLE_MS) state_=State::SEND_AUTO_COPS;
        break;
    case State::SEND_AUTO_COPS:
        sendCommand("AT+COPS?",State::WAIT_AUTO_COPS); break;
    case State::WAIT_AUTO_COPS:
        collectResponse();
        if(responseOk()){ Serial.println("[LTE-TSEL][ROLLBACK][COPS][RAW-BEGIN]"); Serial.print(response_); Serial.println("[LTE-TSEL][ROLLBACK][COPS][RAW-END]"); state_=State::SEND_AUTO_CEREG; }
        else if(responseError() || now-stateStartedAt_>=QUERY_TIMEOUT_MS){ Serial.println("[LTE-TSEL][ROLLBACK] COPS verification unavailable."); state_=State::SEND_AUTO_CEREG; }
        break;
    case State::SEND_AUTO_CEREG:
        sendCommand("AT+CEREG?",State::WAIT_AUTO_CEREG); break;
    case State::WAIT_AUTO_CEREG:
        collectResponse();
        if(responseOk()){ Serial.println("[LTE-TSEL][ROLLBACK][CEREG][RAW-BEGIN]"); Serial.print(response_); Serial.println("[LTE-TSEL][ROLLBACK][CEREG][RAW-END]"); }
        else if(responseError() || now-stateStartedAt_>=QUERY_TIMEOUT_MS) Serial.println("[LTE-TSEL][ROLLBACK] CEREG verification unavailable.");
        Serial.printf("[LTE-TSEL][ROLLBACK][RESULT] AT+COPS=0 %s; inspect COPS/CEREG for service recovery.\n",autoModeRestored_?"accepted":"not confirmed");
        state_=State::COMPLETE; break;
    case State::COMPLETE:
    case State::FAILED: break;
    }
}
}
