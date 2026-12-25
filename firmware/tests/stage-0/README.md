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
| S0.4 | ACCEPTED / EVIDENCE GAP | No complete uninterrupted 10-minute log supplied; COM8 reconnect observed, not proof of MCU reset |
| S0.5 | PASS | Correct target and SAFE INPUT MONITOR banner |
| S0.6 | PASS | Operator measured TP201 / GPIO21 = 0 V |
| S0.7 | PASS | Four keypad inputs observed ACTIVE and INACTIVE; heartbeat around every 5 seconds |

## Closure
**STAGE RESULT: PASS — OPERATOR ACCEPTED.**

Use `REPORT-2026-12-26-final.md` for the detailed record. Do not rewrite historical evidence as if unrecorded tests had been performed.
