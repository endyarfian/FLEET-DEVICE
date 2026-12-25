# Stage 1 — ST7789 Physical Bring-up Report

**Date:** 2026-12-26  
**Environment:** `stage-1` (ST7789)  
**Serial:** COM8, 115200 baud  
**Result:** **PASS — basic physical display initialization and rendering**

## Operator evidence

Serial output shows the Stage 1 diagnostic heartbeat repeating at five-second intervals:

```text
[HEARTBEAT] stage-1 TFT diagnostic running; relay remains OFF
```

Operator visually confirms the screen displays:
- “FLEET DEVICE”
- Stage 1 identification
- Module/controller information
- Diagnostic color-bar pattern

## Assessment

The connected ST7789 panel initializes and renders the Stage 1 diagnostic screen. The screen is illuminated while using the current direct GPIO37 backlight implementation.

GPIO21 / RELAY_CTRL is reported OFF by the firmware heartbeat. The OEM starter path remains disconnected.

## Scope and limitations

This PASS is for basic ST7789 bring-up only. The submitted evidence does not demonstrate:
- A continuous 10-minute soak test.
- Exact color fidelity or final RGB/BGR configuration.
- Final panel offsets, edge clipping and all-corner geometry.
- Measured backlight current or verified long-term GPIO37 electrical margin.

The ILI9341 profile remains build-tested only. It has not been physically validated.

## Follow-up

No further action is required to close basic ST7789 bring-up. If full panel qualification is desired, record the remaining checks above. Physical ILI9341 testing is required before claiming dual-controller hardware validation.

Keep GPIO21 LOW/OFF and the OEM starter path disconnected during diagnostics.
