# Stage 1 — TFT Display Bring-up (ST7789 first, ILI9341 supported)

**Status:** ST7789 and ILI9341 controller signatures have both been recognized with the same Stage 1 image. Runtime driver initialization/rendering is the current test; build and physical rendering verification for this revision are PENDING.  
**Target:** LilyGO T-A7670X-S3 Standard + Main Board Rev 1.2D.  
**Display:** 2.8-inch, 240×320, SPI.  
**Current physical module identified by operator:** ST7789.  
**Same-codebase alternate:** ILI9341.

## 1. Objective and design decision

Long-term objective: one firmware image must support either controller. The current `stage-1` build performs a low-speed SPI register probe, identifies ST7789 or ILI9341 from complete signatures, then initializes the matching Arduino_GFX driver at the configured SPI frequency and renders a common diagnostic pattern. Unknown or ambiguous signatures fail closed and skip initialization. There is no separate `stage-1-ili9341` environment or build-time controller macro.

Automatic identification depends on valid register readback. If the module does not return a trusted ID, firmware reports UNKNOWN and refuses to guess.

Library: `moononournation/GFX Library for Arduino@1.6.0`, pinned for compatibility with Arduino-ESP32 2.0.17 in PlatformIO `espressif32@6.12.0`. Do not let the resolved dependency silently remain at 1.7.0. The upstream library lists both ILI9341 and ST7789 support and ESP32 hardware SPI support. See the library registry and upstream README:
- https://registry.platformio.org/libraries/moononournation/GFX%20Library%20for%20Arduino
- https://github.com/moononournation/Arduino_GFX

## 2. Files added/updated

- `platformio.ini`: stage-1 ST7789 default and stage-1-ili9341 alternate environment.
- `include/config/display_config.hpp`: controller selection, geometry and provisional panel settings.
- `include/app/display_manager.hpp`: common display API.
- `src/app/display_manager.cpp`: SPI bus and controller-specific driver objects; diagnostic pattern.
- `src/main.cpp`: Stage 1 TFT mode selected by `FLEET_STAGE_1_TFT`; relay forced LOW before peripheral setup.
- `memory.md`: cross-stage decision and progress log.

## 3. Confirmed carrier net assignments

Source: schematic/netlist mapping in `docs/HARDWARE_PIN_MAPPING.md`. These are carrier signals, not the physical connector order printed on the TFT module.

| Signal | ESP32-S3 GPIO | Carrier net |
|---|---:|---|
| CS | 14 | `TFT_CS_IO14` |
| RESET | 15 | `TFT_RST_IO15` |
| D/C | 16 | `TFT_DC_IO16` |
| MOSI | 35 | `TFT_MOSI_IO35` |
| SCK | 36 | `TFT_SCK_IO36` |
| Backlight control | 37 | `TFT_BL_IO37` |
| MISO | 43 | `TFT_MISO_IO43` |
| VCC | 3V3 | `VCC_3V3` |
| GND | GND | `GND` |

Before wiring, match the module's printed labels to the carrier signals. Do not assume the module's connector order from this table.

## 4. Current profile settings

| Parameter | ST7789 (current) | ILI9341 (alternate) |
|---|---|---|
| Resolution | 240×320 | 240×320 |
| Rotation | 0 | 0 |
| Initial SPI clock | 20 MHz | 20 MHz |
| X/Y offsets | 0/0 (provisional) | 0/0 default |
| IPS profile flag | true (provisional) | false |
| Backlight | GPIO37 LOW during init, HIGH after successful init | GPIO37 LOW during init, HIGH after successful init |

These are initial settings to get a controlled first test, not guaranteed universal values. ST7789 panels may need offsets, different inversion, color order, or rotation depending on the actual module.

## 5. Safety constraints

1. GPIO21 / `RELAY_CTRL` is set LOW before peripheral initialization and remains unused by display code.
2. OEM starter relay path must remain disconnected during Stage 1.
3. Per the operator-confirmed current PCB connection, TFT LED is directly connected to GPIO37. The current Stage 1 test configures GPIO37 OUTPUT and drives it HIGH before SPI probing/driver initialization, matching the operator-tested diagnostic baseline. Direct-drive current and electrical margin remain unqualified.
4. The module's internal current limiting and GPIO37 electrical margin have not been independently measured. Monitor for abnormal heating, current, rail sag or instability; stop power if observed.
5. Confirm TFT VCC and all signal inputs are 3.3 V compatible before wiring.
6. Power down before changing wiring.
7. Do not initialize other peripherals in this isolated display test.

## 6. Build commands

From the `firmware` directory:

```powershell
pio run -e stage-1
pio run -e stage-0
```

Upload the single auto-detect Stage 1 test build:

```powershell
pio run -e stage-1 -t upload
pio device monitor -b 115200
```

Keep `stage-0` available for safe-input regression. The two Stage 1 environments share the same code; only the controller selection macro changes.

## 7. Test procedure

### T1.1 — Clean build
- Build `stage-1` (ST7789).
- Build `stage-1-ili9341` (ILI9341 compile compatibility).
- Save complete output, dependency version and commit SHA.
- Do not mark build PASS until actual PlatformIO output is captured.

### T1.2 — Wiring and power pre-check
- Photograph TFT front, rear and connector markings.
- Map module labels VCC/GND/CS/RST/DC/SDA-or-MOSI/SCL-or-SCK/BL/SDO-or-MISO to carrier signals.
- Confirm 3.3 V logic compatibility and GND continuity.
- Confirm MISO availability; it may be omitted only if the physical module does not expose it and the selected bus configuration is adjusted accordingly.
- Identify backlight driver and polarity before enabling GPIO37.

### T1.3 — Initialization
- Keep starter path disconnected.
- Upload `stage-1` to test the ST7789 module.
- Confirm serial reports ST7789, 240×320 and the schematic-derived SPI GPIO assignment.
- Confirm no reset, watchdog or initialization error.
- If the display stays dark, do not immediately toggle GPIO37; first establish whether backlight power is controlled by the module or carrier.

### T1.4 — Diagnostic rendering
The current diagnostic pattern draws:
- Header and controller label.
- Six solid color bars (red, green, blue, white, yellow, cyan).
- Frame and center crosshair.
- Four corner markers.
- Footer with geometry and relay-safe status.

Check orientation, clipping, color order, inversion, offsets and all four corners. Photograph the screen.

### T1.5 — Runtime
- Keep the static pattern on screen for at least 10 minutes.
- Confirm no reset, display corruption, SPI lock-up, abnormal heating or brownout.
- Record supply voltage and current if available.
- Confirm TP201/GPIO21 remains LOW/OFF.

### T1.6 — Backlight (separate controlled test)
Only after the circuit is confirmed:
- Document whether GPIO37 drives a transistor/enable input or another topology.
- Establish active polarity and safe logic level from the schematic.
- Implement/enable backlight control only after this evidence exists.
- Test ON/OFF and brightness only if the hardware supports PWM safely.

### T1.7 — Runtime auto-detection on both modules
Use the exact same `stage-1` firmware image with the ST7789 and ILI9341 modules, one at a time. Confirm the Serial Monitor identifies each controller correctly and the diagnostic pattern renders. Save raw `[TFT][PROBE]` and `[TFT][DETECT]` output for both tests. If UNKNOWN is reported, do not force a driver; investigate the readback values.

## 8. Pass criteria

For the ST7789 test:
- clean build and upload;
- correct initialization and visible diagnostic pattern;
- 240×320 geometry/orientation correct;
- colors, inversion and offsets correct;
- corner markers and text visible without clipping;
- 10-minute runtime without reset/lock-up;
- backlight behavior safely verified once circuit details are confirmed;
- GPIO21 remains LOW/OFF.

For dual-controller qualification, repeat the physical test for ILI9341. If only ST7789 is physically available, record ST7789 status independently and mark ILI9341 NOT TESTED; overall dual-controller qualification stays PENDING.

## 9. Troubleshooting

- Blank/dark display: verify supply, ground, connector pin mapping, CS, RST, DC, MOSI and SCK. Establish backlight topology before touching BL.
- White screen: verify controller profile, reset line, SPI mapping and module voltage.
- Shifted/cropped image: adjust panel-specific offsets only after confirming module documentation/observations.
- Wrong colors: test RGB/BGR order and inversion profile separately.
- No MISO/readback: confirm whether SDO/MISO is actually wired; do not assume it is required for write-only rendering.
- Resets or brownout: stop, inspect supply/current and wiring, and save serial logs.

## 10. Current status

Earlier operator-provided logs confirmed successful builds for both controller-specific profiles using GFX 1.6.0 and `espressif32@6.12.0`. The operator subsequently confirmed basic physical rendering on both ST7789 and ILI9341. The new single-image runtime auto-detection implementation is committed but its build and physical tests are still pending. See `REPORT-2026-12-26-runtime-auto-detect-implementation.md`.


## 11. Build compatibility note (added 2026-12-26)

The first operator build with GFX Library for Arduino 1.7.0 failed because the library's ESP32 SPI databus includes `esp32-hal-periman.h`, which is absent from the Arduino-ESP32 2.0.17 framework supplied by official PlatformIO `espressif32@6.12.0`. A separate compile error occurred because `main.cpp` did not include `config/display_config.hpp`; that include is now present.

Repository corrective changes:
- GFX Library for Arduino pinned to 1.6.1.
- Common compiler flags now include `-std=gnu++17` for `inline constexpr` declarations.
- Stage 1 `main.cpp` includes the display profile header conditionally.

The operator subsequently confirmed GFX 1.6.2 still includes `esp32-hal-periman.h`, and the compiler still selected GNU++11 despite `-std=gnu++17`. The dependency is now pinned to 1.6.1 (verified upstream source header has no periman include), and `build_unflags = -std=gnu++11` is added so GNU++17 can take effect. Rebuild all three environments and inspect the verbose compiler command if warnings persist. See the dated reports for evidence.

Reference: https://github.com/moononournation/Arduino_GFX/issues/742


## 12. Second corrective action (2026-12-26)

The clean local rebuild proved that GFX 1.6.2 still includes `esp32-hal-periman.h`; upstream issue #742 explicitly states that the change appeared after tag 1.6.2 and is incompatible with official PlatformIO `espressif32@6.12.0` / Arduino Core 2.0.17. The project now pins GFX 1.6.1 for both controller profiles. The upstream `v1.6.1` `Arduino_ESP32SPI.h` was checked and does not include `esp32-hal-periman.h`. The ST7789 and ILI9341 constructors used by this project are present in the v1.6.1 headers.

The build output also showed that merely appending `-std=gnu++17` is insufficient because PlatformIO's default `-std=gnu++11` remains active later in the compiler command. Added `build_unflags = -std=gnu++11` in the common environment. This is intended to remove the default standard flag before applying GNU++17.

**Verification pending:** these changes are repository-side corrective actions only. The operator must delete `.pio` and rebuild `stage-1`, `stage-1-ili9341`, and `stage-0`. Do not upload until all required builds pass.


## 13. Third corrective action — GFX 1.6.0 (2026-12-26)

The operator's dependency resolution to GFX 1.6.1 removed the missing esp32-hal-periman.h failure and the C++17 warnings, but the build then failed while compiling the library's unused ESP32-S3 RGB-panel source: esp_rgb_panel_t was not declared in Arduino_ESP32RGBPanel.cpp. This is an upstream Arduino_GFX compatibility defect with Arduino-ESP32 2.0.17, not a TFT SPI application-code error.

Upstream evidence:
- Arduino_GFX issue #723 reports this exact esp_rgb_panel_t error with Arduino-ESP32 2.0.17 and says GFX 1.6.0 works while 1.6.1 fails: https://github.com/moononournation/Arduino_GFX/issues/723
- Issue #714 discusses the conditional-compilation regression in the RGB-panel implementation: https://github.com/moononournation/Arduino_GFX/issues/714
- The upstream v1.6.0 Arduino_ESP32SPI.h does not include esp32-hal-periman.h; its RGB-panel header declares the legacy esp_rgb_panel_t structure for Arduino-ESP32 versions below 3. The SPI display constructors remain available in this version.

Repository action:
- Pin both stage-1 and stage-1-ili9341 to GFX 1.6.0.
- Keep the existing Arduino framework/platform and GNU++17 flag correction unchanged.

Verification remains pending. The next clean build must show GFX 1.6.0 and compile both display profiles. No upload or physical TFT test is authorized by this build-only correction. Keep GPIO21 LOW/OFF, starter path disconnected, and GPIO37 backlight undriven.


## 14. Fifth build results and Stage 0 isolation correction (2026-12-26)

Operator logs confirm:
- `stage-1` (ST7789): SUCCESS, GFX 1.6.0, RAM 19,028 bytes (5.8%), Flash 297,133 bytes (9.4%), build duration 86.70 s.
- `stage-1-ili9341`: SUCCESS, GFX 1.6.0, RAM 19,028 bytes (5.8%), Flash 297,057 bytes (9.4%), build duration 90.75 s.
- Both profiles compile/link and generate firmware images. This is compile-time verification, not physical display validation.
- `stage-0`: FAIL because PlatformIO compiled `src/app/display_manager.cpp` despite the TFT feature being disabled in `main.cpp`; Stage 0 has no GFX dependency, so the translation unit cannot find `Arduino_GFX_Library.h`.

Repository correction:
- Add `build_src_filter` to `env:stage-0`, including the normal source tree but excluding `app/display_manager.cpp`. Stage 0 remains free of GFX dependency and TFT code.
- This is a source-selection fix, not a change to Stage 1 behavior.

Verification pending: pull latest main and rerun `pio run -e stage-0`. The two Stage 1 builds are recorded PASS at build level. No upload or physical TFT test has been performed. Keep GPIO21 LOW/OFF, starter path disconnected, and GPIO37 undriven.


## 15. Cross-environment build matrix update (2026-12-26)

The operator subsequently verified the Stage 0 source-isolation correction. Current build-level matrix:

| Environment | Profile | Build result | Evidence |
|---|---|---|---|
| stage-0 | Safe input monitor; no TFT/GFX | **PASS** | ../stage-0/REPORT-2026-12-26-build-regression-verification.md |
| stage-1 | ST7789 | **PASS** | REPORT-2026-12-26-fifth-build-results-and-stage0-fix.md |
| stage-1-ili9341 | ILI9341 | **PASS** | REPORT-2026-12-26-fifth-build-results-and-stage0-fix.md |

All three environments have now passed build/link/image generation on the operator's local PlatformIO setup. This does not mean Stage 1 has passed physical display testing. ST7789 upload, initialization, rendering, color/orientation/offset, runtime and safe backlight validation remain pending. ILI9341 remains compile-tested only unless a physical ILI9341 module is separately tested.

Do not proceed to TFT upload/wiring until module connector labels/order and electrical requirements are checked. Keep GPIO21 LOW/OFF, OEM starter path disconnected, and GPIO37 backlight undriven.


## 16. TFT module connector order confirmed (2026-12-26)

The operator visually checked both physical TFT module variants and confirmed the same printed connector order on each:

VCC, GND, CS, RST, DC, SDI, SCK, LED, SDO.

Carrier mapping for Main Board Rev 1.2D:

| TFT module label | SPI / carrier function | ESP32-S3 carrier GPIO / rail |
|---|---|---:|
| VCC | Display supply | 3V3 (per carrier schematic; confirm module supply rating) |
| GND | Ground | GND |
| CS | Chip select | GPIO14 |
| RST | Reset | GPIO15 |
| DC | Data/command | GPIO16 |
| SDI | SPI data input to TFT (host MOSI) | GPIO35 |
| SCK | SPI clock | GPIO36 |
| LED | Backlight input | GPIO37 carrier backlight net — **do not drive yet** |
| SDO | SPI data output from TFT (host MISO) | GPIO43 |

The matching connector order is now operator-confirmed for the two modules. It does not establish supply/logic voltage tolerance, continuity, backlight driver topology, current limit or active polarity. In particular, do not connect LED directly to an ESP32 GPIO or enable GPIO37 until the backlight circuit is understood. Verify module model/revision and electrical ratings, then inspect the carrier backlight path before applying power.

The GPIO21 / RELAY_CTRL output must remain LOW/OFF and the OEM starter relay path disconnected during TFT bring-up.


## 17. Provisional electrical assumptions when module rating is unavailable

The operator has no datasheet, exact manufacturer/model, revision, or official electrical rating for the currently identified ST7789 module. For a controlled first bring-up, use the following **provisional assumptions**, not as a substitute for a manufacturer rating:

| Item | Initial operating assumption | Restriction |
|---|---|---|
| TFT VCC | **3.3 V DC** | Do not apply 5 V based on an undocumented assumption. |
| SPI/control logic | **3.3 V** | Direct ESP32-S3 logic only; do not expose pins to 5 V. |
| SPI clock | 20 MHz | Already configured as a conservative starting point. |
| Backlight LED pin | Isolated / undriven | Do not connect directly to GPIO37; verify driver, current path and polarity first. |
| Module current | Unknown | Measure during first power-up; no current rating is inferred. |

The 3.3 V choice is a conservative interface assumption for the ESP32-S3 system. It does **not** prove the unidentified module's official supply range, internal regulator arrangement, or absolute maximum ratings. Stop if the module does not start normally, the 3V3 rail sags, current is unexpectedly high, or any component heats abnormally.

### Updated connector wiring reference

The operator visually confirmed this physical order on both module variants: VCC, GND, CS, RST, DC, SDI, SCK, LED, SDO.

| Module pin | Connect to | State for first test |
|---|---|---|
| VCC | Main Board 3V3 | Connect only after unpowered short/continuity review. |
| GND | Main Board GND | Common ground. |
| CS | GPIO14 | Connected per schematic. |
| RST | GPIO15 | Connected per schematic. |
| DC | GPIO16 | Connected per schematic. |
| SDI | GPIO35 / MOSI | Connected per schematic. |
| SCK | GPIO36 | Connected per schematic. |
| LED | GPIO37 carrier backlight net | **Leave isolated; do not drive.** |
| SDO | GPIO43 / MISO | Connect per schematic; readback is not assumed to work until tested. |

### Mandatory pre-power sequence
1. Disconnect USB and all other power sources before wiring.
2. Keep the OEM starter relay path disconnected. Do not connect a starter load for this test.
3. Verify connector orientation and GND continuity; check for shorts between VCC-GND and adjacent pins.
4. Inspect/trace the carrier backlight circuit before connecting the module LED pin. Keep GPIO37 undriven.
5. Confirm GPIO21 / RELAY_CTRL is configured LOW/OFF in the diagnostic firmware.
6. Only then perform a controlled 3.3 V first-power test, measuring the 3V3 rail and module current. Stop on abnormal current, voltage sag, smell, or heating.

These assumptions do not change the firmware profile or constitute a physical test PASS. ST7789 upload/render/runtime remains PENDING; ILI9341 remains compile-only unless separately tested.


## 18. Backlight design decision — single LED pin (2026-12-26)

The operator confirms the module has one backlight pin labelled `LED`, without explicit LED+/LED− marking, and instructs the project to use engineering judgement where the module documentation is unavailable.

**Provisional interpretation:** treat `LED` as the positive backlight supply input (BL+/LED+) and module GND as the common return. This is the most plausible interpretation for a small SPI TFT breakout with a single LED pin and common ground, but it is not measured proof of polarity or proof that the module contains a current-limiting resistor/driver.

### Selected architecture

- Keep carrier GPIO37 reserved as the backlight PWM control signal.
- Do not connect GPIO37 directly to the TFT `LED` pin and do not use the ESP32-S3 GPIO as the backlight power source.
- Use a suitable external transistor/MOSFET driver to switch the backlight supply. Because `LED` is provisionally interpreted as a positive input, a high-side switched positive feed is the straightforward conceptual topology.
- Do not finalize high-side/low-side implementation, transistor type, gate/base resistor, pull-up/down, supply rail, PWM polarity, or current limit until the Main Board GPIO37 circuit and TFT module current path are inspected. Do not improvise a low-side connection to the module's single `LED` pin without confirming the module circuit.
- Firmware target after hardware qualification: default OFF during reset/boot; enable after display initialization; provide ON/OFF and 0–100% brightness via PWM. 80% may be used as a starting user preference during bench tuning, not as a guaranteed safe electrical setting.

### Validation before energizing backlight

1. Trace GPIO37 on the Main Board schematic/PCB and identify any existing transistor, resistor, or driver components.
2. Confirm that the TFT `LED` pin is not being driven directly by an MCU pin.
3. With all power removed, inspect wiring and check for shorts.
4. During a controlled test, measure the backlight current and supply voltage. Stop on unexpected current, rail sag, or abnormal heating.
5. Keep GPIO21 / `RELAY_CTRL` LOW/OFF and the OEM starter relay path disconnected.

**Status:** architecture decision recorded; electrical topology and physical backlight test remain PENDING. Do not energize the LED pin yet.


## 19. GPIO37 direct backlight connection clarification (2026-12-26)

The operator clarified that the TFT module's single `LED` pin is connected directly to Main Board GPIO37, with no transistor/driver between GPIO37 and the module pin.

This supersedes the earlier proposed architecture that treated GPIO37 as a control input for an external driver. The actual PCB connection is direct. However, the fact that the display needs backlight illumination does not establish that the direct GPIO connection is electrically safe: module backlight current and onboard current-limiting components remain unknown.

**Practical decision:** do not change the firmware to drive GPIO37 HIGH or PWM yet. First check whether the TFT module includes a series resistor/current regulator or measure its backlight current with a current-limited setup. Do not guess a resistor value or assume the GPIO can supply the LED current. If current is not limited to a safe GPIO level, the correct remedy is a separate driver/current-limited backlight supply and a hardware revision; do not alter `hardware-design/` without explicit authorization.

The rest of the TFT mapping remains unchanged. GPIO21 / `RELAY_CTRL` stays LOW/OFF and the OEM starter relay path remains disconnected. Stage 1 physical display validation remains PENDING.


## 20. Direct GPIO37 backlight firmware behavior (2026-12-26)

The operator confirms TFT module pin `LED` is wired directly to carrier GPIO37. Stage 1 firmware now:

1. Configures GPIO37 as output and holds it LOW/OFF during TFT initialization.
2. If display initialization succeeds, drives GPIO37 HIGH to turn the backlight ON.
3. If initialization fails, leaves GPIO37 LOW/OFF.

This is ON/OFF only; PWM dimming is not part of this basic bring-up. Stage 0 is unaffected. GPIO21 / `RELAY_CTRL` remains LOW/OFF.

The module's internal backlight current limiting has not been independently measured. On first power-up, watch for abnormal current, heating, 3V3 rail sag or instability and switch off if observed. Build/upload and physical TFT behavior remain to be verified by the operator.


## 21. Physical bring-up result — ST7789 (2026-12-26)

**PASS — basic display initialization and visible rendering.**

Operator evidence:
- COM8 serial monitor at 115200 baud.
- Stage 1 diagnostic heartbeat repeats every five seconds and reports that the relay remains OFF.
- Physical TFT visibly displays “FLEET DEVICE”, Stage 1 identification, module/controller information, and the color-bar pattern.

This confirms the selected ST7789 profile can initialize the connected panel and render the Stage 1 diagnostic screen. The display is illuminated with the current direct GPIO37 backlight implementation.

Remaining limitations (not claimed PASS):
- A continuous 10-minute runtime/soak was not demonstrated in the submitted evidence.
- Exact color fidelity, RGB/BGR order, panel offsets, edge clipping and all-corner geometry have not been separately qualified.
- Backlight current and GPIO37 electrical margin have not been measured.
- The ILI9341 profile remains compile-tested only; physical ILI9341 testing is still required for dual-controller qualification.

Safety: serial heartbeat reports relay OFF; keep GPIO21 / RELAY_CTRL LOW/OFF and the OEM starter path disconnected during further diagnostics.

See `REPORT-2026-12-26-st7789-physical-bringup.md`.


## 19. ST7789 physical bring-up result (2026-12-26)

**PASS — basic physical initialization and rendering confirmed by operator.** The operator's COM8 / 115200 log shows the Stage 1 heartbeat every five seconds and reports that the relay remains OFF. The operator confirms the screen displays “FLEET DEVICE”, the Stage 1 label, module/controller information, and diagnostic color bars. This confirms basic ST7789 initialization and visible rendering, including an illuminated screen with the current GPIO37 direct-backlight implementation.

This result does not establish a continuous 10-minute soak, exact RGB/BGR fidelity, edge/offset/clipping accuracy, measured backlight current, or long-term GPIO37 electrical margin. ILI9341 remains build-tested only; its physical validation is NOT TESTED. See `REPORT-2026-12-26-st7789-physical-bringup.md`.

## 22. Runtime controller auto-detection implementation (2026-12-26)

**Implementation committed; clean build and bench verification PENDING.**

Stage 1 now uses one build environment (stage-1) and probes the display controller at boot through TFT MISO/SDO before constructing the Arduino_GFX driver.

Detection sequence:
1. Hold CS inactive and reset the panel.
2. Start a temporary SPI probe at 1 MHz, SPI mode 0.
3. Read ST7789 RDDID command 0x04 twice. Accept common signatures with manufacturer byte 0x85 or 0x81 and driver byte 0x52 or 0xB3, only when both reads match.
4. If no ST7789 signature is found, read ILI9341 ID bytes through its 0xD9 indexed-read / 0xD3 register sequence twice. Require ID bytes 0x93 and 0x41 and matching repeated reads.
5. Stop the probe bus and construct the matching Arduino_GFX driver.
6. If no trusted signature is obtained, report UNKNOWN and do not guess or initialize either driver.

The controller signatures are based on the ST7789 RDDID register and documented/observed ILI9341 indexed ID reads. Real modules may omit or alter readback, so the UNKNOWN path is intentional. A module that cannot return an ID over MISO will require a future explicit fallback strategy; it must not be silently classified.

Serial diagnostics include raw probe bytes, selected controller, probe frequency and pin map. GPIO21 remains forced LOW/OFF. Existing GPIO37 behavior is retained: LOW during display initialization and HIGH only after successful driver initialization, per the current operator-confirmed direct connection. Backlight electrical current margin remains a separate unresolved hardware qualification item.

### New build/test procedure

From firmware:

    pio run -e stage-1
    pio run -e stage-0

Only stage-1 remains for both display types. The former stage-1-ili9341 environment has been removed.

Test the same generated Stage 1 firmware image on each module separately:
- ST7789 module: expect [TFT][DETECT] Controller identified: ST7789.
- ILI9341 module: expect [TFT][DETECT] Controller identified: ILI9341.
- Confirm the diagnostic pattern renders correctly on both.
- If detection prints UNKNOWN, save all [TFT][PROBE] lines. Do not change wiring or force a driver until the readback is understood.
- Keep OEM starter path disconnected and verify GPIO21 / TP201 remains LOW/OFF.

The user has now reported that both ST7789 and ILI9341 modules have displayed the diagnostic pattern under their respective earlier controller-specific builds. That is prior physical evidence for both panels, but it does not yet verify the new runtime auto-detection implementation.


## 19. Runtime diagnostic revision — backlight-first and recurring status (2026-12-26)

The runtime auto-detect test initially produced only periodic heartbeat lines in the operator's captured COM8 monitor output; no startup or TFT probe messages were captured, and both panels were reported dark. This is not evidence that controller readback itself failed.

Revision committed after that observation:
- Stage 1 now configures GPIO37 as OUTPUT and drives it HIGH at the beginning of `DisplayManager::begin()`, before controller probing. This deliberately keeps the backlight on even when the controller is UNKNOWN or driver initialization fails, so a readback failure cannot itself leave the screen unlit.
- If a trusted controller ID is found, the matching driver is initialized while backlight remains ON. Driver result is logged as SUCCESS/FAILED. The firmware does not turn the backlight off on an UNKNOWN ID or driver-init failure.
- `DisplayManager` exposes controller, initialization and backlight state.
- Stage 1 emits a recurring `[TFT][STATUS]` line every five seconds, independently of the one-time startup banner. This makes diagnostic state observable even if the USB CDC monitor attaches after boot.
- GPIO21 remains forced LOW/OFF; OEM starter path must remain disconnected.
- Electrical note: GPIO37 is directly connected to the module LED pin per operator confirmation. Its current and module-side limiting remain unmeasured. Stop immediately if abnormal current, heating, 3V3 sag, smell or instability occurs. This firmware change is a diagnostic action, not proof that direct GPIO drive is electrically qualified.
- This revision does not alter hardware-design files or TFT wiring.

**Verification:** repository implementation only. PlatformIO build, upload and physical tests are PENDING until the operator runs the commands in the next report. Do not mark runtime auto-detection or either panel PASS based on this code change alone.

## 19. Repeatable boot diagnostics — five replays (2026-12-26)

**Implementation committed; local build/upload verification PENDING.** The operator's latest COM8 capture showed only recurring `[TFT][STATUS] controller=UNKNOWN init=NOT_OK backlight=ON` and heartbeat lines. The boot-time banner and raw probe details were not captured after monitor attachment.

Stage 1 now:
- Prints a full startup/input report once during setup.
- Prints the initial cached TFT probe report immediately after the detection attempt.
- Replays the startup/input report and cached raw probe results **five additional times**, every 2 seconds after setup, so a late-attached USB CDC monitor can capture them.
- Includes both ST7789 read attempts (manufacturer/version/driver bytes) and both ILI9341 indexed-ID attempts (ID2/ID3 bytes), along with match flags and final controller/init/backlight state.
- Keeps the existing five-second compact `[TFT][STATUS]` and heartbeat messages.

The probe itself is not repeated during these report replays; only the cached results are printed. This avoids repeatedly resetting or sending commands to the panel just to reproduce logs. If the raw bytes are all zero or all 0xFF, the next investigation should focus on MISO/SDO electrical readback and SPI transaction behavior. If bytes are non-default but signatures are unrecognized, investigate controller-specific ID behavior.

Expected recurring report markers:
```text
FLEET DEVICE — FIRMWARE DIAGNOSTICS
Mode: STAGE 1 — TFT AUTO-DETECT
[TFT][BOOT-REPORT] ---- cached controller probe ----
[TFT][PROBE][ST7789] pass1=... id=...; pass2=... id=...
[TFT][PROBE][ILI9341] pass1=... id2=...; pass2=... id2=...
[TFT][RESULT] controller=... init=... backlight=...
```

Operator verification:
```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

After upload, open the monitor and press RESET/EN once if needed. Capture the five replayed reports. Test one TFT module at a time and power down before swapping. GPIO21 remains LOW/OFF and the OEM starter path remains disconnected. No `hardware-design/` files or pin assignments changed.

## 20. Stage 1 — SPI raw readback diagnostic (2026-12-26)

**Implementation committed; local build, upload and physical capture are PENDING.**

The operator supplied same-firmware runtime-probe logs for each module separately:
- ST7789 module: ST7789 RDDID returned `C0 D9 FF` on both passes; ILI9341 indexed D3 returned `FF FF`.
- ILI9341 module: ST7789 RDDID returned `00 00 00` on both passes; ILI9341 indexed D3 returned `FF FF`.

These values do not establish a trusted controller ID. The former ID-based auto-detection has therefore been disabled for this diagnostic build; firmware intentionally leaves controller UNKNOWN and skips display-driver initialization.

New raw diagnostic behavior:
- Samples GPIO43/MISO idle logic level before starting the SPI peripheral (no internal pull-up/down is requested).
- Resets the panel using the existing GPIO15 sequence.
- Performs raw ST7789 RDDID (command 0x04) and ILI9341 indexed read (D9 index 0x12 followed by D3) transactions at 100 kHz, 500 kHz and 1 MHz, SPI mode 0, MSB first.
- Captures and prints eight raw bytes from each read at each frequency. The bytes are diagnostic observations only; no signature is accepted.
- Keeps GPIO37 behavior as in the current diagnostic baseline and reports the backlight state. This does not qualify the GPIO electrical margin.
- Replays the cached report five times after boot using the existing startup-report mechanism. The SPI sweep itself runs once at boot.
- No pin assignments, connector order, or `hardware-design/` files changed. GPIO21 remains forced LOW/OFF; OEM starter path remains disconnected.

Expected output markers:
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

Operator procedure from `firmware/`:
```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Capture one complete report with the ST7789 installed, then power OFF before swapping to ILI9341 and capture another. Do not connect both modules simultaneously. Compare byte patterns across frequencies and modules; do not infer a controller from a single byte or force a driver. If possible, also verify powered-off continuity from TFT SDO to carrier GPIO43 and common ground. Stop if abnormal heating, current, rail sag, smell or instability occurs.


## 21. Stage 1 — SPI register read matrix (2026-12-26)

**Implementation committed; build/upload/physical verification PENDING.**

The previous raw SPI captures were repeatable at all three tested clock rates, with MISO idle HIGH:
- ST7789 module: RDDID stream began `40 C0 D9 FF 80 00 00 00`; ILI9341 candidate read returned zeros.
- ILI9341 module: ST7789 RDDID returned zeros; ILI9341 candidate stream began `93 FF FF FF FF FF FF FF`.
- The identical values at 100 kHz, 500 kHz and 1 MHz make a simple clock-rate sensitivity less likely. They do not prove the byte alignment or correctness of the command sequence.

The new firmware narrows the next test to 100 kHz, SPI mode 0, MSB first, and captures twelve bytes per transaction:
- ST7789: RDDID `0x04`, Read Display Status `0x09`, Get Power Mode `0x0A`.
- ILI9341: direct `0xD3` read, compared with the existing `0xD9` index `0x12` followed by `0xD3`.
- Each normal register transaction uses a fresh CS assertion, command phase with DC LOW, then read phase with DC HIGH. The indexed ILI9341 transaction records the full sequence with the D9 parameter phase.
- Twelve-byte streams preserve dummy bytes and possible alignment differences; do not assume the first returned byte is the first ID byte. Compare candidate offsets 0–7 offline.

The firmware still reports UNKNOWN, skips driver initialization, and does not claim controller detection. The register matrix is captured once at boot and cached report output is replayed by the existing startup-report mechanism. No pin assignment or `hardware-design/` file changed. GPIO21 remains forced LOW/OFF and the OEM starter path must remain disconnected.

Expected serial markers:
```text
[TFT][MATRIX][100000Hz][ST7789_RDDID_04] ...
[TFT][MATRIX][100000Hz][ST7789_RDDST_09] ...
[TFT][MATRIX][100000Hz][ST7789_RDDPM_0A] ...
[TFT][MATRIX][100000Hz][ILI9341_DIRECT_D3] ...
[TFT][MATRIX][100000Hz][ILI9341_D9_12_THEN_D3] ...
[TFT][MATRIX][ALIGNMENT] ...
[TFT][RESULT] controller=UNKNOWN init=NOT_OK backlight=ON mode=REGISTER_MATRIX
```

Operator procedure: pull latest `main`, build `stage-1` and `stage-0`, upload the same `stage-1` image, then capture one complete report for each module separately. Power OFF before swapping. Compare all twelve bytes and candidate offsets; retain exact logs. Build/upload/physical validation remain PENDING until operator evidence is received.


## 22. Stage 1 — indexed controller ID follow-up (2026-12-26)

**Implementation committed; build/upload/physical verification PENDING.**

Operator supplied full register matrix captures for both modules.

### ILI9341 module
- `RDDID 0x04`: twelve zero bytes.
- `RDDST 0x09`: `00 30 80` followed by zeros.
- `RDDPM 0x0A`: `08` followed by zeros.
- Direct `D3`: zeros except final captured byte `0F`.
- Existing `D9 → 0x12 → D3`: `93` followed by eleven `FF` bytes.

### ST7789 module
- `RDDID 0x04`: `40 C0 D9 FF 80` followed by zeros.
- `RDDST 0x09`: `00 30 80` followed by zeros.
- `RDDPM 0x0A`: `08` followed by zeros.
- Direct `D3` and indexed `D9 → 0x12 → D3`: zeros.

The key interpretation is that `0x12` is the D9 selector for indexed byte 2 (`0x10 + 2`). The observed ILI9341 `0x93` therefore plausibly represents one indexed ID4 byte, not a complete ID. A known SPI register-read reference documents ILI9341 ID4 as requiring indexed reads and shows a four-byte example `41 00 93 41`; this is a protocol lead, not a guarantee for this module. See the ILI9341 indexed-read explanation and sample register values in the public reference linked in the engineering discussion.

Firmware follow-up:
- Read ILI9341 ID4 `0xD3` at indexes 0, 1, 2, 3 using D9 parameters `0x10`, `0x11`, `0x12`, `0x13`. D9 selector and D3 read are separate CS transactions.
- Read ST7789 RDID1/RDID2/RDID3 commands `0xDA`, `0xDB`, `0xDC` as individual single-byte transactions.
- Preserve the full direct D3 and common ST7789 register streams.
- Continue to report UNKNOWN and skip display driver initialization until the complete signatures are validated on both modules.

Expected additional serial markers:
```text
[TFT][MATRIX][100000Hz][ST7789_RDID_DA_DB_DC] xx xx xx
[TFT][MATRIX][100000Hz][ILI9341_D3_INDEXED_D9_10_TO_13] xx xx xx xx
```

No wiring, pin assignment, connector order, or `hardware-design/` files changed. GPIO21 remains forced LOW/OFF and the OEM starter path remains disconnected. New build, upload, and physical verification are PENDING.


## 23. Stage 1 — physical controller signature confirmation (2026-12-26)

**Operator evidence: both controller signatures MATCH. Firmware identification-only implementation committed; local build/upload re-verification PENDING.**

### ST7789 module
- MISO idle HIGH.
- ST7789 RDID1/RDID2/RDID3 commands 0xDA/0xDB/0xDC: **`81 81 B3`**.
- ILI9341 indexed D3: `FF FF FF FF`.
- The complete RDID signature is accepted as the ST7789 identification signature.

### ILI9341 module
- MISO idle HIGH.
- ST7789 RDID1/RDID2/RDID3: `00 00 00`.
- ILI9341 D3 indexed through D9 selectors 0x10..0x13: **`41 00 93 41`**.
- The complete indexed ID4 sequence is accepted as the ILI9341 identification signature.

RDDST `00 30 80` and RDDPM `08` are identical across both modules and are not used for identification. MISO idle HIGH is diagnostic only. Earlier literal `\\n` output in two labels was caused by escaped format strings; those output strings are corrected.

### Firmware change
- ST7789 iff RDID1/RDID2/RDID3 are exactly `81 81 B3`.
- ILI9341 iff indexed D3 bytes 0..3 are exactly `41 00 93 41`.
- Neither or both signatures match => `UNKNOWN` (fail-closed).
- Firmware prints `[TFT][IDENTIFY]` with both match flags and selected controller.
- Driver initialization remains intentionally skipped for this incremental identification test.

### Operator verification
From `firmware/`:
```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Use the same image with each module separately. Expected:
- ST7789: `[TFT][IDENTIFY] st7789_match=YES ili9341_match=NO selected=ST7789`
- ILI9341: `[TFT][IDENTIFY] st7789_match=NO ili9341_match=YES selected=ILI9341`

Power OFF before swapping. GPIO21 must remain LOW/OFF and OEM starter path disconnected. GPIO37 remains driven HIGH by the diagnostic baseline; its direct-drive current/electrical margin is unqualified. Stop if abnormal heating, current, rail sag, smell or instability occurs.

No `hardware-design/` files, pin assignments, connector order or wiring changed. Driver initialization, same-image rendering, 10-minute soak, backlight qualification and full dual-controller Stage 1 acceptance remain PENDING.


## 24. Stage 1 — runtime driver initialization after confirmed auto-detection (2026-12-26)

**Controller identification: operator-confirmed PASS for both modules. Runtime driver initialization/rendering: PENDING.**

### Operator evidence

The operator confirmed that the same Stage 1 firmware recognizes both modules:
- ILI9341 test status: `[TFT][STATUS] controller=ILI9341 init=NOT_OK backlight=ON`.
- ST7789 test report: `[TFT][RESULT] controller=ST7789 init=NOT_OK backlight=ON mode=IDENTIFICATION_ONLY`, with RDID1/RDID2/RDID3 = `81 81 B3`.

The `init=NOT_OK` status is expected from the previous identification-only firmware because it deliberately did not call the display driver's `begin()` method. The operator confirms both controller choices are now recognized.

### Implementation

- Retain strict fail-closed controller signatures: ST7789 `81 81 B3`; ILI9341 indexed ID4 `41 00 93 41`.
- For exactly one matching signature, instantiate the corresponding `Arduino_ST7789` or `Arduino_ILI9341` object using the shared SPI pin map.
- Call `gfx_->begin(display::SPI_FREQUENCY_HZ)`; configured initial bus speed remains 20 MHz.
- If signature is unknown/ambiguous, allocation fails, or `begin()` returns false, do not render; keep `initialized=false`.
- On successful initialization, `main.cpp` calls the existing shared diagnostic renderer: header, six color bars, frame/crosshair, four corner markers and footer.
- Update serial mode/heartbeat labels to identify the runtime auto-detect test.
- GPIO37 is configured OUTPUT/HIGH before probe and initialization, preserving the already exercised diagnostic baseline. Its direct-drive current/electrical margin is still not qualified.
- GPIO21 remains forced LOW/OFF before peripherals and throughout this test. Keep the OEM starter path disconnected.
- No pin mapping, connector order, wiring or `hardware-design/` files changed.

### Build and operator test

From `firmware/`:

```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Use one image and test each module separately; power OFF before swapping. Expected serial markers:

```text
[TFT][IDENTIFY] st7789_match=YES ili9341_match=NO selected=ST7789
[TFT][INIT] success controller=ST7789
[TFT][RESULT] controller=ST7789 init=OK backlight=ON mode=RUNTIME_INIT
```

or

```text
[TFT][IDENTIFY] st7789_match=NO ili9341_match=YES selected=ILI9341
[TFT][INIT] success controller=ILI9341
[TFT][RESULT] controller=ILI9341 init=OK backlight=ON mode=RUNTIME_INIT
```

Visually check the diagnostic pattern, all four corners, orientation, color order, inversion, offsets and clipping. If one module fails initialization or renders incorrectly, capture the full serial log and photograph; do not change controller signatures to work around a rendering issue. Do not mark physical rendering PASS from serial initialization alone.

Build/upload, rendering on both panels, 10-minute soak, SPI-frequency margin, and GPIO37 current/backlight qualification remain PENDING until operator evidence is received.


## 24. Stage 1 — runtime driver initialization after confirmed auto-detection (2026-12-26)

**Controller identification: operator-confirmed PASS for both modules. Runtime driver initialization/rendering: PENDING.**

### Operator evidence

The operator confirmed that the same Stage 1 firmware recognizes both modules:
- ILI9341 test status: `[TFT][STATUS] controller=ILI9341 init=NOT_OK backlight=ON`.
- ST7789 test report: `[TFT][RESULT] controller=ST7789 init=NOT_OK backlight=ON mode=IDENTIFICATION_ONLY`, with RDID1/RDID2/RDID3 = `81 81 B3`.

The `init=NOT_OK` status is expected from the previous identification-only firmware because it deliberately did not call the display driver's `begin()` method. The operator confirms both controller choices are now recognized.

### Implementation

- Retain strict fail-closed controller signatures: ST7789 `81 81 B3`; ILI9341 indexed ID4 `41 00 93 41`.
- For exactly one matching signature, instantiate the corresponding `Arduino_ST7789` or `Arduino_ILI9341` object using the shared SPI pin map.
- Call `gfx_->begin(display::SPI_FREQUENCY_HZ)`; configured initial bus speed remains 20 MHz.
- If signature is unknown/ambiguous, allocation fails, or `begin()` returns false, do not render; keep `initialized=false`.
- On successful initialization, `main.cpp` calls the existing shared diagnostic renderer: header, six color bars, frame/crosshair, four corner markers and footer.
- Update serial mode/heartbeat labels to identify the runtime auto-detect test.
- GPIO37 is configured OUTPUT/HIGH before probe and initialization, preserving the already exercised diagnostic baseline. Its direct-drive current/electrical margin is still not qualified.
- GPIO21 remains forced LOW/OFF before peripherals and throughout this test. Keep the OEM starter path disconnected.
- No pin mapping, connector order, wiring or `hardware-design/` files changed.

### Build and operator test

From `firmware/`:

```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Use one image and test each module separately; power OFF before swapping. Expected serial markers:

```text
[TFT][IDENTIFY] st7789_match=YES ili9341_match=NO selected=ST7789
[TFT][INIT] success controller=ST7789
[TFT][RESULT] controller=ST7789 init=OK backlight=ON mode=RUNTIME_INIT
```

or

```text
[TFT][IDENTIFY] st7789_match=NO ili9341_match=YES selected=ILI9341
[TFT][INIT] success controller=ILI9341
[TFT][RESULT] controller=ILI9341 init=OK backlight=ON mode=RUNTIME_INIT
```

Visually check the diagnostic pattern, all four corners, orientation, color order, inversion, offsets and clipping. If one module fails initialization or renders incorrectly, capture the full serial log and photograph; do not change controller signatures to work around a rendering issue. Do not mark physical rendering PASS from serial initialization alone.

Build/upload, rendering on both panels, 10-minute soak, SPI-frequency margin, and GPIO37 current/backlight qualification remain PENDING until operator evidence is received.


## 25. Stage 1 — ST7789 inversion correction (2026-12-26)

**Implementation committed; build/upload and physical re-test PENDING.**

### Operator evidence

After runtime controller identification and driver initialization were enabled, the operator reported different visible polarity between the two panels:

- ILI9341: color bars appear red, green, blue, white, yellow, cyan; text white on black.
- ST7789: corresponding bars appear cyan, magenta, yellow, black, blue, red; text black on white.

Each ST7789 bar is the RGB complement of the corresponding ILI9341 bar. Text/background are also inverted. This pattern is consistent with display inversion, not a simple RGB/BGR channel swap.

### Controlled firmware change

- Change only `display::ST7789_IPS` from `true` to `false` in `firmware/include/config/display_config.hpp`.
- Leave ILI9341 constructor/profile unchanged.
- Leave color-bar order and RGB565 test colors unchanged.
- Leave dimensions, rotation, offsets, SPI frequency, controller signatures, GPIO assignments and wiring unchanged.
- The intent is to change the ST7789 inversion command selected by the Arduino_GFX ST7789 IPS profile. This is a single-variable experiment; it is not yet a confirmed fix.

### Operator procedure

From `firmware/`:

```powershell
git pull --ff-only origin main
pio run -e stage-1
pio run -e stage-0
pio run -e stage-1 -t upload
pio device monitor -b 115200 --port COM8 --filter direct
```

Test the ST7789 first, then power OFF before swapping to ILI9341 and repeat with the same firmware image.

Expected visual result if the inversion hypothesis is correct:
- ST7789 bars: red, green, blue, white, yellow, cyan.
- ST7789 text: white on black.
- ILI9341 remains unchanged: red, green, blue, white, yellow, cyan; white text on black.

Record both serial initialization results and photographs. If ST7789 remains inverted, do not change RGB/BGR order or apply additional inversion commands blindly; inspect the exact Arduino_GFX 1.6.0 ST7789 initialization sequence and panel-specific inversion behavior before another change.

### Safety and status

GPIO21 / RELAY_CTRL must remain LOW/OFF; keep the OEM starter path disconnected. GPIO37 remains driven HIGH by the current Stage 1 diagnostic firmware; direct-drive current and electrical margin are not qualified. Stop on abnormal heating, current, 3V3 sag, smell or instability.

No `hardware-design/` files, pin assignments, connector order or wiring changed. Build, upload and physical visual confirmation are PENDING.


## 26. Stage 1 — operator visual confirmation after ST7789 inversion correction (2026-12-26)

**Color consistency: PASS by operator confirmation. Full Stage 1 physical qualification: PENDING.**

The operator confirmed that the ST7789 and ILI9341 colors are now uniform after the ST7789 IPS/inversion profile was changed to `false`.

This closes the specific color-inversion discrepancy observed in the previous test. No additional firmware or hardware changes were made in this step.

Evidence boundary:
- Confirmed: the operator reports that the displayed colors are now consistent between the two panels.
- Not independently established by this short confirmation: exact six-bar order, text/background polarity, geometry/rotation/offset/clipping, corner markers, 10-minute continuous soak, SPI frequency margin, or backlight electrical qualification.
- Keep `display::ST7789_IPS = false`. Do not add further inversion commands or RGB/BGR changes without new test evidence.

Remaining checks:
1. Confirm text is white on black on both modules.
2. Confirm all six color bars and all four corner markers, orientation, offsets and clipping.
3. Capture the serial identification and successful driver initialization for each module.
4. Perform a 10-minute uninterrupted soak.
5. Separately qualify GPIO37 backlight drive/current and SPI operating margin.

Safety: GPIO21 / RELAY_CTRL must remain LOW/OFF; OEM starter path disconnected. GPIO37 is driven HIGH by current Stage 1 firmware; its direct-drive current/electrical margin are not qualified. Stop on abnormal heating, current, 3V3 sag, smell or instability.


## 27. Physical display and 10-minute stability acceptance (2026-12-26)

**PASS — functional TFT validation**

The operator reports that both the ST7789 and ILI9341 modules, tested using the same runtime auto-detect firmware, meet these checks:
- Text is white on a black background.
- Four corner markers are visible: green, red, blue, and white.
- A 1 px white perimeter line is visible.
- The displays remained on and visually stable for 10 minutes.

**Backlight current measurement:** explicitly waived by the operator and not required for this Stage 1 functional acceptance.

### Acceptance boundary
- This PASS covers operator-reported display function, visual polarity, corner/perimeter rendering, and the 10-minute functional soak for both tested modules.
- No photographs or instrument logs were supplied with this update; the evidence is the operator's direct test report.
- Backlight current consumption was not measured, by decision.
- GPIO37 directly drives the TFT LED/backlight pin in the tested setup. Its electrical current margin and long-term reliability remain unqualified. Functional display PASS must not be interpreted as electrical design qualification or production safety approval.
- SPI margin outside the tested configured operating condition is not characterized.
- No firmware, pin mapping, wiring, or hardware-design/ files were changed in this acceptance update.

### Safety constraints retained
- GPIO21 / RELAY_CTRL remains LOW/OFF.
- Keep the OEM starter relay path disconnected during diagnostics.
- display::ST7789_IPS = false remains the accepted setting.
- Stop testing if abnormal heating, rail sag, smell, or instability occurs.

Immutable report: firmware/tests/stage-1/REPORT-2026-12-26-physical-display-acceptance.md.
