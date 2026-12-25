# Stage 1 — SPI raw readback diagnostic

**Date:** 2026-12-26  
**Implementation status:** Committed to `main`  
**Build status:** PENDING operator verification  
**Upload / physical test status:** PENDING operator verification

## 1. Triggering evidence

The operator tested the runtime auto-detect image with one module installed at a time.

| Installed module | ST7789 RDDID, two passes | ILI9341 indexed D3, two passes |
|---|---|---|
| ST7789 | `C0 D9 FF` | `FF FF` |
| ILI9341 | `00 00 00` | `FF FF` |

Neither result matches the currently accepted ID signatures. These bytes alone cannot distinguish a controller protocol issue from MISO electrical/readback behavior.

## 2. Implementation

The previous ID-based controller decision has been disabled for this diagnostic image. The firmware deliberately reports `controller=UNKNOWN`, does not allocate or initialize either display driver, and avoids guessing.

At boot it now:
1. Samples GPIO43/MISO idle logic level before SPI peripheral initialization, without enabling an internal pull-up or pull-down.
2. Applies the existing hardware reset sequence on GPIO15.
3. Starts the existing FSPI bus with GPIO36 SCK, GPIO43 MISO, GPIO35 MOSI and GPIO14 CS.
4. Runs both raw read transactions at 100 kHz, 500 kHz and 1 MHz, SPI mode 0, MSB first.
5. Captures eight bytes after the command phase for each transaction:
   - ST7789: command 0x04 (RDDID).
   - ILI9341: command 0xD9 with index parameter 0x12, followed by command 0xD3 and eight read clocks.
6. Caches the result. The existing startup report mechanism prints it immediately and replays the cached result five more times at two-second intervals. It does not repeat SPI transactions during replays.

The ILI9341 sequence is a diagnostic candidate based on the existing probe implementation; the raw byte stream is being collected to validate or revise that transaction protocol. It is not asserted as a proven universal read sequence for every module variant.

## 3. Expected serial markers

```text
[TFT][MISO] idle_level=...
[TFT][RAW][100000Hz][ST7789_RDDID_04] ...
[TFT][RAW][100000Hz][ILI9341_D9_12_D3] ...
[TFT][RAW][500000Hz][ST7789_RDDID_04] ...
[TFT][RAW][500000Hz][ILI9341_D9_12_D3] ...
[TFT][RAW][1000000Hz][ST7789_RDDID_04] ...
[TFT][RAW][1000000Hz][ILI9341_D9_12_D3] ...
[TFT][RESULT] controller=UNKNOWN init=NOT_OK backlight=ON mode=RAW_ONLY
```

## 4. Operator verification procedure

From the `firmware/` directory:

```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Capture a complete report with the ST7789 installed. Power OFF before swapping modules, then capture a complete report with the ILI9341 installed. Never connect both modules simultaneously for this test.

If practical, perform a powered-off continuity check from the TFT SDO pin to carrier GPIO43 and verify common ground. Do not change connector order or pin mapping based solely on these logs.

## 5. Safety and scope

- GPIO21 / RELAY_CTRL remains forced LOW/OFF.
- OEM starter relay path remains disconnected.
- GPIO37 backlight behavior is unchanged from the current diagnostic baseline; current limit and GPIO output margin remain unqualified. Stop if abnormal heating, current, 3V3 rail sag, smell or instability appears.
- No `hardware-design/` files or pin assignments were changed.
- No build, upload, or physical result is claimed by this report. Auto-detection remains unverified.
