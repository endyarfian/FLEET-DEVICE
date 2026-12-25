# Stage 1 — Fourth Build Attempt and Third Corrective Action

**Date:** 2026-12-26  
**Environment:** Windows PowerShell, PlatformIO, espressif32@6.12.0, Arduino-ESP32 2.0.17  
**Environment tested:** stage-1 only  
**Result:** FAIL — GFX 1.6.1 RGB-panel source compile error. Corrective dependency pin committed; not yet verified.

## 1. Operator-provided evidence

The operator fast-forwarded the local checkout from 9b5d877 to 973549c.

The attempt to remove .pio did not complete because Windows reported that .pio/libdeps/stage-1.lock was held by another process. The directory was not fully deleted.

The subsequent build resolved GFX Library for Arduino 1.6.1 and failed in:

    .pio/libdeps/stage-1/GFX Library for Arduino/src/databus/Arduino_ESP32RGBPanel.cpp

Primary diagnostic:

    error: 'esp_rgb_panel_t' was not declared in this scope

## 2. What this run proves

- GFX 1.6.1 was selected by PlatformIO.
- The earlier missing esp32-hal-periman.h failure did not recur.
- No C++17 inline-variable warnings appeared in the supplied output.
- The earlier fleet::display namespace error did not recur.
- The build did not complete; no firmware image or successful environment result is claimed.
- The lock prevented full manual deletion of .pio; this was not a fully clean cache removal.

## 3. Root-cause assessment

The new error originates inside the library's ESP32-S3 RGB-panel implementation, not the project's SPI display-manager source.

Upstream evidence:
- Arduino_GFX issue #723 documents the exact esp_rgb_panel_t compile error with Arduino-ESP32 2.0.17 and reports that version 1.6.0 works while 1.6.1 fails: https://github.com/moononournation/Arduino_GFX/issues/723
- Arduino_GFX issue #714 discusses the related RGB-panel conditional-compilation regression: https://github.com/moononournation/Arduino_GFX/issues/714
- The upstream v1.6.0 Arduino_ESP32SPI.h does not include esp32-hal-periman.h; the v1.6.0 RGB-panel header retains the legacy esp_rgb_panel_t declaration for Arduino-ESP32 versions below 3.

This points to an upstream library/framework compatibility issue. It is not evidence of incorrect TFT wiring or an application-level SPI pin error.

## 4. Repository correction committed

- Both stage-1 and stage-1-ili9341 now pin moononournation/GFX Library for Arduino@1.6.0.
- Framework remains espressif32@6.12.0 / Arduino-ESP32 2.0.17.
- Common build_unflags = -std=gnu++11 and -std=gnu++17 remain unchanged.
- No source pin mapping, hardware design, backlight behavior, or relay behavior was changed.

## 5. Next verification procedure

1. Close other PlatformIO build/monitor tasks or VS Code instances that may hold .pio/libdeps/stage-1.lock. Do not forcibly delete a locked directory while a build process is active.
2. Pull latest main.
3. From firmware, run:

       pio run -e stage-1

4. Confirm dependency graph reports GFX 1.6.0 and build reaches SUCCESS.
5. Only after Stage 1 passes, run separately:

       pio run -e stage-1-ili9341
       pio run -e stage-0

6. Preserve each environment's result separately. Do not infer an unrun build passed.

## 6. Safety and hardware status

- No upload was performed in this attempt.
- No physical TFT initialization or display test was performed.
- GPIO21 / RELAY_CTRL remains required LOW/OFF.
- OEM starter relay path must remain disconnected.
- GPIO37 backlight remains undriven until the backlight circuit topology and polarity are confirmed.

**Stage 1 status remains PENDING.**
