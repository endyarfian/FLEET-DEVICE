#pragma once

#include <Arduino.h>

namespace fleet {

class DebouncedInput {
public:
    explicit DebouncedInput(uint8_t pin, bool usePullup = false,
                            uint32_t debounceMs = 30)
        : pin_(pin), usePullup_(usePullup), debounceMs_(debounceMs) {}

    void begin() {
        pinMode(pin_, usePullup_ ? INPUT_PULLUP : INPUT);
        const bool initial = digitalRead(pin_) == LOW;
        rawActive_ = initial;
        stableActive_ = initial;
        rawChangedAt_ = millis();
        initialized_ = true;
    }

    // Returns true only when the debounced active state changes.
    bool update() {
        if (!initialized_) {
            return false;
        }

        const bool sampleActive = digitalRead(pin_) == LOW;
        const uint32_t now = millis();

        if (sampleActive != rawActive_) {
            rawActive_ = sampleActive;
            rawChangedAt_ = now;
        }

        if (rawActive_ != stableActive_ &&
            static_cast<uint32_t>(now - rawChangedAt_) >= debounceMs_) {
            stableActive_ = rawActive_;
            return true;
        }

        return false;
    }

    bool isActive() const {
        return stableActive_;
    }

private:
    uint8_t pin_;
    bool usePullup_;
    uint32_t debounceMs_;
    bool rawActive_ = false;
    bool stableActive_ = false;
    uint32_t rawChangedAt_ = 0;
    bool initialized_ = false;
};

} // namespace fleet
