# Stage 0 — Build Regression Verification Report

**Date:** 2026-12-26  
**Repository:** endyarfian/FLEET-DEVICE  
**Local repository update:** fast-forward from 8460feb to 0fec0ad  
**Environment:** stage-0  
**Result:** **PASS — BUILD ONLY**  
**Evidence source:** operator-provided complete PlatformIO console output

---

## 1. Objective

Verify the Stage 0 source-isolation correction introduced after the previous Stage 0 build failed because PlatformIO attempted to compile the TFT display manager without the Arduino_GFX dependency.

The expected behavior is that Stage 0 compiles its safe input-monitor firmware without compiling src/app/display_manager.cpp and without resolving Arduino_GFX.

## 2. Repository synchronization

Operator ran:

```powershell
git pull --ff-only origin main
```

The local branch fast-forwarded from 8460feb to 0fec0ad. The pull included the Stage 0 build_src_filter correction, Stage 1 documentation, the project memory update and the prior Stage 1 build report.

## 3. Test command

```powershell
pio run -e stage-0
```

## 4. Observed result

**SUCCESS**

| Measurement | Observed |
|---|---:|
| PlatformIO environment | stage-0 |
| Platform | espressif32@6.12.0 |
| Board | esp32-s3-wroom-1-n16r2 |
| Framework package | Arduino-ESP32 2.0.17 |
| Build duration | 23.257 s |
| RAM used | 18,988 bytes / 327,680 bytes (5.8%) |
| Flash used | 260,725 bytes / 3,145,728 bytes (8.3%) |
| Dependency scan | No dependencies |
| Project source compilation shown | src/main.cpp |
| Link | firmware.elf successful |
| Image generation | firmware.bin successful |
| Final PlatformIO summary | 1 succeeded |

The output does not show src/app/display_manager.cpp being compiled. The dependency scan reports “No dependencies”, and the build reaches link and image generation without the previous missing Arduino_GFX_Library.h error.

## 5. Diagnosis and correction verification

Previous failure:
- Stage 0 did not enable TFT functionality in its application path, but PlatformIO's default source discovery still compiled all source files under src/.
- display_manager.cpp includes Arduino_GFX, which is intentionally not a Stage 0 dependency.
- Consequently, Stage 0 failed at the missing Arduino_GFX_Library.h header.

Correction in platformio.ini, under [env:stage-0]:

```ini
build_src_filter =
    +<*>
    -<app/display_manager.cpp>
```

The successful build confirms the source filter is effective for this environment.

## 6. Stage matrix after this run

| Environment | Intended profile | Build status |
|---|---|---|
| stage-0 | Safe input monitor, no TFT dependency | **PASS** |
| stage-1 | ST7789 TFT profile | **PASS** |
| stage-1-ili9341 | ILI9341 TFT profile | **PASS** |

Stage 1 build measurements are retained in firmware/tests/stage-1/REPORT-2026-12-26-fifth-build-results-and-stage0-fix.md.

## 7. Scope and limitations

This run verifies compilation, linking and firmware image generation only. It does not provide evidence of:
- firmware upload during this run;
- serial boot or runtime behavior during this run;
- keypad or RTC behavior during this run;
- GPIO21 voltage measurement during this run;
- TFT wiring, initialization or rendering.

The earlier Stage 0 upload/boot/input/safe-output test remains operator-accepted PASS in REPORT-2026-12-26-final.md. This report does not alter or overstate that historical evidence.

## 8. Safety and next step

- Keep GPIO21 / RELAY_CTRL LOW/OFF.
- Keep the OEM starter relay path disconnected during TFT diagnostics.
- Do not configure or drive GPIO37 backlight until its circuit topology, polarity and current path are verified.
- Before Stage 1 upload, inspect the actual ST7789 module's printed connector labels/order, supply and logic compatibility, and whether MISO is exposed. Carrier net assignments must not be mistaken for module connector order.

**Conclusion:** Stage 0 build regression is resolved and verified. All three firmware environments now pass build-level checks. Stage 1 physical TFT validation remains pending.
