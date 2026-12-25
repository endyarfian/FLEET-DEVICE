# Stage 1 — Indexed controller ID follow-up

**Date:** 2026-12-26  
**Implementation status:** Committed to `main`  
**Build status:** PENDING operator verification  
**Upload / physical test status:** PENDING operator verification

## 1. Operator test evidence

### ILI9341 module

```text
[TFT][MISO] idle_level=1
[TFT][MATRIX][100000Hz][ST7789_RDDID_04] 00 00 00 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ST7789_RDDST_09] 00 30 80 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ST7789_RDDPM_0A] 08 00 00 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ILI9341_DIRECT_D3] 00 00 00 00 00 00 00 00 00 00 00 0F
[TFT][MATRIX][100000Hz][ILI9341_D9_12_THEN_D3] 93 FF FF FF FF FF FF FF FF FF FF FF
```

### ST7789 module

```text
[TFT][MISO] idle_level=1
[TFT][MATRIX][100000Hz][ST7789_RDDID_04] 40 C0 D9 FF 80 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ST7789_RDDST_09] 00 30 80 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ST7789_RDDPM_0A] 08 00 00 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ILI9341_DIRECT_D3] 00 00 00 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ILI9341_D9_12_THEN_D3] 00 00 00 00 00 00 00 00 00 00 00 00
```

Both logs were repeated by cached startup reporting; the repeated reports do not represent additional SPI bus transactions.

## 2. Protocol interpretation

The prior indexed transaction sent D9 parameter `0x12`, followed by D3. The D9 indexed-read convention uses `0x10 + index`; therefore `0x12` selects byte index 2. The ILI9341 module returning `0x93` at that selected position is consistent with a single indexed ID4 byte. The subsequent `FF` values should not be treated as a multi-byte ID response.

A public SPI register-read reference explains that ILI9341 ID4 (`0xD3`) is read using indexed access and documents an example indexed sequence `41 00 93 41`. This is a protocol reference/example, not a guaranteed expected signature for every module or clone:
- https://github.com/ropg/spi_lcd_read
- ILI9341 datasheet read-cycle section: https://www.digikey.com/htmldatasheets/production/1640716/0/0/1/ILI9341-Datasheet.pdf

The ST7789 module's RDDID stream `40 C0 D9 FF 80...` remains nonstandard/unvalidated relative to the common reference signatures. RDDST and RDDPM returning the same initial bytes on both modules does not uniquely identify either controller.

## 3. Firmware follow-up implemented

The diagnostic firmware now adds:
1. ILI9341 ID4 indexed byte reads for indexes 0, 1, 2, and 3. D9 parameters are `0x10`, `0x11`, `0x12`, and `0x13`. Each D9 selector transaction is followed by a separate CS transaction for the D3 register read.
2. ST7789 RDID1, RDID2, and RDID3 single-byte reads using commands `0xDA`, `0xDB`, and `0xDC`.
3. Existing 12-byte direct register captures and common RDDID/RDDST/RDDPM captures are retained.

Expected additional serial markers:

```text
[TFT][MATRIX][100000Hz][ST7789_RDID_DA_DB_DC] xx xx xx
[TFT][MATRIX][100000Hz][ILI9341_D3_INDEXED_D9_10_TO_13] xx xx xx xx
```

Potential confirmation pattern for an ILI9341-like controller is a credible four-byte indexed sequence such as `41 00 93 41`, but do not enable auto-detection based only on this external example. Confirm repeatability and contrast against the ST7789 module first.

## 4. Operator verification

From `firmware/`:

```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Capture the complete report with each module separately. Power OFF before swapping. Send the two new marker lines plus the full matrix from both modules.

## 5. Safety and scope

- Controller remains `UNKNOWN`; display-driver initialization remains intentionally skipped.
- GPIO21 / `RELAY_CTRL` remains forced LOW/OFF; OEM starter path must remain disconnected.
- Backlight GPIO37 behavior is unchanged; electrical margin/current remain unqualified.
- No wiring, connector, pin map, or `hardware-design/` files changed.
- Build, upload, and physical validation of this follow-up remain PENDING.
