# FLEET DEVICE Firmware — Project Memory

> Living engineering log. Update after each completed stage and whenever a special instruction, confirmed decision, changed constraint, or important finding is issued. Separate code/build verification from physical hardware evidence.

## Project identity
- Repository: `endyarfian/FLEET-DEVICE`, branch `main`.
- Firmware root: `firmware/`.
- Target: LilyGO T-A7670X-S3 Standard; ESP32-S3-WROOM-1, 16 MB flash, 2 MB PSRAM.
- Framework/build: Arduino / PlatformIO, `espressif32@6.12.0`, Board ID `esp32-s3-wroom-1-n16r2`.
- Official PlatformIO `espressif32@6.12.0` resolves Arduino-ESP32 2.0.17; it does not provide Arduino Core 3.x APIs.
- Serial: 115200 baud; upload: 460800 baud.

## Permanent engineering/repository rules
1. Fetch current `main` before every repository change.
2. Never guess GPIOs, connector pin order, signal polarity, controller, or module variant. Verify from schematic/netlist or reliable component/module documentation.
3. Distinguish schematic-derived mappings from physical bench verification.
4. Do not modify `hardware-design/` unless explicitly requested.
5. Firmware should be modular and non-blocking in its main application loop.
6. GPIO21 / `RELAY_CTRL` must remain LOW/OFF during diagnostic stages. No starter path connected/activated during TFT bring-up.
7. Every stage requires a repeatable `README.md`, report template, and immutable dated test report(s). Never overwrite old session evidence.
8. Update this file after every completed stage and every special instruction/decision.
9. Record PASS/FAIL/BLOCKED/PENDING accurately. Operator acceptance may close a stage while evidence gaps remain, but those gaps must be retained.
10. Never claim a build or physical test passed unless the output/evidence exists.

## Schematic-derived carrier pin allocation
Source: `firmware/docs/HARDWARE_PIN_MAPPING.md`, netlist Main Board Rev 1.2D.
- GPIO21: `RELAY_CTRL`, LOW/OFF safe.
- GPIO1: `IGN_SENSE`, active-low.
- GPIO41: `BYPASS_SENSE`, active-low STARTER_NO live sense; not a key START request.
- GPIO38/39/40/47: active-low keypad UP/DOWN/OK/BACK.
- TFT: CS GPIO14, RST GPIO15, DC GPIO16, MOSI GPIO35, SCK GPIO36, BL GPIO37, MISO GPIO43.
- RTC: SDA GPIO2, SCL GPIO13.
- R503: ESP RX GPIO11, ESP TX GPIO12, wake GPIO44.
These are carrier net assignments, not physical pin order on a peripheral module. Match module labels before wiring.

## Peripheral context
- RTC: external DS3231 module on breadboard temporarily substitutes for onboard DS3231M U8 because carrier PCB is not fabricated. Operator confirms SDA GPIO2, SCL GPIO13, 3V3 and GND wiring matches schematic. Do not parallel-connect external module when onboard RTC is populated.
- TFT operator requirement: 2.8-inch, 240×320, SPI. One source tree/common display API must support either ILI9341 or ST7789. Controller-specific initialization profiles are allowed.
- Controller selection is explicit at build time; do not assume automatic controller detection.
- Backlight GPIO37 must not be configured until the module/carrier backlight driver and active polarity are confirmed.
- Shared SPI signals do not prove identical connector pin order, offsets, inversion, color order, rotation or reset behavior.

## Firmware architecture and environments
- `stage-0`: safe input monitor baseline; retained for regression.
- `stage-1`: TFT diagnostic firmware, selected profile ST7789.
- `stage-1-ili9341`: alternate ILI9341 build profile using the same source tree.
- Platform: `espressif32@6.12.0` (Arduino-ESP32 2.0.17).
- TFT library currently pinned to `moononournation/GFX Library for Arduino@1.6.0`. GFX 1.6.1 avoids the `esp32-hal-periman.h` include but has a separate ESP32-S3 RGB-panel compilation regression against Arduino-ESP32 2.0.17 (`esp_rgb_panel_t` undeclared). Upstream issue #723 reports that exact failure and identifies 1.6.0 as working. Do not upgrade the library without deliberately migrating and validating the framework.
- C++ language standard explicitly set to `gnu++17` to support existing `inline constexpr` pin/config declarations.
- Common display API: `firmware/include/app/display_manager.hpp`.
- Controller/panel settings: `firmware/include/config/display_config.hpp`.
- Driver implementation: `firmware/src/app/display_manager.cpp`.
- Stage 1 test main is selected with `FLEET_STAGE_1_TFT`; controller macros must select exactly one profile.
- Initial SPI frequency: 20 MHz (conservative starting point; validate on actual wiring).
- ST7789 defaults: 240×320, rotation 0, IPS=true, offsets 0/0/0/0. Provisional pending exact panel validation.
- ILI9341 defaults: 240×320, rotation 0, IPS=false, default offsets 0. Compile and physical tests pending.
- TFT backlight is deliberately not driven in current Stage 1 code.
- GPIO21 is forced LOW before other peripheral initialization; no Stage 1 code path drives it HIGH.

## Stage status

### Stage 0 — Build/upload/boot/safe-output baseline
**PASS — operator accepted on 2026-12-26.**
Operator reported successful build/upload, Serial 115200 and banner, keypad inputs UP/DOWN/OK/BACK active/inactive, heartbeat ~5 s, and TP201/GPIO21 = 0 V. Captured logs did not conclusively evidence a continuous uninterrupted 10-minute run; COM8 reconnect alone does not prove MCU reset. See `firmware/tests/stage-0/REPORT-2026-12-26-final.md`. Stage closed by operator decision; do not reopen unless new evidence warrants it.

### Stage 1 — TFT
**Build status: BOTH CONTROLLER PROFILES PASS (operator logs 2026-12-26). Physical TFT validation: PENDING.**
- On 2026-12-26 operator confirmed the current test module uses ST7789.
- Same source tree contains both ST7789 and ILI9341 compile-time profiles.
- First build using GFX 1.7.0 failed: missing `esp32-hal-periman.h` against official `espressif32@6.12.0` / Arduino-ESP32 2.0.17. This is a library/framework compatibility issue, not evidence of TFT wiring failure.
- First build also found `fleet::display::CONTROLLER_NAME` undeclared in `main.cpp`; `config/display_config.hpp` was not included. Fixed with a conditional include.
- Existing `inline constexpr` declarations produced C++17 warnings. Added `-std=gnu++17` to common build flags.
- GFX dependency pinned to 1.6.0 after testing upstream compatibility against Arduino-ESP32 2.0.17.
- Operator logs confirm `stage-1` ST7789 and `stage-1-ili9341` ILI9341 builds both SUCCESS with GFX 1.6.0. Memory/flash results are recorded in the dated report.
- Build success does not establish physical TFT initialization, image, color, orientation, offset, backlight, or runtime behavior; those remain untested.
- Verify module pin labels/order, supply/logic compatibility, backlight topology/polarity, MISO availability, panel offsets, RGB/BGR and inversion.
- Keep relay command OFF and OEM starter path disconnected.
- Full dual-controller qualification requires physical tests of both controllers. If only ST7789 is available, record it independently and keep ILI9341 NOT TESTED.

### Stage 1 — second local build attempt (2026-12-26)
**Historical result: LOCAL BUILD FAIL; superseded by subsequent corrected builds.**
- Operator successfully ran the three `-t clean` commands; these only removed build outputs and do not establish dependency/source synchronization.
- Subsequent `pio run -e stage-1` still resolved GFX Library for Arduino 1.7.0, emitted C++17 inline-variable warnings, and reported `fleet::display` undeclared plus missing `esp32-hal-periman.h`.
- Current `main` was fetched and inspected: `platformio.ini` specifies GFX 1.6.2 and `-std=gnu++17`; `main.cpp` includes `config/display_config.hpp` for Stage 1; that header declares `fleet::display::CONTROLLER_NAME`.
- Therefore, the submitted log does not represent a build using the current corrective files. Most likely causes: stale local checkout, wrong PlatformIO project root/config file, or stale `.pio/libdeps`. Stale library cache alone would not explain the other pre-fix symptoms.
- New immutable evidence: `firmware/tests/stage-1/REPORT-2026-12-26-second-build-attempt.md`.
- Next: inspect Git root/branch/status, fast-forward pull `origin/main`, verify the three source/config changes, remove the local `.pio` directory, then rebuild Stage 1. Expect dependency graph GFX 1.6.2 and no C++17 warnings or namespace error.
- No upload or physical TFT test. GPIO21 remains LOW/OFF; OEM starter path disconnected; GPIO37 backlight remains undriven.
- Stage 1 remains PENDING.

### Stage 1 — third build attempt and second corrective action (2026-12-26)
**Historical result: FAIL on GFX 1.6.2; superseded by later dependency corrections.**
- Operator removed the complete local `.pio` directory. PlatformIO freshly installed GFX 1.6.2, proving the local dependency now matched the previous pin.
- Build still failed because GFX 1.6.2's `Arduino_ESP32SPI.h` includes `esp32-hal-periman.h`; upstream issue #742 explicitly identifies this include as introduced after tag 1.6.2 and missing from official `espressif32@6.12.0` / Arduino Core 2.0.17.
- Upstream `v1.6.1` `Arduino_ESP32SPI.h` fetched and inspected: no periman include. Upstream v1.6.1 ST7789 and ILI9341 constructor declarations match the current call signatures.
- C++17 warnings remained, indicating the default PlatformIO `-std=gnu++11` flag was still effective despite appending `-std=gnu++17`. Added common `build_unflags = -std=gnu++11` while retaining GNU++17 in build_flags.
- Both TFT environments were initially pinned to GFX 1.6.1, but the operator's latest build found an upstream RGB-panel compile regression; the current corrective commit changes both profiles to GFX 1.6.0. Stage 0 inherits common build flag correction.
- New immutable report: `firmware/tests/stage-1/REPORT-2026-12-26-third-build-attempt-and-fix.md`.
- Stage README updated. No local build has verified these latest changes yet.
- Next: remove `.pio`, build stage-1, stage-1-ili9341 and stage-0. Confirm dependency graph says GFX 1.6.1 and C++17 warnings are gone. If warnings persist, inspect verbose compiler command before further edits.
- No upload or physical TFT test. GPIO21 LOW/OFF, OEM starter path disconnected, GPIO37 backlight remains undriven.
- Stage 1 remains PENDING.

## Documentation contract
Each stage folder must have `README.md`, `TEST_REPORT_TEMPLATE.md`, and immutable dated report(s). Root `firmware/memory.md` is the cross-stage decision log.


### Stage 1 — fourth build attempt and third corrective action (2026-12-26)
**Historical result: FAIL on GFX 1.6.1; superseded by successful GFX 1.6.0 builds.**
- Operator fast-forwarded local checkout to commit 973549c. Attempted to remove .pio, but Windows refused to remove .pio/libdeps/stage-1.lock because another process held it; the directory was not fully deleted.
- The subsequent build nevertheless resolved GFX Library for Arduino 1.6.1.
- Positive evidence: the missing esp32-hal-periman.h error is gone; no GNU++17 inline-variable warnings appear; the previous fleet::display namespace error does not recur.
- New failure: GFX library file Arduino_ESP32RGBPanel.cpp fails because esp_rgb_panel_t is undeclared. The failure is in an unused RGB-panel source compiled as part of the library, not in the project's SPI display manager.
- Upstream issue #723 reports the same error with Arduino-ESP32 2.0.17 and specifically says GFX 1.6.0 works while 1.6.1 fails. Issue #714 describes the RGB-panel conditional compilation regression. Upstream v1.6.0 SPI header has no periman include; its RGB-panel header retains the legacy structure declaration for core versions below 3.
- Corrective repository action: pin both TFT environments to GFX 1.6.0. Keep espressif32@6.12.0 / Arduino-ESP32 2.0.17 and build_unflags = -std=gnu++11 plus -std=gnu++17.
- New immutable report: firmware/tests/stage-1/REPORT-2026-12-26-fourth-build-attempt-and-fix.md.
- Next: stop any PlatformIO process holding the lock, then rebuild stage-1; if it passes, separately build stage-1-ili9341 and stage-0. Do not infer results for unrun environments.
- No upload or physical TFT test. GPIO21 LOW/OFF; OEM starter path disconnected; GPIO37 backlight undriven.
- Stage 1 remains PENDING.


### Stage 1 — fifth build results and Stage 0 source-isolation fix (2026-12-26)
**Operator result: Stage 1 ST7789 PASS (build); Stage 1 ILI9341 PASS (build); Stage 0 FAIL; source-filter correction committed, verification pending.**
- Operator pulled commit 8460feb and ran all three environments.
- `stage-1`: SUCCESS, GFX 1.6.0, RAM 19,028 / 327,680 bytes (5.8%), Flash 297,133 / 3,145,728 bytes (9.4%), duration 86.70 s.
- `stage-1-ili9341`: SUCCESS, GFX 1.6.0, RAM 19,028 / 327,680 bytes (5.8%), Flash 297,057 / 3,145,728 bytes (9.4%), duration 90.75 s.
- Both Stage 1 profiles compiled application code and GFX, linked firmware.elf and generated firmware.bin. No upload or physical TFT test is evidenced.
- `stage-0`: FAIL because PlatformIO compiled `src/app/display_manager.cpp` even though Stage 0 did not enable TFT. Since Stage 0 intentionally has no GFX dependency, it failed to find `Arduino_GFX_Library.h`.
- Corrective repository change: `build_src_filter` in `[env:stage-0]` now includes normal sources but excludes `app/display_manager.cpp`. This preserves Stage 0 as a GFX-free input-monitor baseline.
- Next: pull latest main and rerun `pio run -e stage-0`; provide output. Stage 0 result must be verified independently.
- Stage 1 compile status PASS for both controller profiles; Stage 1 hardware status remains PENDING. No upload or physical display validation. GPIO21 LOW/OFF, OEM starter path disconnected, GPIO37 backlight undriven.
- Immutable report: `firmware/tests/stage-1/REPORT-2026-12-26-fifth-build-results-and-stage0-fix.md`.


### Stage 0 — source-isolation fix verification (2026-12-26)
**PASS — operator build log verified.**
- Operator fast-forwarded local checkout from 8460feb to 0fec0ad (git pull --ff-only origin main).
- Ran pio run -e stage-0; PlatformIO reported SUCCESS, duration 23.257 s.
- Build compiled src/main.cpp, linked firmware.elf, and generated firmware.bin.
- RAM: 18,988 / 327,680 bytes (5.8%). Flash: 260,725 / 3,145,728 bytes (8.3%).
- Dependency scan reported “No dependencies”; display_manager.cpp was not compiled, confirming the Stage 0 source filter excludes the TFT translation unit and prevents the GFX header dependency.
- This closes the pending Stage 0 build regression check. It does not replace the earlier operator-accepted Stage 0 upload/boot/input/safe-output PASS, nor does it represent a new upload or hardware test.
- Build matrix now: stage-0 PASS; stage-1 ST7789 build PASS; stage-1-ili9341 ILI9341 build PASS.
- Stage 1 physical TFT validation remains PENDING. Before upload/wiring, verify physical module labels/order, supply/logic compatibility, MISO availability and backlight topology/polarity. Keep GPIO21 LOW/OFF, OEM starter path disconnected, and GPIO37 backlight undriven.
- Immutable report: firmware/tests/stage-0/REPORT-2026-12-26-build-regression-verification.md.


### Stage 1 — TFT module connector order confirmed by operator (2026-12-26)
**CONFIRMED by operator visual inspection for both controller module variants.**
- Operator checked the physical module pin labels and confirmed that both TFT modules use the same connector order: VCC, GND, CS, RST, DC, SDI, SCK, LED, SDO.
- Map these labels to the Main Board Rev 1.2D carrier nets as follows: VCC→3V3, GND→GND, CS→GPIO14, RST→GPIO15, DC→GPIO16, SDI→MOSI/GPIO35, SCK→GPIO36, LED→backlight net GPIO37, SDO→MISO/GPIO43.
- This closes the previously open connector-label/order identification item for the two modules. SDI/SDO naming is interpreted as SPI data-in/data-out from the TFT module perspective (SDI is host MOSI; SDO is host MISO).
- This confirmation is operator visual inspection; it does not independently verify module supply tolerance, signal voltage tolerance, actual continuity, or backlight electrical topology/current/polarity.
- GPIO37 must remain undriven until the LED/backlight circuit is established. Do not infer that LED can connect directly to an ESP32 GPIO.
- Next: record module model/revision and confirm VCC/logic requirements from its documentation or measured board topology; identify the LED/backlight circuit and polarity. Then perform a powered-off continuity/wiring review before Stage 1 upload.
- Keep GPIO21 / RELAY_CTRL LOW/OFF and OEM starter relay path disconnected throughout TFT diagnostics.


### Stage 1 — provisional TFT electrical operating assumptions (2026-12-26)
**Decision recorded: use 3.3 V as the conservative provisional supply and logic level; module ratings remain undocumented and unverified.**
- Operator has no module datasheet, exact manufacturer/model, revision, or printed electrical rating available.
- For the first controlled bring-up, treat VCC as 3.3 V DC and all SPI/control inputs as 3.3 V logic. Do not apply 5 V to VCC or signal pins on the basis of assumption alone.
- This is a conservative engineering operating assumption for direct ESP32-S3 interfacing, not a claim that the unidentified module is officially rated for 3.3 V or that every module variant is electrically identical.
- Current physical test target remains the operator-identified ST7789 module. The alternate ILI9341 profile remains compile-tested only.
- Keep the TFT backlight LED pin isolated/undriven until the carrier/module backlight circuit, current limiting, and polarity are verified. Do not connect the LED pin directly to GPIO37.
- Use the confirmed module connector order VCC, GND, CS, RST, DC, SDI, SCK, LED, SDO and the schematic-derived carrier mapping already recorded above. Power must remain OFF during wiring and continuity checks.
- Before first power, inspect the Main Board backlight path and check for shorts/continuity on the unpowered assembly. At first power, measure 3V3 rail and module current; stop if voltage collapses, current is abnormal, or any component heats unexpectedly.
- GPIO21 / RELAY_CTRL remains LOW/OFF; OEM starter relay path remains disconnected.
- New immutable record: tests/stage-1/REPORT-2026-12-26-provisional-electrical-assumptions.md.
- Stage 1 physical qualification remains PENDING; this decision only closes the provisional voltage-selection question for a controlled test, not electrical verification.


### Stage 1 — backlight polarity/design interpretation (2026-12-26)
**Provisional design decision: treat the single TFT module pin labelled LED as the positive backlight supply input (BL+/LED+), with module GND as common return; retain GPIO37 as a PWM control signal through an external driver.**
- Operator confirms the module exposes only the label LED (no LED+/LED− marking) and instructs the project to use engineering judgement where module documentation is unavailable.
- Based on the single backlight pin, common GND, and typical small SPI TFT breakout conventions, the most plausible interpretation is a positive backlight supply input. This remains an engineering assumption, not measured proof of polarity or onboard current limiting.
- Do not connect GPIO37 directly to the LED pin. A backlight can draw more current than an ESP32-S3 GPIO should supply, and the module's internal current-limiting arrangement is unknown.
- Firmware/hardware architecture: reserve GPIO37 for PWM command; use a suitable external transistor/MOSFET driver to switch the backlight supply. The exact high-side/low-side topology, transistor type, resistor values, polarity/inversion, and supply rail must remain unfinalized until the carrier schematic path and module current are checked. Since the pin is assumed positive, a high-side switched positive feed is the straightforward conceptual arrangement; do not improvise a low-side connection to the module's single LED pin without confirming the module circuit.
- Initial firmware behavior after hardware qualification: backlight OFF during reset/boot; enable only after display initialization; provide ON/OFF and 0–100% brightness control using PWM. Default brightness target 80% is a software preference, not an electrical rating, and should be confirmed during bench test.
- Before applying power, inspect the carrier GPIO37 path and any existing transistor/resistor circuitry. With power off, check for shorts. At first controlled power-up, measure backlight current and rail voltage. Stop on abnormal current, rail sag, or heating.
- GPIO21 / RELAY_CTRL remains LOW/OFF; OEM starter relay path remains disconnected throughout display diagnostics.
- Immutable decision report: tests/stage-1/REPORT-2026-12-26-backlight-design-decision.md.
- Physical backlight validation remains PENDING; no LED pin is to be energized until the circuit is inspected.


### Stage 1 — GPIO37 backlight connection clarified (2026-12-26)
**Operator clarification:** TFT backlight pin LED is connected directly to carrier GPIO37; no separate transistor/driver is present in this path.
- Correct the previous assumption that GPIO37 is a driver-control signal for an external transistor. The actual described connection is direct GPIO37-to-TFT-LED.
- Do not assume this is electrically safe merely because the screen requires backlight to be illuminated. The TFT module's LED current and onboard current-limiting arrangement are still unknown. A direct MCU GPIO connection can be overloaded if the module does not limit current.
- Before enabling GPIO37, check whether the TFT module has onboard series resistance/current regulation or measure/limit the backlight current. Do not add a guessed resistor value or drive HIGH/PWM blindly.
- If the module's LED input is already current-limited and its measured current is within a safe GPIO output budget, a controlled GPIO37 ON test may be considered. Otherwise use a suitable external driver/current-limited supply and revise hardware separately; do not silently change hardware-design files.
- Firmware remains unchanged for now: GPIO37 backlight is not enabled in Stage 1. GPIO21 / RELAY_CTRL remains LOW/OFF and starter path disconnected.
- Status: physical TFT bring-up PENDING; direct backlight path identified by operator, electrical suitability not yet verified.
- Immutable report: `firmware/tests/stage-1/REPORT-2026-12-26-gpio37-direct-backlight-clarification.md`.


### Stage 1 — direct GPIO37 backlight enabled in firmware (2026-12-26)
**Implementation committed; build/upload/physical validation PENDING.**
- Operator confirms TFT module pin `LED` is connected directly to carrier GPIO37 and asks to proceed on the assumption that the module is designed for this MCU interface.
- Stage 1 display manager now configures GPIO37 as output and holds it LOW during TFT initialization. If display initialization succeeds, GPIO37 is driven HIGH to turn the backlight ON. If initialization fails, it remains LOW.
- No PWM/dimming added; this is a simple ON/OFF bring-up.
- Stage 0 remains unchanged and excludes the TFT display manager.
- GPIO21 / `RELAY_CTRL` remains LOW/OFF; OEM starter path stays disconnected.
- Electrical current limiting within the TFT module has not been independently measured or verified. During first power-up, stop if abnormal current, heating, rail sag or instability appears.
- Immutable report: `firmware/tests/stage-1/REPORT-2026-12-26-gpio37-backlight-firmware.md`.


### Stage 1 — ST7789 physical display bring-up (2026-12-26)
**PASS — basic physical display initialization and rendering confirmed by operator.**
- Operator's COM8 / 115200 serial log shows the Stage 1 TFT diagnostic heartbeat at five-second intervals, with the message explicitly stating the relay remains OFF.
- Operator confirms the physical screen displays the text “FLEET DEVICE”, the Stage 1 label, module/controller information, and a color-bar pattern.
- This is sufficient to mark the ST7789 basic bring-up PASS: the selected ST7789 firmware profile initializes the panel and renders visible graphics; the directly connected GPIO37 backlight behavior also results in an illuminated display in this test.
- GPIO21 / RELAY_CTRL remains commanded OFF according to the serial heartbeat. OEM starter path remains disconnected.
- Scope limitation: the submitted evidence does not establish a continuous 10-minute soak, exact color fidelity/RGB-BGR correctness, all-edge clipping/offset correctness, measured backlight current, or long-term GPIO37 electrical margin. Do not claim those checks passed.
- The ILI9341 profile remains build-tested only; no physical ILI9341 result is supplied.
- Immutable physical test record: `firmware/tests/stage-1/REPORT-2026-12-26-st7789-physical-bringup.md`.

### Stage 1 — ILI9341 physical bring-up result (2026-12-26)
**PASS — basic physical display initialization and visible rendering confirmed by operator.**
- Operator reports that the ILI9341 module now displays the diagnostic content (after the earlier white-screen issue).
- This closes the earlier ILI9341 physical bring-up gap for the controller-specific firmware profile.
- This is a basic display result only; it does not establish a 10-minute soak, exact color fidelity/offsets, or backlight electrical margin.
- Together with the earlier ST7789 visible-rendering result, both panel types have now been physically shown working with their respective earlier build profiles.
- The new shared runtime auto-detection firmware is a separate implementation and is NOT YET VERIFIED on either physical module.

### Stage 1 — runtime TFT controller auto-detection implementation (2026-12-26)
**Implementation committed to main; build and hardware verification PENDING.**
- Operator requested one Stage 1 firmware image that identifies either ST7789 or ILI9341 at boot, instead of selecting the controller in PlatformIO.
- Removed the separate stage-1-ili9341 environment and controller-selection macros. stage-1 is now the only TFT environment.
- display_config.hpp now contains shared panel dimensions, SPI rates and ST7789 provisional panel defaults, without compile-time controller selection.
- DisplayManager now owns a runtime-created Arduino_GFX instance. It probes the controller before creating the display bus/driver.
- Probe uses a temporary ESP32-S3 FSPI bus at 1 MHz, mode 0, with TFT CS/DC/RST and MISO GPIO43.
- ST7789 detection: read RDDID command 0x04 twice; require stable recognized signature (manufacturer 0x85 or 0x81; driver 0x52 or 0xB3).
- ILI9341 detection: use 0xD9 indexed access to read ID bytes from 0xD3; require stable 0x93, 0x41.
- If neither trusted signature is obtained, log raw probe values, return UNKNOWN and refuse to guess/initialize a driver. This is safer than silently displaying a wrong panel profile.
- The implementation assumes module SDO/MISO is electrically connected and returns readable IDs. Some modules omit readback or use unusual IDs; such modules will need evidence-based fallback support.
- Existing direct GPIO37 backlight sequence is retained: LOW during display init, HIGH only after successful init. The module current-limit/electrical margin remains unmeasured.
- GPIO21 / RELAY_CTRL is still forced LOW/OFF before peripheral initialization; OEM starter path must remain disconnected.
- Source files changed: platformio.ini, include/config/display_config.hpp, include/app/display_manager.hpp, src/app/display_manager.cpp, src/main.cpp.
- Documentation updated in tests/stage-1/README.md; immutable implementation record: tests/stage-1/REPORT-2026-12-26-runtime-auto-detect-implementation.md.
- Next operator action: fast-forward pull main, remove stale .pio if needed, run pio run -e stage-1 and pio run -e stage-0; then upload the SAME stage-1 image with each physical module in turn and send complete [TFT][PROBE] / [TFT][DETECT] logs.
- Do not claim auto-detection PASS until both physical modules are correctly identified and render the diagnostic pattern using this same image.


### Stage 1 — backlight-first diagnostic revision (2026-12-26)
**Implementation committed; build/upload/physical verification PENDING.**
- Operator tested runtime auto-detect firmware at commit 844a44c. COM8 output showed only the five-second Stage 1 heartbeat; no startup banner, `[TFT]`, `[TFT][PROBE]` or `[TFT][DETECT]` lines were captured. Both TFT modules were reported completely dark.
- Code review found GPIO37 was configured only after a trusted controller ID had been detected and a driver object allocated. Thus an UNKNOWN result would return before GPIO37 was configured/enabled, leaving the directly connected backlight pin undriven. This is a credible failure mode, not yet confirmed as the sole root cause.
- Revised Stage 1 `DisplayManager::begin()` to configure GPIO37 OUTPUT and drive it HIGH before reset/probe. Backlight remains ON for UNKNOWN controller and for driver-init failure, specifically to distinguish backlight visibility from controller-readback/driver-init issues.
- Added DisplayManager state accessors for controller name, driver initialization result and backlight state.
- Added recurring five-second `[TFT][STATUS]` serial reporting in the Stage 1 loop so the state can be observed after late USB CDC monitor attachment.
- GPIO21 / RELAY_CTRL remains LOW/OFF; OEM starter path must remain disconnected. No hardware-design files or pin assignments changed.
- Direct GPIO37-to-LED current and module current-limiting remain unmeasured. Stop immediately if abnormal heating, current, 3V3 rail sag, smell or instability appears.
- New immutable report: `tests/stage-1/REPORT-2026-12-26-backlight-first-diagnostic-revision.md`.
- Next: pull latest main; run `pio run -e stage-1` and `pio run -e stage-0`; if both pass, upload Stage 1 and capture recurring `[TFT][STATUS]` plus probe lines with each TFT module, one at a time.
- This is an implementation correction only. Do not claim build, auto-detect, backlight electrical qualification or physical display PASS until fresh operator evidence is received.

### Stage 1 — five-repeat boot diagnostic logging (2026-12-26)
**Implementation committed; build and hardware verification pending.**
- Operator's latest COM8 output contained only the recurring compact status and heartbeat lines; the initial banner and raw probe logs were not visible in the capture.
- Stage 1 now caches the two ST7789 RDDID read results and two ILI9341 indexed-ID read results during the single boot probe.
- Added `DisplayManager::printDiagnosticReport()` to replay the cached raw bytes, match flags, and final controller/init/backlight state without re-probing or resetting the display.
- After setup, firmware reprints the full startup/input report plus cached TFT probe report five additional times at 2-second intervals. It also retains the five-second compact status and heartbeat.
- This change is specifically intended to make boot diagnostics visible when the USB CDC monitor attaches late. The probe is still performed once; repeated output does not imply repeated hardware transactions.
- No pin mapping or `hardware-design/` change. GPIO21 / RELAY_CTRL remains LOW/OFF; OEM starter path remains disconnected.
- The current operator observation remains: both panels show white, while serial status says controller UNKNOWN, init NOT_OK, backlight ON. This does not prove either controller or module is defective; raw SPI response bytes are now required.
- Immutable report: `tests/stage-1/REPORT-2026-12-26-five-repeat-boot-diagnostics.md`.
- Next: pull latest main; run `pio run -e stage-1` and `pio run -e stage-0`; upload Stage 1 and capture all five replay reports. Build/upload/physical validation are not yet confirmed.

### Stage 1 — SPI raw readback diagnostic (2026-12-26)
**Implementation committed; build/upload/physical verification PENDING.**
- Operator provided separate same-firmware probe logs: ST7789 module produced ST7789 RDDID `C0 D9 FF` (both passes) and ILI9341 D3 `FF FF`; ILI9341 module produced ST7789 RDDID `00 00 00` (both passes) and ILI9341 D3 `FF FF`.
- These bytes are not trusted controller signatures. Disabled ID-based driver selection in the current diagnostic implementation; it intentionally reports UNKNOWN and skips display initialization rather than guessing.
- Added one boot-time raw SPI sweep at 100 kHz, 500 kHz and 1 MHz (mode 0, MSB first).
- Samples GPIO43/MISO idle level before SPI begin, then captures eight bytes for ST7789 RDDID command 0x04 and ILI9341 indexed D9(0x12)/D3 read at each frequency.
- Cached raw data is replayed by the existing initial report and five additional reports; the bus transactions themselves run only once per boot.
- GPIO37 behavior remains as in the current diagnostic baseline. GPIO21 / RELAY_CTRL remains LOW/OFF and OEM starter path disconnected. No hardware-design files or pin mappings changed.
- Next: operator must pull latest main, build stage-1 and stage-0, upload stage-1, then capture one full report with each module installed separately. Build and physical results are not yet verified.
- Immutable report: `tests/stage-1/REPORT-2026-12-26-spi-raw-diagnostic.md`.


### Stage 1 — SPI register read matrix (2026-12-26)
**Implementation committed; build/upload/physical verification PENDING.**
- Latest operator captures: both modules report MISO idle HIGH. ST7789 module RDDID begins `40 C0 D9 FF 80 00 00 00`; ILI9341 candidate read is all zero. ILI9341 module ST7789 RDDID is all zero; ILI9341 candidate read begins `93 FF FF FF FF FF FF FF`. Each module's values are stable across 100 kHz, 500 kHz and 1 MHz.
- Interpretation is deliberately limited: readback is not uniformly stuck at one value, and no clock-frequency dependency was observed. The ST7789 stream is not a validated ID. The ILI9341 stream contains a possible `0x93` ID byte but lacks a confirmed `0x41` partner. Do not call either controller identified or infer a wiring/module fault.
- Replaced the three-frequency sweep with a focused 100 kHz, mode 0, MSB-first register matrix. Captures twelve bytes per transaction for ST7789 RDDID `0x04`, RDDST `0x09`, RDDPM `0x0A`; ILI9341 direct D3 and D9(index 0x12) then D3.
- Each stream is printed in full so dummy-byte offsets 0–7 can be evaluated without rerunning commands. Fresh CS assertion is used for each direct register read; DC is LOW for command and HIGH for read. Indexed D9/D3 sequence is separately preserved.
- Firmware continues to report controller UNKNOWN and intentionally skips display-driver initialization. No ID signature is accepted yet.
- No pin map, connector order, or `hardware-design/` file changed. GPIO21 / RELAY_CTRL remains LOW/OFF; OEM starter path remains disconnected.
- New immutable report: `tests/stage-1/REPORT-2026-12-26-spi-register-read-matrix.md`.
- Next: operator pulls main, builds `stage-1` and `stage-0`, uploads one image and captures the full matrix with each module separately. Build/upload/physical verification are still PENDING.


### Stage 1 — indexed controller ID follow-up (2026-12-26)
**Implementation committed; build/upload/physical verification PENDING.**
- Operator's ILI9341 matrix: RDDST 0x09 = `00 30 80...`; RDDPM 0x0A = `08...`; direct D3 mostly zero; indexed D9 parameter 0x12 then D3 = `93 FF...`.
- Operator's ST7789 matrix: RDDID 0x04 = `40 C0 D9 FF 80...`; RDDST and RDDPM same initial bytes as ILI9341; direct/indexed D3 zero.
- Protocol interpretation: D9 selector 0x12 addresses indexed byte 2 (0x10 + index). Thus ILI9341's 0x93 is a plausible single ID4 byte; FF tail is not evidence of eleven valid bytes. Reference SPI read library describes ID4 as indexed and demonstrates a four-byte sample `41 00 93 41`; use this as a lead, not a pass criterion without operator readback.
- Firmware now probes ILI9341 D3 indexed bytes 0..3 using D9 parameters 0x10..0x13, with D9 selector and D3 read in separate CS transactions. It also probes ST7789 RDID1/2/3 commands DA/DB/DC individually.
- Existing raw reads retained; controller remains UNKNOWN and driver init skipped. No hardware-design, wiring, connector, or pin changes. GPIO21 remains LOW/OFF; OEM starter path disconnected.
- Build/upload/physical verification PENDING. Await new four-byte ILI9341 indexed sequence and three-byte ST7789 RDID sequence from both modules.
- New immutable report: `tests/stage-1/REPORT-2026-12-26-indexed-controller-id-followup.md`.

### Stage 1 — physical controller signature confirmation (2026-12-26)
**Operator evidence: ST7789 and ILI9341 signatures both confirmed. Identification-only implementation committed; build/upload re-verification PENDING.**
- ST7789 module: MISO idle HIGH; RDID1/RDID2/RDID3 commands DA/DB/DC return exactly `81 81 B3`; ILI9341 indexed ID4 returns `FF FF FF FF`.
- ILI9341 module: MISO idle HIGH; ST7789 DA/DB/DC return `00 00 00`; ILI9341 D3 indexed via D9 selectors 0x10..0x13 returns exactly `41 00 93 41`.
- Strict matching: ST7789 exact `81 81 B3`; ILI9341 exact `41 00 93 41`; neither/both => UNKNOWN. Shared RDDST and RDDPM values are not used.
- Updated `src/app/display_manager.cpp` to emit `[TFT][IDENTIFY]` match flags and selected controller. Driver initialization remains disabled for this incremental step.
- Corrected literal backslash-n output in RDID/indexed labels and changed diagnostic mode label to IDENTIFICATION_ONLY.
- No pin mapping, connector order, wiring or hardware-design file changed. GPIO21 remains LOW/OFF; OEM starter path disconnected. GPIO37 remains driven HIGH by diagnostic baseline; electrical margin/current remain unqualified.
- Immutable report: `tests/stage-1/REPORT-2026-12-26-controller-signature-confirmation.md`.
- Next: pull main, build stage-1 and stage-0, upload same stage-1 image, capture `[TFT][IDENTIFY]` and final status for each module separately. Only after this passes should driver initialization/rendering be enabled.
- Same-image identification re-verification, driver rendering on both panels, 10-minute soak and GPIO37 qualification remain pending. Do not mark Stage 1 PASS.

### Stage 1 — runtime TFT driver initialization enabled (2026-12-26)
**Operator confirmed controller recognition on both modules. Runtime initialization/rendering code committed; build/upload/physical verification PENDING.**
- Operator confirmed the same auto-detect image recognizes ILI9341 (controller=ILI9341) and ST7789 (controller=ST7789). Supplied ST7789 matrix confirms RDID1/2/3 `81 81 B3`; prior ILI9341 indexed ID4 signature was `41 00 93 41`.
- init=NOT_OK in the supplied status is expected from the previous identification-only revision, which intentionally skipped gfx_->begin().
- Updated `src/app/display_manager.cpp`: after exactly one strict signature matches, instantiate matching `Arduino_ST7789` or `Arduino_ILI9341`, then call `gfx_->begin(display::SPI_FREQUENCY_HZ)` (20 MHz). Unknown/ambiguous signatures remain fail-closed. Failed allocation or driver begin prevents rendering.
- Successful `DisplayManager::begin()` allows existing `main.cpp` path to render the common diagnostic pattern. Updated Stage 1 banner/heartbeat to runtime auto-detect terminology.
- GPIO37 remains OUTPUT/HIGH before probe and driver init, preserving the operator-tested diagnostic baseline. Direct-drive current/electrical margin remain unqualified. GPIO21 remains LOW/OFF; OEM starter path disconnected.
- No pin mapping, connector order, wiring or hardware-design file changed.
- Next: pull main; build stage-1 and stage-0; upload the same stage-1 image and test each module separately. Capture IDENTIFY, INIT, RESULT and visual evidence. Check orientation, color order, inversion, offsets and clipping; then perform 10-minute soak.
- Immutable report: `tests/stage-1/REPORT-2026-12-26-runtime-driver-init.md`.
- Do not mark Stage 1 physical rendering PASS until both modules have been initialized and visibly rendered using the same image. Build/upload after this change, runtime soak, SPI-frequency margin and GPIO37 qualification remain pending.


## Stage 1 — ST7789 inversion correction (2026-12-26)

**Implementation committed; build/upload and physical re-test PENDING.**

Operator visual evidence after runtime driver initialization:
- ILI9341 displays RGB565 bars in the expected sequence: red, green, blue, white, yellow, cyan, with white text on black.
- ST7789 displays the exact complementary sequence: cyan, magenta, yellow, black, blue, red, with black text on white.
- This complete RGB complement, including white/black reversal, strongly indicates display inversion rather than RGB/BGR ordering.

Controlled change:
- Set `fleet::display::ST7789_IPS` to `false` in `firmware/include/config/display_config.hpp`.
- No changes to ILI9341, color constants/order, dimensions, rotation, offsets, SPI frequency, controller identification, pin mapping, wiring or `hardware-design/`.
- This tests the ST7789 IPS/inversion profile as a single variable. The fix is not considered confirmed until the operator re-tests both modules with the same image.

Next operator test:
1. Pull `origin/main`, build `stage-1` and `stage-0`.
2. Upload `stage-1`; test ST7789 and capture visual/serial evidence.
3. Power OFF, swap to ILI9341, repeat with the same image.
4. Confirm both display the intended RGB bars and white-on-black text.

Expected if the hypothesis is correct: ST7789 now matches ILI9341's displayed bar order and text/background polarity; ILI9341 remains unchanged. If not, inspect the exact GFX 1.6.0 ST7789 initialization sequence before further changes.

Safety unchanged: GPIO21 forced LOW/OFF, OEM starter path disconnected. GPIO37 is driven HIGH by current diagnostic firmware; current/electrical margin remains unqualified. Stop on abnormal heating, current, 3V3 sag, smell or instability.

Immutable detailed record: `firmware/tests/stage-1/REPORT-2026-12-26-st7789-inversion-correction.md`.


## Stage 1 — operator confirms uniform TFT colors after ST7789 inversion change (2026-12-26)

**Visual color consistency: operator-confirmed PASS for the tested panels. Full Stage 1 qualification remains PENDING.**

- Following the change of `display::ST7789_IPS` from `true` to `false`, the operator confirmed that the colors are now uniform between the ST7789 and ILI9341 modules.
- This is physical operator evidence that the inversion correction resolved the previously observed complementary color presentation.
- Do not infer from the short confirmation alone that text/background polarity, RGB order across every test patch, rotation, offsets, clipping, all corners, or long-duration stability have each been independently rechecked unless separately reported.
- No further firmware or hardware changes were made for this confirmation.
- Keep the ST7789 IPS setting at `false`; do not introduce additional inversion or RGB/BGR changes without new evidence.
- Remaining Stage 1 work: confirm full text/background appearance and geometry on both panels; capture controller/init serial output; perform the planned 10-minute soak; qualify GPIO37 backlight electrical loading and SPI operating margin.
- Safety remains unchanged: GPIO21 forced LOW/OFF, OEM starter path disconnected. GPIO37 is driven HIGH in current diagnostic firmware and its direct-drive current/electrical margin remain unqualified.
- Immutable evidence: `tests/stage-1/REPORT-2026-12-26-st7789-inversion-visual-confirmation.md`.


### Stage 1 — physical display and 10-minute stability acceptance (2026-12-26)
**Functional TFT validation: PASS by operator confirmation for both ST7789 and ILI9341 modules.**

Operator reports the following results after runtime auto-detection, controller-specific initialization, and the ST7789 inversion correction:
- Text is white on a black background.
- The four corner markers are visible in green, red, blue, and white respectively.
- A 1 px white perimeter line is visible.
- Both displays remained powered and visually stable for 10 minutes.
- Operator explicitly waived backlight current-consumption measurement; it is not a Stage 1 acceptance requirement.

This closes the remaining operator-reported visual checks and 10-minute functional soak. Stage 1 TFT functional acceptance is therefore PASS for the two tested modules, using the same runtime auto-detect firmware.

Evidence boundary and retained risks:
- PASS is based on operator-reported physical observations; no photographs, instrument logs, or independent measurement were supplied in this update.
- Backlight current consumption was intentionally not measured, per operator decision.
- GPIO37 directly drives the TFT LED/backlight pin in the tested setup. Its current capability, electrical margin, and long-term reliability are not established by the 10-minute visual test. Do not interpret functional PASS as electrical qualification or production safety approval.
- SPI margin beyond the tested configured operating condition is not independently characterized.
- No change to hardware-design/, pin mapping, connector order, or wiring was made.
- GPIO21 / RELAY_CTRL remains forced LOW/OFF; keep the OEM starter relay path disconnected during diagnostics.
- Keep display::ST7789_IPS = false; do not introduce additional inversion or RGB/BGR changes without new evidence.

Immutable evidence: firmware/tests/stage-1/REPORT-2026-12-26-physical-display-acceptance.md.

### Stage 2 — GPS/GNSS preparation (2026-12-26)
**Documentation prepared; GNSS execution BLOCKED pending modem and hardware identification.**
- Stage 1 operational result is TFT functional PASS for ST7789 and ILI9341. This does not mean the modem AT interface passed.
- Existing draft firmware/docs/HARDWARE_TEST_PLAN.md defines Stage 2 as GPS/GNSS and requires a prior modem AT PASS. The draft's Stage 1 numbering describes modem validation, whereas the actual operational repository stages are Stage 0 safe input and Stage 1 TFT. Preserve the completed Stage 1 TFT history; treat modem AT validation as an explicit prerequisite gate before Stage 2 GNSS execution.
- Repository compatibility review lists distinct A7670 SKU capabilities: A7670E-FASE (H800) and A7670SA-FASE (H801) with internal GNSS; A7670E-LASE (H800-01) and A7670SA-LASE (H801-01) without GNSS; A7670G-LLSE (H799) may use external Quectel L76K; H799-01 has no GNSS module option. Do not assume the installed variant.
- LilyGO documented modem UART is GPIO4/5; GPS UART is GPIO48/45; PPS GPIO17; GPIO0 shield-wake only on external GPS variant. GPS UART/RTS-CTS overlap must be checked against exact board revision before initialization.
- Mandatory preflight: record exact LilyGO PCB revision and modem SKU; verify repeatable modem AT and ATI / AT+SIMCOMATI; identify internal GNSS vs external L76K vs no GNSS; verify antenna connector and antenna power requirements; review GPS UART flow-control conflict.
- Planned GNSS tests: enable/status using SKU-specific vendor method; capture NMEA or parsed data; outdoor sky-view TTFF; validate coordinates/fix/satellites/timestamp; loss-of-fix/reacquisition; stop GNSS and verify modem AT remains responsive. Indoor no-fix alone is not hardware failure.
- No GNSS firmware, PlatformIO environment, pin initialization, source code, wiring or hardware-design changes were made. No MQTT/TLS/backend/access-control tests.
- GPIO21 / RELAY_CTRL remains LOW/OFF; OEM starter relay path disconnected.
- Stage folder: firmware/tests/stage-2/ with README, session template, and immutable preparation record.


## Stage 1 — documentation consolidation and final status (2026-12-26)

**Operational status: TFT functional validation CLOSED — PASS for the tested ST7789 and ILI9341 modules.** This is the authoritative current status and supersedes earlier intermediate entries that still say runtime rendering or physical validation is PENDING.

- Reworked `firmware/tests/stage-1/README.md` into the current operational guide: accepted configuration, strict runtime signatures, physical connector order, test result matrix, safety limits, reproduction commands, and explicit qualification boundaries.
- Added `firmware/tests/stage-1/REPORT-INDEX.md` to navigate the immutable dated diagnostic reports by topic and chronology. Historical reports were retained, not rewritten or deleted.
- Updated `firmware/tests/stage-1/TEST_REPORT_TEMPLATE.md` so future records distinguish functional display tests from electrical/reliability qualification. Backlight current measurement is recorded as waived/not tested when applicable, not as a functional failure.
- Final functional acceptance remains based on operator-reported physical observations for both panels: white text on black; green/red/blue/white corner markers; 1 px white perimeter; stable 10-minute operation.
- Backlight current measurement was explicitly waived by the operator and is not a Stage 1 functional acceptance requirement. GPIO37 direct-drive current capability, electrical margin, thermal margin, and long-term reliability remain NOT QUALIFIED. SPI margin beyond the tested 20 MHz operating point remains NOT CHARACTERIZED.
- Accepted configuration remains 240×320, rotation 0, SPI 20 MHz; ST7789 signature `81 81 B3`; ILI9341 indexed D3 signature `41 00 93 41`; `display::ST7789_IPS = false`; connector order VCC, GND, CS, RST, DC, SDI, SCK, LED, SDO.
- No firmware source, PlatformIO environment, pin assignment, wiring, or `hardware-design/` file changed in this documentation consolidation. No new build, upload, or physical test was performed.
- GPIO21 / RELAY_CTRL remains required LOW/OFF; OEM starter relay path remains disconnected during diagnostics.


## Stage 0 — final report completion (2026-12-26)

**Operational result: PASS — explicitly accepted by operator.** The final test report has now been completed from the test results already supplied during the session; the operator is not expected to fill it in.

- S0.1 PlatformIO build: PASS (operator reported successful build; a later regression build also completed successfully in 23.257 s).
- S0.2 ESP-USB upload: PASS (operator reported successful upload).
- S0.3 Serial Monitor: PASS (COM8 at 115200 baud; startup output/banner visible).
- S0.4 Runtime/heartbeat: PASS for operator-accepted stage closure. Heartbeat around 5-second intervals and diagnostic loop were observed. Evidence limitation: a complete uninterrupted 10-minute log was not captured; COM8 disconnect/reconnect alone does not prove an MCU reset.
- S0.5 Target/mode banner: PASS (correct LilyGO target and SAFE INPUT MONITOR mode).
- S0.6 GPIO21 / TP201 safe state: PASS; operator measured 0 V relative to GND. Exact measurement phase and repeated reset/startup readings were not preserved.
- S0.7 Diagnostic inputs: PASS; KEY_UP GPIO38, KEY_DOWN GPIO39, KEY_OK GPIO40 and KEY_BACK GPIO47 each observed ACTIVE and INACTIVE; heartbeat continued around every 5 seconds.
- `firmware/tests/stage-0/REPORT-2026-12-26-final.md` is the authoritative completed report. `README.md` aligns with the accepted PASS and retains S0.4/S0.6 evidence qualifications.
- `TEST_REPORT_TEMPLATE.md` is explicitly reserved for future retests; it is not a form the operator must fill for the completed Stage 0 session.
- The later build regression report is build-only and does not claim a new upload or physical test.
- Keep GPIO21 LOW/OFF and the OEM starter path disconnected. No hardware-design or firmware source changes were made during this documentation update.


### Stage 2 — H799 GNSS architecture identified (2026-12-26)
**Architecture selected: external Quectel L76K; GNSS execution remains BLOCKED pending AT prerequisite and physical board verification.**
- Operator identified the modem SKU as H799 and supplied the official LilyGO T-A7670X-S3 Standard documentation.
- Official LilyGO guide maps H799 to A7670G-LLSE, with no built-in GPS and an external Quectel L76K GPS option. H799 GPS versions must use the dedicated `S3_StandardSeries_External_GPS_Shield` example; other GPS examples are not applicable. H799-01 is a distinct no-GPS option.
- Required vendor example: `https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series/blob/main/examples/S3_StandardSeries_External_GPS_Shield/S3_StandardSeries_External_GPS_Shield.ino`.
- GPS UART GPIO48/45, PPS GPIO17, external shield wake GPIO0. GPIO48/45 are associated with modem RTS/CTS pads; inspect exact PCB revision and solder-pad routing before initializing GPS UART. Vendor example says modem GPS connection must be disconnected from ESP for this external-GPS shield example.
- Example's actual GPS UART initialization is 9600 baud. Verify actual L76K output; do not rely on conflicting nearby comment.
- Do not use internal-GNSS A7670 AT-command examples or assume internal antenna-power AT configuration applies to external L76K.
- Still pending: exact LilyGO PCB revision, repeatable modem AT / AT+SIMCOMATI and controlled restart, physical L76K population/marking, antenna/connector, GPIO48/45 solder-pad topology and GPIO0 wake wiring/reset implications.
- No firmware source, PlatformIO environment, GPIO initialization, wiring or hardware-design files changed. No build/upload/physical test performed.
- Stage 2 remains PREPARED with execution BLOCKED. GPIO21 / RELAY_CTRL remains LOW/OFF; OEM starter relay path disconnected.
- Immutable record: `firmware/tests/stage-2/REPORT-2026-12-26-H799-architecture-identification.md`.


### Stage 2 — passive modem AT prerequisite firmware prepared (2026-12-26)
**Repository implementation committed; build/upload and physical modem response NOT YET TESTED.**
- Official LilyGO Standard-series guide and `examples/ATdebug/utilities.h` confirm modem UART ESP32 RX GPIO5 / TX GPIO4, default baud 115200, and modem PWRKEY GPIO46. This diagnostic uses only the UART; it does not drive GPIO46.
- Added `firmware/include/app/modem_at_diagnostic.hpp` and `firmware/src/app/modem_at_diagnostic.cpp`. The non-blocking diagnostic sends `AT` three times, then `ATI` and `AT+SIMCOMATI`, and prints raw responses to ESP USB Serial at 115200.
- Added PlatformIO environment `stage-2-at-prereq`; existing `stage-0` and `stage-1` remain separate and unchanged in purpose.
- No PWRKEY pulse, RESET, DTR, RING, GPS UART/PPS/wake GPIO, auto-baud scan, modem firmware update, SIM/network configuration or GNSS command is performed. If the modem is not already powered/responding, the probe stops; power sequencing must be separately reviewed before toggling controls.
- GPIO21 / RELAY_CTRL remains forced LOW/OFF before peripheral initialization. OEM starter path remains disconnected. No `hardware-design/` changes.
- New immutable report: `firmware/tests/stage-2/REPORT-2026-12-26-modem-at-diagnostic-preparation.md`.
- Validation status: source and environment committed; compile NOT RUN; upload NOT RUN; AT response NOT TESTED; modem restart/recovery NOT TESTED; GNSS NOT STARTED.
- Next operator step: fast-forward `main`, build/upload `stage-2-at-prereq`, open ESP USB serial at 115200 and preserve the full `AT`, `ATI`, `AT+SIMCOMATI` output. Do not use Modem-USB for ESP firmware upload. If AT does not answer, stop and review board revision/power sequence before any PWRKEY action.


## Stage 2 modem power-up diagnostic update — 2026-12-27
- Operator reports powering the LilyGO T-A7670X-S3 Standard through ESP-USB using a laptop USB 3.0 port and a 5V/2A adapter; DONE indicator is green, but NET and STATE remain off and the prior passive UART diagnostic returned no AT response.
- Official LilyGO Standard-series `utilities.h` maps modem UART RX/TX GPIO5/GPIO4, DTR GPIO7, PWRKEY GPIO46, and power-save mode GPIO42. GPIO42 is documented as 1=power-save disabled, 0=enabled. Official ATdebug uses DTR LOW and a PWRKEY pulse LOW 100ms → HIGH 100ms → LOW for A7670-family devices.
- Updated `stage-2-at-prereq` diagnostic to set GPIO42 HIGH, DTR GPIO7 LOW, and PWRKEY GPIO46 idle LOW. It probes AT up to 10 times before power-on; only after all fail, sends one 100ms PWRKEY pulse and waits 3s, then retries AT up to 10 times. If still no response, it stops without further power cycling. On AT success it requests ATI and AT+SIMCOMATI.
- GPIO21 / RELAY_CTRL remains initialized LOW/OFF in main setup; no GNSS pins, reset, or ring signals are driven.
- Firmware changes committed to GitHub:
  - `firmware/src/app/modem_at_diagnostic.cpp`: commit `faaabd08e970bc9f22c193ec8f04dd15e513b4ab`
  - `firmware/include/app/modem_at_diagnostic.hpp`: commit `46d5a3159cfaa06fe6c2b884e73ec192b5539005`
- Build, upload, and physical execution of this revised diagnostic have NOT yet been performed/verified. Keep Stage 2 modem gate pending until the operator supplies the new serial log and LED observations.


### Stage 2 — modem AT prerequisite PASS (2026-12-27)
**Guarded modem power-up, AT communication, and identity queries: PASS. GNSS execution remains BLOCKED pending physical hardware verification.**
- Operator ran the revised `stage-2-at-prereq` firmware through ESP USB, COM8 at 115200 baud. Runtime banner confirms the new Stage 2 modem power-up diagnostic was running.
- Initial AT probes 1/10 through 10/10 returned no valid response. Firmware then executed exactly one vendor-defined PWRKEY pulse. Post-power-on probes 1/10 and 2/10 still had no response; probe 3/10 returned `AT` / `OK`.
- `ATI` PASS: SIMCOM INCORPORATED, model `A7670G-LLSE`, revision `V1.11.2`.
- `AT+SIMCOMATI` PASS: model `A7670G-LLSE`, revision `A124B02A7670M7`, build `A7670M7_B02V01_251111`.
- Operator confirms the modem-reported IMEI matches the physical sticker. Do not duplicate the unique IMEI in project memory or reports.
- Diagnostic heartbeat continued after the identity sequence and reported relay remains OFF. GPIO21 / RELAY_CTRL is still required LOW/OFF; OEM starter relay path stays disconnected.
- This closes the modem AT prerequisite gate and confirms A7670G-LLSE identity for the H799 assembly. It does not prove LTE registration, SIM readiness, data connectivity, internal GNSS, or physical external L76K population.
- Build output was not separately supplied; firmware runtime execution is evidenced by the new diagnostic banner and full state-machine output. Controlled modem restart/recovery remains NOT TESTED.
- GNSS remains BLOCKED pending exact LilyGO PCB revision, physical L76K population/marking, antenna/connector verification, GPIO48/45 solder-pad routing, and GPIO0 wake/reset topology. No GNSS commands or GNSS firmware have been run.
- Immutable physical result: `firmware/tests/stage-2/REPORT-2026-12-27-modem-at-prerequisite.md`; Stage 2 guide updated.


### Stage 2 — external L76K GNSS diagnostic firmware implemented (2026-12-27)
- Operator supplied a photograph showing the installed external receiver module marked `L76K` and an attached coax RF lead. This supports the H799 / A7670G-LLSE external Quectel L76K path; it does not prove antenna performance or UART routing.
- Added `stage-2-gnss` PlatformIO environment and modular `GnssDiagnostic` implementation in `include/app/gnss_diagnostic.hpp` and `src/app/gnss_diagnostic.cpp`.
- Follows LilyGO `S3_StandardSeries_External_GPS_Shield` actual `SerialGPS.begin(9600, SERIAL_8N1, MODEM_GPS_TX_PIN, MODEM_GPS_RX_PIN)` call: Arduino RX=GPIO45, TX=GPIO48, 9600 baud. GPIO0 external shield wake HIGH is configured after ESP32 startup; GPIO17 PPS is polled for rising edges.
- Sets modem DTR GPIO7 LOW and power-save GPIO42 HIGH; does not pulse PWRKEY or RESET. GPIO21 / RELAY_CTRL remains forced LOW/OFF.
- NMEA checksum validation and GGA/RMC parsing implemented. A valid fix requires fresh GGA fix-quality/coordinates and fresh active RMC; stale/incomplete data reports NO_FIX. Status interval 5 seconds. No additional GPS library dependency.
- Photo does not establish GPIO48/GPIO45 solder-pad routing. LilyGO documents shared GPS UART / modem RTS-CTS-associated nets and says modem GPS connection must be disconnected from ESP for the external shield example. Retain routing/flow-control as a hardware qualification item; do not infer receiver failure from no NMEA until this is resolved.
- Implementation commit: see `REPORT-2026-12-27-gnss-firmware-implementation.md`.
- Source implementation committed; PlatformIO build NOT RUN by repository integration; upload and indoor/outdoor physical tests NOT RUN. No GNSS PASS claimed.


### Stage 2 — vendor GPS UART routing clarification (2026-12-27)
- Reviewed the current LilyGO T-A7670X-S3 Standard guide: GPIO48/GPIO45 are the external GPS RX/TX signals; modem RTS/CTS are **not connected by default** and are connected only after deliberate solder-pad bridging/separation on the PCB rear.
- The GNSS firmware therefore assumes the factory-default external GPS routing. Do not enable modem hardware flow control on GPIO48/GPIO45. Only a board previously modified for RTS/CTS needs its solder-pad configuration restored.
- The guide marks GPIO0 and GPIO45 as ESP32-S3 strapping pins. Firmware configures GPIO0 wake and Serial2 only after startup; this follows the vendor external GPS shield example. Preserve the attached shield's original hardware configuration.
- NMEA CSV parsing was hardened to preserve empty fields, which occur in no-fix NMEA sentences; GGA/RMC field positions remain correct when optional fields are blank.


### Stage 2 — external L76K outdoor position fix PASS (2026-12-27)
- Operator supplied outdoor GNSS serial evidence showing transition from `NO_FIX` to repeated `VALID` reports.
- First visible valid report: GGA quality 1, 8 satellites, latitude `-7.614384`, longitude `110.374043`, UTC `174103.000`, date `261226`.
- Subsequent samples maintained 8–9 satellites. Across the supplied valid samples, latitude ranged `-7.614391..-7.614318`, longitude ranged `110.373993..110.374081`; this small variation is consistent with normal GNSS position variation.
- PPS counter increased from 1 to 36. At the last supplied sample: 2,750 NMEA sentences, 2,749 checksum-valid, 1 checksum-invalid, 259 GGA and 259 RMC.
- NMEA reception, outdoor acquisition, position fields, active RMC/fresh GGA, PPS detection, and repeated valid fix during the supplied excerpt are accepted PASS.
- Exact TTFF cannot be calculated because no receiver power-on/start timestamp was supplied. A deliberate loss-of-fix/reacquisition test remains NOT TESTED. Modem AT responsiveness after stopping GNSS remains NOT TESTED. Physical GPIO21 relay voltage/contact state was not measured; the log only reports the firmware command remains forced LOW/OFF.
- Immutable report: `firmware/tests/stage-2/REPORT-2026-12-27-outdoor-gnss-fix.md`; Stage 2 README updated.
- Safety: GPIO21 / RELAY_CTRL must remain LOW/OFF; OEM starter relay path remains physically disconnected. No hardware-design changes.


### Stage 2 — GNSS reconnect / post-restart recovery observation (2026-12-27)
- Operator log showed valid quality-1 GPS fixes before COM8 serial disconnect; after reconnect, diagnostic banner reappeared and counters restarted at low values. This suggests MCU/diagnostic restart, but cause is unknown and must not be attributed to GNSS.
- After apparent restart, receiver reported NO_FIX then recovered to repeated GGA quality-1 fixes with 5–7 satellites; PPS counter increased to 18. Last supplied coordinate: `-7.614169, 110.374291`.
- Recovery after apparent restart: OBSERVED. Deliberate signal-loss/reacquisition remains NOT TESTED because no controlled RF/antenna interruption was performed.
- One intermediate GGA quality 6 sample is estimated/dead reckoning, not ordinary GPS fix; firmware must distinguish it from quality 1. Review GNSS fix classification before further qualification.
- Immutable evidence: `firmware/tests/stage-2/REPORT-2026-12-27-gnss-reconnect-observation.md`; Stage 2 README updated.
- COM8 error cause remains unknown. Physical relay voltage/contact state not measured; OEM starter relay path remains physically disconnected.


### Stage 2 — GNSS quality classification correction and power-off clarification (2026-12-27)
- Operator clarified that the COM8 disconnect/reconnect event occurred because the operator manually powered the device OFF. It was not an unexpected MCU reset or spontaneous serial fault. The earlier reconnect observation report is retained as an immutable raw-session record; this clarification supersedes its tentative "apparent restart / cause unknown" interpretation.
- The post-power-on log showed GNSS returning through NO_FIX and subsequently reacquiring repeated GGA quality-1 fixes with 5–7 satellites and PPS increments. Classify this as **recovery after manual power cycle: OBSERVED**. It is not a deliberate signal-loss/reacquisition test.
- Source review found the GNSS parser incorrectly accepted all GGA quality codes 1–8 as valid fixes. Corrected `firmware/src/app/gnss_diagnostic.cpp`: only quality 1–5 are accepted as position fixes; quality 6 (estimated/dead reckoning), 7 (manual), and 8 (simulation) are rejected. Quality code is preserved and printed with a descriptive label in NO_FIX status. Fresh accepted GGA plus fresh active RMC remains required.
- Source commit: `2986f7b20c1b64609c14551a0bdf518ecd7a9ce7`.
- Immutable correction report: `firmware/tests/stage-2/REPORT-2026-12-27-gnss-quality-classification-correction.md`.
- Build, upload, and physical retest of this correction remain PENDING. Existing outdoor quality-1 results were collected with the earlier firmware and do not validate the corrected parser.
- Next: build/upload `stage-2-gnss`; verify outdoor quality-1 still reports VALID and any quality-6 sample reports NO_FIX. After this, plan a controlled GNSS stop followed by modem AT verification. Do not toggle GPIO0 or alter RF wiring until the vendor shield wake and board routing behavior are reviewed.
- GPIO21 / RELAY_CTRL remains required LOW/OFF; OEM starter relay path remains physically disconnected. No `hardware-design/` files changed.


### Stage 2 — corrected GNSS quality parser physical validation (2026-12-27)
- Operator deployed the corrected `stage-2-gnss` firmware and supplied COM8 serial output.
- Observed quality 0 → `NO_FIX quality=0(INVALID_NO_FIX)`; quality 6 → `NO_FIX quality=6(ESTIMATED_DEAD_RECKONING)` despite five satellites; subsequent quality 1 → repeated `VALID quality=1` with 5–7 satellites. This physically validates the targeted rejection/acceptance behavior.
- NMEA counters increased (105→464 sentences, GGA 9→39, RMC 8→38); PPS increased 0→17; heartbeat continued; one cumulative checksum error did not stop valid traffic.
- Quality 2–5 and 7–8 did not occur in this log and remain untested. Exact TTFF not measured. Modem AT after GNSS stop remains not tested.
- The repeated startup banner is the intentional five-report startup sequence in `firmware/src/main.cpp` (2-second intervals), not proof of repeated MCU resets.
- Immutable report: `firmware/tests/stage-2/REPORT-2026-12-27-gnss-quality-classification-physical-validation.md`; README updated.
- Next: inspect vendor external GPS shield wake implementation and Main Board GPIO0 routing before designing a controlled standby/stop test; GPIO0 is a strapping pin. Do not toggle it casually. Keep GPIO21 LOW/OFF and OEM starter relay path physically disconnected. No hardware-design files changed.


### Stage 2 — GNSS standby request and modem AT interaction (2026-12-27)
**PASS — modem AT and ATI remain responsive while GPIO0 is LOW requesting external L76K standby. Actual receiver low-power entry/current reduction remains NOT TESTED.**
- Operator's `MODEM_AT_LIVE_TEST` with GPIO0 HIGH and GNSS VALID returned no AT response; GNSS continued producing valid quality-1 fixes.
- Operator then ran `MODEM_AT_WAKE_TEST`. Exactly one LilyGO vendor PWRKEY sequence (LOW 100 ms → HIGH 100 ms → LOW) was sent. AT attempts 1–2 had no response; `+CPIN: READY` appeared during attempt 3; AT returned OK on attempt 4. ATI PASS identified SIMCOM A7670G-LLSE, revision V1.11.2. Unique IMEI deliberately omitted. GPIO0 remained HIGH and no RESET pulse was used.
- Following the wake sequence, operator ran `GNSS_AT_TEST`: GPIO0 LOW for 1.2 seconds, then AT and ATI both returned OK without PWRKEY or RESET. Firmware restored GPIO0 HIGH. The following GNSS report was VALID quality 1, 7 satellites; counters: 1,432 sentences, 1,429 checksum-valid, 3 checksum-invalid, GGA 119, RMC 119, PPS 91.
- Conclusion: the modem UART remains responsive during the tested GPIO0 LOW standby request. The earlier AT no-response state is most consistent with the modem not yet completing its PWRKEY startup/readiness sequence; this is a supported interpretation, not a proven internal root cause.
- This does not prove L76K entered verified low-power mode, current reduction, or cessation of NMEA during standby. The synchronous test pauses normal GNSS parsing during the AT transaction. LTE registration/data connectivity and controlled modem restart/recovery remain NOT TESTED.
- Immutable report: `firmware/tests/stage-2/REPORT-2026-12-27-gnss-standby-modem-at-interaction.md`; Stage 2 README section 16 updated.
- Do not repeat the one-shot PWRKEY command within the same boot. GPIO21 / RELAY_CTRL remains required LOW/OFF; OEM starter relay path remains physically disconnected. No `hardware-design/` files changed.
- Next: design a non-invasive timestamped observation to distinguish GPIO0 standby request from actual receiver output cessation and wake recovery; do not claim power-saving without current/output evidence.


### Stage 2 — non-blocking GNSS standby output observation command implemented (2026-12-27)
- Added one-shot USB serial command `GNSS_STANDBY_OBSERVE` to `stage-2-gnss`.
- The command is a non-blocking state machine: 10 s GPIO0 HIGH baseline, 10 s GPIO0 LOW standby request, then 20 s GPIO0 HIGH wake request. GNSS UART parsing, NMEA checksum validation, GGA/RMC counters, PPS edge counting, heartbeat and main loop continue throughout; modem UART is not touched.
- Each phase reports interval deltas for NMEA, checksum-valid/invalid, GGA, RMC and PPS. GPIO0 automatically returns HIGH after the LOW interval and remains HIGH at completion. Command is one-shot per boot.
- This avoids the synchronous blind interval in the earlier GNSS_AT_TEST. Output cessation/resumption can support a behavioral observation but cannot prove current reduction or a specified low-power state.
- Source commits: `fd47ad5d991f91768500857eb29eafd7b649d270` (state machine), `a4c75718282db1fddfa0f47ad68935193aac688e` (header), `2b87cf8d56f4bd261a32e8dbc9014faa9fc0c6aa` (format line ending). Stage 2 README section 17 updated in `281ec52f8629d3552a612dc08a3dcff941f2c997`.
- Build, upload and physical execution are PENDING; do not claim test PASS until operator supplies output. No `hardware-design/` files changed.
- Test outdoors with clear sky and wait for VALID before issuing command. Do not power off/reset while GPIO0 is LOW. GPIO21 remains LOW/OFF; OEM starter relay path remains physically disconnected.


### Stage 2 — physical GNSS standby output observation (2026-12-27)
- Operator executed `GNSS_STANDBY_OBSERVE` outdoors after a VALID quality-1 fix with five satellites.
- Baseline GPIO0 HIGH / 10 s: 120 NMEA, 120 checksum-valid, 0 bad, 10 GGA, 10 RMC, 10 PPS.
- GPIO0 LOW standby request / 10 s: 0 NMEA, 0 GGA, 0 RMC; one PPS edge.
- GPIO0 HIGH wake request / 20 s: 235 NMEA, 234 checksum-valid, 1 bad, 20 GGA, 19 RMC, 0 PPS. Thus output cessation during LOW and output resumption after HIGH are physically observed on this assembly.
- A fresh VALID fix did not return during the 20-second wake interval or subsequent supplied log. Output recovery PASS; valid-fix reacquisition after wake remains PENDING. Do not infer a receiver fault from this alone; continue outdoor observation and record recovery time.
- No supply-current measurement was taken. The test demonstrates GPIO0-related output behavior, not verified low-power state or quantified power saving. One PPS edge occurred during LOW; no PPS edge occurred during the wake interval.
- Firmware reported GPIO21 LOW/OFF; heartbeat continued; no PWRKEY/RESET pulse was issued by this command; GPIO0 automatically returned HIGH. OEM starter relay path remains physically disconnected.
- Immutable physical report: `firmware/tests/stage-2/REPORT-2026-12-27-gnss-standby-output-observation.md`; Stage 2 README section 18 updated.
- No `hardware-design/` changes. Next: keep GPIO0 HIGH and wait outdoors for a fresh VALID fix; if power-saving qualification is required, measure receiver/shield supply current at a defined point.


### Stage 2 — GNSS wake valid-fix reacquisition follow-up (2026-12-27)
- Operator continued the same COM8 serial session after `GNSS_STANDBY_OBSERVE`; GPIO0 remained HIGH.
- NMEA output continued after wake. At 01:37:17, GGA quality 1 was fresh but RMC stale/inactive, so parser correctly reported NO_FIX. At 01:37:22 and 01:37:27, quality 6 (estimated/dead reckoning) was correctly rejected.
- At 01:37:32.750, fresh `VALID quality=1` returned with 6 satellites, latitude `-7.614101`, longitude `110.374183`; another valid report followed at 01:37:37.750.
- Wake request began at 01:35:08.733; first subsequent VALID fix appeared approximately 144 seconds later. Record as observed recovery interval, not guaranteed TTFF.
- PPS counter remained 23 from 01:35:02 through 01:37:37; no PPS edge was observed after wake, even after valid fixes returned. PPS wake recovery remains NOT OBSERVED and needs separate investigation.
- Combined result: GPIO0 LOW NMEA cessation PASS; GPIO0 HIGH NMEA recovery PASS; valid-fix reacquisition after wake PASS; PPS wake recovery NOT OBSERVED; verified low-power/current reduction NOT TESTED.
- Immutable report: `firmware/tests/stage-2/REPORT-2026-12-27-gnss-wake-reacquisition-follow-up.md`; Stage 2 README section 19 updated.
- Next: review L76K PPS output configuration, physical signal routing and firmware edge detection against vendor documentation before another physical test. Keep GPIO0 HIGH. No PWRKEY/RESET pulse or wiring change. GPIO21 remains LOW/OFF; OEM starter relay path physically disconnected. No `hardware-design/` changes.


### Stage 2 — PPS diagnostic refinement implemented (2026-12-27)
- Review of `gnss_diagnostic.cpp` found PPS GPIO17 was polled using `digitalRead()` in the main loop and rising edges were counted in software. LilyGO's official T-A7670X-S3 external GPS example instead configures GPIO17 INPUT and attaches a RISING interrupt. This mismatch is a plausible detection weakness, not a proven cause of the prior zero PPS count.
- Updated PPS capture to an IRAM rising-edge ISR that increments a volatile 32-bit counter; the main loop snapshots the counter. Added instantaneous `PPS_LEVEL` to periodic status.
- Added NMEA GSA parsing and status telemetry for GSA count, freshness and 2D/3D fix dimension. This is diagnostic only and does not change the existing GGA+RMC VALID decision.
- Reference verification: LilyGO board documentation maps GPS PPS to GPIO17 and external GPS shield wake to GPIO0; official external GPS example uses a rising-edge interrupt. Quectel L76K hardware design specifies a 100 ms 1PPS pulse. L76K protocol default NMEA messages include GSA.
- No PPS configuration command was sent; no PWRKEY/RESET, GPIO0 standby transition, wiring change, or hardware-design edit was made.
- Source commits: `2d5853ee73afc206ff7488066aef611cd7ecb061` (ISR and GSA parser), `d8b807bde70469ee863928a29694e1e9d34c618e` (header), `6ca260ea3c39092d69d44a7c1aeab3b44a3e0f3d` (GSA/PPS status output fix).
- Stage 2 README section 20 records the diagnostic change. Build, upload and physical validation are PENDING; do not claim PPS recovery until logs show edge counts advancing.
- Next: operator fast-forward pull, build `stage-2-gnss`, upload to COM8, then run passive outdoor observation with GPIO0 HIGH. Expect `GSA_DIM=...`, `GSA_FRESH=...`, `PPS=...`, and `PPS_LEVEL=...` in status. Do not run `GNSS_STANDBY_OBSERVE` yet. GPIO21 remains LOW/OFF; OEM starter relay path remains physically disconnected.


### Stage 2 — GNSS standby / wake / PPS recovery final physical observation (2026-12-27)
- Operator ran the non-blocking `GNSS_STANDBY_OBSERVE` command on COM8 at 115200 baud.
- Baseline GPIO0 HIGH / 10 s: NMEA 130, checksum-valid 130, bad 0, GGA 10, RMC 10, PPS 10; GNSS VALID quality 1, GSA_DIM=3D, 14 satellites.
- GPIO0 LOW / 10 s: NMEA 0, GGA 0, RMC 0, PPS 0; heartbeat continued.
- GPIO0 HIGH wake / 20 s: NMEA 251, checksum-valid 251, bad 0, GGA 19, RMC 19, PPS 6.
- Fresh VALID quality-1 fix with GSA_DIM=3D and 12 satellites returned by 18:06:00. PPS had not advanced at that first valid sample, but resumed during the wake phase: PPS=35 at 18:06:10, then 40, 45, 50 and 55 at five-second intervals. This is consistent with approximately 1 Hz after recovery.
- Result: NMEA/PPS cessation on GPIO0 LOW request PASS; NMEA/fix/PPS recovery on GPIO0 HIGH PASS for this session. The prior session with no observed PPS after wake remains preserved as historical evidence and is superseded for the tested setup by this later successful run.
- The command issued no PWRKEY/RESET pulse, restored GPIO0 HIGH and left it HIGH. Firmware reported GPIO21 LOW/OFF; physical relay voltage/contact state was not measured. OEM starter relay path remains physically disconnected.
- Immutable report: `firmware/tests/stage-2/REPORT-2026-12-27-gnss-standby-wake-pps-final.md`; Stage 2 README section 21 updated.
- Important limit: this proves observable output behavior, not actual low-power entry or current reduction. GNSS/shield supply-current comparison remains NOT TESTED. LTE registration/data and modem AT after stopping GNSS remain PENDING; controlled modem restart/recovery remains NOT TESTED.
- Next: if standby power saving is required, prepare a safe current-measurement procedure at a defined GNSS/shield supply point, comparing GPIO0 HIGH and LOW under controlled supply/load conditions. Do not modify `hardware-design/` unless explicitly requested.
