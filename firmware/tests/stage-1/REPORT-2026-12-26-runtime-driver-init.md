# Stage 1 — Runtime TFT Driver Initialization

**Date:** 2026-12-26
**Status:** Implementation committed; build, upload and physical rendering verification pending.

## 1. Prior physical identification evidence

The operator confirmed that the same Stage 1 image recognizes both controller variants:
- ILI9341 status output: `controller=ILI9341 init=NOT_OK backlight=ON`.
- ST7789 matrix output: RDID1/RDID2/RDID3 = `81 81 B3`, final controller `ST7789`.
- The previously established ILI9341 indexed ID4 signature is `41 00 93 41`.

`init=NOT_OK` belonged to the identification-only revision, which intentionally skipped display driver initialization. It was not a controller-detection failure.

## 2. Code change

After the raw SPI probe, firmware accepts exactly one of two signatures:
- ST7789: `81 81 B3`.
- ILI9341: `41 00 93 41`.

For one unique match, `DisplayManager` constructs the matching `Arduino_ST7789` or `Arduino_ILI9341` driver and calls `gfx_->begin(display::SPI_FREQUENCY_HZ)` (configured 20 MHz). Unknown/ambiguous signatures, null allocation or failed begin prevent rendering.

On successful initialization, the existing `main.cpp` path calls the shared diagnostic renderer: header, six color bars, frame/crosshair, four corner markers and footer. The Stage 1 banner and heartbeat now identify the runtime TFT test.

GPIO37 remains OUTPUT/HIGH before probe and initialization, preserving the operator-tested diagnostic baseline. Its direct-drive current and electrical margin are not qualified. GPIO21 remains LOW/OFF; OEM starter path must remain disconnected. No pin map, connector, wiring or hardware-design files changed.

## 3. Operator test procedure

From `firmware/`:

```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Use the same uploaded image with one module at a time. Power OFF before swapping. Capture `[TFT][IDENTIFY]`, `[TFT][INIT]`, `[TFT][RESULT]`, and a photo of each rendered panel.

Expected ST7789 serial markers:

```text
[TFT][IDENTIFY] st7789_match=YES ili9341_match=NO selected=ST7789
[TFT][INIT] success controller=ST7789
[TFT][RESULT] controller=ST7789 init=OK backlight=ON mode=RUNTIME_INIT
```

Expected ILI9341 serial markers:

```text
[TFT][IDENTIFY] st7789_match=NO ili9341_match=YES selected=ILI9341
[TFT][INIT] success controller=ILI9341
[TFT][RESULT] controller=ILI9341 init=OK backlight=ON mode=RUNTIME_INIT
```

Visually inspect orientation, all four corners, color order, inversion, offsets and clipping. A serial init success is not by itself proof of correct rendering.

## 4. Verification matrix

| Item | Status |
|---|---|
| ST7789 signature recognition | PASS — operator evidence |
| ILI9341 signature recognition | PASS — operator confirmation and prior indexed-ID evidence |
| Runtime driver initialization code | IMPLEMENTED |
| Local build after this change | PENDING |
| Upload after this change | PENDING |
| ST7789 rendering with common image | PENDING |
| ILI9341 rendering with common image | PENDING |
| 10-minute soak | PENDING |
| SPI 20 MHz margin | PENDING |
| GPIO37 electrical/backlight qualification | PENDING |

## 5. Safety

Keep GPIO21/RELAY_CTRL LOW/OFF and the OEM starter path disconnected. GPIO37 is driven HIGH by the diagnostic baseline; stop if abnormal heating, current, 3V3 rail sag, smell or instability occurs. Power OFF before swapping TFT modules.

## 6. Conclusion

The code now proceeds from verified controller identification to the matching runtime driver. No build, upload or rendering PASS is claimed until the operator supplies fresh evidence for this revision.