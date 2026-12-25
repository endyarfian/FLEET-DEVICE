# Stage 0 — Test Report (Progress Snapshot)

**Report type:** Progress snapshot from operator-reported evidence  
**Date recorded:** 2026-12-26  
**Repository:** `endyarfian/FLEET-DEVICE` / `main`  
**Environment:** `stage-0`  
**Target:** LilyGO T-A7670X-S3 Standard  
**Board ID:** `esp32-s3-wroom-1-n16r2`

> This report records evidence already supplied in the conversation. It is not a claim that the complete Stage 0 procedure has passed. Unknown details are intentionally left unknown.

## 1. Known setup

- OS: Windows 10 (from development context)
- PlatformIO Core: 6.2.0 (from development context)
- Serial port observed: COM8
- Serial baud: 115200
- Upload interface: ESP-USB
- OEM starter path: expected to remain disconnected during Stage 0; operator confirmation for this session: not recorded here.
- Power source and measured supply voltage/current: not provided.
- Exact LilyGO PCB revision / modem SKU: not recorded in this progress snapshot.

## 2. Test results

| Test ID | Test | Evidence currently available | Status |
|---|---|---|---|
| S0.1 | Clean build | Operator reported successful PlatformIO build | PASS (reported) |
| S0.2 | ESP-USB upload | Operator reported successful upload; COM8 used | PASS (reported) |
| S0.3 | Serial 115200 | Startup banner visible in Serial Monitor | PASS (reported) |
| S0.4 | Continuous stability >=10 minutes | No uninterrupted >=10-minute evidence supplied; COM8 disconnect/reconnect occurred in captured session(s), cause not established | PENDING |
| S0.5 | Target/mode banner | Banner identifies LilyGO T-A7670X-S3 Standard, SAFE INPUT MONITOR, relay forced LOW/OFF | PASS (reported) |
| S0.6 | GPIO21 / TP201 LOW/OFF | Operator reports physical measurement = 0 V. Exact measurement phase and repeated reset/startup/idle readings not recorded | PARTIAL — idle/measurement condition not fully documented |
| S0.7 | Diagnostic loop and input baseline | Heartbeat observed; four keypad inputs each reported ACTIVE and INACTIVE during functional checks | PARTIAL — full uninterrupted runtime/input baseline evidence pending |

## 3. Keypad observations

| Input | GPIO | Operator-reported observation |
|---|---:|---|
| KEY_UP | 38 | ACTIVE and INACTIVE transitions observed |
| KEY_DOWN | 39 | ACTIVE and INACTIVE transitions observed |
| KEY_OK | 40 | ACTIVE and INACTIVE transitions observed |
| KEY_BACK | 47 | ACTIVE and INACTIVE transitions observed |

## 4. Relay safety measurement

- Signal: GPIO21 / `RELAY_CTRL`
- Test point: TP201
- Operator-reported measured voltage: **0 V**
- Interpretation: consistent with LOW/OFF at the measurement condition.
- Measurement instrument, reference point, board power condition, and whether this was measured during reset, startup, or idle: not supplied.
- Do not connect the OEM starter path based solely on this result.

## 5. Serial / runtime observations

- Heartbeat was observed at approximately 5-second intervals.
- COM8 disconnect/reconnect was observed.
- A serial-port disconnect by itself does not establish that the ESP32 rebooted. Correlate with a fresh boot banner, reset reason, or other MCU evidence.
- Continuous uninterrupted runtime >=10 minutes remains unverified.

## 6. Outstanding actions

1. Run Serial Monitor continuously for at least 10 minutes without intentionally resetting the board or closing the monitor.
2. Preserve the full log from initial boot through the end of the observation.
3. Record heartbeat continuity and check for a repeated startup banner, reset reason, panic, watchdog, or brownout output.
4. Record the exact condition for the GPIO21 = 0 V measurement. If safe and accessible, measure during reset/startup/idle against logic GND.
5. Confirm no OEM starter relay path is connected during this stage.

## 7. Stage conclusion

**STAGE 0 RESULT: PENDING**

Build, upload, serial banner, keypad operation, heartbeat, and a 0 V GPIO21 measurement have been reported successful. The mandatory uninterrupted >=10-minute stability evidence is still missing, and the GPIO21 measurement conditions need to be recorded more precisely. Do not declare Stage 0 complete or authorize Stage 1 hardware execution until the outstanding Stage 0 gates pass.
