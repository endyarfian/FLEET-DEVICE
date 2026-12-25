# FLEET DEVICE Firmware — Project Memory

> Living engineering log. Update after each completed stage and whenever a special instruction, confirmed decision, changed constraint, or important finding is issued. Separate code/build verification from physical hardware evidence.

## Project identity
- Repository: `endyarfian/FLEET-DEVICE`, branch `main`.
- Firmware root: `firmware/`.
- Target: LilyGO T-A7670X-S3 Standard; ESP32-S3-WROOM-1, 16 MB flash, 2 MB PSRAM.
- Framework/build: Arduino / PlatformIO, `espressif32@6.12.0`, Board ID `esp32-s3-wroom-1-n16r2`.
- Serial: 115200 baud; upload: 460800 baud.
- PlatformIO environments are stage-based. Keep hardware target separate from stage names.

## Permanent engineering/repository rules
1. Fetch current `main` before every repository change.
2. Never guess GPIOs, connector pin order, signal polarity, controller, or module variant. Verify from schematic/netlist or reliable component/module documentation.
3. Distinguish schematic-derived mappings from physical bench verification.
4. Do not modify `hardware-design/` unless explicitly requested.
5. Firmware should be modular and non-blocking in its main application loop.
6. GPIO21 / `RELAY_CTRL` must remain LOW/OFF during diagnostic stages. No starter path connected/activated during TFT bring-up.
7. Every stage requires a repeatable `README.md`, report template, and immutable dated test report(s). Never overwrite old session evidence.
8. Update this file after every completed stage and every special instruction/decision.
9. Record PASS/FAIL/BLOCKED/PENDING accurately. Operator acceptance may close a stage while evidence gaps remain, but those gaps must be retained.
10. Never claim a build or physical test passed unless the output/evidence exists.

## Schematic-derived carrier pin allocation
Source document: `firmware/docs/HARDWARE_PIN_MAPPING.md`, netlist Main Board Rev 1.2D.
- GPIO21: `RELAY_CTRL`, LOW/OFF safe.
- GPIO1: `IGN_SENSE`, active-low.
- GPIO41: `BYPASS_SENSE`, active-low STARTER_NO live sense; not a key START request.
- GPIO38/39/40/47: active-low keypad UP/DOWN/OK/BACK.
- TFT: CS GPIO14, RST GPIO15, DC GPIO16, MOSI GPIO35, SCK GPIO36, BL GPIO37, MISO GPIO43.
- RTC: SDA GPIO2, SCL GPIO13.
- R503: ESP RX GPIO11, ESP TX GPIO12, wake GPIO44.
These are carrier net assignments, not physical pin order on a peripheral module. Match module labels before wiring.

## Peripheral context
- RTC: external DS3231 module on breadboard temporarily substitutes for onboard DS3231M U8 because carrier PCB is not fabricated. Operator confirms SDA GPIO2, SCL GPIO13, 3V3 and GND wiring matches schematic. Do not parallel-connect external module when onboard RTC is populated.
- TFT operator requirement: 2.8-inch, 240×320, SPI. One source tree/common display API must support either ILI9341 or ST7789. Controller-specific initialization profiles are allowed.
- Controller selection is explicit at build time; do not assume automatic controller detection.
- Backlight GPIO37 must not be configured until the module/carrier backlight driver and active polarity are confirmed.
- Shared SPI signals do not prove identical connector pin order, offsets, inversion, color order, rotation or reset behavior.

## Firmware architecture and environments
- `stage-0`: safe input monitor baseline; retained for regression.
- `stage-1`: TFT diagnostic firmware, selected profile ST7789.
- `stage-1-ili9341`: alternate ILI9341 build profile using the same codebase.
- Display library: `moononournation/GFX Library for Arduino@1.7.0`; upstream documentation lists ILI9341 and ST7789 support and ESP32 hardware SPI.
- Common display API: `firmware/include/app/display_manager.hpp`.
- Controller/panel settings: `firmware/include/config/display_config.hpp`.
- Driver implementation: `firmware/src/app/display_manager.cpp`.
- Stage 1 test main is selected with `FLEET_STAGE_1_TFT`; controller macros must select exactly one profile.
- Initial SPI frequency: 20 MHz (conservative starting point; validate on actual wiring).
- ST7789 profile defaults: 240×320, rotation 0, IPS=true, offsets 0/0/0/0. These are provisional panel-profile values, not yet confirmed for the exact module.
- ILI9341 profile defaults: 240×320, rotation 0, IPS=false, default offsets 0. Must be compile-checked and physically tested with an ILI9341 module.
- TFT backlight is deliberately not driven in current Stage 1 code.
- GPIO21 is forced LOW before other peripheral initialization; no Stage 1 code path drives it HIGH.

## Stage status

### Stage 0 — Build/upload/boot/safe-output baseline
**PASS — operator accepted on 2026-12-26.**
Operator reported successful build/upload, Serial 115200 and banner, keypad inputs UP/DOWN/OK/BACK active/inactive, heartbeat ~5 s, and TP201/GPIO21 = 0 V. Captured logs did not conclusively evidence a continuous uninterrupted 10-minute run; COM8 reconnect alone does not prove MCU reset. See `firmware/tests/stage-0/REPORT-2026-12-26-final.md`. Stage closed by operator decision; do not reopen unless new evidence warrants it.

### Stage 1 — TFT
**Status: IMPLEMENTED IN REPOSITORY; BUILD AND HARDWARE TEST PENDING.**
- On 2026-12-26 operator confirmed the current test module uses ST7789.
- The same source tree contains both ST7789 and ILI9341 compile-time profiles.
- Current default `stage-1` selects ST7789; `stage-1-ili9341` selects ILI9341.
- No claim yet that either environment compiles on operator's machine; no Stage 1 build log supplied.
- No physical TFT initialization, image, color, orientation, offset, backlight, or runtime test has been reported.
- Need verify exact module pin labels/order, supply/logic compatibility, backlight topology/polarity, MISO availability, panel offsets, RGB/BGR and inversion.
- Keep relay command OFF and OEM starter path disconnected.
- Stage 1 passes full dual-controller qualification only after both controller variants are physically tested. If only ST7789 is available, report ST7789 hardware result and keep ILI9341 NOT TESTED; overall dual-controller qualification remains PENDING.

### Stage 2 — RTC
NOT STARTED. See RTC peripheral context above.

### Stage 3 — Fingerprint
NOT STARTED. Verify exact R503 variant, UART baud/direction, wake behavior and power before implementation.

## Documentation contract
Each stage folder must have:
- `README.md`: scope, prerequisites, safety, procedure, expected outcomes, pass/fail criteria, troubleshooting and evidence checklist.
- `TEST_REPORT_TEMPLATE.md`: reusable template.
- Dated immutable report for each session, including incomplete/progress sessions.
Root `firmware/memory.md` is the cross-stage decision log.
