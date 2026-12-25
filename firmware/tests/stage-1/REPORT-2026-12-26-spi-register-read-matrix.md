# Stage 1 — SPI register read matrix

**Date:** 2026-12-26  
**Implementation status:** Committed to `main`  
**Build status:** PENDING operator verification  
**Upload / physical test status:** PENDING operator verification

## 1. Triggering physical evidence

The operator supplied the following raw SPI captures using the preceding diagnostic firmware, with one module installed at a time.

### ST7789 module

```text
[TFT][MISO] idle_level=1
[TFT][RAW][100000Hz][ST7789_RDDID_04] 40 C0 D9 FF 80 00 00 00
[TFT][RAW][100000Hz][ILI9341_D9_12_D3] 00 00 00 00 00 00 00 00
[TFT][RAW][500000Hz][ST7789_RDDID_04] 40 C0 D9 FF 80 00 00 00
[TFT][RAW][500000Hz][ILI9341_D9_12_D3] 00 00 00 00 00 00 00 00
[TFT][RAW][1000000Hz][ST7789_RDDID_04] 40 C0 D9 FF 80 00 00 00
[TFT][RAW][1000000Hz][ILI9341_D9_12_D3] 00 00 00 00 00 00 00 00
```

### ILI9341 module

```text
[TFT][MISO] idle_level=1
[TFT][RAW][100000Hz][ST7789_RDDID_04] 00 00 00 00 00 00 00 00
[TFT][RAW][100000Hz][ILI9341_D9_12_D3] 93 FF FF FF FF FF FF FF
[TFT][RAW][500000Hz][ST7789_RDDID_04] 00 00 00 00 00 00 00 00
[TFT][RAW][500000Hz][ILI9341_D9_12_D3] 93 FF FF FF FF FF FF FF
[TFT][RAW][1000000Hz][ST7789_RDDID_04] 00 00 00 00 00 00 00 00
[TFT][RAW][1000000Hz][ILI9341_D9_12_D3] 93 FF FF FF FF FF FF FF
```

## 2. Interpretation (limited)

- Both modules show MISO idle HIGH.
- Each module returns a stable, module-distinct stream at all three tested frequencies. A simple frequency-sensitivity explanation is therefore less likely.
- The ST7789 response `40 C0 D9 FF 80...` is repeatable but is not an accepted/validated ST7789 ID signature.
- The ILI9341 response begins with `0x93`, which may be relevant to its ID, but the expected `0x41` partner has not been recovered. Dummy-byte alignment and command sequencing remain open.
- These observations do not justify changing the pin map, declaring a module defective, or enabling a driver.

## 3. New implementation

The frequency sweep has been replaced by a focused register-read matrix at 100 kHz, SPI mode 0, MSB first. The firmware captures twelve bytes per transaction and prints the complete stream:

| Module/protocol candidate | Command sequence | Purpose |
|---|---|---|
| ST7789 RDDID | `0x04` | Read display identification |
| ST7789 RDDST | `0x09` | Compare display status readback |
| ST7789 RDDPM | `0x0A` | Compare power-mode readback |
| ILI9341 direct D3 | `0xD3` | Test D3 without D9 indexed preamble |
| ILI9341 indexed D3 | `0xD9`, parameter `0x12`, then `0xD3` | Compare with prior candidate sequence |

For direct reads, each command receives a fresh CS assertion. DC is LOW during the command and HIGH during read clocks. The indexed ILI9341 candidate records the full D9 parameter and D3 sequence. Twelve bytes are retained so possible dummy-byte positions can be compared at offsets 0–7 without choosing an alignment in firmware.

The raw streams are cached once at boot and replayed by the existing startup diagnostic report. Report replay does not repeat SPI transactions.

## 4. Expected serial markers

```text
[TFT][MISO] idle_level=...
[TFT][MATRIX][100000Hz][ST7789_RDDID_04] <12 bytes>
[TFT][MATRIX][100000Hz][ST7789_RDDST_09] <12 bytes>
[TFT][MATRIX][100000Hz][ST7789_RDDPM_0A] <12 bytes>
[TFT][MATRIX][100000Hz][ILI9341_DIRECT_D3] <12 bytes>
[TFT][MATRIX][100000Hz][ILI9341_D9_12_THEN_D3] <12 bytes>
[TFT][MATRIX][ALIGNMENT] inspect each 12-byte stream at offsets 0..7; no byte offset is preselected
[TFT][RESULT] controller=UNKNOWN init=NOT_OK backlight=ON mode=REGISTER_MATRIX
```

## 5. Operator verification procedure

From the `firmware/` directory:

```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Capture the complete matrix with the ST7789 installed. Power OFF before swapping modules, then capture the complete matrix with the ILI9341 installed. Use the same generated `stage-1` firmware image for both tests. Include the startup report and all five cached replays if available.

For each 12-byte stream, retain the exact byte order and evaluate candidate windows at offsets 0–7. In particular, check whether an ILI9341 stream contains a credible `93 41` sequence at any offset, and whether the other commands produce plausible, repeatable status bytes.

## 6. Safety and scope

- Firmware intentionally reports `controller=UNKNOWN` and skips display-driver initialization. This is a readback experiment, not a display bring-up image.
- GPIO21 / `RELAY_CTRL` remains forced LOW/OFF.
- OEM starter relay path must remain disconnected.
- GPIO37 backlight behavior is unchanged from the current diagnostic baseline; its current limit and GPIO electrical margin are not qualified. Stop if abnormal heating, current, 3V3 rail sag, smell or instability occurs.
- No pin assignments, connector order, or `hardware-design/` files were changed.
- This report records implementation and prior operator evidence only. It does not claim that the new code builds, uploads, or passes physical testing.
