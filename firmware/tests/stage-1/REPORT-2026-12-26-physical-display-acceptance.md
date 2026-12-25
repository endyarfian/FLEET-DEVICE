# Stage 1 — Physical TFT Display Acceptance Report

- Date: 2026-12-26
- Repository: endyarfian/FLEET-DEVICE
- Firmware area: firmware/
- Test stage: Stage 1 — TFT runtime auto-detection and rendering
- Evidence source: operator-reported physical test results in the project conversation
- Hardware variants: 2.8-inch 240×320 ST7789 and ILI9341 SPI TFT modules
- Firmware behavior: same Stage 1 image with runtime controller identification and controller-specific driver initialization

## 1. Test results

| Check | Operator result | Status |
|---|---|---|
| Controller-specific rendering on both modules | Both modules had previously been recognized and rendered using the same firmware | PASS |
| Text/background polarity | White text on black background | PASS |
| Corner markers | Green, red, blue, and white visible at the four corners | PASS |
| Perimeter | White line, 1 px | PASS |
| Continuous visual stability | Both displays remained on and stable for 10 minutes | PASS |
| Backlight current measurement | Explicitly waived by operator; excluded from functional acceptance | WAIVED |

## 2. Acceptance

**Stage 1 functional TFT validation: PASS for the tested ST7789 and ILI9341 modules.**

The operator's latest observations close the remaining visual polarity, corner/perimeter, and 10-minute stability checks. This acceptance is limited to the functional behavior described above and is based on the operator's report; no photographs or instrument logs were supplied in this update.

## 3. Electrical and qualification boundaries

- Backlight current consumption was not measured, as explicitly waived by the operator.
- GPIO37 directly drives the TFT LED/backlight pin in the tested setup. GPIO current capability, electrical margin, thermal behavior over extended operation, and long-term reliability have not been established.
- The 10-minute visual soak does not constitute electrical stress testing or production qualification.
- SPI operating margin outside the configured/tested operating condition has not been characterized.
- Do not describe this functional PASS as proof that the direct GPIO37 backlight drive is electrically qualified.

## 4. Safety constraints

- GPIO21 / RELAY_CTRL must remain LOW/OFF.
- OEM starter relay path must remain disconnected during TFT diagnostics.
- Keep display::ST7789_IPS = false; no further inversion or RGB/BGR changes are justified by current evidence.
- Stop testing if abnormal heating, 3V3 rail sag, smell, or instability occurs.

## 5. Change scope

This documentation-only acceptance update does not change firmware source, pin assignments, connector order, wiring, or any hardware-design/ files.

## 6. Reproduction record

The operator's test procedure and exact serial logs were not included in this acceptance update. Retain prior controller-signature and runtime-init reports as the supporting implementation history. This report records only the newly supplied visual and 10-minute soak observations.
