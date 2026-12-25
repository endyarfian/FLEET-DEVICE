#include <Arduino.h>

#include "app/debounced_input.hpp"
#include "config/pins.hpp"

namespace {

using fleet::DebouncedInput;

DebouncedInput ignitionInput(fleet::pins::IGNITION_SENSE);
DebouncedInput bypassInput(fleet::pins::BYPASS_SENSE);

DebouncedInput keyUp(fleet::pins::KEY_UP, true);
DebouncedInput keyDown(fleet::pins::KEY_DOWN, true);
DebouncedInput keyOk(fleet::pins::KEY_OK, true);
DebouncedInput keyBack(fleet::pins::KEY_BACK, true);

uint32_t lastHeartbeatAt = 0;
uint32_t lastStartupReportAt = 0;
uint8_t startupReportsRemaining = 5;

constexpr uint32_t HEARTBEAT_INTERVAL_MS = 5000;
constexpr uint32_t STARTUP_REPORT_INTERVAL_MS = 2000;
constexpr uint32_t USB_CDC_WAIT_TIMEOUT_MS = 5000;

void printInputState(const char* label, bool active) {
    Serial.printf("[INPUT] %s=%s\n", label, active ? "ACTIVE" : "INACTIVE");
}

void reportInitialInputs() {
    printInputState("IGNITION", ignitionInput.isActive());
    printInputState("BYPASS_STARTER_FEED", bypassInput.isActive());
    printInputState("KEY_UP", keyUp.isActive());
    printInputState("KEY_DOWN", keyDown.isActive());
    printInputState("KEY_OK", keyOk.isActive());
    printInputState("KEY_BACK", keyBack.isActive());
}

void printStartupReport() {
    Serial.println();
    Serial.println("========================================");
    Serial.println("FLEET DEVICE — FIRMWARE DIAGNOSTICS");
    Serial.println("Target: LilyGO T-A7670X-S3 Standard");
    Serial.println("Mode: SAFE INPUT MONITOR");
    Serial.println("Relay command: FORCED LOW / OFF");
    Serial.println("========================================");
    reportInitialInputs();
}

void monitorInputs() {
    if (ignitionInput.update()) {
        printInputState("IGNITION", ignitionInput.isActive());
    }
    if (bypassInput.update()) {
        printInputState("BYPASS_STARTER_FEED", bypassInput.isActive());
    }
    if (keyUp.update()) {
        printInputState("KEY_UP", keyUp.isActive());
    }
    if (keyDown.update()) {
        printInputState("KEY_DOWN", keyDown.isActive());
    }
    if (keyOk.update()) {
        printInputState("KEY_OK", keyOk.isActive());
    }
    if (keyBack.update()) {
        printInputState("KEY_BACK", keyBack.isActive());
    }
}

} // namespace

void setup() {
    // Establish the OFF output latch before enabling the relay GPIO as output.
    // This diagnostic firmware intentionally contains no relay-ON command.
    digitalWrite(fleet::pins::RELAY_CTRL, LOW);
    pinMode(fleet::pins::RELAY_CTRL, OUTPUT);
    digitalWrite(fleet::pins::RELAY_CTRL, LOW);

    Serial.begin(115200);

    // Wait for the native USB CDC host, but never block startup indefinitely.
    const uint32_t serialWaitStartedAt = millis();
    while (!Serial &&
           static_cast<uint32_t>(millis() - serialWaitStartedAt) < USB_CDC_WAIT_TIMEOUT_MS) {
        delay(10);
    }

    ignitionInput.begin();
    bypassInput.begin();
    keyUp.begin();
    keyDown.begin();
    keyOk.begin();
    keyBack.begin();

    delay(30); // Short startup settling only; no periodic blocking operation.

    printStartupReport();
    lastStartupReportAt = millis();
    lastHeartbeatAt = millis();
}

void loop() {
    monitorInputs();

    const uint32_t now = millis();

    // Repeat the startup report briefly so it is still visible if the USB
    // serial monitor attaches just after reset or reconnects during boot.
    if (startupReportsRemaining > 0 &&
        static_cast<uint32_t>(now - lastStartupReportAt) >= STARTUP_REPORT_INTERVAL_MS) {
        lastStartupReportAt = now;
        --startupReportsRemaining;
        printStartupReport();
    }

    if (static_cast<uint32_t>(now - lastHeartbeatAt) >= HEARTBEAT_INTERVAL_MS) {
        lastHeartbeatAt = now;
        Serial.println("[HEARTBEAT] diagnostic loop running; relay remains OFF");
    }
}
