# Stage 1 — Five-repeat boot diagnostic logging

**Date:** 2026-12-26  
**Status:** IMPLEMENTED; LOCAL BUILD / UPLOAD / HARDWARE VERIFICATION PENDING

## Trigger

The operator captured COM8 output containing only:
```text
[TFT][STATUS] controller=UNKNOWN init=NOT_OK backlight=ON
[HEARTBEAT] stage-1 TFT diagnostic running; relay remains OFF
```
The startup banner and detailed probe logs were not present in the capture. Both TFT modules were reported to show a white screen.

## Change

- Cache both ST7789 RDDID read attempts, preserving manufacturer/version/driver bytes and each signature-match result.
- Cache both ILI9341 indexed D3 ID attempts, preserving ID2/ID3 bytes and each signature-match result.
- Add `DisplayManager::printDiagnosticReport()` to print the cached raw values and final controller/init/backlight state.
- Print one diagnostic report immediately after the initial boot probe.
- Replay the complete startup/input report and cached TFT diagnostic report five additional times at 2-second intervals after setup.
- Keep the compact five-second TFT status and heartbeat output.
- Replays print cached values only; they do not reset the TFT or repeat SPI transactions.

## Expected capture

```text
========================================
FLEET DEVICE — FIRMWARE DIAGNOSTICS
Target: LilyGO T-A7670X-S3 Standard
Mode: STAGE 1 — TFT AUTO-DETECT
Relay command: FORCED LOW / OFF
========================================
[TFT][BOOT-REPORT] ---- cached controller probe ----
[TFT][PROBE][ST7789] pass1=... id=...; pass2=... id=...
[TFT][PROBE][ILI9341] pass1=... id2=...; pass2=... id2=...
[TFT][RESULT] controller=UNKNOWN init=NOT_OK backlight=ON
```

The report should appear once immediately after setup and five additional times at approximately 2-second intervals. Exact timestamps may vary with USB CDC attachment and loop timing.

## How to verify

From `firmware/`:
```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
```

If both builds pass:
```powershell
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Open the monitor and press RESET/EN once if necessary. Save the full output from the startup banner through the fifth replay. Test one module at a time.

## Interpretation guide

- All ID bytes `00`: possible MISO held LOW, no response, wrong bus mapping, or transaction/read timing issue.
- All ID bytes `FF`: possible MISO floating/high, SDO not driven, CS/read protocol issue, or no response.
- Stable nonzero/non-FF bytes that fail signature checks: controller variant or command protocol may differ; investigate before changing signatures.
- Valid signature but driver init fails: inspect reset, command/data, SPI write path and driver configuration.
- Valid signature and init success but white screen: investigate panel geometry, reset timing, SPI write path and panel-specific initialization.

These are diagnostic possibilities, not conclusions from the current test.

## Safety and scope

- GPIO21 / RELAY_CTRL remains LOW/OFF.
- OEM starter relay path remains disconnected.
- GPIO37 behavior remains as previously implemented; direct LED current and module current limiting are not electrically qualified. Stop on abnormal heating, current, 3V3 rail sag, smell or instability.
- No hardware-design files, wiring maps, pin assignments, controller signatures or SPI settings were changed.

## Verification matrix

| Item | Status |
|---|---|
| Cached probe values implementation | COMMITTED |
| Five post-boot report replays | COMMITTED |
| Stage 1 local build | PENDING |
| Stage 0 regression build | PENDING |
| Upload and five-report capture | PENDING |
| ST7789 auto-detect/render | PENDING |
| ILI9341 auto-detect/render | PENDING |