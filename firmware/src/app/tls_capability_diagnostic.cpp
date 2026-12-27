#include "app/tls_capability_diagnostic.hpp"
#include <cstring>
namespace fleet { namespace {
constexpr uint8_t RX=5,TX=4,DTR=7,MODEM_PS_CTRL=42;
constexpr uint32_t AT_TIMEOUT=1500,GAP_MS=300,CMD_TIMEOUT=12000;
const char* const COMMANDS[]={"AT+CSSLCFG=?","AT+CCERTLIST","AT+CCHSET=?","AT+CCHMODE?"};
}
void TlsCapabilityDiagnostic::clear(){memset(buf_,0,sizeof(buf_));len_=0;}
void TlsCapabilityDiagnostic::read(){while(Serial1.available()&&len_<sizeof(buf_)-1){int c=Serial1.read();if(c<0)break;buf_[len_++]=(char)c;}buf_[len_]=0;}
void TlsCapabilityDiagnostic::send(const char*c,uint32_t t){clear();Serial.printf("[TLS-CAP][TX] %s\n",c);Serial1.print(c);Serial1.print("\r\n");started_=millis();timeout_=t;state_=State::CMD_WAIT;}
void TlsCapabilityDiagnostic::begin(){pinMode(MODEM_PS_CTRL,OUTPUT);digitalWrite(MODEM_PS_CTRL,HIGH);pinMode(DTR,OUTPUT);digitalWrite(DTR,LOW);Serial1.begin(115200,SERIAL_8N1,RX,TX);Serial1.setTimeout(10);started_=millis();attempts_=0;index_=0;clear();state_=State::START;Serial.println("[TLS-CAP] Read-only A7670 SSL/TLS command capability probe.");Serial.println("[TLS-CAP] No certificate writes, TLS connections, data payload, PWRKEY or RESET.");Serial.println("[SAFETY] GPIO21 remains LOW/OFF.");}
void TlsCapabilityDiagnostic::update(){uint32_t n=millis();switch(state_){
case State::START:if(n-started_>=1000)state_=State::AT_SEND;break;
case State::AT_SEND:clear();Serial.printf("[TLS-CAP][AT] Probe %u/10\n",attempts_+1);Serial1.print("AT\r\n");started_=n;state_=State::AT_WAIT;break;
case State::AT_WAIT:read();if(strstr(buf_,"\nOK\r\n")){Serial.println("[TLS-CAP][AT] PASS");state_=State::GAP;started_=n;}else if(strstr(buf_,"\nERROR\r\n")||n-started_>=AT_TIMEOUT){if(++attempts_>=10){Serial.println("[TLS-CAP][FATAL] No AT response; stopped without PWRKEY/RESET.");state_=State::FAILED;}else{state_=State::GAP;started_=n;}}break;
case State::GAP:if(n-started_>=GAP_MS)state_=(index_==0&&attempts_>0)?State::AT_SEND:State::CMD_SEND;break;
case State::CMD_SEND:if(index_>=4){Serial.println("[TLS-CAP][SUMMARY] Read-only capability probe complete.");Serial.println("[TLS-CAP][LIMIT] No TLS handshake or certificate validation performed.");state_=State::DONE;}else send(COMMANDS[index_],CMD_TIMEOUT);break;
case State::CMD_WAIT:read();if(strstr(buf_,"\nOK\r\n")||strstr(buf_,"\nERROR\r\n")){Serial.printf("[TLS-CAP][RX][%u] %s\n",index_+1,buf_);Serial.printf("[TLS-CAP][RESULT] %s: %s\n",COMMANDS[index_],strstr(buf_,"\nOK\r\n")?"RESPONSE_OK":"MODEM_ERROR");++index_;started_=n;state_=State::GAP;}else if(n-started_>=timeout_){Serial.printf("[TLS-CAP][TIMEOUT] %s\n",COMMANDS[index_]);++index_;started_=n;state_=State::GAP;}break;
case State::DONE:case State::FAILED:break;
}}
}