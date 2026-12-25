# Stage 1 — Provisional TFT Electrical Assumptions

- Date: 2026-12-26
- Scope: decision record and safe pre-power plan
- Current physical test target: operator-identified ST7789, 2.8-inch 240×320 SPI
- Repository: endyarfian/FLEET-DEVICE

## Result

**Decision recorded; physical verification PENDING.** The operator has no datasheet, exact manufacturer/model, module revision, or official electrical rating. For a controlled first bring-up, the project will provisionally use 3.3 V DC for TFT VCC and 3.3 V logic for SPI/control signals. 5 V will not be applied based on guesswork.

This is a conservative system-level assumption for direct ESP32-S3 interfacing. It is not an assertion of the unidentified module's official rating, internal regulator arrangement, or absolute maximum limits.

## Connector order and carrier mapping

The operator visually confirmed the same printed connector order on both available module variants:

| Order | TFT label | Carrier connection |
|---:|---|---|
| 1 | VCC | 3V3 |
| 2 | GND | GND |
| 3 | CS | GPIO14 |
| 4 | RST | GPIO15 |
| 5 | DC | GPIO16 |
| 6 | SDI | GPIO35 / MOSI |
| 7 | SCK | GPIO36 |
| 8 | LED | GPIO37 backlight net — keep isolated/undriven |
| 9 | SDO | GPIO43 / MISO |

## Constraints

- Do not apply 5 V to VCC or signal pins.
- Do not connect the backlight LED pin directly to an ESP32 GPIO.
- Do not configure or drive GPIO37 until the carrier/module backlight driver, current limiting, and active polarity are understood.
- Module current consumption is unknown and must be measured at first controlled power-up.
- Keep GPIO21 / RELAY_CTRL LOW/OFF and OEM starter relay path disconnected.
- Power OFF during wiring and continuity checks.

## Required checks before first power

1. Verify connector orientation and GND continuity with all power disconnected.
2. Check for shorts between VCC and GND and inspect adjacent-pin soldering/bridges.
3. Trace the Main Board backlight circuit; leave the module LED pin isolated until its safe connection is known.
4. Confirm diagnostic firmware retains GPIO21 LOW/OFF.
5. Apply controlled 3.3 V only after the above checks; measure the 3V3 rail and module current. Stop for rail sag, unexpected current, smell, or abnormal heating.

## Evidence classification

| Item | Status | Evidence |
|---|---|---|
| Connector order | CONFIRMED | Operator visual inspection of both modules |
| Carrier GPIO mapping | DOCUMENTED | Main Board Rev 1.2D schematic/netlist mapping |
| Provisional 3.3 V operating assumption | DECIDED | Conservative system-level choice; not datasheet-confirmed |
| Official module voltage/current rating | UNKNOWN | No model/datasheet/marking supplied |
| Backlight topology/polarity/current path | PENDING | Must inspect carrier circuit |
| Powered wiring / continuity checks | PENDING | No measurements supplied |
| TFT upload / initialization / rendering | PENDING | No physical test evidence |

## Outcome

This report records the provisional voltage and interface assumptions only. It does not authorize unconditional power-up and does not mark Stage 1 hardware testing PASS. Continue with the unpowered wiring/continuity review and backlight-path inspection. Keep relay output safe throughout.
