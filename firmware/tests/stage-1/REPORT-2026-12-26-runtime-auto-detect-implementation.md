# Stage 1 — Runtime TFT Controller Auto-Detection Implementation

**Date:** 2026-12-26  
**Repository:** endyarfian/FLEET-DEVICE  
**Branch:** main  
**Implementation status:** COMMITTED  
**Build status:** PENDING operator verification  
**Physical runtime auto-detection status:** PENDING

## 1. Objective

Replace the two compile-time controller profiles with one Stage 1 firmware image that identifies either the ST7789 or ILI9341 controller at boot and creates the corresponding Arduino_GFX driver.

## 2. Repository changes

- firmware/platformio.ini: removed stage-1-ili9341 and controller-selection macros. The single stage-1 environment now builds the runtime detector.
- firmware/include/config/display_config.hpp: removed compile-time controller selection; retained shared 240×320 geometry, 20 MHz display SPI, 1 MHz probe SPI, and provisional ST7789 panel defaults.
- firmware/include/app/display_manager.hpp: display manager now owns a runtime-created driver and exposes the detected controller name.
- firmware/src/app/display_manager.cpp: added pre-driver SPI probing and runtime driver construction.
- firmware/src/main.cpp: startup banner reports auto-detect mode and prints the selected controller after initialization.
- firmware/tests/stage-1/README.md: documented probe protocol, build procedure and physical test matrix.
- firmware/memory.md: recorded the design decision, safety constraints and pending verification.

## 3. Detection protocol

### ST7789

- Send RDDID command 0x04.
- Read dummy byte plus three ID bytes.
- Accept common signatures where manufacturer is 0x85 or 0x81, and driver byte is 0x52 or 0xB3.
- Require two identical positive reads.

### ILI9341

- Use command 0xD9 to select indexed bytes from the 0xD3 ID register.
- Read ID byte index 2 and index 3.
- Require 0x93 0x41 and repeat the same successful result.

### Unknown / unreadable module

If neither signature is stable and recognized:
- print the raw probe values;
- report UNKNOWN;
- do not guess a driver or initialize a controller-specific display.

This protects against false-positive identification. Modules without working SDO/MISO readback or with nonstandard IDs may be reported UNKNOWN even if they can render when manually configured.

## 4. Runtime flow

1. GPIO21 is forced LOW/OFF before peripheral setup.
2. Reset the TFT and probe it using temporary FSPI at 1 MHz, mode 0.
3. End the probe SPI instance.
4. Construct the ST7789 or ILI9341 Arduino_GFX driver according to the trusted ID.
5. Initialize the driver at 20 MHz.
6. Keep GPIO37 LOW during initialization and set it HIGH only after successful initialization, preserving the existing Stage 1 implementation.
7. Render the diagnostic pattern.

## 5. Safety

- GPIO21 / RELAY_CTRL remains LOW/OFF.
- OEM starter path remains disconnected.
- GPIO37 direct-to-LED behavior is unchanged from the operator-confirmed current implementation. The TFT module's backlight current and GPIO electrical margin are not independently measured; monitor for abnormal heating, current, rail sag or instability.
- No files under hardware-design/ were modified.

## 6. Prior physical evidence

Before this runtime-detection change, the operator confirmed:
- ST7789 showed the Stage 1 diagnostic pattern.
- ILI9341 initially showed white only, then the operator confirmed that the ILI9341 display was now showing the expected diagnostic content.

These results validate the earlier controller-specific builds, not the new automatic detector.

## 7. Verification required

Run from firmware:

    pio run -e stage-1
    pio run -e stage-0

Then upload the same stage-1 binary and test each physical module separately.

| Test | Expected | Result |
|---|---|---|
| Stage 1 clean build | SUCCESS | PENDING |
| Stage 0 regression build | SUCCESS | PENDING |
| ST7789 auto-detection | Controller identified: ST7789 | PENDING |
| ST7789 diagnostic rendering | Correct visible pattern | PENDING |
| ILI9341 auto-detection | Controller identified: ILI9341 | PENDING |
| ILI9341 diagnostic rendering | Correct visible pattern | PENDING |
| Relay safe state | GPIO21 LOW/OFF | Must remain safe |

Save complete [TFT][PROBE] and [TFT][DETECT] serial output for both modules. If UNKNOWN is reported, do not force a driver; inspect the raw bytes and revise detection only from measured evidence.

## 8. Conclusion

The runtime auto-detection implementation is committed, but Stage 1 auto-detection is not yet PASS. Build verification and same-binary physical testing on both controller variants are required.
