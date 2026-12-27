# Firmware Development Baseline

**Document purpose:** current technical baseline for firmware development and controlled diagnostics.  
**Hardware target:** LilyGO T-A7670X-S3 Standard + Fleet Device Main Board Rev 1.2D.  
**Framework:** Arduino C++ / PlatformIO.  
**Status:** Stage 0 and Stage 1 have operator-accepted functional results; Stage 2 GNSS and LTE connectivity validation is in progress. Stage 3 has not started.

## 1. Hardware and toolchain baseline

| Item | Value |
|---|---|
| MCU board | LilyGO T-A7670X-S3 Standard |
| ESP32-S3 PlatformIO board ID | `esp32-s3-wroom-1-n16r2` |
| Modem SKU | SIMCom A7670G-LLSE (H799) |
| GNSS architecture | External Quectel L76K shield; modem has no internal GNSS |
| Platform | `espressif32@6.12.0` |
| Framework | Arduino |
| C++ standard | GNU++17 |
| USB CDC on boot | Enabled |
| Serial monitor | 115200 baud |
| Upload speed | 460800 baud |

The physical board marking and PCB revision must be checked before enabling an interface. H799 and H799-01 are not interchangeable GNSS configurations.

## 2. Repository structure

- `platformio.ini`: shared build configuration and isolated diagnostic environments.
- `src/main.cpp`: application entry point and diagnostic selection.
- `src/app/`: subsystem diagnostic implementations.
- `include/app/`: application interfaces.
- `include/config/`: pin and display configuration.
- `docs/`: firmware and hardware-interface documentation.
- `tests/`: stage procedures and immutable test reports.
- `memory.md`: append-only engineering history; retain historical entries.

Hardware design source of truth remains in the repository-level `hardware-design/` directory.

## 3. Validation status

| Stage | Scope | Current status |
|---|---|---|
| Stage 0 | Safe input monitor and relay-off baseline | Operator-accepted PASS |
| Stage 1 | TFT/display diagnostics | Operator-confirmed functional PASS |
| Stage 2 — GNSS | External L76K communication, fix, standby/wake, and PPS behavior | Functional evidence recorded; consult latest dated reports for remaining gates |
| Stage 2 — LTE | SIM/network registration, packet data, DNS, and outbound TCP reachability | Connectivity evidence recorded; scope is limited to LTE connectivity |
| Stage 3 | CA provisioning/validation, TLS handshake, MQTT/MQTTS authentication, publish/subscribe, backend persistence | Deferred; not yet validated |

Stage 2 does not include TLS or MQTT. Historical SSL capability probes in the source tree are exploratory artifacts only and must not be represented as Stage 2 acceptance tests.

## 4. Safety baseline

1. GPIO21 / `RELAY_CTRL` must remain LOW/OFF throughout diagnostics.
2. Keep the OEM starter relay physically disconnected during diagnostic work.
3. Do not activate ignition or starter outputs during firmware tests.
4. Do not issue modem RESET or PWRKEY unless a separate recovery procedure is reviewed and explicitly authorized.
5. External GNSS shield wake GPIO0 is active-high for operating state. Restore HIGH; do not leave it LOW during reset or power-down.
6. Never infer hardware compatibility solely from GPIO availability in the ESP32 datasheet. Check the exact LilyGO revision, carrier netlist, and solder-pad routing.

## 5. Known interface constraints

- Modem UART: ESP32 GPIO4 (TX) / GPIO5 (RX), 115200 baud.
- External L76K UART: ESP32 GPIO45 (RX) / GPIO48 (TX), 9600 baud.
- External GNSS PPS: GPIO17.
- External GNSS shield wake: GPIO0; LOW requests standby, HIGH enables operating state.
- Modem power-save control: GPIO42; DTR: GPIO7; PWRKEY: GPIO46.
- Carrier GPIO21 is the relay command and must remain OFF during diagnostics.
- Carrier GPIO1 and GPIO41 are optocoupler sensing inputs; GPIO41 reports starter-feed state, not a direct key START request.
- GPIO48/45 routing must follow the LilyGO external GPS shield topology. Do not enable modem RTS/CTS on these pins unless the hardware routing is deliberately changed and separately verified.

For the complete carrier assignments and conflict analysis, see `HARDWARE_PIN_MAPPING.md` and `HARDWARE_COMPATIBILITY_REVIEW.md`.

## 6. Build discipline

- Build and upload environments must be selected explicitly with `pio run -e <environment>`.
- A successful build is not a physical test PASS.
- Do not upload an environment until its procedure, source filter, GPIO behavior, and safety conditions have been reviewed.
- Keep dated reports immutable. Update templates and index documents without rewriting historical evidence.
- Record commit SHA, environment, build/upload output, serial logs, and physical observations for each test session.

## 7. Stage 2 acceptance boundary

Stage 2 may establish GNSS functionality and LTE data connectivity, including DNS resolution and outbound TCP reachability to a specifically recorded endpoint. DNS/TCP success does not prove HTTPS response, API authentication, TLS certificate validation, MQTT/MQTTS, or backend persistence.

Those items belong to Stage 3 and require confirmed broker hostname/port, server CA chain, and provisioned device credentials before testing.
