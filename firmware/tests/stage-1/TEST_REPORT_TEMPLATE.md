# Stage 1 — TFT Test Report

> Copy this file for each test session. Never overwrite previous evidence. Record actual observations; do not fill unknown values with assumptions.

## 1. Session identity

- Session ID:
- Date/time:
- Operator:
- Repository branch:
- Firmware commit SHA:
- PlatformIO Core version:
- OS:
- Environment:
- Hardware target:
- LilyGO board marking / PCB revision:
- Main Board revision:
- Display manufacturer/model:
- Display controller: ILI9341 / ST7789 / unknown
- Display module markings:
- Display module photo/evidence path:
- Module pin labels and physical order:

## 2. Electrical setup

- Supply source:
- TFT VCC measured:
- Logic level compatibility confirmed:
- GND continuity:
- Backlight circuit description:
- Backlight control polarity:
- Backlight current (if measured):
- SPI wiring continuity verified:
- MISO present and connected:
- OEM starter path disconnected: Yes / No
- GPIO21 / RELAY_CTRL remains isolated/LOW: Yes / No
- Measurement instrument:

## 3. Firmware/build

- PlatformIO environment:
- Selected controller profile:
- Selection method: build-time / runtime / other
- Build command:
- Build result: [PASS] / [FAIL] / [BLOCKED]
- Upload command:
- Upload result: [PASS] / [FAIL] / [BLOCKED]
- Serial port:
- Serial baud:
- Build/upload logs:

## 4. Test matrix

| Test ID | Test | Expected result | Actual result / evidence | Status |
|---|---|---|---|---|
| S1.1 | Stage 0 gate | Stage 0 formally PASS | | [PASS] / [FAIL] / [BLOCKED] |
| S1.2 | Power and logic levels | Correct voltage, no abnormal current/heat | | [PASS] / [FAIL] / [BLOCKED] |
| S1.3 | SPI wiring continuity | Each module signal matches carrier net | | [PASS] / [FAIL] / [BLOCKED] |
| S1.4 | Controller initialization | Correct profile initializes module | | [PASS] / [FAIL] / [BLOCKED] |
| S1.5 | Color fills | Black/white/red/green/blue correct | | [PASS] / [FAIL] / [BLOCKED] |
| S1.6 | Geometry/orientation | 240×320 and orientation correct | | [PASS] / [FAIL] / [BLOCKED] |
| S1.7 | Corner coordinates | All four corner markers at correct positions | | [PASS] / [FAIL] / [BLOCKED] |
| S1.8 | Text/primitive rendering | No unexpected clipping/corruption | | [PASS] / [FAIL] / [BLOCKED] |
| S1.9 | Backlight | Correct operation and safe current | | [PASS] / [FAIL] / [BLOCKED] |
| S1.10 | Relay safety | GPIO21 remains LOW/OFF | | [PASS] / [FAIL] / [BLOCKED] |
| S1.11 | ILI9341 variant | Physical test passes (if module available) | | [PASS] / [FAIL] / [NOT TESTED] |
| S1.12 | ST7789 variant | Physical test passes (if module available) | | [PASS] / [FAIL] / [NOT TESTED] |

## 5. Display parameters observed

| Parameter | ILI9341 | ST7789 |
|---|---|---|
| Resolution | 240×320 requirement | 240×320 requirement |
| Rotation | | |
| X offset | | |
| Y offset | | |
| RGB/BGR order | | |
| Inversion | | |
| SPI clock validated | | |
| Reset timing | | |
| MISO/readback capability | | |

## 6. Serial log

```text
Paste complete relevant serial output here.
```

## 7. Photos and evidence

- Wiring overview:
- Module front:
- Module rear/controller marking:
- Color test:
- Geometry/corner test:
- Backlight measurement:
- Other evidence:

## 8. Faults and corrective actions

| Symptom | Evidence | Root cause (confirmed / suspected) | Action | Retest result |
|---|---|---|---|---|
| | | | | |

## 9. Stage conclusion

- ILI9341 result: PASS / FAIL / BLOCKED / NOT TESTED
- ST7789 result: PASS / FAIL / BLOCKED / NOT TESTED
- Shared firmware architecture verified:
- Runtime selection verified (if required):
- Known limitations:
- Outstanding work:

**STAGE 1 RESULT:** PASS / FAIL / BLOCKED / PENDING

A full dual-controller PASS requires physical validation of both variants. If one variant was unavailable, explicitly mark it NOT TESTED and retain overall status as PENDING for dual-controller qualification.
