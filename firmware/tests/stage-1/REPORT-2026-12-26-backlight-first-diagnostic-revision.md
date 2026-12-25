# Stage 1 — Backlight-first runtime diagnostic revision

**Date:** 2026-12-26  
**Status:** IMPLEMENTED; BUILD / UPLOAD / HARDWARE VERIFICATION PENDING

## Triggering observation
The operator built and ran runtime auto-detect firmware at commit `844a44c`. Captured COM8 output contained only periodic Stage 1 heartbeat lines. No startup banner, `[TFT]`, `[TFT][PROBE]` or `[TFT][DETECT]` lines were captured. Both modules were reported completely dark. A direct-filter monitor capture reproduced the missing startup/TFT lines.

This does not prove controller probing failed; available serial evidence did not identify the failing step.

## Code-review finding
Previously GPIO37 was configured and driven HIGH only after a trusted controller ID was read and a driver object was created. The UNKNOWN branch returned before GPIO37 initialization. Therefore an unrecognized/unreadable ID would leave the directly connected backlight pin undriven. This is a credible defect in the diagnostic sequence, not yet confirmed as the sole cause.

## Changes implemented
1. Configure GPIO37 OUTPUT and drive it HIGH at the beginning of `DisplayManager::begin()`, before reset and controller probing.
2. Keep backlight ON if controller detection returns UNKNOWN.
3. Keep backlight ON if driver allocation or `gfx_->begin()` fails; report initialization result.
4. Expose `controllerName()`, `initialized()` and `backlightEnabled()`.
5. Emit recurring `[TFT][STATUS]` every five seconds in Stage 1 loop, independently of one-time startup banner.
6. Preserve GPIO21 LOW/OFF before peripheral initialization. No starter relay command added.
7. No hardware-design files, pin mappings, controller ID signatures, SPI clock or geometry changed.

## Expected serial evidence

Detected controller:
```text
[TFT][DETECT] Controller identified: ST7789
[TFT] Driver init result: SUCCESS
[TFT][STATUS] controller=ST7789 init=OK backlight=ON
```

Unknown controller:
```text
[TFT][DETECT] UNKNOWN — no trusted controller ID; refusing to guess
[TFT] Driver init skipped: controller UNKNOWN; backlight remains ON
[TFT][STATUS] controller=UNKNOWN init=NOT_OK backlight=ON
```

UNKNOWN is a diagnostic result, not a display PASS. If the backlight illuminates but no graphics appear, investigate MISO readback and driver selection separately.

## Operator verification procedure
From `firmware/`:
```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
```

If both builds succeed:
```powershell
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Capture recurring `[TFT][STATUS]` and all `[TFT][PROBE]` / `[TFT][DETECT]` output. Test one module at a time and power down before swapping.

## Electrical and operational cautions
- TFT LED is directly connected to GPIO37 per operator confirmation. Its current draw and module-side current limiting are unmeasured. Driving GPIO37 HIGH before detection is a diagnostic action, not proof that direct GPIO drive is electrically qualified.
- Stop immediately if abnormal heating, current, 3V3 rail sag, smell or instability appears.
- Keep GPIO21 / RELAY_CTRL LOW/OFF and OEM starter relay path disconnected.
- No hardware-design changes were made.

## Verification status

| Item | Status |
|---|---|
| Code revision | IMPLEMENTED |
| Stage 1 build | PENDING |
| Stage 0 regression build | PENDING |
| Stage 1 upload | PENDING |
| ST7789 auto-detect + rendering | PENDING |
| ILI9341 auto-detect + rendering | PENDING |
| GPIO37 electrical qualification | NOT VERIFIED |
| GPIO21 relay-safe state | Preserved in code; verify during test |

Do not mark runtime auto-detection PASS until the same firmware image correctly identifies and renders on both physical modules.
