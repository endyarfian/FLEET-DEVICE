#pragma once

#include <Arduino.h>

namespace fleet {

class GnssDiagnostic {
public:
    void begin();
    void update();

private:
    void consumeByte(char value);
    void processSentence(char* sentence);
    bool validateChecksum(const char* sentence) const;
    void parseGga(char* sentence);
    void parseRmc(char* sentence);
    void parseGsa(char* sentence);
    static double parseCoordinate(const char* value, const char* hemisphere);
    void printStatus(uint32_t now);
    bool readModemResponse(char* response, size_t capacity, uint32_t timeoutMs);
    void runModemAtTest(bool requestGnssStandby);
    void runModemAtWakeTest();
    void startStandbyObservation();
    void updateStandbyObservation(uint32_t now);
    void printStandbyPhase(const char* phase, uint32_t now);

    char line_[128] = {};
    char usbCommand_[32] = {};
    size_t usbCommandLength_ = 0;
    bool standbyAtTestRun_ = false;
    bool liveAtTestRun_ = false;
    bool wakeAtTestRun_ = false;
    uint8_t standbyObservationState_ = 0;
    uint32_t standbyObservationStartedAt_ = 0;
    uint32_t standbyPhaseStartedAt_ = 0;
    uint32_t standbyPhaseStartSentences_ = 0;
    uint32_t standbyPhaseStartChecksumPass_ = 0;
    uint32_t standbyPhaseStartChecksumFail_ = 0;
    uint32_t standbyPhaseStartPps_ = 0;
    uint32_t standbyPhaseStartGga_ = 0;
    uint32_t standbyPhaseStartRmc_ = 0;
    size_t lineLength_ = 0;
    uint32_t sentencesSeen_ = 0;
    uint32_t checksumPass_ = 0;
    uint32_t checksumFail_ = 0;
    uint32_t ggaCount_ = 0;
    uint32_t rmcCount_ = 0;
    uint32_t gsaCount_ = 0;
    uint32_t lastStatusAt_ = 0;
    uint32_t lastGgaAt_ = 0;
    uint32_t lastActiveRmcAt_ = 0;
    uint32_t lastGsaAt_ = 0;
    uint32_t ppsCount_ = 0;
    bool ggaFix_ = false;
    bool rmcActive_ = false;
    uint8_t fixQuality_ = 0;
    uint8_t satellites_ = 0;
    uint8_t fixDimension_ = 0;
    double latitude_ = 0.0;
    double longitude_ = 0.0;
    char utcTime_[16] = {};
    char utcDate_[16] = {};
};

} // namespace fleet
