# Stage 0 — Firmware Build, Upload, dan Boot Validation

**Target:** LilyGO T-A7670X-S3 Standard + Fleet Device Main Board Rev 1.2D  
**PlatformIO environment:** `stage-0`  
**Framework:** PlatformIO / Arduino  
**Status:** **PASS — accepted by operator on 2026-12-26**  
**Final report:** `REPORT-2026-12-26-final.md`

Stage 0 was closed as PASS by explicit operator decision. The final report preserves the evidence caveat: a continuous uninterrupted 10-minute stability log and detailed reset/startup/idle voltage readings were not fully captured in the available test record. This does not change the operator's accepted stage result.

## Scope
- Clean build and ESP-USB upload.
- Serial Monitor at 115200 baud.
- SAFE INPUT MONITOR startup and diagnostic loop.
- Active/inactive behavior of four keypad inputs.
- Physical verification of GPIO21 / TP201 at LOW/OFF.

## Safety
- GPIO21 / RELAY_CTRL remains LOW/OFF.
- OEM starter relay and vehicle starter path remain disconnected.
- Do not activate relay during Stage 0.

## Recorded results

| Test ID | Result | Evidence summary |
|---|---|---|
| S0.1 | PASS | Operator reported PlatformIO build succeeded |
| S0.2 | PASS | Operator reported ESP-USB upload succeeded |
| S0.3 | PASS | Serial 115200 and startup banner visible |
| S0.4 | PASS* | Operator accepted Stage 0; heartbeat/diagnostic loop observed. Continuous uninterrupted 10-minute log was not captured. |
| S0.5 | PASS | Correct target and SAFE INPUT MONITOR banner |
| S0.6 | PASS | Operator measured TP201 / GPIO21 = 0 V |
| S0.7 | PASS | Four keypad inputs observed ACTIVE and INACTIVE; heartbeat around every 5 seconds |

## Closure
**STAGE RESULT: PASS — OPERATOR ACCEPTED.** All S0.1–S0.7 checks are recorded as PASS, with the S0.4 and S0.6 evidence limitations explicitly retained in the final report.

Use `REPORT-2026-12-26-final.md` for the completed test matrix, evidence qualifications and final acceptance record. `PASS*` above means accepted PASS with the stated evidence limitation; it does not claim an unrecorded 10-minute soak. Do not rewrite historical evidence as if unrecorded tests had been performed.


## Build regression verification — 2026-12-26

**Result: PASS — operator-provided PlatformIO log.**

The operator pulled repository commit 0fec0ad and reran:

```powershell
pio run -e stage-0
```

| Item | Result |
|---|---:|
| PlatformIO environment | stage-0 |
| Build result | **SUCCESS** |
| Duration | 23.257 s |
| RAM | 18,988 / 327,680 bytes (5.8%) |
| Flash | 260,725 / 3,145,728 bytes (8.3%) |
| Dependency scan | No dependencies |
| Project source compiled | src/main.cpp |
| TFT display translation unit | Excluded as intended |
| Firmware image | firmware.bin generated |

This verifies the source-isolation correction: Stage 0 no longer compiles src/app/display_manager.cpp and therefore does not require Arduino_GFX. The build completed through link and ESP32-S3 image generation.

**Scope limitation:** this is a build-only regression check. No upload, serial boot, keypad, heartbeat, or GPIO voltage test was performed in this run. The earlier Stage 0 hardware/functional result remains operator-accepted PASS as documented in REPORT-2026-12-26-final.md.

See REPORT-2026-12-26-build-regression-verification.md for the immutable test record.
