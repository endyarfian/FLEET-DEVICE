#include "app/lte_connectivity_diagnostic.hpp"
#include <cstdio>
#include <cstring>
namespace fleet { namespace {
constexpr uint8_t RX=5,TX=4,DTR=7,MODEM_PS_CTRL=42; constexpr uint32_t START=1500,ATTO=1500,GAP=300,NETTO=120000,DNSTO=15000,TCPT0=45000,CLOSET0=15000;
constexpr char HOST[]="api.beejourney.net"; constexpr uint16_t PORT=443;
bool has(const char*s,const char*t){return s&&strstr(s,t);}
}
void LteConnectivityDiagnostic::begin(){pinMode(MODEM_PS_CTRL,OUTPUT);digitalWrite(MODEM_PS_CTRL,HIGH);pinMode(DTR,OUTPUT);digitalWrite(DTR,LOW);Serial1.begin(115200,SERIAL_8N1,RX,TX);Serial1.setTimeout(10);state_=State::STARTUP;started_=millis();attempts_=0;clear();Serial.println("[LTE-DATA] DNS + outbound TCP test; PWRKEY/RESET untouched.");Serial.printf("[LTE-DATA] Target %s:%u; TCP reachability only, no TLS or application payload. GPIO42=HIGH, DTR=LOW.\n",HOST,PORT);Serial.println("[LTE-DATA] NETOPEN may activate PDP service/use a small amount of data; NETCLOSE not sent.");Serial.println("[SAFETY] GPIO21 remains LOW/OFF.");}
void LteConnectivityDiagnostic::clear(){memset(buf_,0,sizeof(buf_));len_=0;}
void LteConnectivityDiagnostic::read(){while(Serial1.available()&&len_<sizeof(buf_)-1){int c=Serial1.read();if(c<0)break;buf_[len_++]=(char)c;}buf_[len_]=0;}
void LteConnectivityDiagnostic::send(const char*c,State s,uint32_t t){clear();Serial.printf("[LTE-DATA][TX] %s\n",c);Serial1.print(c);Serial1.print("\r\n");started_=millis();timeout_=t;state_=s;}
bool LteConnectivityDiagnostic::dns(){const char*p=strstr(buf_,"+CDNSGIP: 1,");if(!p)return false;const char*a=strchr(p,',');if(!a)return false;const char*b=strchr(a+1,',');if(!b)return false;const char*s=b+1;while(*s==' '||*s=='"')++s;const char*e=s;while(*e&&*e!='"'&&*e!=','&&*e!='\r'&&*e!='\n')++e;size_t n=e-s;if(!n||n>=sizeof(ip_))return false;memcpy(ip_,s,n);ip_[n]=0;return true;}
void LteConnectivityDiagnostic::fail(const char*m){Serial.printf("[LTE-DATA][FAIL] %s\n",m);if(len_){Serial.println("[LTE-DATA][RAW-RESPONSE-BEGIN]");Serial.println(buf_);Serial.println("[LTE-DATA][RAW-RESPONSE-END]");}else Serial.println("[LTE-DATA][RAW-RESPONSE] <empty>");Serial.println("[SAFETY] GPIO21 LOW/OFF; no PWRKEY/RESET; no credentials or payload sent.");state_=State::FAILED;}
void LteConnectivityDiagnostic::update(){uint32_t n=millis();switch(state_){
case State::STARTUP:if(n-started_>=START)state_=State::SEND_AT;break;
case State::SEND_AT:clear();Serial.printf("[LTE-DATA][AT] Probe %u/10\n",attempts_+1);Serial1.print("AT\r\n");started_=n;state_=State::WAIT_AT;break;
case State::WAIT_AT:read();if(has(buf_,"\nOK\r\n")){Serial.println("[LTE-DATA][AT] PASS");send("AT+NETOPEN?",State::NET_QUERY,5000);}else if(has(buf_,"\nERROR\r\n")||n-started_>=ATTO){if(++attempts_>=10)fail("No AT response after 10 probes; no automatic PWRKEY recovery.");else{started_=n;state_=State::AT_GAP;}}break;
case State::AT_GAP:if(n-started_>=GAP)state_=State::SEND_AT;break;
case State::NET_QUERY:read();if(has(buf_,"\nOK\r\n")||has(buf_,"\nERROR\r\n")){Serial.printf("[LTE-DATA][NETOPEN?] %s\n",buf_);if(has(buf_,"+NETOPEN: 1")){started_=n;state_=State::DNS_GAP;}else if(has(buf_,"+NETOPEN: 0"))send("AT+NETOPEN",State::NET_ACK,NETTO);else fail("NETOPEN state unknown.");}else if(n-started_>=5000)fail("NETOPEN? timeout.");break;
case State::NET_ACK:read();if(has(buf_,"\nERROR\r\n")){if(has(buf_,"already opened")){started_=n;state_=State::DNS_GAP;}else fail("NETOPEN ERROR.");}else if(has(buf_,"+NETOPEN: 0")){Serial.printf("[LTE-DATA][NETOPEN] %s\n",buf_);started_=n;state_=State::DNS_GAP;}else if(n-started_>=NETTO)fail("NETOPEN timeout.");break;
case State::DNS_GAP:if(n-started_>=GAP){char c[96];snprintf(c,sizeof(c),"AT+CDNSGIP=\"%s\"",HOST);send(c,State::DNS_WAIT,DNSTO);}break;
case State::DNS_WAIT:read();if(has(buf_,"\nOK\r\n")||has(buf_,"\nERROR\r\n")){Serial.printf("[LTE-DATA][DNS] %s\n",buf_);if(!dns())fail("DNS failed/no IPv4 result.");else{Serial.printf("[LTE-DATA][DNS] PASS %s -> %s\n",HOST,ip_);char c[128];snprintf(c,sizeof(c),"AT+CIPOPEN=0,\"TCP\",\"%s\",%u",ip_,PORT);send(c,State::TCP_WAIT,TCPT0);}}else if(n-started_>=DNSTO)fail("DNS timeout.");break;
case State::TCP_WAIT:read();if(has(buf_,"+CIPOPEN: 0,0")){Serial.printf("[LTE-DATA][TCP] PASS %s:%u\n",HOST,PORT);send("AT+CIPCLOSE=0",State::CLOSE_WAIT,CLOSET0);}else if(has(buf_,"+CIPOPEN: 0,")||has(buf_,"\nERROR\r\n")){Serial.printf("[LTE-DATA][TCP] %s\n",buf_);fail("TCP connection failed.");}else if(n-started_>=TCPT0)fail("TCP timeout.");break;
case State::CLOSE_WAIT:read();if(has(buf_,"\nOK\r\n")||has(buf_,"\nERROR\r\n")||has(buf_,"+CIPCLOSE: 0,")){Serial.printf("[LTE-DATA][CLOSE] %s\n",buf_);Serial.println("[LTE-DATA][SUMMARY] DNS PASS; outbound TCP PASS; socket close command returned.");Serial.println("[LTE-DATA][LIMIT] TLS, certificate validation, MQTT auth/backend NOT TESTED.");state_=State::COMPLETE;}else if(n-started_>=CLOSET0){Serial.println("[LTE-DATA][CLOSE] timeout; cleanup uncertain.");state_=State::COMPLETE;}break;
case State::COMPLETE:case State::FAILED:break;}}
}