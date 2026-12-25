# Stage 1 — Second Local Build Attempt / Workspace Mismatch

- Date: 2026-12-26
- Stage: 1 — TFT display bring-up
- Current physical controller: ST7789 (operator-confirmed)
- Repository target: `endyarfian/FLEET-DEVICE`, branch `main`
- Platform expected: `espressif32@6.12.0` / Arduino-ESP32 2.0.17
- Test command: `pio run -e stage-1`
- Clean commands: `pio run -e stage-1 -t clean`, `stage-1-ili9341 -t clean`, `stage-0 -t clean`
- Clean result: SUCCESS for all three environments
- Stage 1 build result: FAIL
- Stage 1 status: PENDING — local workspace/configuration mismatch suspected

## 1. Operator-submitted evidence

The three clean operations succeeded. The subsequent `stage-1` compile failed with:
- Dependency graph reported `GFX Library for Arduino @ 1.7.0`.
- `src/main.cpp:54`: `fleet::display` has not been declared.
- GFX ESP32 SPI databus could not find `esp32-hal-periman.h`.
- `inline constexpr` declarations emitted C++17 language-standard warnings.
- Environment summary: `stage-1 FAILED`.

No successful firmware image was produced and no upload should be attempted.

## 2. Comparison with the corrective repository state

The current `main` branch files fetched for review contain:
- `platformio.ini`: GFX pinned to `moononournation/GFX Library for Arduino@1.6.2`.
- Common `build_flags`: `-std=gnu++17`.
- `src/main.cpp`: conditionally includes `config/display_config.hpp` for Stage 1.
- `include/config/display_config.hpp`: declares `fleet::display::CONTROLLER_NAME`.

The submitted local build output exhibits all three pre-correction symptoms simultaneously. Therefore, this run does not verify the corrective repository state. The most likely explanation is that the local checkout/configuration used by PlatformIO is not synchronized with the current `main` branch, or PlatformIO is being invoked from a different project/configuration root. A stale installed dependency may also remain under `.pio/libdeps`, but that alone does not explain the old compiler flags and missing namespace declaration.

## 3. Required local diagnosis

From the intended repository root, verify:
1. `git rev-parse --show-toplevel` points to `D:\\DIY PROJECT\\A.T.O.M\\FLEET-DEVICE`.
2. `git branch --show-current` is `main`.
3. `git status --short` is reviewed before pulling, so local edits are not overwritten.
4. `git pull --ff-only origin main` completes successfully.
5. `firmware/platformio.ini` contains GFX `@1.6.2` and `-std=gnu++17`.
6. `firmware/src/main.cpp` includes `config/display_config.hpp` inside the Stage 1 conditional.

Then, from `firmware/`, remove the stale PlatformIO package cache and rebuild:
```powershell
Remove-Item -Recurse -Force .pio
pio run -e stage-1
```

The expected dependency graph must explicitly show GFX Library for Arduino `@ 1.6.2`. The build log must no longer emit the C++17 inline-variable warnings or the `fleet::display` namespace error.

After ST7789 succeeds, run:
```powershell
pio run -e stage-1-ili9341
pio run -e stage-0
```

## 4. Safety and test boundary

- Do not upload the failed build.
- Keep GPIO21 / `RELAY_CTRL` LOW/OFF.
- Keep the OEM starter relay path disconnected.
- GPIO37 backlight remains unconfigured and undriven pending electrical verification.
- No TFT wiring, rendering, backlight or runtime test was performed in this attempt.

## 5. Test matrix

| Test | Result |
|---|---|
| Clean stage-1 | PASS — cleanup only |
| Clean stage-1-ili9341 | PASS — cleanup only |
| Clean stage-0 | PASS — cleanup only |
| Stage-1 compile from submitted local workspace | FAIL |
| Verification of current main corrective files | PASS — repository files reviewed |
| Build using synchronized current main | PENDING |
| Stage-1-ili9341 compile | NOT RUN in this attempt |
| Stage-0 compile | NOT RUN in this attempt |
| TFT physical test | NOT RUN |
| GPIO21 physical voltage check during Stage 1 | NOT RUN |

## 6. Final assessment

This is a second failed local Stage 1 build attempt, but it still does not test the corrective source/configuration currently present on `main`. Resolve and document the local checkout/configuration mismatch first. Stage 1 remains PENDING; no upload or hardware qualification is authorized by this result.
