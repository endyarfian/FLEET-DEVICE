# Fleet Device — Sequential Hardware Validation & Function Test Plan

**Firmware target:** LilyGO T-A7670X-S3 Standard + Fleet Device Main Board Rev 1.2D  
**Framework:** PlatformIO / Arduino C++  
**Plan status:** Draft 0.1 — pending exact module and peripheral identification  
**Test philosophy:** One subsystem at a time, evidence-based PASS/FAIL, no progression while a prerequisite fails.

## 1. Test rules

1. Each test stage has its own firmware test mode or isolated test module.
2. Build must pass before upload.
3. Record firmware commit, build result, upload result, serial log, observed hardware behavior, and measured values.
4. Run one test at a time. Do not test multiple new peripherals simultaneously.
5. Every stage ends with a named summary and per-test `[PASS]` / `[FAIL]` status.
6. A stage is complete only when all mandatory tests pass. A compile success is not a hardware PASS.
7. Do not erase sensor templates, reset persistent data, or change hardware wiring as an undocumented recovery step.
8. Do not connect or activate the OEM starter relay path during this peripheral-validation phase.
9. GPIO21 / RELAY_CTRL must remain LOW for the entire validation campaign.
10. Stop immediately on brownout, repeated reboot, unexpected heating, abnormal current draw, bus contention, or unexpected GPIO state.

## 2. Required test record

For each subtest, record:
- Test ID and description.
- Firmware version / Git commit.
- Build and upload result.
- Exact command or operator action.
- Expected result.
- Actual serial output / display behavior.
- Measured voltage/current where relevant.
- Result: `[PASS]`, `[FAIL]`, or `[BLOCKED]`.
- Recovery action, if any.

Use the final format:

```text
TEST <STAGE-ID> SUMMARY
[PASS] <subtest>
[PASS] <subtest>
[FAIL] <subtest> — reason
[BLOCKED] <subtest> — prerequisite missing
STAGE RESULT: PASS | FAIL | BLOCKED
```

Do not mark a stage PASS if any mandatory subtest is FAIL or BLOCKED.

## 3. Stage 0 — Build, boot and safe-state baseline

**Purpose:** Establish a stable firmware and power baseline before enabling peripherals.

Tests:
- S0.1 PlatformIO dependency resolution and clean build.
- S0.2 Upload through the LilyGO ESP-USB connector (not Modem-USB).
- S0.3 Serial monitor enumerates at 115200 baud.
- S0.4 Stable boot; no reset loop, brownout, watchdog, or Guru Meditation.
- S0.5 Firmware identifies target and build version.
- S0.6 GPIO21 remains LOW during reset, startup, and idle.
- S0.7 Main loop heartbeat continues without blocking.

Pass gate: all S0 tests pass. If USB disconnects repeatedly or the board reboots, isolate power and peripherals before retrying. Do not erase flash as a first recovery step.

## 4. Stage 1 — LilyGO modem hardware and AT interface

**Purpose:** Verify the modem independently before network functions.

Prerequisites:
- Exact module SKU recorded.
- LTE antenna connected to the correct LTE connector.
- SIM inserted before power-up.
- Stable power supply capable of the board's peak current.
- Modem USB and ESP USB are not confused.
- Confirm exact modem UART pins and power-key sequence from the board revision.

Tests:
- S1.1 ESP32 starts without modem test commands.
- S1.2 Modem power-on sequence completes.
- S1.3 UART responds to `AT`.
- S1.4 `ATI` / `AT+SIMCOMATI` identifies module and firmware.
- S1.5 `AT+CPIN?` reports SIM ready (or explicitly records SIM absent/locked).
- S1.6 `AT+CSQ` returns a parseable signal report.
- S1.7 `AT+CEREG?` / applicable registration query reports network registration state.
- S1.8 Repeated AT request test: no UART lockup or uncontrolled reset.
- S1.9 Controlled modem restart and recovery.

Do not test MQTT, HTTP, TLS, or backend communication in this stage.

Pass gate: stable modem power, repeatable AT communication, SKU and firmware identified.

## 5. Stage 2 — GPS / GNSS

**Purpose:** Determine which GPS architecture is physically present and verify location output.

Prerequisites:
- Operational modem AT prerequisite PASS (the original draft's Stage 1 modem checks; TFT operational Stage 1 PASS does not substitute for it).
- Modem SKU and GPS architecture confirmed. Current device is operator-identified H799 / A7670G-LLSE: external Quectel L76K path, no internal GNSS.
- Physical L76K population/marking and GNSS antenna connection verified.
- Follow LilyGO `S3_StandardSeries_External_GPS_Shield` example only for H799 GPS; do not use internal-GNSS modem commands/examples.
- Verify exact PCB revision and rear solder-pad topology. GPS UART GPIO48/45 overlap the modem RTS/CTS-associated pads; do not use both functions concurrently.
- Verify external shield wake GPIO0 electrical connection and safe reset/strapping behavior before driving it.

Tests:
- S2.1 Identify H799 external-L76K architecture and physically verify module/antenna.
- S2.2 Verify GPS UART / RTS-CTS solder-pad routing and external shield wake topology.
- S2.3 Start external L76K using the H799-specific LilyGO external-GPS shield sequence.
- S2.4 Confirm NMEA stream or parsed location data is received.
- S2.5 Outdoor sky-view acquisition test; record time-to-first-fix.
- S2.6 Verify latitude, longitude, fix validity, satellites, and timestamp.
- S2.7 Loss-of-fix and reacquisition test.
- S2.8 Stop external GPS and verify modem AT remains responsive.

Pass gate: valid fix and repeatable data under suitable outdoor conditions. Indoor no-fix is not automatically a hardware failure.

## 6. Stage 3 — TFT display

**Purpose:** Verify display wiring and rendering independently of the application UI.

Prerequisites:
- Exact TFT controller, resolution, interface, and module revision known.
- Connector pin order and voltage/current requirements checked.
- Camera interface unused or GPIO overlap explicitly resolved.
- Backlight electrical polarity and current path confirmed.
- SPI pins and reset sequence confirmed.

Tests:
- S3.1 Display initialization.
- S3.2 Backlight off/on test within electrical limits.
- S3.3 Solid-color screen test.
- S3.4 Color bars and orientation test.
- S3.5 Text rendering test.
- S3.6 Screen refresh / repeated redraw test.
- S3.7 Reset and reinitialization test.
- S3.8 Long-running display test for corruption or instability.

Pass gate: correct image, stable refresh, no unexpected heating or supply drop.

## 7. Stage 4 — Navigation keypad

**Purpose:** Verify each physical button and its event handling.

Prerequisites:
- TFT stage PASS (if the test uses TFT feedback).
- Keypad connector orientation and GND confirmed.
- Carrier keypad capacitors and active-low behavior confirmed.

Tests:
- S4.1 Idle state: all four buttons released.
- S4.2 UP press/release.
- S4.3 DOWN press/release.
- S4.4 OK press/release.
- S4.5 BACK press/release.
- S4.6 Debounce: one event per press.
- S4.7 Long press and repeated press behavior.
- S4.8 Simultaneous key press behavior.
- S4.9 No phantom input during idle observation.

Pass gate: each physical key maps to exactly one logical event and no phantom presses.

## 8. Stage 5 — Fingerprint sensor (R503)

**Purpose:** Verify sensor communication and fingerprint operations in controlled steps.

Prerequisites:
- Exact sensor model confirmed (expected R503 based on current carrier documentation).
- Supply voltage and UART logic levels checked.
- ESP TX/RX crossover and connector pinout verified.
- Wake pin polarity and timing confirmed before using wake control.

Tests:
- S5.1 Sensor power and stable boot.
- S5.2 UART handshake / sensor address response.
- S5.3 Read system parameters.
- S5.4 Read template count and capacity.
- S5.5 Capture image without storing.
- S5.6 Image-to-template conversion.
- S5.7 Search/match against an already enrolled test template.
- S5.8 Invalid/no-finger handling.
- S5.9 Sensor timeout and communication recovery.

Data safety:
- Do not delete templates.
- Do not run bulk enrollment or database synchronization in this hardware stage.
- Do not change security level or sensor parameters unless a separate test requires it and the prior configuration is recorded.

Pass gate: stable communication, parameters readable, capture/conversion/search operations work without corrupting stored templates.

## 9. Stage 6 — RTC over I2C (DS3231M)

**Purpose:** Verify I2C electrical bus and RTC behavior.

Prerequisites:
- Resolve GPIO2 overlap with LilyGO fixed QWIIC SCL.
- Confirm actual carrier-to-module wiring and whether QWIIC is electrically connected.
- Confirm SDA/SCL pull-ups, logic voltage, and common logic ground.
- Confirm DS3231M supply and backup cell arrangement.

Tests:
- S6.1 I2C bus scan; record all addresses.
- S6.2 DS3231M address detection (expected 0x68).
- S6.3 Read RTC registers / library date-time.
- S6.4 Set a known test time only after recording the previous value.
- S6.5 Read back and compare drift over a defined interval.
- S6.6 Power-cycle with backup battery; verify time retained.
- S6.7 Missing-device / bus-error handling.
- S6.8 Confirm no collision with any QWIIC device.

Pass gate: stable bus, expected RTC address, correct time read/write, backup retention.

## 10. Stage 7 — Integrated peripheral smoke test

Only after Stages 1–6 have individually passed:
- Modem remains responsive while TFT updates.
- Keypad events are handled while modem is idle/receiving.
- Fingerprint UART operations do not disrupt I2C.
- RTC reads remain stable during display refresh.
- GNSS data acquisition does not starve input processing.
- No watchdog reset, brownout, UART framing storm, I2C lockup, or unexpected relay command.
- GPIO21 remains LOW throughout.

Pass gate: all enabled subsystems operate together for a defined soak interval with clean logs.

## 11. Out of scope for this campaign

Do not implement or test these yet:
- MQTT / TLS / backend integration.
- Operator enrollment workflow.
- Access authorization logic.
- Ignition/starter relay control.
- Emergency bypass behavior.
- Production power-management policy.
- IMU/BNO085 (no confirmed carrier connection in current netlist).

These become later development stages after the listed hardware is validated.

## 12. Current blockers

- Exact T-A7670X-S3 Standard PCB revision and modem SKU not yet recorded.
- Confirm whether the installed modem variant has internal GNSS or external L76K.
- Resolve GPIO2 carrier RTC SDA vs LilyGO fixed QWIIC SCL.
- Confirm whether SD socket and camera interface are unused.
- Confirm TFT controller/resolution and backlight electrical design.
- Confirm fingerprint model and wake electrical behavior.
- Run and record the Stage 0 PlatformIO build/upload/boot test.

The hardware test campaign begins at Stage 0 and advances strictly in order. Do not skip a blocked prerequisite.

## Operational stage numbering reconciliation (2026-12-26)

The stage labels in this draft were written before the current firmware validation sequence and do not exactly match the repository's implemented stages. Preserve the historical test records:
- Operational Stage 0: safe input monitor — accepted PASS.
- Operational Stage 1: TFT runtime auto-detection and rendering — operator-confirmed functional PASS.
- Operational Stage 2: GPS/GNSS — prepared in firmware/tests/stage-2/, but execution is BLOCKED until the modem AT prerequisite and exact GNSS architecture are verified.

The modem AT tests listed under the original Section 4 are still mandatory prerequisites for GNSS. Their numbering in this draft must not be interpreted as evidence that modem testing has passed. The TFT PASS does not imply modem readiness. Do not renumber or overwrite historical Stage 0/Stage 1 reports.

For current Stage 2 gates, follow firmware/tests/stage-2/README.md and the Stage 2 session template.
