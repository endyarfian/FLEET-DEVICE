# Stage 1 — Progress Report (ST7789 profile selected)

- **Date:** 2026-12-26
- **Stage:** 1 — TFT display bring-up
- **Selected physical controller:** ST7789 (operator-confirmed)
- **Display requirement:** 2.8-inch, 240×320, SPI
- **Repository branch:** `main`
- **Firmware build result:** NOT RUN / NOT PROVIDED
- **Hardware test result:** NOT RUN
- **Stage result:** PENDING

## 1. Operator decisions

1. One firmware source tree must support either ILI9341 or ST7789.
2. Controller selection is explicit; automatic detection is not assumed.
3. Current module to test first is ST7789.

## 2. Repository implementation

| Item | Implementation |
|---|---|
| Display library | GFX Library for Arduino 1.7.0 |
| Default test environment | `stage-1` → ST7789 |
| Alternate environment | `stage-1-ili9341` → ILI9341 |
| Shared API | `include/app/display_manager.hpp` |
| Controller settings | `include/config/display_config.hpp` |
| Driver implementation | `src/app/display_manager.cpp` |
| Stage entry | `src/main.cpp` selected by `FLEET_STAGE_1_TFT` |
| SPI frequency | 20 MHz initial conservative value |
| Backlight GPIO37 | Not driven pending circuit/polarity verification |
| Relay GPIO21 | Forced LOW/OFF before peripheral setup |

## 3. Schematic-derived carrier pins

| Signal | GPIO |
|---|---:|
| CS | 14 |
| RESET | 15 |
| D/C | 16 |
| MOSI | 35 |
| SCK | 36 |
| BL control | 37 (not initialized by current test) |
| MISO | 43 |

These are carrier net assignments, not module connector pin order.

## 4. Test matrix

| Test ID | Description | Result |
|---|---|---|
| T1.1 | ST7789 clean build | PENDING — operator build log required |
| T1.2 | ILI9341 alternate clean build | PENDING — operator build log required |
| T1.3 | Module wiring/voltage verification | PENDING — exact module pin labels and electrical details not yet recorded |
| T1.4 | ST7789 initialization/upload | NOT RUN |
| T1.5 | Color/geometry/corner rendering | NOT RUN |
| T1.6 | 10-minute runtime | NOT RUN |
| T1.7 | Backlight electrical validation | BLOCKED pending backlight circuit topology/polarity |
| T1.8 | ILI9341 physical test | NOT RUN — alternate module not confirmed available |
| T1.9 | GPIO21 safe state during TFT test | Must be rechecked during hardware session |

## 5. Important qualification notes

- The ST7789 profile currently assumes a 240×320 panel with rotation 0, IPS flag true and zero offsets. These are provisional values pending visual validation against the actual panel.
- The ILI9341 profile exists in the same codebase but has not been compile- or hardware-verified.
- The firmware does not toggle GPIO37 backlight.
- No compile, upload, screen rendering, current draw or thermal result is invented in this report.

## 6. Next required evidence

1. Run `pio run -e stage-1` and share the complete output.
2. Run `pio run -e stage-1-ili9341` and share the complete output.
3. Provide module rear/connector photo or exact printed pin labels.
4. Confirm how the backlight is powered/controlled.
5. After wiring review, upload ST7789 build and photograph the diagnostic pattern.
