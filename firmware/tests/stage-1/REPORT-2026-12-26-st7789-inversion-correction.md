# Stage 1 Test Report — ST7789 inversion correction

- Date: 2026-12-26
- Status: IMPLEMENTED; BUILD / UPLOAD / PHYSICAL RE-TEST PENDING
- Repository: `endyarfian/FLEET-DEVICE`
- Scope: `firmware/include/config/display_config.hpp` only for functional change

## Operator observation

With the runtime controller detection and display driver initialization firmware, the operator reported:

| Panel | Six color bars as observed | Text/background |
|---|---|---|
| ILI9341 | Red, green, blue, white, yellow, cyan | White text on black |
| ST7789 | Cyan, magenta, yellow, black, blue, red | Black text on white |

The ST7789 colors are exact RGB complements of the intended colors. This is consistent with display inversion and is not the pattern expected from only swapping red and blue channels.

## Change

Changed:

```cpp
inline constexpr bool ST7789_IPS = true;
```

to:

```cpp
inline constexpr bool ST7789_IPS = false;
```

No other firmware behavior was intentionally changed. In particular:
- ILI9341 profile unchanged.
- RGB565 color constants and bar order unchanged.
- Dimensions, rotation, offsets and SPI frequency unchanged.
- Controller ID signatures unchanged.
- No pin, wiring or hardware-design changes.

## Hypothesis and limitation

The single-variable test targets the ST7789 IPS/inversion setting used by the pinned Arduino_GFX 1.6.0 driver. It is a hypothesis-driven correction, not yet a proven fix. Confirm the actual result on the physical panel before treating it as accepted.

## Test procedure

From `firmware/`:

```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Test ST7789 first. Then power OFF before swapping to ILI9341 and repeat using the same firmware image.

Expected if successful:
- Both panels show red, green, blue, white, yellow, cyan bars.
- Both panels show white text on black.
- Controller identification and driver initialization remain successful for each respective panel.
- ILI9341 appearance remains unchanged.

Capture serial output and a clear photograph of each display. If ST7789 remains inverted, do not add another inversion command or change RGB/BGR ordering without inspecting the exact GFX 1.6.0 initialization path.

## Safety

- GPIO21 / RELAY_CTRL remains forced LOW/OFF.
- OEM starter relay path remains disconnected.
- GPIO37 is driven HIGH by the current Stage 1 diagnostic firmware. Its direct-drive current and electrical margin are not qualified. Stop if abnormal heating, current, 3V3 sag, smell or instability occurs.
- Power OFF before swapping modules.

## Verification record

- Repository implementation: committed.
- PlatformIO build: PENDING operator run.
- Upload: PENDING operator run.
- ST7789 visual re-test: PENDING.
- ILI9341 regression re-test: PENDING.
- Stage 1 physical display qualification: remains PENDING.
