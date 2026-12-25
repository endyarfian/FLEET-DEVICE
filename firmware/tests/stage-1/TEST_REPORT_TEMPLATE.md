# Stage 1 — TFT Retest / Regression Report Template

> Copy this file for each new session. Never overwrite a dated report. Record only observed facts; distinguish functional behavior from electrical qualification.

## 1. Session identity

- Date/time:
- Operator:
- Branch / firmware commit:
- PlatformIO Core / environment:
- LilyGO board marking / PCB revision:
- Main Board revision:
- Display module marking:
- Display controller: ST7789 / ILI9341 / unknown
- Evidence links or filenames:

## 2. Test setup

- Supply source and voltage:
- TFT VCC:
- Connector order confirmed:
- SPI wiring checked:
- Backlight wiring / GPIO37 configuration:
- OEM starter path disconnected: Yes / No
- GPIO21 / RELAY_CTRL LOW/OFF: Yes / No
- Notes / instruments used:

## 3. Build and upload evidence

- Build command:
- Build result: PASS / FAIL / BLOCKED
- Upload command:
- Upload result: PASS / FAIL / BLOCKED
- Serial port / baud:
- Full relevant log location:

## 4. Runtime identification and initialization

| Item | Expected / accepted value | Observed | Status |
|---|---|---|---|
| ST7789 signature (if installed) | `81 81 B3` | | PASS / FAIL / N/A |
| ILI9341 indexed ID4 (if installed) | `41 00 93 41` | | PASS / FAIL / N/A |
| Runtime controller selection | Exactly one strict signature match | | PASS / FAIL |
| Driver initialization | Selected driver initializes successfully | | PASS / FAIL |
| Unknown/ambiguous behavior | Fail closed; no guessed driver | | PASS / FAIL / NOT TESTED |

## 5. Functional visual checks

| Check | Accepted behavior | Observation | Status |
|---|---|---|---|
| Text/background | White text on black | | PASS / FAIL |
| Corner markers | Green, red, blue, white | | PASS / FAIL |
| Perimeter | 1 px white line | | PASS / FAIL |
| Geometry | 240×320, rotation 0, no clipping | | PASS / FAIL |
| Color presentation | Consistent expected RGB colors | | PASS / FAIL |
| Runtime soak | Stable for at least 10 minutes | Duration: | PASS / FAIL |

## 6. Electrical / reliability observations (separate from functional PASS)

- Backlight current measured: Yes / No / Waived
- If measured, current and method:
- GPIO37 voltage/current or load evidence:
- 3V3 rail observation:
- Temperature / abnormal heating:
- SPI frequency tested:
- SPI timing margin characterized: Yes / No
- Long-term reliability characterized: Yes / No
- Other limitations:

A waived or unmeasured item must be recorded as NOT TESTED or WAIVED, never PASS. A functional display PASS does not establish electrical qualification.

## 7. Safety and anomalies

- GPIO21 / RELAY_CTRL stayed LOW/OFF: Yes / No
- OEM starter path remained disconnected: Yes / No
- Brownout/reset/watchdog/bus contention:
- Abnormal heat/current/smell/rail sag:
- Stop/recovery action:

## 8. Conclusion

- ST7789 functional result: PASS / FAIL / NOT TESTED
- ILI9341 functional result: PASS / FAIL / NOT TESTED
- Runtime auto-detection result: PASS / FAIL / NOT TESTED
- Functional stage result: PASS / FAIL / BLOCKED / PENDING
- Electrical qualification result: QUALIFIED / NOT QUALIFIED / NOT IN SCOPE
- Outstanding risks and next action:

**Do not downgrade the accepted Stage 1 result solely because an explicitly waived electrical measurement remains unperformed. Do not upgrade electrical qualification based on visual operation alone.**
