# Stage 1 — TFT Display Bring-up (ILI9341 / ST7789)

**Target:** LilyGO T-A7670X-S3 Standard + Fleet Device Main Board Rev 1.2D  
**Display requirement:** 2.8-inch, 240×320, SPI, ILI9341 and ST7789 controller variants  
**PlatformIO environment:** `stage-1` (to be added when implementation is ready)  
**Status:** PREPARATION ONLY — hardware execution blocked until Stage 0 is PASS and module details are confirmed.

---

## 1. Objective

Bring up the TFT through a reusable display abstraction while supporting two controller profiles:

- ILI9341
- ST7789

The application layer should call one common display interface. Controller-specific initialization and panel parameters must remain isolated in the corresponding driver/profile configuration.

The same firmware source tree must support both controller types. Whether this is delivered as one binary with explicit runtime profile selection or as two build profiles is not yet decided. Do not claim automatic controller detection until it has been demonstrated on the exact modules.

## 2. Confirmed operator requirements

| Attribute | Requirement |
|---|---|
| Physical size | 2.8 inch |
| Resolution | 240 × 320 pixels |
| Interface | SPI |
| Controller variants | ILI9341 and ST7789 |
| Firmware architecture | One common application/display API, controller-specific profiles |
| Carrier board | Main Board Rev 1.2D |

The operator has stated that the two controller variants share the same SPI pinout. This is treated as a shared interface requirement, not proof that every module has identical physical connector order, reset/backlight wiring, or panel offsets.

## 3. Carrier schematic pin assignments

The current carrier schematic/netlist mapping in `docs/HARDWARE_PIN_MAPPING.md` records:

| Signal | ESP32-S3 GPIO | Carrier net |
|---|---:|---|
| TFT CS | GPIO14 | `TFT_CS_IO14` |
| TFT RESET | GPIO15 | `TFT_RST_IO15` |
| TFT D/C | GPIO16 | `TFT_DC_IO16` |
| SPI MOSI | GPIO35 | `TFT_MOSI_IO35` |
| SPI SCK | GPIO36 | `TFT_SCK_IO36` |
| Backlight control | GPIO37 | `TFT_BL_IO37` |
| SPI MISO | GPIO43 | `TFT_MISO_IO43` |
| Supply | 3V3 | `VCC_3V3` |
| Ground | GND | `GND` |

**Important:** These are carrier-board net assignments. They do not establish the TFT module's physical pin sequence. Before wiring, match each module's printed pin labels to the carrier connector using its own documentation/continuity checks. Do not assume that two modules with the same SPI signals have the same connector order.

## 4. Controller profile requirements

Each controller profile must explicitly account for the module-specific parameters that may differ:

- Controller initialization sequence.
- Width and height.
- Rotation/orientation and coordinate origin.
- X/Y offsets, including ST7789 panel offsets where applicable.
- RGB/BGR color order.
- Display inversion setting.
- Reset behavior and startup delay.
- SPI frequency validated against the actual module and wiring.
- MISO availability/readback capability.
- Backlight enable polarity and electrical driver arrangement.

Do not hard-code a single panel configuration and assume it works on both controllers.

## 5. Architecture requirements

Recommended logical structure (file names may be refined during implementation):

- `config/display_config.hpp`: selected display profile and common pin binding.
- `drivers/display/`: controller-specific setup/profile code.
- `app/display_manager.hpp/.cpp`: common application-facing display operations.
- `tests/stage-1/`: procedure, report template, and immutable test-session reports.

The rest of the application should not need to know which controller is installed. It should use common operations such as initialization, clear, text, primitive drawing, and status screen rendering.

Avoid blocking delays in the main application loop. Any controller-specific reset/initialization wait should be confined to display startup and kept to the minimum required by the module specification.

## 6. Safety and prerequisites

1. Stage 0 must be formally PASS before executing Stage 1 on the hardware.
2. Keep the OEM starter relay path disconnected.
3. Preserve GPIO21 / `RELAY_CTRL` LOW/OFF. TFT testing must not initialize or alter GPIO21.
4. Confirm 3.3 V logic compatibility for every TFT signal. Do not connect a 5 V logic module directly to ESP32-S3 GPIO.
5. Confirm the backlight circuit and current path. Do not drive a bare LED backlight directly from GPIO37 unless the schematic explicitly provides an appropriate driver.
6. Verify the exact module pin labels before connecting the cable.
7. Do not initialize other peripherals during this isolated TFT bring-up test.

## 7. Information required before implementation freeze

- Whether the operator has two separate modules (one ILI9341 and one ST7789) or one module sold/configured as either controller variant.
- Whether a single binary must select the controller at runtime, or separate PlatformIO build profiles are acceptable.
- Exact module board markings/photos and pin labels.
- Backlight pin behavior and whether the module includes a current-limiting/driver circuit.
- Any module-specific resolution, offsets, inversion, and color-order information supplied by its vendor.

## 8. Test procedure outline

The detailed procedure will be finalized after module identity and driver/profile strategy are confirmed.

Planned checks:

1. Confirm Stage 0 PASS and record firmware commit.
2. Verify module supply voltage and logic compatibility before connecting signals.
3. Verify cable continuity and signal-to-signal mapping.
4. Build the selected Stage 1 profile.
5. Upload via ESP-USB.
6. Verify display reset and initialization.
7. Run color-fill checks (black, white, red, green, blue).
8. Verify orientation and all four corners with coordinate markers.
9. Verify text rendering and clipping at 240×320.
10. Verify backlight control and check for abnormal heating/current.
11. Repeat the same test matrix for both ILI9341 and ST7789 variants.
12. Confirm GPIO21 remains LOW/OFF throughout.

## 9. Pass criteria

Stage 1 can be marked PASS only when both controller variants have been physically tested and all required checks pass:

- Correct controller profile selected for the installed module.
- Stable initialization with no blank screen, corruption, or repeated reset.
- Correct 240×320 geometry and orientation.
- Correct color order and inversion.
- Correct offsets; all four corners render at expected coordinates.
- Text and primitive graphics render without unexpected clipping.
- Backlight operates safely with no abnormal heating/current.
- No interference with Stage 0 input diagnostics.
- GPIO21 remains LOW/OFF.
- Build/upload logs, photos, measurements, and serial output are saved in the stage report.

If only one controller variant is physically available, report the other as NOT TESTED; do not declare full dual-controller support PASS.

## 10. Failure handling

- Blank/white screen: stop and verify supply, GND, CS, RESET, D/C, MOSI, SCK, and module pin labels.
- Incorrect colors: inspect RGB/BGR order and inversion profile.
- Shifted/cropped image: verify panel geometry and offsets for the exact module.
- No MISO/readback: do not assume the controller is faulty; confirm whether the module exposes MISO and whether the selected test requires it.
- Backlight not working: inspect the module's backlight driver and polarity before changing GPIO behavior.
- Abnormal current/heat: stop and disconnect power safely; record measurements and wiring.

Never change pin assignments by guess. Any hardware discrepancy must be reconciled against the schematic and module documentation before proceeding.
