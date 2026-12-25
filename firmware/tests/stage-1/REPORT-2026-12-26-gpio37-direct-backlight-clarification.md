# Stage 1 — GPIO37 direct backlight connection clarification

**Date:** 2026-12-26  
**Status:** Decision recorded; electrical suitability and physical test PENDING.

## Operator-confirmed fact
The TFT module pin labelled `LED` is connected directly to carrier GPIO37. There is no separate transistor/driver in this path, according to the operator.

## Decision
- Correct the earlier assumption that GPIO37 controls an external backlight driver.
- Do not enable GPIO37 HIGH/PWM yet. The module's backlight current and onboard current-limiting arrangement are unknown.
- Check for a series resistor/current regulator on the TFT module or measure backlight current using a current-limited setup.
- Do not guess a resistor value or assume an ESP32-S3 GPIO can supply the backlight current.
- If current exceeds a safe GPIO output level or is not limited, use a separate driver/current-limited supply. Any hardware redesign is outside this firmware-only update.

## Unchanged safety conditions
- GPIO21 / RELAY_CTRL remains LOW/OFF.
- OEM starter relay path remains disconnected.
- TFT VCC and SPI/control logic remain at the provisional 3.3 V assumption.

## Test result
No new firmware build, upload, or physical display test was performed as part of this clarification. Stage 1 remains PENDING for physical TFT initialization/rendering and backlight validation.
