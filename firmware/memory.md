# FLEET DEVICE Firmware — Project Memory

> Living engineering log. Update after each completed stage and whenever a special instruction, confirmed decision, changed constraint, or important test finding is issued.
> Distinguish schematic-derived facts, operator-reported measurements, software verification, and unverified items.

## Project identity
- Repository: `endyarfian/FLEET-DEVICE`
- Active branch: `main`
- Firmware root: `firmware/`
- Target: LilyGO T-A7670X-S3 Standard
- MCU: ESP32-S3-WROOM-1, 16 MB flash, 2 MB PSRAM
- Framework/build: Arduino / PlatformIO
- Platform: `espressif32@6.12.0`
- Board ID: `esp32-s3-wroom-1-n16r2`
- Serial monitor: 115200 baud; upload speed: 460800 baud
- PlatformIO environments must be stage-based (`stage-0`, `stage-1`, ...), not named after the hardware model.

## Engineering and repository rules
1. Fetch current `main` before every repository change.
2. Never guess GPIO assignments, connector pin order, polarity, controller, or module variant. Verify against schematic/netlist, component documentation, or operator evidence.
3. Clearly distinguish schematic/netlist mapping from bench-verified behavior.
4. Do not modify `hardware-design/` unless explicitly requested.
5. Keep firmware modular, event-driven, and non-blocking where practical.
6. Preserve relay safety: GPIO21 / `RELAY_CTRL` remains LOW/OFF during diagnostic stages unless a later, explicitly authorized safe test defines otherwise.
7. Do not connect or activate the OEM starter path during early diagnostics.
8. Every stage has its own repeatable test procedure and test report. Preserve reports per session; do not overwrite historical evidence.
9. Update this `memory.md` after each completed stage and whenever a special instruction, confirmed decision, changed constraint, or important finding is issued.
10. Use PASS, FAIL, BLOCKED, and PENDING precisely. Record operator acceptance separately from evidence completeness.

## Hardware pin references
The schematic/netlist-derived mapping is recorded in `firmware/docs/HARDWARE_PIN_MAPPING.md`.
- GPIO21: `RELAY_CTRL`; LOW/OFF safe state.
- GPIO1: `IGN_SENSE`, active-low.
- GPIO41: `BYPASS_SENSE`, active-low STARTER_NO live sense; not a direct key START request.
- GPIO38/39/40/47: active-low keypad UP/DOWN/OK/BACK.
- TFT carrier nets: CS GPIO14, RST GPIO15, DC GPIO16, MOSI GPIO35, SCK GPIO36, backlight GPIO37, MISO GPIO43.
- RTC: SDA GPIO2, SCL GPIO13 per schematic. External DS3231 module is temporarily used on breadboard because carrier PCB is not fabricated; operator confirms wiring matches schematic.
- Fingerprint allocation: GPIO11/GPIO12 UART and GPIO44 wake, as documented in pin mapping.
Do not infer physical LilyGO header pin order from carrier connector tables. Reconcile module pin labels and carrier J1/J2 mapping before wiring.

## Firmware baseline
- Existing environment: `stage-0`.
- Stage 0 firmware is SAFE INPUT MONITOR.
- GPIO21 is established LOW before OUTPUT mode; Stage 0 has no relay-ON code path.
- Reads IGNITION, BYPASS_STARTER_FEED and four keypad inputs; heartbeat every 5 seconds.
- Does not initialize TFT, RTC, fingerprint, modem, GNSS, buzzer, IMU, MQTT, or backend.

## Stage status

### Stage 0 — Build, upload, boot and safe-output baseline
**Overall status: PASS — accepted by operator on 2026-12-26.**

Evidence reported by operator:
- PlatformIO build succeeded.
- ESP-USB upload succeeded.
- Serial Monitor at 115200 baud works and startup banner is visible.
- Keypad UP GPIO38, DOWN GPIO39, OK GPIO40, BACK GPIO47 each reported ACTIVE and INACTIVE during functional checks.
- Heartbeat appeared at approximately 5-second intervals in captured logs.
- GPIO21 / TP201 (`RELAY_CTRL`) measured 0 V by operator.
- COM8 disconnect/reconnect occurred in a session; this alone does not prove an MCU reset.

Evidence-quality note:
- The 10-minute uninterrupted stability criterion was not fully evidenced in the captured logs available here.
- The 0 V measurement is operator-reported; detailed measurement conditions (power-up/reset/idle) were not fully recorded.
- Despite these documentation gaps, the operator explicitly instructed that Stage 0 be considered PASS. Record this as **operator-accepted PASS**, not as a claim that every original evidence item was captured.
- Stage 0 is closed by operator decision; do not block Stage 1 on the missing historic evidence. Keep the evidence caveat in reports.

### Stage 1 — TFT display
**Status: PREPARATION / SPECIFICATION CONFIRMED; firmware implementation and hardware test not started.**

Operator requirement (2026-12-26):
- 2.8-inch TFT, 240×320, SPI.
- The same firmware codebase must support either an ILI9341-based module or an ST7789-based module.
- This means selectable controller support in one firmware project, not two unrelated firmware projects. Prefer a common display abstraction with controller-specific initialization profiles.
- Do not assume reliable automatic controller detection; ID/MISO readback depends on the actual module and may not be connected. Use an explicit controller selection mechanism unless verified hardware supports detection.
- The exact selection UX/build configuration is to be documented before coding (e.g. build-time profile or persistent runtime setting). No controller is assumed to be physically installed until operator identifies the current module.
- Shared SPI pinout does not guarantee identical reset timing, offsets, color order, inversion, rotation, or backlight behavior. Validate each controller profile separately.
- Schematic-derived carrier assignment: CS GPIO14, RST GPIO15, DC GPIO16, MOSI GPIO35, SCK GPIO36, backlight GPIO37, MISO GPIO43. These are net assignments, not TFT module physical connector pin order.
- Exact module label/pin order, backlight circuit polarity, and controller-specific offsets remain to be verified.
- Keep GPIO21 LOW/OFF throughout Stage 1.

### Stage 2 — RTC
**Status: NOT STARTED.**
External DS3231 module is a temporary functional stand-in for the not-yet-fabricated carrier PCB's onboard DS3231M. Operator confirms external module wiring per schematic: SDA GPIO2, SCL GPIO13, 3V3, GND. Do not connect the external module in parallel with onboard U8 after the carrier PCB is assembled/populated.

### Stage 3 — Fingerprint
**Status: NOT STARTED.**
R503 allocation is in `HARDWARE_PIN_MAPPING.md`. Verify exact sensor model, UART direction, baud rate, wake polarity/timing and power behavior before implementation.

## Documentation policy
Each stage folder should contain:
- `README.md`: scope, prerequisites, safety, exact procedure, expected results, pass criteria, failure handling, evidence checklist.
- `TEST_REPORT_TEMPLATE.md`: reusable blank report template.
- Immutable per-session report named with date/session identifier; never overwrite previous reports.
The root `firmware/memory.md` is the cross-stage decision and progress log.
