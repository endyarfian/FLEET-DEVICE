# Stage 1 — TFT Backlight Design Decision

- Date: 2026-12-26
- Scope: interpret the module's single backlight pin and define a safe control architecture
- Module: operator-identified 2.8-inch 240×320 SPI TFT; current physical test target ST7789
- Repository: endyarfian/FLEET-DEVICE

## Operator-provided observation

The module exposes a single pin labelled `LED`; there is no explicit LED+ or LED− marking. The module shares the system GND. No exact module model, datasheet, current rating, or internal backlight schematic is available.

## Engineering interpretation

Treat the single `LED` pin provisionally as the positive backlight supply input (BL+/LED+) and module GND as common return. This is the most plausible interpretation for a small SPI TFT breakout with one backlight pin and common ground. It is not verified polarity, and it does not prove the module has an onboard current-limiting resistor or driver.

## Design decision

- Reserve Main Board GPIO37 as the PWM control command for backlight brightness.
- Never use GPIO37 as the backlight power source; do not connect it directly to the TFT `LED` pin.
- Use an appropriately rated external transistor/MOSFET driver to switch backlight supply.
- Given the provisional positive-input interpretation, a high-side switched positive feed is the straightforward conceptual arrangement. Exact topology and component selection remain open until the Main Board GPIO37 circuit and module current path are inspected.
- Do not finalize the supply rail, transistor/MOSFET part, resistor values, PWM polarity/frequency, or current limit from the pin label alone.
- Firmware behavior after electrical qualification: OFF during reset/boot; enable only after display initialization; provide ON/OFF and 0–100% brightness PWM. An 80% initial setting is only a bench-tuning preference, not a rating or safety guarantee.

## Required checks

1. Trace GPIO37 through the Main Board schematic/PCB and identify existing driver/current-limiting components.
2. Confirm the module `LED` pin is not driven directly by an ESP32-S3 GPIO.
3. With all power disconnected, inspect wiring and check for shorts.
4. During controlled backlight testing, measure current and supply voltage. Stop for unexpected current, rail sag, or abnormal heating.
5. Keep GPIO21 / `RELAY_CTRL` LOW/OFF and the OEM starter relay path disconnected.

## Status

| Item | Status |
|---|---|
| Single module pin labelled LED | CONFIRMED by operator |
| LED interpreted as positive backlight input | PROVISIONAL DESIGN ASSUMPTION |
| Common GND return | Project wiring assumption; verify continuity |
| GPIO37 reserved for PWM control | DECIDED |
| External driver required | DECIDED as architecture; component/topology pending inspection |
| Module current / internal current limiting | UNKNOWN |
| Main Board GPIO37 path inspection | PENDING |
| Backlight powered test | PENDING — do not energize yet |

This report records the design interpretation only. It does not authorize connecting the LED pin to 3.3 V or GPIO37 before the current path and carrier circuit have been checked.
