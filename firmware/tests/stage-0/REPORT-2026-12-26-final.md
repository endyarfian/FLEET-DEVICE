# Stage 0 — Final Test Report (Operator-Accepted)

- **Stage:** 0 — Build, upload, boot and safe-output baseline
- **Date closed:** 2026-12-26
- **Target:** LilyGO T-A7670X-S3 Standard
- **Environment:** `stage-0`
- **Decision:** **PASS — accepted by operator**
- **Evidence qualification:** Some original procedure evidence was not fully captured in the conversation. This report preserves that limitation rather than fabricating measurements or logs.

## 1. Reported results

| Test ID | Test | Reported result | Status |
|---|---|---|---|
| S0.1 | PlatformIO build | Operator reported successful build | PASS |
| S0.2 | ESP-USB upload | Operator reported successful upload | PASS |
| S0.3 | Serial Monitor 115200 | Serial output and startup banner visible | PASS |
| S0.4 | Continuous stability >=10 minutes | Captured sessions included shorter intervals and COM8 disconnect/reconnect; no complete uninterrupted 10-minute evidence supplied | ACCEPTED / EVIDENCE GAP |
| S0.5 | Target and mode banner | Correct FLEET DEVICE diagnostics / SAFE INPUT MONITOR banner visible | PASS |
| S0.6 | GPIO21 / TP201 safe output | Operator measured 0 V relative to GND | PASS |
| S0.7 | Diagnostic inputs and loop | Four keypad inputs each observed ACTIVE and INACTIVE; heartbeat approximately every 5 seconds | PASS |

## 2. Keypad observations

| Input | GPIO | Observed behavior |
|---|---:|---|
| KEY_UP | 38 | ACTIVE and INACTIVE reported |
| KEY_DOWN | 39 | ACTIVE and INACTIVE reported |
| KEY_OK | 40 | ACTIVE and INACTIVE reported |
| KEY_BACK | 47 | ACTIVE and INACTIVE reported |

## 3. Relay safe-state measurement

- Net: `RELAY_CTRL`
- Test point: TP201
- GPIO: 21
- Operator-reported measured voltage: **0 V**
- Expected safe state: LOW / OFF
- Result: **PASS**

Measurement detail not captured: meter model, exact reference pad, and whether the reading was separately recorded during power-up/reset, startup and idle. No claim is made about those unrecorded conditions.

## 4. Serial/runtime notes

- Heartbeat observed at approximately 5-second intervals.
- COM8 disconnect/reconnect occurred in a captured session.
- A serial-port disconnect alone does not establish that the ESP32 rebooted.
- A complete uninterrupted 10-minute runtime log was not supplied in the available evidence.

## 5. Final decision

**STAGE RESULT: PASS — OPERATOR ACCEPTED**

The operator explicitly instructed on 2026-12-26 that Stage 0 should be considered PASS. This report records that acceptance as the stage closure decision while retaining the evidence gap for traceability.

## 6. Carry-forward safety constraints

- Keep GPIO21 / RELAY_CTRL LOW/OFF in Stage 1.
- Do not connect or activate the OEM starter path during TFT testing.
- Any new stability or reset observations should be recorded in the relevant later test report; do not retroactively alter this report.
