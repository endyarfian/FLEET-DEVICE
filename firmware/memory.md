# FLEET DEVICE Firmware — Project Memory

> Living engineering log for firmware development. Update this file after each completed stage and whenever a special instruction, confirmed decision, changed constraint, or important test finding is issued.
> Keep this file factual: distinguish schematic-derived facts, operator-reported measurements, software verification, and items still unverified.

## Project identity

- Repository: `endyarfian/FLEET-DEVICE`
- Active branch: `main`
- Firmware root: `firmware/`
- Target: LilyGO T-A7670X-S3 Standard
- MCU: ESP32-S3-WROOM-1, 16 MB flash, 2 MB PSRAM
- Framework/build: Arduino / PlatformIO
- Platform: `espressif32@6.12.0`
- Board ID: `esp32-s3-wroom-1-n16r2`
- Serial monitor: 115200 baud
- Upload speed: 460800 baud
- Stage-based PlatformIO environments are required (for example, `stage-0`, `stage-1`); do not name environments after the hardware model.

## Engineering and repository rules

1. Use the current repository state on `main` as the source of truth before every change.
2. Never guess GPIO assignments, connector pin order, electrical polarity, peripheral controller, or module variant. Verify against the current schematic/netlist, component documentation, or operator evidence.
3. Keep schematic/netlist-derived assignments clearly distinguished from bench-verified behavior.
4. Do not modify `hardware-design/` unless the operator explicitly requests it.
5. Keep firmware modular, event-driven, and non-blocking where practical.
6. Preserve the relay safety invariant: GPIO21 / `RELAY_CTRL` remains LOW/OFF during diagnostic stages unless a later, explicitly authorized test stage defines a safe controlled test.
7. Do not connect or activate the OEM starter path during early firmware diagnostics.
8. Every stage must have its own repeatable test procedure and its own test report. Never overwrite prior session evidence.
9. Update this `memory.md` when a stage is completed and whenever a special instruction, confirmed decision, changed constraint, or important finding occurs.
10. Never mark a stage PASS without the required operator evidence. Use PASS, FAIL, BLOCKED, and PENDING precisely.

## Hardware pin references

The current mapping is recorded in `firmware/docs/HARDWARE_PIN_MAPPING.md` and is derived from the carrier schematic/netlist. Key assignments currently used by firmware:

- GPIO21: `RELAY_CTRL`, relay command; LOW/OFF is safe state.
- GPIO1: `IGN_SENSE`, active-low ignition sense.
- GPIO41: `BYPASS_SENSE`, active-low STARTER_NO live sense; it is not a direct key START request.
- GPIO38/39/40/47: active-low keypad UP/DOWN/OK/BACK.
- GPIO14/15/16/35/36/37/43: TFT interface nets per carrier mapping. Exact TFT module/controller and electrical details must still be confirmed before implementation.
- GPIO2/GPIO13: RTC SDA/SCL per carrier schematic. An external DS3231 module is temporarily used on a breadboard because the carrier PCB has not yet been fabricated; operator confirms wiring matches the schematic.
- GPIO11/GPIO12/GPIO44: fingerprint UART/wake allocation per carrier mapping.

Do not infer the physical LilyGO header pin order from the carrier connector table. Reconcile module pin labels and carrier J1/J2 mappings before wiring.

## Firmware baseline

- Current environment: `stage-0`.
- Current firmware: SAFE INPUT MONITOR.
- GPIO21 is established LOW before OUTPUT mode and has no relay-ON code path in Stage 0.
- Stage 0 reads IGNITION, BYPASS_STARTER_FEED, and four keypad inputs; it emits a heartbeat every 5 seconds.
- Stage 0 does not initialize TFT, RTC, fingerprint, modem, GNSS, buzzer, IMU, MQTT, or backend.
- Latest known relevant source files: `firmware/platformio.ini`, `firmware/include/config/pins.hpp`, `firmware/src/main.cpp`, `firmware/include/app/debounced_input.hpp`.

## Stage status

### Stage 0 — Build, upload, boot and safe-output baseline

**Overall status: PENDING — do not mark complete yet.**

Operator-reported evidence:
- PlatformIO build succeeded.
- Upload via ESP-USB succeeded.
- Serial monitor at 115200 baud works and startup banner is visible.
- Four keypad inputs were exercised; UP GPIO38, DOWN GPIO39, OK GPIO40, BACK GPIO47 each reported ACTIVE and INACTIVE.
- Heartbeat appeared at approximately 5-second intervals in captured logs.
- COM8 disconnect/reconnect occurred in a session; this alone does not prove an MCU reset.
- Operator measured GPIO21 / TP201 (`RELAY_CTRL`) at 0 V. This confirms LOW at the reported measurement condition; reset/startup measurement conditions are not yet fully documented.
- A continuous, uninterrupted 10-minute stability run has not yet been evidenced.

Remaining Stage 0 evidence:
- Complete one uninterrupted >=10-minute runtime observation with heartbeat and no evidence of spontaneous MCU reset/panic/brownout.
- Record whether the 0 V GPIO21 measurement was taken during idle, and capture reset/startup/idle measurements if safely accessible.
- Preserve complete serial log and test session details.

Stage 0 must be fully PASS before Stage 1 hardware execution. Stage 1 planning and code preparation may proceed without energizing the peripheral, but must not be treated as authorization to bypass the Stage 0 safety gate.

### Stage 1 — TFT

**Status: PREPARATION — controller support requirement recorded; implementation and hardware test not started.**

Operator requirement (2026-12-26): 2.8-inch TFT, 240×320, SPI interface; firmware must support both ILI9341 and ST7789 controller variants using the same carrier SPI pin allocation. Shared SPI pinout does not imply identical controller initialization, offsets, color order, inversion, or geometry. Maintain separate controller profiles behind one display abstraction. Do not assume reliable runtime auto-detection; MISO/ID-read capability is module-dependent. The selection mechanism (single binary with explicit runtime selection vs build-time profile) remains to be decided after clarifying whether the operator has two module variants or a single configurable module. Exact module pin labels, connector cable order, backlight circuit/polarity, and module-specific offsets remain unverified.

Schematic-derived carrier assignments are recorded in `HARDWARE_PIN_MAPPING.md`: CS GPIO14, RST GPIO15, DC GPIO16, MOSI GPIO35, SCK GPIO36, backlight control GPIO37, and MISO GPIO43. These are carrier net assignments, not confirmation of the TFT module's physical pin order. Do not wire by assumed pin sequence.

### Stage 2 — RTC

**Status: NOT STARTED.**

Operator uses an external DS3231 module as a temporary functional stand-in for the not-yet-fabricated carrier PCB's onboard DS3231M. Operator confirms external module wiring matches the schematic: SDA GPIO2, SCL GPIO13, 3V3, GND. Do not connect the external module in parallel with onboard U8 after the carrier PCB is assembled/populated.

### Stage 3 — Fingerprint

**Status: NOT STARTED.**

R503 interface allocations are documented in `HARDWARE_PIN_MAPPING.md`. Verify actual sensor model, UART direction, baud rate, wake polarity/timing, and power behavior against the exact sensor documentation before implementation.

## Documentation policy

Each stage folder should contain:
- `README.md`: scope, prerequisites, safety, exact procedure, expected results, pass criteria, failure handling, and evidence checklist.
- `TEST_REPORT_TEMPLATE.md`: reusable blank report template.
- One immutable report per test session, named with a date/session identifier; do not overwrite previous reports.

The firmware root `memory.md` is the cross-stage decision and progress log.
