# Stage 1 — Fifth Build Results and Stage 0 Source-Isolation Fix

**Date:** 2026-12-26  
**Target:** LilyGO T-A7670X-S3 Standard / ESP32-S3-WROOM-1 N16R2  
**Platform:** espressif32@6.12.0 / Arduino-ESP32 2.0.17  
**Library:** GFX Library for Arduino 1.6.0

## 1. Operator test results

| Environment | Controller profile | Result | Duration | RAM | Flash |
|---|---|---:|---:|---:|---:|
| `stage-1` | ST7789 | PASS (build) | 86.70 s | 19,028 B / 327,680 (5.8%) | 297,133 B / 3,145,728 (9.4%) |
| `stage-1-ili9341` | ILI9341 | PASS (build) | 90.75 s | 19,028 B / 327,680 (5.8%) | 297,057 B / 3,145,728 (9.4%) |
| `stage-0` | Safe input monitor | FAIL | 13.42 s | Not generated | Not generated |

Both Stage 1 builds selected GFX 1.6.0, compiled application and library sources, linked `firmware.elf`, and generated `firmware.bin`. These are successful compile/link/image-generation results for both controller profiles.

## 2. Stage 0 failure diagnosis

Stage 0 failed with:

    src/app/display_manager.cpp:4:10: fatal error: Arduino_GFX_Library.h: No such file or directory

`main.cpp` correctly excludes display-manager declarations and initialization when `FLEET_STAGE_1_TFT` is not defined. However, PlatformIO's default source selection still compiles every `.cpp` under `src/`, including `src/app/display_manager.cpp`. Stage 0 intentionally has no GFX dependency, so that translation unit cannot compile.

This is a build-source-selection defect. It is not a Stage 1 display driver failure.

## 3. Repository correction committed

`firmware/platformio.ini` now adds a source filter only to `[env:stage-0]`:

    build_src_filter =
        +<*>
        -<app/display_manager.cpp>

This keeps the Stage 0 baseline free of TFT driver code and GFX dependency. Stage 1 environments continue compiling `display_manager.cpp` normally.

## 4. Verification still required

Pull latest `main`, then from `firmware` run:

    pio run -e stage-0

Only the Stage 0 result remains outstanding in this three-environment build matrix. Do not infer Stage 0 passed until its own log ends in SUCCESS.

## 5. Scope and safety

- Stage 1 ST7789: build PASS only; no upload or hardware test evidenced.
- Stage 1 ILI9341: build PASS only; no upload or hardware test evidenced.
- Stage 0: build FAIL on this run; source-filter fix committed, pending local verification.
- No physical TFT wiring, initialization, rendering, orientation, color, backlight, or 10-minute runtime test is evidenced.
- GPIO21 / `RELAY_CTRL` must remain LOW/OFF.
- OEM starter relay path remains disconnected.
- GPIO37 backlight remains undriven until its circuit topology and polarity are confirmed.

**Stage 1 overall physical qualification remains PENDING.**
