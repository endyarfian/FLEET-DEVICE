#include "app/telkomsel_data_status_diagnostic.hpp"
#include <cstring>
namespace fleet {
namespace {
constexpr uint8_t RX_PIN=5, TX_PIN=4, DTR_PIN=7, POWER_SAVE_PIN=42;
constexpr uint32_t BAUD=115200, STARTUP_MS=1500, AT_TIMEOUT_MS=1500, AT_GAP_MS=300, QUERY_TIMEOUT_MS=5000, QUERY_GAP_MS=350;
const char* const QUERIES[]={
    "AT+CPIN?",
    "AT+CFUN?",
    "AT+CSQ",
    "AT+COPS?",
    "AT+CEREG?",
    "AT+CGATT?",
    "AT+CGACT?",
    "AT+CGPADDR=1",
    "AT+CGDCONT?"
};
constexpr uint8_t QUERY_COUNT=sizeof(QUERIES)/sizeof(QUERIES[0]);
}
void TelkomselDataStatusDiagnostic::begin(){
    pinMode(POWER_SAVE_PIN,OUTPUT); digitalWrite(POWER_SAVE_PIN,HIGH);
    pinMode(DTR_PIN,OUTPUT); digitalWrite(DTR_PIN,LOW);
    // Deliberately do not configure or pulse PWRKEY; do not touch RESET or GNSS GPIOs.
    Serial1.begin(BAUD,SERIAL_8N1,RX_PIN,TX_PIN); Serial1.setTimeout(10);
    atAttempts_=0; queryIndex_=0; stateStartedAt_=millis(); state_=State::STARTUP;
    Serial.println("[TSEL-DATA] Read-only SIM/operator/packet/PDP status check.");
    Serial.println("[TSEL-DATA] AT preflight: 10 attempts maximum; no PWRKEY or RESET fallback.");
    Serial.println("[TSEL-DATA] Queries: CPIN, CFUN, CSQ, COPS, CEREG, CGATT, CGACT, CGPADDR, CGDCONT.");
    Serial.println("[TSEL-DATA] No operator/APN/PDP writes, no PDP activation, DNS, sockets, ping, or user payload.");
    Serial.println("[SAFETY] GPIO21 RELAY_CTRL remains forced LOW/OFF; GNSS GPIOs unchanged.");
}
void TelkomselDataStatusDiagnostic::clearResponse(){memset(response_,0,sizeof(response_));responseLength_=0;}
void TelkomselDataStatusDiagnostic::collectResponse(){
    while(Serial1.available() && responseLength_<sizeof(response_)-1){int v=Serial1.read();if(v<0)break;response_[responseLength_++]=static_cast<char>(v);}
    response_[responseLength_]='\0';
}
void TelkomselDataStatusDiagnostic::sendCurrentQuery(){
    while(Serial1.available())(void)Serial1.read();
    clearResponse();
    Serial.printf("[TSEL-DATA][TX][%u/%u] %s\n",unsigned(queryIndex_+1),unsigned(QUERY_COUNT),QUERIES[queryIndex_]);
    Serial1.print(QUERIES[queryIndex_]);Serial1.print("\r\n");
    stateStartedAt_=millis();state_=State::WAIT_QUERY;
}
void TelkomselDataStatusDiagnostic::finishCurrentQuery(){
    Serial.printf("[TSEL-DATA][RX][%u/%u] %s\n",unsigned(queryIndex_+1),unsigned(QUERY_COUNT),responseLength_?response_:"<no response>");
    const bool ok=strstr(response_,"\nOK\r\n")||strcmp(response_,"OK")==0||
      (responseLength_>=4 && strcmp(response_+responseLength_-4,"OK\r\n")==0);
    const bool error=strstr(response_,"\nERROR\r\n")||strstr(response_,"+CME ERROR:")||strstr(response_,"+CMS ERROR:");
    Serial.printf("[TSEL-DATA][RESULT] %s: %s\n",QUERIES[queryIndex_],ok?"RESPONSE_OK":(error?"MODEM_ERROR":"TIMEOUT_OR_INCOMPLETE"));
    ++queryIndex_;
    if(queryIndex_>=QUERY_COUNT){
        Serial.println("[TSEL-DATA][SUMMARY] Read-only status sequence complete.");
        Serial.println("[TSEL-DATA][LIMIT] No packet activation or internet reachability test was performed.");
        Serial.println("[SAFETY] GPIO21 remains LOW/OFF; no PWRKEY/RESET.");
        state_=State::COMPLETE;
    }else{stateStartedAt_=millis();state_=State::QUERY_GAP;}
}
void TelkomselDataStatusDiagnostic::update(){
    const uint32_t now=millis();
    switch(state_){
    case State::STARTUP: if(now-stateStartedAt_>=STARTUP_MS)state_=State::SEND_AT;break;
    case State::SEND_AT:
        while(Serial1.available())(void)Serial1.read();clearResponse();
        Serial.printf("[TSEL-DATA][AT] Probe %u/%u\n",unsigned(atAttempts_+1),unsigned(AT_PROBE_LIMIT));
        Serial1.print("AT\r\n");stateStartedAt_=now;state_=State::WAIT_AT;break;
    case State::WAIT_AT:
        collectResponse();
        if(strstr(response_,"\nOK\r\n")||strcmp(response_,"OK")==0||
           (responseLength_>=4&&strcmp(response_+responseLength_-4,"OK\r\n")==0)){
            Serial.println("[TSEL-DATA][AT] PASS; modem responsive.");queryIndex_=0;state_=State::SEND_QUERY;
        }else if(strstr(response_,"\nERROR\r\n")||now-stateStartedAt_>=AT_TIMEOUT_MS){
            if(++atAttempts_>=AT_PROBE_LIMIT){Serial.println("[TSEL-DATA][FATAL] No AT response after 10 probes. Stopping WITHOUT PWRKEY/RESET.");state_=State::FAILED;}
            else{stateStartedAt_=now;state_=State::AT_GAP;}
        }break;
    case State::AT_GAP:if(now-stateStartedAt_>=AT_GAP_MS)state_=State::SEND_AT;break;
    case State::SEND_QUERY:sendCurrentQuery();break;
    case State::WAIT_QUERY:
        collectResponse();
        if(strstr(response_,"\nOK\r\n")||strstr(response_,"\nERROR\r\n")||
           strstr(response_,"+CME ERROR:")||strstr(response_,"+CMS ERROR:")||now-stateStartedAt_>=QUERY_TIMEOUT_MS)finishCurrentQuery();
        break;
    case State::QUERY_GAP:if(now-stateStartedAt_>=QUERY_GAP_MS)state_=State::SEND_QUERY;break;
    case State::COMPLETE:case State::FAILED:break;
    }
}
}
