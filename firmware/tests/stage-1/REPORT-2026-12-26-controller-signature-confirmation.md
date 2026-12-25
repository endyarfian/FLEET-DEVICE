# Stage 1 — Controller Signature Confirmation

**Date:** 2026-12-26  
**Repository:** `endyarfian/FLEET-DEVICE`  
**Branch:** `main`  
**Evidence:** Operator-supplied physical serial logs and repository implementation  
**Status:** Both physical signatures confirmed; build/upload re-verification pending.

## 1. Objective

Confirm controller identification from complete register signatures on the 2.8-inch 240×320 SPI modules, using one module connected at a time.

## 2. ST7789 module — operator evidence

```text
[TFT][MISO] idle_level=1 (sampled before SPI begin)
[TFT][MATRIX][100000Hz][ST7789_RDDID_04] 40 C0 D9 FF 80 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ST7789_RDDST_09] 00 30 80 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ST7789_RDDPM_0A] 08 00 00 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ST7789_RDID_DA_DB_DC] 81 81 B3
[TFT][MATRIX][100000Hz][ILI9341_DIRECT_D3] FF FF FF FF FF FF FF FF FF FF FF FF
[TFT][MATRIX][100000Hz][ILI9341_D3_INDEXED_D9_10_TO_13] FF FF FF FF
```

The complete ST7789 RDID sequence is `81 81 B3`, consistent with the ST7789 module. The ILI9341 indexed read does not match.

## 3. ILI9341 module — operator evidence

```text
[TFT][MISO] idle_level=1 (sampled before SPI begin)
[TFT][MATRIX][100000Hz][ST7789_RDDID_04] 00 00 00 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ST7789_RDDST_09] 00 30 80 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ST7789_RDDPM_0A] 08 00 00 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ST7789_RDID_DA_DB_DC] 00 00 00
[TFT][MATRIX][100000Hz][ILI9341_DIRECT_D3] 00 00 00 00 00 00 00 00 00 00 00 00
[TFT][MATRIX][100000Hz][ILI9341_D3_INDEXED_D9_10_TO_13] 41 00 93 41
```

The complete indexed ILI9341 ID4 sequence is `41 00 93 41`, matching the expected ILI9341 pattern. The ST7789 RDID sequence does not match.

## 4. Cross-module analysis

| Observation | ST7789 module | ILI9341 module | Used for identification |
|---|---|---|---|
| MISO idle | HIGH | HIGH | No |
| ST7789 RDID1/2/3 | `81 81 B3` | `00 00 00` | Yes |
| ILI9341 indexed ID4 | `FF FF FF FF` | `41 00 93 41` | Yes |
| RDDST | `00 30 80...` | `00 30 80...` | No |
| RDDPM | `08...` | `08...` | No |

The modules produce distinct complete signatures. Shared status/power values are excluded from identification.

## 5. Repository implementation

Stage 1 now uses strict, fail-closed matching:
- ST7789 only when RDID1/RDID2/RDID3 are exactly `81 81 B3`.
- ILI9341 only when indexed D3 bytes 0..3 are exactly `41 00 93 41`.
- Neither signature or both signatures => `UNKNOWN`.

The firmware emits `[TFT][IDENTIFY]` with both match flags and the selected controller. Driver initialization remains intentionally skipped to isolate identification from display-driver initialization. Two diagnostic format strings that previously emitted literal backslash-n characters were corrected.

No pin mapping, wiring, connector order or `hardware-design/` file was changed.

## 6. Verification status

| Item | Status |
|---|---|
| ST7789 physical signature | PASS — operator serial capture |
| ILI9341 physical signature | PASS — operator serial capture |
| Strict identification logic committed | IMPLEMENTED |
| Local PlatformIO build after change | PENDING |
| Upload of identification-only build | PENDING |
| Same-image identification confirmation after change | PENDING |
| Driver initialization/rendering with same image | PENDING — intentionally disabled |
| 10-minute runtime soak | PENDING |
| GPIO37 electrical/backlight qualification | PENDING — current and margin unmeasured |

## 7. Next test procedure

From `firmware/`:

```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Use the same uploaded image with each module separately. Power OFF before swapping. Expected identify output:

```text
[TFT][IDENTIFY] st7789_match=YES ili9341_match=NO selected=ST7789
[TFT][IDENTIFY] st7789_match=NO ili9341_match=YES selected=ILI9341
```

Capture the identify line and final status for each module. Keep GPIO21 LOW/OFF and OEM starter path disconnected. GPIO37 is still driven HIGH by the current diagnostic baseline; stop if abnormal heating, current, 3V3 rail sag, smell or instability occurs.

## 8. Conclusion

The physical logs provide complete, distinct signatures for both controllers. This supports a strict identification decision, but does not yet prove the new code compiles or that the same image initializes and renders on both displays. Stage 1 remains open.
