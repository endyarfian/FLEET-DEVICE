# Stage 1 — enable direct TFT backlight on GPIO37

**Date:** 2026-12-26  
**Change:** Firmware implementation committed; build and physical test pending.

## Implementation
- Stage 1 initializes GPIO37 (`TFT_BACKLIGHT`) as an output and holds it LOW while the display initializes.
- If ST7789/ILI9341 initialization succeeds, GPIO37 is driven HIGH to turn the module backlight ON.
- If initialization fails, GPIO37 remains LOW/OFF.
- No PWM/dimming is added in this basic bring-up; the goal is simply a visible display.
- Stage 0 is unaffected because it excludes the TFT display manager.
- GPIO21 / RELAY_CTRL remains forced LOW/OFF.

## Wiring assumption
Operator states that carrier GPIO37 is directly connected to the TFT module pin labelled LED. Firmware therefore treats HIGH as backlight ON. The module's onboard current limiting is not independently verified; monitor for abnormal current, heating, or GPIO/rail instability during the first powered test.

## Verification
No PlatformIO build, upload, or physical display test was run in this repository operation. Run `pio run -e stage-1`, then upload and confirm the backlight and diagnostic pattern. Record actual result before marking physical Stage 1 PASS.
