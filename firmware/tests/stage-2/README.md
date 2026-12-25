# Stage 2 — GPS / GNSS Validation

**Status: PREPARED — execution BLOCKED pending modem/GNSS identification and modem AT prerequisite.**

## 1. Objective

Identify the GNSS architecture physically present on the LilyGO T-A7670X-S3 Standard assembly, then verify that the supported receiver can acquire, report, lose, and reacquire a valid location without disrupting the modem or the existing Stage 0/Stage 1 functions.

This stage is GNSS hardware validation only. It does not include MQTT, TLS, backend reporting, geofencing, access authorization, or production location policy.

## 2. Current project baseline

- Repository: `endyarfian/FLEET-DEVICE`, branch `main`.
- Board: LilyGO T-A7670X-S3 Standard + Main Board Rev 1.2D.
- ESP32-S3 PlatformIO baseline: `espressif32@6.12.0`, Arduino framework, 115200 baud monitor, 460800 baud upload.
- Stage 0 safe input monitor: operator-accepted PASS.
- Stage 1 TFT runtime auto-detection/rendering: operator-confirmed functional PASS for ST7789 and ILI9341.
- GPIO21 / `RELAY_CTRL`: must remain LOW/OFF. OEM starter relay path disconnected.
- No GNSS-specific PlatformIO environment or GNSS firmware implementation is enabled yet.

## 3. Mandatory gates before GNSS activation

### Gate A — modem AT interface

The current Stage 1 result is TFT, not modem. Therefore modem validation must be completed as a prerequisite gate and must not be inferred from Stage 1 PASS.

Required evidence:
1. Exact LilyGO board PCB revision and exact modem SKU recorded from the module marking/order record.
2. LTE antenna and SIM setup recorded; ESP USB is distinguished from modem USB.
3. Modem powers up using the verified board-specific sequence.
4. Modem UART responds repeatably to `AT`.
5. `ATI` / `AT+SIMCOMATI` output identifies the installed modem SKU and firmware.
6. Repeated AT requests and a controlled modem restart recover without UART lockup or uncontrolled ESP32 reset.

Do not proceed to GNSS command testing until this gate passes.

### Gate B — identify the GNSS hardware path

The modem family may have different GNSS implementations. The compatibility review records these possibilities:

| Modem SKU family | GNSS architecture |
|---|---|
| A7670E-FASE (H800) | Internal GNSS |
| A7670SA-FASE (H801) | Internal GNSS |
| A7670E-LASE (H800-01) | No built-in GNSS |
| A7670SA-LASE (H801-01) | No built-in GNSS |
| A7670G-LLSE (H799) | No internal GNSS; optional external Quectel L76K path |
| A7670G-LLSE (H799-01) | No GNSS module option |

These are identification leads from the repository compatibility review, not a substitute for reading the actual module marking and vendor documentation.

Record one verified path:
- **Internal GNSS:** modem GNSS controlled using the exact SKU's supported AT command set and its required antenna power/configuration.
- **External L76K:** separate GNSS receiver path; confirm the physical L76K module, its supply, antenna, UART routing, and board-revision-specific control signals.

If the installed SKU has no GNSS and no external L76K, mark GNSS execution BLOCKED. Do not try internal-GNSS commands against an unsupported SKU.

## 4. GPIO and interface constraints

From `firmware/docs/HARDWARE_COMPATIBILITY_REVIEW.md`:
- LilyGO modem UART: ESP32 GPIO4 / GPIO5.
- GPS UART: ESP32 GPIO48 / GPIO45.
- GPS PPS: GPIO17.
- GPS shield wake GPIO0 is documented only for the external-GPS variant.
- GPS UART pins may overlap with modem RTS/CTS configuration depending on the exact board variant. Resolve this before enabling a GPS UART.
- Carrier GPIO assignments remain sourced from `HARDWARE_PIN_MAPPING.md`; do not reassign them by assumption.
- Do not initialize a GPS UART, PPS, antenna power, or wake signal until the exact board revision and selected GNSS architecture are confirmed.

## 5. Test sequence

| Test ID | Test | Expected evidence |
|---|---|---|
| S2.1 | Record board PCB revision, modem SKU, module marking, and GNSS architecture | Photo/transcription and matching vendor documentation |
| S2.2 | Verify GNSS antenna/module and its correct connector; confirm antenna power requirements | Physical inspection and variant-specific documentation |
| S2.3 | Enable GNSS using the exact vendor-supported method for the identified architecture | Command/API response indicates GNSS enabled |
| S2.4 | Query GNSS status | Valid, parseable status response |
| S2.5 | Receive NMEA sentences or parsed GNSS data | Complete raw sample retained; no fabricated/default coordinates |
| S2.6 | Outdoor sky-view acquisition | Valid fix; record time-to-first-fix (TTFF), satellites, timestamp, latitude and longitude |
| S2.7 | Validate fix fields | Latitude/longitude ranges, fix validity, satellite count and timestamp are internally consistent |
| S2.8 | Loss-of-fix and reacquisition | Invalid/no-fix state is reported correctly, then a new valid fix is acquired |
| S2.9 | Disable/stop GNSS and retest modem AT responsiveness | GNSS stops cleanly; modem still answers AT |

### Test environment

- Perform acquisition outdoors with a reasonably open sky view.
- Record location environment, antenna placement/orientation, start time, first valid fix time, and elapsed TTFF.
- Indoor no-fix is not automatically a hardware failure.
- Use the same known antenna and cable for repeat tests; document any changes.
- Preserve raw serial/NMEA output. Redact SIM identifiers or other personal/network identifiers before sharing logs.

## 6. Acceptance criteria

Stage 2 GNSS functional PASS requires:
1. The exact GNSS architecture is positively identified.
2. The correct vendor-supported enable/status/data path is used.
3. Valid location data is received under suitable outdoor sky-view conditions.
4. Fix validity, coordinates, satellite information and timestamp are plausible and parseable.
5. Loss-of-fix is represented as invalid rather than stale valid coordinates.
6. Receiver reacquires a valid fix after signal is restored.
7. Modem AT communication remains responsive after GNSS is disabled/stopped.
8. No brownout, uncontrolled reset, UART lockup, bus contention, abnormal heating, or unexpected relay state occurs.

If the receiver architecture or antenna prerequisite is absent, result is BLOCKED, not FAIL. If a suitable outdoor test was not performed, acquisition remains PENDING.

## 7. Safety and scope

- GPIO21 / `RELAY_CTRL` remains LOW/OFF throughout.
- OEM starter relay path remains disconnected.
- Do not change carrier wiring or `hardware-design/` during this firmware test preparation.
- Do not enable MQTT, TLS, HTTP, backend communication, geofencing, or access-control behavior.
- Do not alter modem firmware, SIM provisioning, or persistent configuration as an undocumented recovery action.
- Stop immediately on brownout, repeated reset, abnormal heating/current, bus contention, or unexpected GPIO state.

## 8. Current blockers and next action

**Execution is not yet authorized by available evidence.** The repository does not currently record the exact LilyGO PCB revision, modem SKU, `AT+SIMCOMATI` output, or whether an external L76K is populated.

Next action: complete the modem AT prerequisite and provide the module marking / SKU plus `AT+SIMCOMATI` response. Then select the correct internal-GNSS or external-L76K test implementation. Only after that should a dedicated `stage-2` PlatformIO environment and source code be added.

## 9. Operator result summary

Use the session template in this folder and retain every dated report as immutable evidence.

```text
TEST STAGE-2 SUMMARY
[PASS] S2.1 — GNSS architecture identified
[PASS] S2.2 — GNSS antenna/module verified
[PASS] S2.3 — GNSS enabled using supported method
[PASS] S2.4 — status response valid
[PASS] S2.5 — NMEA / parsed data received
[PASS] S2.6 — outdoor fix and TTFF recorded
[PASS] S2.7 — location fields validated
[PASS] S2.8 — loss-of-fix and reacquisition
[PASS] S2.9 — modem AT responsive after GNSS stop
STAGE RESULT: PASS | FAIL | BLOCKED
```
