# Stage 1 — TFT Runtime Auto-Detection & Display Validation

**Current result: FUNCTIONAL PASS (operator-confirmed) for the tested ST7789 and ILI9341 modules.**  
**Scope:** 2.8-inch, 240×320 SPI TFT; one firmware image identifies the controller at runtime and initializes the matching driver.  
**Target:** LilyGO T-A7670X-S3 Standard + Fleet Device Main Board Rev 1.2D.  
**Last acceptance:** 2026-12-26 — see [physical display acceptance report](REPORT-2026-12-26-physical-display-acceptance.md).

> This README is the current operational summary. Earlier dated reports are retained as immutable development history. Where an earlier report says PENDING, that status applied at the time it was written; the later acceptance report supersedes it for the functional test result.

## 1. Current status at a glance

| Area | Current status | Boundary |
|---|---|---|
| ST7789 controller identification | PASS | Exact signature `81 81 B3` |
| ILI9341 controller identification | PASS | Exact indexed D3 signature `41 00 93 41` |
| Runtime driver selection | PASS | Strict signature match; unknown/ambiguous IDs fail closed |
| Physical rendering on both modules | PASS | Same runtime auto-detect image, operator-confirmed |
| Text and background | PASS | White text on black |
| Corner markers | PASS | Green, red, blue, white |
| Perimeter | PASS | 1 px white line |
| Visual stability | PASS | 10-minute operator-observed run on both modules |
| Backlight current measurement | NOT TESTED — WAIVED | Explicitly waived; not an acceptance criterion |
| GPIO37 electrical margin / long-term reliability | NOT QUALIFIED | Functional display PASS does not establish electrical qualification |
| SPI margin outside tested operating point | NOT CHARACTERIZED | No sweep or margin qualification claimed |

## 2. Accepted hardware and firmware configuration

### Display variants

- ST7789, 240×320, SPI.
- ILI9341, 240×320, SPI.
- The same Stage 1 firmware image is used for both modules; do not maintain separate controller-specific production images solely for this test.

### Carrier signal mapping

| TFT signal | ESP32-S3 GPIO / rail |
|---|---:|
| CS | GPIO14 |
| RST | GPIO15 |
| DC | GPIO16 |
| SDI / MOSI | GPIO35 |
| SCK | GPIO36 |
| LED / backlight | GPIO37 |
| SDO / MISO | GPIO43 |
| VCC | 3V3 |
| GND | GND |

The operator confirmed the physical connector order on both modules as:

`VCC, GND, CS, RST, DC, SDI, SCK, LED, SDO`.

This is the module connector order, not the carrier GPIO table. Keep those two concepts distinct when wiring.

### Runtime detection signatures

| Controller | Detection method | Accepted signature |
|---|---|---|
| ST7789 | RDID1/RDID2/RDID3 (DA/DB/DC) | `81 81 B3` |
| ILI9341 | Indexed D3 via D9 selectors 0x10–0x13 | `41 00 93 41` |

Only an exact supported signature selects a driver. Unknown or ambiguous results must fail closed; do not guess a controller from a partial byte or shared status-register values.

### Display profile

- Resolution: 240×320.
- Rotation: 0.
- SPI clock: 20 MHz.
- ST7789 inversion profile: `display::ST7789_IPS = false` — retain this accepted setting.
- Library/framework baseline recorded in project build history: Arduino_GFX 1.6.0, PlatformIO `espressif32@6.12.0`, Arduino-ESP32 2.0.17.

## 3. Safety and qualification boundaries

1. GPIO21 / `RELAY_CTRL` must remain LOW/OFF throughout diagnostic testing.
2. OEM starter relay path must remain disconnected.
3. The tested arrangement drives the TFT backlight through GPIO37. The operator waived backlight current measurement; do not reopen it as a Stage 1 blocker or acceptance requirement.
4. That waiver is not evidence that GPIO37 drive current, electrical margin, thermal margin, or long-term reliability is qualified. Record these as open engineering risks, not failed functional tests.
5. The 10-minute visual soak is not an electrical stress test or production qualification.
6. Do not change accepted controller signatures, pin mapping, connector order, SPI frequency, or ST7789 inversion without new evidence and a separately recorded change.
7. Stop if abnormal heating, 3V3 rail sag, smell, brownout, reset, bus contention, or unexpected GPIO state occurs.

## 4. Reproduction

From the `firmware/` directory:

```powershell
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200
```

The two physical TFT variants are tested one at a time with the same Stage 1 image. Before swapping modules, power down the board. Confirm the serial controller-identification and initialization result, then visually check text polarity, corner markers, perimeter and stable rendering.

Historical build evidence for both controller-specific profiles and the Stage 0 source-isolation regression is retained in the dated reports listed in [REPORT-INDEX.md](REPORT-INDEX.md). Do not infer a new build result from this documentation summary; run the commands against the current checkout when a fresh build is required.

## 5. Evidence and report navigation

Start with these documents:

1. [Final physical display acceptance](REPORT-2026-12-26-physical-display-acceptance.md) — authoritative functional result and qualification limits.
2. [Report index](REPORT-INDEX.md) — chronological map of all immutable Stage 1 reports.
3. [Test report template](TEST_REPORT_TEMPLATE.md) — format for any future retest or regression.

The dated reports preserve the diagnostic trail: initial electrical assumptions, connector confirmation, SPI read investigation, controller signature confirmation, driver initialization, build corrections, inversion correction, backlight decision, and final physical acceptance.

## 6. Exit decision

**Stage 1 functional TFT validation is CLOSED — PASS** for the two operator-tested display modules.

This does not close electrical qualification of the GPIO37 backlight path, long-term reliability, or SPI timing margin. Those are explicitly outside the accepted functional test and must not be silently represented as passed.

No Stage 1 source code, PlatformIO configuration, pin assignment, wiring, or `hardware-design/` file is changed by this documentation summary.
