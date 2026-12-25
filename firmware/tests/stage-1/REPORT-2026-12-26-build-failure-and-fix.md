# Stage 1 — Build Failure & Corrective Action Report

- Date: 2026-12-26
- Stage: 1 — TFT display bring-up
- Selected controller: ST7789 (operator-confirmed)
- Display: 2.8-inch, 240×320, SPI
- Repository: endyarfian/FLEET-DEVICE, branch main
- Platform: espressif32@6.12.0 / Arduino-ESP32 2.0.17
- Original build: FAIL
- Corrective changes: COMMITTED
- Post-fix verification: PENDING
- Stage result: PENDING

## 1. Submitted build evidence

Operator ran: pio run -e stage-1

The supplied output ended with:
- src/main.cpp:54:58: error: 'fleet::display' has not been declared
- fatal error: esp32-hal-periman.h: No such file or directory
- Environment stage-1: FAILED

No usable firmware image was produced. Do not upload the failed build.

## 2. Failure analysis

### F1 — Display namespace not declared
Observed: fleet::display::CONTROLLER_NAME referenced by printStartupReport(), but the namespace was not visible in main.cpp.
Cause: config/display_config.hpp was not included by main.cpp under the Stage 1 conditional block.
Correction: added #include "config/display_config.hpp" beside the display manager include.

### F2 — GFX library expects unavailable ESP32 header
Observed: Arduino_ESP32SPI.h includes esp32-hal-periman.h, which was not found.
Cause: official PlatformIO espressif32@6.12.0 supplies Arduino-ESP32 2.0.17; GFX 1.7.0 expects a newer ESP32 API/header.
Correction: pinned GFX Library for Arduino to 1.6.2. Framework was not changed and no local header shim was introduced.
Reference: https://github.com/moononournation/Arduino_GFX/issues/742

### F3 — C++17 inline variable warnings
Observed: inline variables require -std=c++17 or -std=gnu++17.
Cause: pin/config namespaces use inline constexpr but compiler standard was not explicitly selected.
Correction: added -std=gnu++17 to common build_flags, inherited by all environments.

## 3. Corrective commits

- firmware/platformio.ini: GFX dependency pinned to 1.6.2; -std=gnu++17 added.
- firmware/src/main.cpp: conditional include for config/display_config.hpp added.
- No files under hardware-design/ changed.

## 4. Safety assessment
- Compilation failure is not evidence of a TFT electrical/wiring fault.
- No firmware upload was performed as part of this report.
- GPIO21 / RELAY_CTRL remains forced LOW before peripheral initialization in source.
- Keep OEM starter relay path disconnected during Stage 1.
- GPIO37 backlight remains unconfigured and undriven pending circuit/polarity verification.

## 5. Required re-test

From firmware/, run:
- pio run -e stage-1
- pio run -e stage-1-ili9341
- pio run -e stage-0

Expected: all three environments compile without missing-header or C++ standard warnings. Save complete logs, resolved library/framework versions and final environment summary. If any environment fails, provide the first compiler error and surrounding lines.

Do not upload until Stage 1 builds successfully and module connector labels/electrical compatibility have been reviewed.

## 6. Test matrix

| Test | Result |
|---|---|
| Original ST7789 build with GFX 1.7.0 | FAIL — F1/F2/F3 observed |
| Display profile include fix | Committed; rebuild pending |
| GFX 1.6.2 pin | Committed; rebuild pending |
| C++17 flag | Committed; rebuild pending |
| ST7789 build after correction | PENDING |
| ILI9341 build after correction | PENDING |
| Stage 0 regression build | PENDING |
| TFT wiring and voltage check | PENDING |
| TFT upload/render/runtime | NOT RUN |
| Backlight electrical test | BLOCKED pending circuit verification |
| GPIO21 voltage check during Stage 1 | PENDING |

## 7. Final assessment

Stage 1 remains PENDING. The first build failure has been diagnosed and repository corrections committed, but no successful post-fix build result exists yet. No physical TFT test or Stage 1 PASS is claimed.
