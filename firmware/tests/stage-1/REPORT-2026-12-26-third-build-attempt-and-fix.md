# Stage 1 — Third Build Attempt and Second Corrective Action

- Date: 2026-12-26
- Hardware target: LilyGO T-A7670X-S3 Standard / ESP32-S3
- TFT: 2.8-inch 240×320 SPI; current module ST7789
- Platform: official PlatformIO `espressif32@6.12.0`, Arduino-ESP32 2.0.17
- Operator command: remove `.pio`, then `pio run -e stage-1`
- Clean cache: DONE
- Dependency resolved: GFX Library for Arduino 1.6.2
- Build result: FAIL
- Stage 1: PENDING

## 1. Operator evidence

The fresh dependency install confirmed:
```
Library Manager: GFX Library for Arduino@1.6.2 has been installed!
Dependency Graph
|-- GFX Library for Arduino @ 1.6.2
```

The build then failed because:
- `Arduino_ESP32SPI.h:21` still includes `esp32-hal-periman.h`, which is absent from the installed Arduino-ESP32 2.0.17 framework.
- `inline constexpr` warnings persisted for both `pins.hpp` and `display_config.hpp`, showing that `-std=gnu++17` had not displaced PlatformIO's default `-std=gnu++11`.
- No successful image was produced. No upload or hardware test was performed.

## 2. Root-cause confirmation

Upstream Arduino_GFX issue #742 states that the `esp32-hal-periman.h` include was introduced after tag 1.6.2 and that PlatformIO `espressif32@6.12.0` does not provide that header:
https://github.com/moononournation/Arduino_GFX/issues/742

The upstream `v1.6.1` source file `src/databus/Arduino_ESP32SPI.h` was fetched and checked. It includes the older ESP32 headers and does not contain `esp32-hal-periman.h`. The v1.6.1 ST7789 constructor supports the same bus/reset/rotation/IPS/geometry/offset argument list used in this firmware. The v1.6.1 ILI9341 constructor supports bus/reset/rotation/IPS, matching the current alternate profile.

PlatformIO's default GNU++11 flag can override a later `-std=gnu++17` flag depending on command ordering. PlatformIO community guidance recommends removing the default using `build_unflags = -std=gnu++11` before applying the desired standard:
https://techoverflow.net/2023/09/07/how-to-use-c17-c23-with-platformio-using-esp32-arduino/
https://community.platformio.org/t/c-17-support-for-arduino-esp32/23655

## 3. Corrective changes committed to main

1. Both `stage-1` and `stage-1-ili9341` now pin `moononournation/GFX Library for Arduino@1.6.1`.
2. Common `[env]` adds:
   ```ini
   build_unflags =
       -std=gnu++11
   ```
3. Existing `-std=gnu++17` remains in common `build_flags`.
4. Stage 1 README and project memory updated.

## 4. Required verification

From `firmware/`:
```powershell
Remove-Item -Recurse -Force .pio
pio run -e stage-1
pio run -e stage-1-ili9341
pio run -e stage-0
```

Expected:
- Dependency graph shows GFX 1.6.1 for both TFT profiles.
- No missing `esp32-hal-periman.h`.
- No C++17 inline-variable warnings.
- Each environment ends in SUCCESS.

If GNU++11 warnings remain, run `pio run -e stage-1 -v` and inspect the actual compiler invocation for the order/retention of `-std` flags. Do not add arbitrary compiler flags or edit library files before reviewing that command.

## 5. Safety and test matrix

| Test | Result |
|---|---|
| Clean .pio before build | DONE |
| GFX 1.6.2 fresh install | CONFIRMED |
| Stage-1 compile on GFX 1.6.2 | FAIL — periman header |
| C++17 effective on prior config | FAIL — GNU++11 warnings remain |
| GFX 1.6.1 upstream header inspection | PASS — no periman include |
| GFX 1.6.1 constructor API inspection | PASS — used constructor signatures exist |
| GFX 1.6.1 local compile | PENDING |
| C++17 after build_unflags | PENDING |
| Stage-1-ili9341 build | PENDING |
| Stage-0 regression build | PENDING |
| TFT upload/render/runtime | NOT RUN |
| GPIO21 physical voltage check | NOT RUN |

Safety remains unchanged: GPIO21 / RELAY_CTRL LOW/OFF, OEM starter path disconnected, GPIO37 backlight not configured/driven. Do not upload until all three builds pass and module electrical/pin-label checks are complete.

## 6. Assessment

The second corrective action addresses both independently evidenced issues. It has not yet been validated by a local build. Stage 1 remains PENDING.
