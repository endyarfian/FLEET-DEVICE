# Stage 0 — Final Test Report

- **Stage:** 0 — Firmware build, upload, boot and safe-input baseline
- **Date:** 2026-12-26
- **Target:** LilyGO T-A7670X-S3 Standard
- **Main Board:** Rev 1.2D
- **PlatformIO environment:** `stage-0`
- **Board ID:** `esp32-s3-wroom-1-n16r2`
- **Serial:** COM8, 115200 baud
- **Final stage decision:** **PASS — operator accepted**
- **Evidence basis:** Operator-provided build/upload results, serial observations, keypad functional checks and TP201 voltage measurement, plus the later successful Stage 0 build-regression log.

## 1. Final test matrix

| Test ID | Test | Recorded result | Status |
|---|---|---|---|
| S0.1 | PlatformIO build | Build succeeded in the original test session. A later regression run also completed successfully in 23.257 s. | **PASS** |
| S0.2 | ESP-USB firmware upload | Operator reported successful upload to the LilyGO board. | **PASS** |
| S0.3 | Serial Monitor | COM8 opened at 115200 baud; startup output and diagnostic banner were visible. | **PASS** |
| S0.4 | Boot/runtime stability | Diagnostic loop and heartbeat were observed. A complete uninterrupted 10-minute log is not present; COM8 disconnect/reconnect was observed but does not by itself prove an MCU reset. | **PASS — operator accepted; evidence limitation recorded** |
| S0.5 | Target and mode identification | Correct LilyGO target and SAFE INPUT MONITOR diagnostic mode were shown in startup output. | **PASS** |
| S0.6 | GPIO21 / RELAY_CTRL safe state | Operator measured TP201 / GPIO21 at **0 V** relative to GND, consistent with LOW/OFF. Exact measurement phase and repeated reset/startup readings were not recorded. | **PASS — measured condition; phase detail unavailable** |
| S0.7 | Diagnostic input loop | All four keypad inputs were observed in ACTIVE and INACTIVE states; heartbeat appeared at approximately 5-second intervals. | **PASS** |

## 2. Keypad functional observations

| Input | GPIO | Observed result | Status |
|---|---:|---|---|
| KEY_UP | 38 | ACTIVE and INACTIVE transitions observed | **PASS** |
| KEY_DOWN | 39 | ACTIVE and INACTIVE transitions observed | **PASS** |
| KEY_OK | 40 | ACTIVE and INACTIVE transitions observed | **PASS** |
| KEY_BACK | 47 | ACTIVE and INACTIVE transitions observed | **PASS** |

## 3. RELAY_CTRL safe-state measurement

- Signal: `RELAY_CTRL`
- ESP32 GPIO: GPIO21
- Test point: TP201
- Operator-reported measurement: **0 V relative to GND**
- Expected state: LOW / OFF
- Result: **PASS**

The exact meter model, reference pad, and whether the reading was taken during reset, startup, or idle were not preserved in the available record. Therefore this report does not claim separate measurements for all three phases.

## 4. Runtime and stability evidence

- SAFE INPUT MONITOR startup banner was observed.
- Heartbeat was observed at approximately 5-second intervals.
- Keypad input transitions were observed for UP, DOWN, OK and BACK.
- COM8 disconnect/reconnect occurred in a captured session. A serial-port disconnect alone is not evidence of an ESP32 reset.
- The available record does not contain a complete uninterrupted 10-minute serial log.

**Acceptance treatment:** Stage 0 remains **PASS** because the operator explicitly accepted the stage result. The missing continuous 10-minute log is retained as an evidence limitation; it is not represented as a separately instrumented 10-minute soak.

## 5. Later build-regression verification

A separate follow-up run used:

```powershell
pio run -e stage-0
```

Recorded result: **SUCCESS**.

| Item | Recorded result |
|---|---:|
| Duration | 23.257 s |
| RAM | 18,988 / 327,680 bytes (5.8%) |
| Flash | 260,725 / 3,145,728 bytes (8.3%) |
| Dependency scan | No dependencies |
| Compiled project source | `src/main.cpp` |
| TFT display translation unit | Excluded as intended |
| Firmware image | `firmware.bin` generated |

This follow-up confirms the Stage 0 source-isolation/build correction. It is build-only evidence and does not add a new upload or physical hardware test. Full details are in [REPORT-2026-12-26-build-regression-verification.md](REPORT-2026-12-26-build-regression-verification.md).

## 6. Final decision

**STAGE 0 RESULT: PASS — OPERATOR ACCEPTED.**

All seven Stage 0 checks are recorded as PASS for the accepted stage result. The qualifications above remain part of the permanent record: the continuous 10-minute log was not captured, and the TP201 measurement phase was not documented precisely. No missing measurement or log is fabricated.

## 7. Safety constraints carried forward

- GPIO21 / `RELAY_CTRL` must remain LOW/OFF during subsequent diagnostic stages.
- OEM starter relay and vehicle starter path must remain disconnected.
- Do not treat this Stage 0 acceptance as authorization to connect or activate the starter path.
