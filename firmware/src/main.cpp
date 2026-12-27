#include <Arduino.h>

#include "app/debounced_input.hpp"
#include "config/pins.hpp"

#if defined(FLEET_STAGE_1_TFT)
#include "app/display_manager.hpp"
#elif defined(FLEET_STAGE_2_AT_PREREQ)
#include "app/modem_at_diagnostic.hpp"
#elif defined(FLEET_STAGE_2_GNSS)
#include "app/gnss_diagnostic.hpp"
#elif defined(FLEET_STAGE_2_LTE_DIAGNOSTIC)
#include "app/lte_diagnostic.hpp"
#elif defined(FLEET_STAGE_2_LTE_CONNECTIVITY)
#include "app/lte_connectivity_diagnostic.hpp"
#elif defined(FLEET_STAGE_2_OPERATOR_SCAN)
#include "app/lte_operator_scan_diagnostic.hpp"
#elif defined(FLEET_STAGE_2_TELKOMSEL_SELECT)
#include "app/lte_telkomsel_select_diagnostic.hpp"
#elif defined(FLEET_STAGE_2_TELKOMSEL_DATA_STATUS)
#include "app/telkomsel_data_status_diagnostic.hpp"
#elif defined(FLEET_STAGE_2_TLS_CAPABILITY)
#include "app/tls_capability_diagnostic.hpp"
#elif defined(FLEET_STAGE_2_SSL_CFG_PROBE)
#include "app/ssl_cfg_single_probe_diagnostic.hpp"
#elif defined(FLEET_STAGE_2_MODEM_RECOVERY)
#include "app/modem_recovery_diagnostic.hpp"
#endif

namespace {

using fleet::DebouncedInput;

DebouncedInput ignitionInput(fleet::pins::IGNITION_SENSE);
DebouncedInput bypassInput(fleet::pins::BYPASS_SENSE);

DebouncedInput keyUp(fleet::pins::KEY_UP, true);
DebouncedInput keyDown(fleet::pins::KEY_DOWN, true);
DebouncedInput keyOk(fleet::pins::KEY_OK, true);
DebouncedInput keyBack(fleet::pins::KEY_BACK, true);

uint32_t lastHeartbeatAt = 0;
uint32_t lastTftStatusAt = 0;
uint32_t lastStartupReportAt = 0;
uint8_t startupReportsRemaining = 5;

constexpr uint32_t HEARTBEAT_INTERVAL_MS = 5000;
constexpr uint32_t TFT_STATUS_INTERVAL_MS = 5000;
constexpr uint32_t STARTUP_REPORT_INTERVAL_MS = 2000;
constexpr uint32_t USB_CDC_WAIT_TIMEOUT_MS = 5000;

#if defined(FLEET_STAGE_1_TFT)
fleet::DisplayManager displayManager;
#elif defined(FLEET_STAGE_2_AT_PREREQ)
fleet::ModemAtDiagnostic modemAtDiagnostic;
#elif defined(FLEET_STAGE_2_GNSS)
fleet::GnssDiagnostic gnssDiagnostic;
#elif defined(FLEET_STAGE_2_LTE_DIAGNOSTIC)
fleet::LteDiagnostic lteDiagnostic;
#elif defined(FLEET_STAGE_2_LTE_CONNECTIVITY)
fleet::LteConnectivityDiagnostic lteConnectivityDiagnostic;
#elif defined(FLEET_STAGE_2_OPERATOR_SCAN)
fleet::LteOperatorScanDiagnostic lteOperatorScanDiagnostic;
#elif defined(FLEET_STAGE_2_TELKOMSEL_SELECT)
fleet::LteTelkomselSelectDiagnostic lteTelkomselSelectDiagnostic;
#elif defined(FLEET_STAGE_2_TELKOMSEL_DATA_STATUS)
fleet::TelkomselDataStatusDiagnostic telkomselDataStatusDiagnostic;
#elif defined(FLEET_STAGE_2_TLS_CAPABILITY)
fleet::TlsCapabilityDiagnostic tlsCapabilityDiagnostic;
#elif defined(FLEET_STAGE_2_SSL_CFG_PROBE)
fleet::SslCfgSingleProbeDiagnostic sslCfgSingleProbeDiagnostic;
#elif defined(FLEET_STAGE_2_MODEM_RECOVERY)
fleet::ModemRecoveryDiagnostic modemRecoveryDiagnostic;
#endif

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
#if defined(FLEET_STAGE_1_TFT)
    Serial.println("Mode: STAGE 1 — TFT RUNTIME AUTO-DETECT");
#elif defined(FLEET_STAGE_2_AT_PREREQ)
    Serial.println("Mode: STAGE 2 — MODEM POWER-UP + AT PREREQUISITE");
#elif defined(FLEET_STAGE_2_GNSS)
    Serial.println("Mode: STAGE 2 — EXTERNAL L76K GNSS DIAGNOSTIC");
#elif defined(FLEET_STAGE_2_LTE_DIAGNOSTIC)
    Serial.println("Mode: STAGE 2 — LTE SIM / NETWORK REGISTRATION DIAGNOSTIC");
#elif defined(FLEET_STAGE_2_LTE_CONNECTIVITY)
    Serial.println("Mode: STAGE 2 — LTE DNS / OUTBOUND TCP CONNECTIVITY DIAGNOSTIC");
#elif defined(FLEET_STAGE_2_OPERATOR_SCAN)
    Serial.println("Mode: STAGE 2 — LTE READ-ONLY OPERATOR AVAILABILITY SCAN");
#elif defined(FLEET_STAGE_2_TELKOMSEL_SELECT)
    Serial.println("Mode: STAGE 2 — CONTROLLED TELKOMSEL OPERATOR SELECTION");
#elif defined(FLEET_STAGE_2_TELKOMSEL_DATA_STATUS)
    Serial.println("Mode: STAGE 2 — TELKOMSEL PACKET / PDP READ-ONLY STATUS");
#elif defined(FLEET_STAGE_2_TLS_CAPABILITY)
    Serial.println("Mode: STAGE 2 — MODEM TLS CAPABILITY READ-ONLY PROBE");
#elif defined(FLEET_STAGE_2_SSL_CFG_PROBE)
    Serial.println("Mode: STAGE 2 — ISOLATED AT+CSSLCFG=? READ-ONLY PROBE");
#elif defined(FLEET_STAGE_2_MODEM_RECOVERY)
    Serial.println("Mode: STAGE 2 — CONTROLLED MODEM RECOVERY (ONE PWRKEY MAX)");
#else
    Serial.println("Mode: SAFE INPUT MONITOR");
#endif
    Serial.println("Relay command: FORCED LOW / OFF");
    Serial.println("========================================");
    reportInitialInputs();
}

void monitorInputs() {
    if (ignitionInput.update()) printInputState("IGNITION", ignitionInput.isActive());
    if (bypassInput.update()) printInputState("BYPASS_STARTER_FEED", bypassInput.isActive());
    if (keyUp.update()) printInputState("KEY_UP", keyUp.isActive());
    if (keyDown.update()) printInputState("KEY_DOWN", keyDown.isActive());
    if (keyOk.update()) printInputState("KEY_OK", keyOk.isActive());
    if (keyBack.update()) printInputState("KEY_BACK", keyBack.isActive());
}

} // namespace

void setup() {
    // Keep relay output inactive before any peripheral initialization.
    digitalWrite(fleet::pins::RELAY_CTRL, LOW);
    pinMode(fleet::pins::RELAY_CTRL, OUTPUT);
    digitalWrite(fleet::pins::RELAY_CTRL, LOW);

    Serial.begin(115200);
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

    printStartupReport();

#if defined(FLEET_STAGE_1_TFT)
    if (!displayManager.begin()) {
        Serial.println("[TFT] ERROR: controller detection or display initialization failed");
    } else {
        Serial.printf("[TFT] Ready: %s\n", displayManager.controllerName());
        displayManager.renderDiagnosticPattern();
    }
    displayManager.printDiagnosticReport();
#elif defined(FLEET_STAGE_2_AT_PREREQ)
    modemAtDiagnostic.begin();
#elif defined(FLEET_STAGE_2_GNSS)
    gnssDiagnostic.begin();
#elif defined(FLEET_STAGE_2_LTE_DIAGNOSTIC)
    lteDiagnostic.begin();
#elif defined(FLEET_STAGE_2_LTE_CONNECTIVITY)
    lteConnectivityDiagnostic.begin();
#elif defined(FLEET_STAGE_2_OPERATOR_SCAN)
    lteOperatorScanDiagnostic.begin();
#elif defined(FLEET_STAGE_2_TELKOMSEL_SELECT)
    lteTelkomselSelectDiagnostic.begin();
#elif defined(FLEET_STAGE_2_TELKOMSEL_DATA_STATUS)
    telkomselDataStatusDiagnostic.begin();
#elif defined(FLEET_STAGE_2_TLS_CAPABILITY)
    tlsCapabilityDiagnostic.begin();
#elif defined(FLEET_STAGE_2_SSL_CFG_PROBE)
    sslCfgSingleProbeDiagnostic.begin();
#elif defined(FLEET_STAGE_2_MODEM_RECOVERY)
    modemRecoveryDiagnostic.begin();
#else
    Serial.println("[MODE] SAFE INPUT MONITOR");
#endif

    lastStartupReportAt = millis();
    startupReportsRemaining = 5;
    lastHeartbeatAt = millis();
    lastTftStatusAt = millis();
}

void loop() {
    monitorInputs();

    const uint32_t now = millis();

#if defined(FLEET_STAGE_2_AT_PREREQ)
    modemAtDiagnostic.update();
#elif defined(FLEET_STAGE_2_GNSS)
    gnssDiagnostic.update();
#elif defined(FLEET_STAGE_2_LTE_DIAGNOSTIC)
    lteDiagnostic.update();
#elif defined(FLEET_STAGE_2_LTE_CONNECTIVITY)
    lteConnectivityDiagnostic.update();
#elif defined(FLEET_STAGE_2_OPERATOR_SCAN)
    lteOperatorScanDiagnostic.update();
#elif defined(FLEET_STAGE_2_TELKOMSEL_SELECT)
    lteTelkomselSelectDiagnostic.update();
#elif defined(FLEET_STAGE_2_TELKOMSEL_DATA_STATUS)
    telkomselDataStatusDiagnostic.update();
#elif defined(FLEET_STAGE_2_TLS_CAPABILITY)
    tlsCapabilityDiagnostic.update();
#elif defined(FLEET_STAGE_2_SSL_CFG_PROBE)
    sslCfgSingleProbeDiagnostic.update();
#elif defined(FLEET_STAGE_2_MODEM_RECOVERY)
    modemRecoveryDiagnostic.update();
#endif

#if defined(FLEET_STAGE_1_TFT)
    if (startupReportsRemaining > 0 &&
        static_cast<uint32_t>(now - lastStartupReportAt) >= STARTUP_REPORT_INTERVAL_MS) {
        lastStartupReportAt = now;
        --startupReportsRemaining;
        printStartupReport();
        displayManager.printDiagnosticReport();
    }

    if (static_cast<uint32_t>(now - lastTftStatusAt) >= TFT_STATUS_INTERVAL_MS) {
        lastTftStatusAt = now;
        Serial.printf("[TFT][STATUS] controller=%s init=%s backlight=%s\n",
                      displayManager.controllerName(),
                      displayManager.initialized() ? "OK" : "NOT_OK",
                      displayManager.backlightEnabled() ? "ON" : "OFF");
    }
#else
    if (startupReportsRemaining > 0 &&
        static_cast<uint32_t>(now - lastStartupReportAt) >= STARTUP_REPORT_INTERVAL_MS) {
        lastStartupReportAt = now;
        --startupReportsRemaining;
        printStartupReport();
    }
#endif

    if (static_cast<uint32_t>(now - lastHeartbeatAt) >= HEARTBEAT_INTERVAL_MS) {
        lastHeartbeatAt = now;
#if defined(FLEET_STAGE_1_TFT)
        Serial.println("[HEARTBEAT] stage-1 TFT runtime test running; relay remains OFF");
#elif defined(FLEET_STAGE_2_AT_PREREQ)
        Serial.println("[HEARTBEAT] stage-2 modem AT prerequisite running; relay remains OFF");
#elif defined(FLEET_STAGE_2_GNSS)
        Serial.println("[HEARTBEAT] stage-2 external L76K GNSS diagnostic running; relay remains OFF");
#elif defined(FLEET_STAGE_2_LTE_DIAGNOSTIC)
        Serial.println("[HEARTBEAT] stage-2 LTE SIM/network diagnostic running; relay remains OFF");
#elif defined(FLEET_STAGE_2_LTE_CONNECTIVITY)
        Serial.println("[HEARTBEAT] stage-2 LTE connectivity diagnostic running; relay remains OFF");
#elif defined(FLEET_STAGE_2_OPERATOR_SCAN)
        Serial.println("[HEARTBEAT] stage-2 LTE operator scan running; relay remains OFF");
#elif defined(FLEET_STAGE_2_TELKOMSEL_SELECT)
        Serial.println("[HEARTBEAT] stage-2 Telkomsel selection diagnostic running; relay remains OFF");
#elif defined(FLEET_STAGE_2_TELKOMSEL_DATA_STATUS)
        Serial.println("[HEARTBEAT] stage-2 Telkomsel data-status diagnostic running; relay remains OFF");
#elif defined(FLEET_STAGE_2_TLS_CAPABILITY)
        Serial.println("[HEARTBEAT] stage-2 TLS capability diagnostic running; relay remains OFF");
#elif defined(FLEET_STAGE_2_SSL_CFG_PROBE)
        Serial.println("[HEARTBEAT] isolated CSSLCFG probe running; relay remains OFF");
#elif defined(FLEET_STAGE_2_MODEM_RECOVERY)
        Serial.println("[HEARTBEAT] stage-2 modem recovery diagnostic running; relay remains OFF");
#else
        Serial.println("[HEARTBEAT] diagnostic loop running; relay remains OFF");
#endif
    }
}
