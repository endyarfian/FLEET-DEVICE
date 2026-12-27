# Stage 2 — GNSS and LTE Connectivity Validation

<escape>**Authoritative scope (updated 2026-12-27):** Stage 2 covers GNSS and LTE connectivity only. MQTT/MQTTS, TLS configuration, CA-certificate provisioning/validation, TLS handshake, broker authentication, publish/subscribe, and backend persistence are deferred to Stage 3.</escape>

**Current evidence summary:** GNSS functional evidence and LTE connectivity evidence are recorded in the dated reports in this directory. Use the latest dated report for each subsystem as the source of current test status; do not infer a full Stage 2 PASS from one subsystem's result.

## Scope and document precedence

- This scope statement supersedes older wording in historical notes below that describes Stage 2 as GNSS-only or discusses SSL/TLS capability probes.
- GNSS and LTE are separate validation tracks and must each have their own evidence-backed result.
- A DNS lookup proves name resolution; a TCP connection proves reachability to the tested host and port. Neither proves HTTPS, TLS certificate validation, MQTT/MQTTS, or backend persistence.
- SSL capability/probe firmware and reports are retained as historical exploratory artifacts. They are not Stage 2 acceptance criteria and must not be run as part of the current Stage 2 procedure.
- Keep dated test reports immutable. Update this README when the stage scope or current handover summary changes.

## Current test documents

- `TEST_REPORT_TEMPLATE.md` — current combined GNSS + LTE session report template.
- `REPORT-*.md` — dated evidence; preserve each report as an immutable record.
- `../stage-3/README.md` — TLS/MQTTS and MQTT integration plan.

---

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
- Dedicated environments: `stage-2-at-prereq` for guarded modem power-up / AT identity checks and `stage-2-gnss` for the external L76K NMEA diagnostic. The GNSS implementation is committed; compile/upload/physical results are not yet available.

## 3. Mandatory gates before GNSS activation

### Gate A — modem power-up and AT interface

The current Stage 1 result is TFT, not modem. Therefore modem validation must be completed as a prerequisite gate and must not be inferred from Stage 1 PASS.

Controlled diagnostic executed and accepted PASS on 2026-12-27:
- Build environment: `stage-2-at-prereq`.
- Modem UART: `Serial1`, ESP32 RX GPIO5, TX GPIO4, 115200 baud, per LilyGO's Standard-series ATdebug configuration.
- The firmware configures GPIO42 HIGH (power-save disabled), GPIO7 DTR LOW, and GPIO46 PWRKEY idle LOW. It first probes `AT` up to 10 times. Only if all initial probes fail, it performs exactly one vendor-defined PWRKEY pulse (LOW 100 ms, HIGH 100 ms, LOW), waits 3 seconds, then retries AT up to 10 times. On success it requests `ATI` and `AT+SIMCOMATI` and prints raw replies.
- Operator serial evidence: initial 10 AT probes had no response; one vendor-defined PWRKEY pulse was executed; post-pulse probe 3 returned AT/OK; ATI and AT+SIMCOMATI identified A7670G-LLSE, revision V1.11.2 / build A124B02A7670M7. No LTE registration or controlled restart test is implied.
- Console: ESP USB, 115200 baud. Do not use Modem-USB for ESP firmware upload.

Required evidence:
1. Exact LilyGO board PCB revision and exact modem SKU recorded from the module marking/order record.
2. LTE antenna and SIM setup recorded; ESP USB is distinguished from Modem-USB.
3. Modem UART responds repeatably to `AT` before or after the guarded one-time power-up sequence.
4. `ATI` / `AT+SIMCOMATI` output identifies the installed modem SKU and firmware.
5. Verify the guarded PWRKEY power-up sequence and record the post-power-up AT response.
6. After the initial read-only probe, perform a separately reviewed controlled modem restart/recovery test; do not combine it with this first probe.

This prerequisite gate is PASS; proceed with the external L76K diagnostic subject to the GPIO48/45 routing qualification.

### Gate B — identify the GNSS hardware path

**Selected path for this device: H799 / A7670G-LLSE with external Quectel L76K.** LilyGO's current T-A7670X-S3 Standard table identifies H799 as having no built-in GPS and lists Quectel L76K as the external GPS option. The vendor explicitly says H799 GPS orders use the external GPS shield example only; other GPS examples are not applicable. This identifies the intended architecture, but does not by itself prove that the L76K module is physically populated on this particular board. Confirm the L76K module marking/population and GNSS antenna connection before powering or initializing it. H799-01 is a different no-GPS option and must not be conflated with H799.

Vendor references:
- Board guide: `https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series/blob/main/docs/en/esp32s3/a7670x-s3-standard/README.MD`
- Required example: `https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series/blob/main/examples/S3_StandardSeries_External_GPS_Shield/S3_StandardSeries_External_GPS_Shield.ino`



The modem family may have different GNSS implementations. The compatibility review records these possibilities:

| Modem SKU family | GNSS architecture |
|---|---|
| A7670E-FASE (H800) | Internal GNSS |
| A7670SA-FASE (H801) | Internal GNSS |
| A7670E-LASE (H800-01) | No built-in GNSS |
| A7670SA-LASE (H801-01) | No built-in GNSS |
| A7670G-LLSE (H799) | No internal GNSS; external Quectel L76K GPS option (H799 GPS version) |
| A7670G-LLSE (H799-01) | No GNSS module option |

These are identification leads from the repository compatibility review, not a substitute for reading the actual module marking and vendor documentation.

Record one verified path:
- **Internal GNSS:** modem GNSS controlled using the exact SKU's supported AT command set and its required antenna power/configuration.
- **External L76K:** separate GNSS receiver path; confirm the physical L76K module, its supply, antenna, UART routing, and board-revision-specific control signals.

If the installed SKU has no GNSS and no external L76K, mark GNSS execution BLOCKED. Do not try internal-GNSS commands against an unsupported SKU.

## 4. GPIO and interface constraints

From the LilyGO Standard guide and the H799 external-GPS example:
- Modem UART: ESP32 GPIO4 / GPIO5.
- External GPS UART: ESP32 GPIO48 / GPIO45; GPS PPS: GPIO17.
- External GPS shield wake: GPIO0; vendor states LOW = standby and HIGH = operating. GPIO0 is a strapping pin, so do not drive it until board revision, reset behavior and the attached shield circuit are checked.
- LilyGO documents GPIO48/45 as GPS RX/TX and also as optional modem RTS/CTS. The vendor guide explicitly states modem RTS/CTS are NOT connected by default; they are connected only after bridging the RTS/CTS solder pads on the PCB back and separating GPS TX/RX pads. The diagnostic uses the factory-default GPS routing and does not enable modem hardware flow control. If this board was previously modified for RTS/CTS, restore the vendor GPS routing before testing.
- The vendor example explicitly states that the modem GPS connection must be disconnected from the ESP for the external-GPS shield example. The current photo does not resolve the relevant solder-pad topology; do not enable modem RTS/CTS hardware flow control on GPIO48/45. If NMEA is absent, treat routing as the first suspect rather than declaring the L76K defective.
- The vendor example starts the external GPS UART at 9600 baud, despite a nearby comment mentioning 115200; use the actual `SerialGPS.begin(9600, ...)` line as the example's initial baud setting, then verify the physical L76K output.
- Carrier GPIO assignments remain sourced from `HARDWARE_PIN_MAPPING.md`; do not reassign them by assumption.
- The `stage-2-gnss` firmware now initializes the external L76K UART, PPS input, and active-high shield wake after ESP32 startup. The operator photo confirms the L76K marking; GPIO48/45 solder-pad routing remains a qualification item. Do not interpret a missing NMEA stream as a receiver failure until this routing is confirmed.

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

**Firmware implementation is ready for compile validation.** The modem AT prerequisite has passed and the operator photo visibly identifies an installed L76K daughterboard with coax connection. Exact PCB revision is not legible in the supplied photo. The vendor guide states the factory default leaves modem RTS/CTS disconnected, so the firmware follows the intended external-GPS routing. Only a board previously modified for RTS/CTS needs pad restoration.

Next action: build and upload `stage-2-gnss`, then capture the complete ESP-USB serial log indoors. Indoor NMEA reception is a valid communication test; no indoor position fix is required. If NMEA is absent, first check antenna/module power, then whether the board was previously modified to bridge modem RTS/CTS onto GPIO48/45. Follow with an outdoor sky-view fix/TTFF test. No internal-GNSS A7670 AT commands should be used for H799.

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


## 10. Latest result — modem power-up and AT prerequisite (2026-12-27)

**PASS — guarded modem power-up, AT communication, and identity queries.** See immutable evidence: `REPORT-2026-12-27-modem-at-prerequisite.md`.

Operator's COM8 / 115200 ESP-USB log establishes:
- Initial AT probes 1/10 through 10/10 returned no valid response.
- The diagnostic executed exactly one vendor-defined PWRKEY pulse, then waited for modem boot.
- Post-power-on probes 1/10 and 2/10 returned no valid response; probe 3/10 returned `AT` / `OK`.
- `ATI` PASS: SIMCOM INCORPORATED, model `A7670G-LLSE`, revision `V1.11.2`.
- `AT+SIMCOMATI` PASS: model `A7670G-LLSE`, revision `A124B02A7670M7`, build `A7670M7_B02V01_251111`.
- Operator confirms the returned IMEI matches the physical modem sticker. The unique IMEI is not repeated in project documentation.
- The recurring diagnostic heartbeat continued and reported the relay remained OFF.

This confirms the modem AT prerequisite and supports the H799 / A7670G-LLSE identification. It does **not** prove LTE registration, SIM readiness, data connectivity, GNSS availability, or physical L76K population. A separate controlled restart/recovery test remains NOT TESTED. The build output was not included in the supplied evidence, although the new diagnostic firmware was demonstrably running.

### Remaining GNSS gates

1. Record exact LilyGO PCB revision.
2. Physically verify external Quectel L76K population and module marking.
3. Verify GNSS antenna and connector.
4. Inspect GPIO48/GPIO45 solder-pad routing and RTS/CTS conflict.
5. Verify GPIO0 external shield wake topology and reset/strapping implications.
6. Review and execute a separate controlled modem restart/recovery test.
7. Only then proceed with the H799 external-L76K vendor example.

GPIO21 / RELAY_CTRL remains required LOW/OFF; OEM starter relay path remains disconnected. No GNSS firmware or hardware-design change was made.


## 11. External L76K diagnostic firmware (2026-12-27)

Implementation details and validation boundary are recorded in `REPORT-2026-12-27-gnss-firmware-implementation.md`.

- The operator photograph shows the installed receiver's `L76K` marking and an attached coax RF lead.
- New PlatformIO environment: `stage-2-gnss`.
- UART: `Serial2`, 9600 baud, RX GPIO45 / TX GPIO48, matching the actual argument order in LilyGO's external GPS shield example.
- GPIO0 is driven HIGH only after ESP32 startup (external shield wake); GPIO17 is sampled for PPS rising edges.
- GPIO42 HIGH and DTR GPIO7 LOW preserve the accepted modem awake/power configuration. No PWRKEY or RESET pulse.
- NMEA checksum validation plus GGA/RMC parsing. A fix is VALID only with a fresh valid GGA and fresh active RMC; stale data is NO_FIX.
- Status every 5 seconds. Indoor no-fix is expected; NMEA reception is the indoor communication criterion.
- Original firmware build/upload and physical GNSS execution were completed by the operator. Indoor NMEA reception, outdoor quality-1 fix, PPS detection, and the corrected parser's observed quality-0/quality-6 rejection plus quality-1 acceptance are PASS from supplied logs. Exact TTFF is unavailable. Post-GNSS modem AT recovery remains PENDING.
- GPIO48/GPIO45 also serve optional modem RTS/CTS only after deliberate solder-pad changes; factory default is GPS routing. Do not enable hardware flow control on those nets.
- GPIO21 / RELAY_CTRL remains LOW/OFF. No hardware-design changes.


## 12. Build and upload commands

Run from PowerShell:

```powershell
cd "D:\DIY PROJECT\A.T.O.M\FLEET-DEVICE"
git pull origin main
cd firmware
pio run -e stage-2-gnss
```

Only after the build succeeds and the GPIO48/GPIO45 routing is known to be compatible with the external GPS shield, upload through the ESP USB port (not Modem-USB):

```powershell
pio run -e stage-2-gnss -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter direct
```

For the indoor test, evaluate NMEA counters and checksum results, not location fix. A healthy indoor communication test can show increasing `sentences`, `checksum_ok`, `GGA`, and `RMC` while `[GNSS][FIX] NO_FIX` remains expected. Preserve the complete serial log.


## 13. Outdoor L76K position-fix result (2026-12-27)

**PASS — outdoor satellite acquisition and valid position fix observed.** Immutable session evidence: `REPORT-2026-12-27-outdoor-gnss-fix.md`.

Operator serial log shows the receiver transitioning from NO_FIX to VALID:
- First visible valid report: GGA quality 1, 8 satellites, latitude `-7.614384`, longitude `110.374043`, UTC `174103.000`, date `261226`.
- Subsequent valid reports maintained 8–9 satellites and coordinates within latitude `-7.614391..-7.614318` and longitude `110.373993..110.374081`.
- PPS counter increased from 1 to 36 in the supplied excerpt.
- Cumulative counters at the last sample: 2,750 sentences, 2,749 checksum-valid, 1 checksum-invalid, 259 GGA, 259 RMC.
- Repeated `[GNSS][FIX] VALID` reports establish fresh GGA/RMC data during the excerpt. The single rejected checksum sentence did not interrupt subsequent valid reports.
- The excerpt does not establish exact TTFF because the receiver's initial power-on/start timestamp is not present.

This closes outdoor acquisition and position validation for this session. It does not close the entire Stage 2: deliberate loss-of-fix/reacquisition and modem AT responsiveness after stopping GNSS remain NOT TESTED. GPIO21 firmware command is reported forced LOW/OFF, but physical relay voltage/contact state was not measured in this log. OEM starter relay path must remain physically disconnected.


## 14. GNSS reconnect / post-restart recovery observation (2026-12-27)

An operator-supplied log showed valid quality-1 GPS fixes before COM8 disconnected. The operator subsequently clarified that the device was manually powered OFF, so the disconnect was intentional and was not an unexpected MCU restart or spontaneous serial fault. After the device was powered ON, the receiver returned to NO_FIX and then recovered to repeated quality-1 fixes with 5–7 satellites and PPS count increasing to 18. The original raw-session report is retained at `REPORT-2026-12-27-gnss-reconnect-observation.md`; the clarification and corrected interpretation are recorded in `REPORT-2026-12-27-gnss-quality-classification-correction.md` and `firmware/memory.md`.

Classify this as **recovery after manual power cycle: OBSERVED**. It is not a deliberate signal-loss/reacquisition test; that test remains NOT TESTED.

The intermediate GGA quality-6 sample is estimated/dead reckoning, not a standard position fix. Firmware correction is committed: only quality 1–5 are accepted; quality 6, 7 and 8 are explicitly rejected and labeled in NO_FIX status. Build, upload and physical retest of the corrected parser remain PENDING.


## 15. Corrected GGA quality parser — physical validation (2026-12-27)

**PASS — corrected quality handling observed on deployed firmware.** Immutable evidence: `REPORT-2026-12-27-gnss-quality-classification-physical-validation.md`.

The operator's COM8 log demonstrates:
- GGA quality 0 → `NO_FIX quality=0(INVALID_NO_FIX)`.
- GGA quality 6 → `NO_FIX quality=6(ESTIMATED_DEAD_RECKONING)`, even while five satellites were reported.
- Subsequent GGA quality 1 → repeated `VALID quality=1` with 5–7 satellites and fresh RMC.
- PPS count increased to 17; NMEA/GGA/RMC counters and heartbeat continued.
- One cumulative checksum error remained isolated while checksum-valid traffic continued.

This physically validates the key quality-6 rejection and quality-1 acceptance behavior. Quality 2–5 and 7–8 were not present in the supplied log and remain untested. The source correction is in `firmware/src/app/gnss_diagnostic.cpp`.

The repeated startup banner in the excerpt is expected: `main.cpp` intentionally prints five startup reports at 2-second intervals. It is not evidence by itself of repeated resets.

**Next test:** controlled GNSS standby/stop followed by modem AT responsiveness. Before implementing a test command, verify the external shield's GPIO0 wake behavior and avoid toggling it casually; GPIO0 is an ESP32-S3 strapping pin. GPIO21 remains forced LOW/OFF and the OEM starter relay path must remain physically disconnected.


## 16. GNSS standby request and modem AT interaction (2026-12-27)

**PASS — modem AT and ATI remain responsive while GPIO0 is LOW requesting external L76K standby.** Immutable evidence: `REPORT-2026-12-27-gnss-standby-modem-at-interaction.md`.

The operator supplied three sequential diagnostic results:

1. With GPIO0 HIGH and GNSS VALID, `MODEM_AT_LIVE_TEST` returned no AT response. GNSS continued receiving valid quality-1 fixes.
2. `MODEM_AT_WAKE_TEST` sent one LilyGO vendor PWRKEY sequence (LOW 100 ms → HIGH 100 ms → LOW), then AT succeeded on attempt 4 and ATI identified SIMCOM A7670G-LLSE, V1.11.2. A `+CPIN: READY` unsolicited message appeared before AT success. GNSS remained live and later reported VALID.
3. With the modem already responsive, `GNSS_AT_TEST` asserted GPIO0 LOW, waited 1.2 seconds, then AT and ATI both returned OK without another PWRKEY or any RESET pulse. GPIO0 was restored HIGH. The following GNSS report was VALID quality 1 with 7 satellites; counters showed 1,432 sentences, 1,429 checksum-valid, 3 checksum-invalid, GGA 119, RMC 119, PPS 91.

Interpretation: modem AT/ATI is independent of the tested GPIO0 standby request in this state. The earlier AT failure is most consistent with the modem not yet having completed its PWRKEY startup/readiness sequence. This does not prove L76K low-power current reduction or actual cessation of NMEA output during standby; those remain NOT TESTED. It also does not prove LTE registration/data service or a controlled modem restart/recovery.

The one-shot wake command must not be repeated within the same boot. Keep GPIO21 LOW/OFF and the OEM starter relay path physically disconnected. No hardware-design changes.


## 17. Non-blocking GNSS standby output observation — firmware command added

A new one-shot USB serial command, `GNSS_STANDBY_OBSERVE`, is implemented in `stage-2-gnss` to observe receiver output continuously while the GPIO0 wake request changes. This avoids the prior synchronous AT test's blind interval.

Procedure when physically validating:
- Wait for GNSS `VALID` outdoors with a clear sky view before issuing the command.
- Send `GNSS_STANDBY_OBSERVE` through the ESP USB Serial Monitor (not PowerShell).
- Firmware records a 10-second baseline with GPIO0 HIGH, a 10-second standby-request interval with GPIO0 LOW, then a 20-second wake-request interval with GPIO0 HIGH.
- NMEA parsing, checksum validation, GGA/RMC counters, PPS edge counting, and the normal loop continue during all phases. The modem UART is not reconfigured or used by this observation.
- At each phase end, firmware prints interval deltas for NMEA, checksum-valid/invalid, GGA, RMC and PPS.
- GPIO0 remains HIGH after completion. The command is one-shot per boot. Do not power off/reset while GPIO0 is LOW; the observation automatically restores HIGH after the 10-second LOW interval.

**Important interpretation limit:** cessation/resumption of NMEA/PPS is evidence of output behavior in response to the GPIO0 request, not a measurement of current and not independent proof of a specified low-power state. No standby current or supply measurement is included.

Firmware source commits:
- `fd47ad5d991f91768500857eb29eafd7b649d270` — non-blocking observation state machine.
- `a4c75718282db1fddfa0f47ad68935193aac688e` — state declarations.
- `2b87cf8d56f4bd261a32e8dbc9014faa9fc0c6aa` — output line-ending correction.

**Status: IMPLEMENTED; build, upload and physical execution PENDING.** No hardware-design files changed. GPIO21 remains required LOW/OFF and the OEM starter relay path must remain physically disconnected.


## 18. GNSS standby output observation — physical validation (2026-12-27)

**PASS — NMEA output stopped during GPIO0 LOW request and resumed after GPIO0 HIGH request.** Immutable evidence: `REPORT-2026-12-27-gnss-standby-output-observation.md`.

Operator's COM8 / 115200 log from `GNSS_STANDBY_OBSERVE` records:
- Baseline, GPIO0 HIGH, 10 seconds: 120 NMEA sentences, 120 checksum-valid, 0 checksum-invalid, 10 GGA, 10 RMC, 10 PPS.
- Standby request, GPIO0 LOW, 10 seconds: **0 NMEA, 0 GGA, 0 RMC**, and one PPS edge.
- Wake request, GPIO0 HIGH, 20 seconds: 235 NMEA sentences, 234 checksum-valid, 1 checksum-invalid, 20 GGA, 19 RMC, 0 PPS.
- Before the test, GNSS was VALID quality 1 with five satellites. During the LOW interval, output stopped. After HIGH was restored, NMEA/GGA/RMC output resumed.
- No VALID position fix returned during the 20-second wake interval or the remainder of the supplied log; status became NO_FIX (first stale/invalid quality 1, then quality 0 / INVALID_NO_FIX, zero satellites). Therefore **output recovery PASS; valid-fix reacquisition PENDING**.
- Heartbeat continued; firmware reported GPIO21 LOW/OFF. The observation itself issued no PWRKEY or RESET pulse. GPIO0 automatically returned HIGH and remained HIGH.

This is strong behavioral evidence that GPIO0 LOW requests cessation of L76K output and GPIO0 HIGH requests output resumption on the tested assembly. It is **not** proof of a specified low-power state or measured power saving: no supply-current measurement was taken. The single PPS edge during LOW and zero PPS edges during the 20-second wake phase are recorded without inferring exact PPS transition timing.

Next: keep GPIO0 HIGH, continue outdoor observation until a fresh VALID fix returns, and record elapsed recovery time if possible. If power-saving qualification is required, measure receiver/shield supply current at a defined point. Do not pulse PWRKEY/RESET or alter wiring for this follow-up without a separately reviewed test.

GPIO21 / RELAY_CTRL remains required LOW/OFF; OEM starter relay path remains physically disconnected. No `hardware-design/` files changed.


## 19. GNSS wake valid-fix reacquisition — follow-up (2026-12-27)

**PASS — fresh quality-1 position fix reacquired after GPIO0 HIGH wake request. PPS wake recovery remains NOT OBSERVED.** Immutable evidence: `REPORT-2026-12-27-gnss-wake-reacquisition-follow-up.md`.

The operator continued the same COM8 / 115200 session after the 20-second wake observation:
- NMEA output continued at approximately 60 sentences per 5-second status interval.
- At 01:37:17, GGA quality 1 was fresh but RMC was stale/inactive; the parser correctly retained NO_FIX.
- At 01:37:22 and 01:37:27, quality 6 (estimated/dead reckoning) was correctly rejected.
- At 01:37:32.750, a fresh `VALID quality=1` fix returned with 6 satellites at latitude `-7.614101`, longitude `110.374183`; another VALID quality-1 report followed at 01:37:37.750.
- Wake request began at 01:35:08.733; first subsequent VALID fix appeared about 144 seconds later. This is the observed recovery interval in this session, not a guaranteed TTFF.
- PPS counter remained 23 from 01:35:02 through 01:37:37; no post-wake PPS edge was observed, including after valid fixes returned.

Updated Stage 2 classification:
- GPIO0 LOW / NMEA output cessation: PASS.
- GPIO0 HIGH / NMEA output recovery: PASS.
- Valid quality-1 fix reacquisition after wake: PASS (observed after approximately 144 s).
- PPS wake recovery: NOT OBSERVED; investigate separately.
- Verified low-power entry / current reduction: NOT TESTED; no current measurement.

The missing PPS cause is not established. Review the PPS signal path, board routing and edge-detection implementation against vendor documentation before further physical testing. Keep GPIO0 HIGH; do not issue PWRKEY/RESET pulses or alter wiring as part of this follow-up. GPIO21 remains LOW/OFF and OEM starter relay path remains physically disconnected. No `hardware-design/` files changed.


## 20. PPS wake investigation — interrupt capture and GSA fix-dimension telemetry

The previous physical run showed NMEA/GGA/RMC output and a valid quality-1 fix returning after GPIO0 HIGH, but the PPS counter did not advance. Code review found that the original firmware polled GPIO17 with `digitalRead()` in the main loop and counted LOW-to-HIGH transitions. This differed from LilyGO's official T-A7670X-S3 external-GPS example, which configures GPIO17 as INPUT and attaches a RISING interrupt.

The diagnostic firmware has now been updated:
- GPIO17 PPS capture uses `attachInterrupt(digitalPinToInterrupt(17), ..., RISING)`, matching the vendor example. The ISR only increments a volatile 32-bit counter; the main loop snapshots it for reporting.
- NMEA GSA sentences are now parsed. Status output reports GSA count, `GSA_DIM=NO_FIX|2D|3D|UNKNOWN`, and whether GSA data is fresh. This distinguishes a position solution from the reported 2D/3D fix dimension; GSA telemetry does not change the existing GGA+RMC VALID gate.
- Status output now includes `PPS_LEVEL=0|1` as a sampled instantaneous GPIO17 level in addition to the interrupt edge count.
- No PPS configuration/write command is sent to the L76K. No PWRKEY, RESET, GPIO0 standby transition, or wiring change is part of this diagnostic refinement.

Reference basis:
- LilyGO T-A7670X-S3 Standard pin map identifies GPS PPS as GPIO17 and external GPS shield wake as GPIO0.
- LilyGO's official `S3_StandardSeries_External_GPS_Shield` example uses `pinMode(MODEM_GPS_PPS_PIN, INPUT)` and `attachInterrupt(..., RISING)`.
- Quectel L76K hardware design specifies a 100 ms 1PPS time-pulse width and identifies the module's 1PPS pin.
- Quectel L76K protocol specification lists GSA among the default NMEA standard messages.

References:
- https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series/blob/main/docs/en/esp32s3/a7670x-s3-standard/README.MD
- https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series/blob/main/examples/S3_StandardSeries_External_GPS_Shield/S3_StandardSeries_External_GPS_Shield.ino
- https://files.waveshare.com/upload/d/db/Quectel_L76K_Hardware_Design_V1.0.pdf
- https://uelectronics.com/wp-content/uploads/2026/01/Quectel_L76K_GNSS_Protocol_Specification_V1.1.pdf

**Status: CODE IMPLEMENTED; build, upload and physical validation PENDING.** This is a diagnostic improvement, not a claim that PPS hardware recovery is fixed. If the interrupt count remains zero while GSA_DIM=3D and a valid fix is present, next isolate GPIO17 electrical level/routing and compare against the module's 1PPS output. No `hardware-design/` files changed. GPIO21 remains LOW/OFF; OEM starter relay path remains physically disconnected.


## 21. GNSS standby / wake / PPS recovery — final physical observation (2026-12-27)

**PASS — NMEA and PPS output cessation during GPIO0 LOW request, followed by NMEA, valid-fix, and PPS recovery after GPIO0 HIGH.** Immutable evidence: `REPORT-2026-12-27-gnss-standby-wake-pps-final.md`.

The operator's COM8 / 115200 log from `GNSS_STANDBY_OBSERVE` records:
- Baseline GPIO0 HIGH / 10 s: 130 NMEA, 130 checksum-valid, 0 checksum-invalid, 10 GGA, 10 RMC, 10 PPS. GNSS was VALID quality 1, GSA_DIM=3D, 14 satellites.
- Standby request GPIO0 LOW / 10 s: 0 NMEA, 0 GGA, 0 RMC, 0 PPS. The diagnostic heartbeat continued.
- Wake request GPIO0 HIGH / 20 s: 251 NMEA, 251 checksum-valid, 0 checksum-invalid, 19 GGA, 19 RMC, 6 PPS.
- A fresh VALID quality-1 fix with GSA_DIM=3D and 12 satellites returned by 18:06:00.
- PPS had not yet advanced at the first valid-fix sample. It resumed during the wake phase: PPS=35 at 18:06:10, then 40, 45, 50 and 55 at successive five-second status reports. This is consistent with approximately 1 Hz after recovery.
- GPIO0 was automatically restored HIGH and remained HIGH. The observation command issued no PWRKEY or RESET pulse. Firmware heartbeat continued and reported GPIO21 LOW/OFF.

This closes the previously pending **observed PPS wake recovery** item for this firmware and test session. The earlier session in which PPS did not return is retained as historical evidence; this later physical result supersedes its pending status for the tested setup.

**Limits:** the test observes output behavior only. It does not measure L76K/shield supply current or prove entry into a specified low-power electrical state. Physical relay voltage/contact state was not measured. LTE registration/data service and modem AT recovery after stopping GNSS remain pending.

**Next qualification:** if standby power saving is required, measure current at a defined GNSS/shield supply point with GPIO0 HIGH versus GPIO0 LOW, keeping supply voltage and other loads controlled. Do not use total USB input current as receiver-only current without accounting for other loads.

GPIO21 / RELAY_CTRL remains required LOW/OFF; OEM starter relay path remains physically disconnected. No `hardware-design/` files changed.

## 22. LTE SIM and network registration diagnostic (2026-12-27)

A dedicated environment `stage-2-lte-diagnostic` has been added for the Java Mifi IoT SIM installed in the LilyGO T-A7670X-S3 Standard / A7670G-LLSE assembly.

Scope is intentionally read-only. The firmware sends these queries over the modem UART:
- `AT+CPIN?` — SIM readiness.
- `AT+CSQ` — radio signal quality.
- `AT+COPS?` — currently selected operator and access technology.
- `AT+CEREG?` — EPS/LTE registration status.
- `AT+CGREG?` — packet-domain registration status.
- `AT+CGATT?` — packet-service attachment.
- `AT+CGDCONT?` — existing PDP context/APN profile.

The diagnostic does not query ICCID/IMSI/IMEI, write an APN, force an operator, activate a PDP context, send user data, pulse PWRKEY, or reset the modem. GPIO42 is set HIGH and GPIO7 DTR LOW, matching the previously validated awake configuration. GPIO21 remains forced LOW/OFF. GPIO0 and GNSS UART are not changed by this environment.

### Build and upload

From the `firmware/` directory:

```powershell
pio run -e stage-2-lte-diagnostic
pio run -e stage-2-lte-diagnostic -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter time
```

Use the actual COM port if it differs from COM8. Upload through the ESP USB connector, not the modem USB connector.

### Acceptance and interpretation

Do not mark LTE registration PASS from SIM dashboard `ACTIVE` alone. Review the complete serial output:
- `+CPIN: READY` indicates the SIM is ready.
- `+CSQ` reports signal quality; `99,99` means unknown/not detectable.
- `+COPS` identifies the selected operator; confirm whether it is Telkomsel or another permitted roaming partner.
- `+CEREG` status 1 means registered on home network; status 5 means registered while roaming. Other values need investigation.
- `+CGATT: 1` means packet service is attached.
- `+CGDCONT` shows configured PDP context(s), including APN if present; it does not prove a data session is active.

Do not force Telkomsel or assume a generic Telkomsel APN. First capture the read-only results. If SIM is ready but registration is denied/searching, ask Java Mifi support for the allowed roaming operator list and the required IoT APN/profile. If registration and packet attachment pass, proceed to a separately controlled PDP activation and internet reachability test.

Redact ICCID, IMSI, IMEI, phone numbers, and any credentials before sharing logs. The current firmware intentionally avoids querying the first three.

**Status:** firmware source and PlatformIO environment committed; compile/upload and physical SIM/network results are PENDING. No LTE registration or internet-connectivity PASS is claimed yet.


## 23. LTE radio / registration / PDP status follow-up (2026-12-27)

The first physical LTE diagnostic session initially reported `CGATT: 0` and no PDP context. In a later operator log, the modem status changed without an ESP32 reboot being evidenced:
- `AT+CGATT?` returned `+CGATT: 1`.
- `AT+CGDCONT?` returned context ID 1, PDP type `IP`, APN `cmhk.mnc012.mcc454.gprs`, and assigned address `10.128.1.184`.
- The modem diagnostic heartbeat continued and reported relay OFF.

This is evidence of packet-service attachment and an existing PDP context with an assigned IP address. It is **not** proof of end-to-end internet reachability, DNS, TCP/TLS, or application connectivity. The APN string's MCC/MNC-like components do not by themselves identify the serving radio operator. The prior `AT+COPS?` result was only `+COPS: 0`, which reports automatic selection mode without an operator name. Do not infer that the modem is connected to Telkomsel or change the APN based on this output.

### Follow-up firmware query set

The read-only LTE diagnostic has been expanded to collect 11 queries:
1. `AT+CPIN?` — SIM readiness (allow time for asynchronous startup messages; inspect the full response, not only the result label).
2. `AT+CFUN?` — modem functionality level.
3. `AT+CSQ` — signal quality.
4. `AT+COPS?` — selected operator/mode.
5. `AT+CEREG?` — EPS/LTE registration.
6. `AT+CREG?` — circuit-switched registration status.
7. `AT+CNMP?` — preferred network mode.
8. `AT+CMNB?` — preferred LTE category mode.
9. `AT+CGATT?` — packet attachment.
10. `AT+CGPADDR=1` — address assigned to PDP context 1.
11. `AT+CGDCONT?` — configured PDP context/APN.

The response timeout is extended to 5 seconds to better capture delayed SIM readiness output. These are query forms only. The diagnostic does not write network mode, APN, or operator settings; does not activate/deactivate a PDP context; and does not open a socket, ping, or transmit application data. It does not pulse PWRKEY or RESET. GPIO21 remains forced LOW/OFF.

### Build and upload

From PowerShell:

```powershell
cd "D:\DIY PROJECT\A.T.O.M\FLEET-DEVICE"
git pull origin main
cd firmware
pio run -e stage-2-lte-diagnostic
```

Only after a successful build:

```powershell
pio run -e stage-2-lte-diagnostic -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter time
```

Capture the complete log from the beginning of the diagnostic sequence, including CPIN, CFUN, CSQ, COPS, CEREG, CREG, CNMP, CMNB, CGATT, CGPADDR and CGDCONT. Redact all unique SIM/device identifiers and credentials.

**Status: source updated; compile, upload and physical validation PENDING.** No internet connectivity PASS is claimed. If attachment and PDP address remain present, the next separately reviewed test may assess actual data reachability. Do not perform PDP activation or socket commands until the read-only results are reviewed and the exact A7670G firmware command support is confirmed.


## 24. LTE DNS and outbound TCP connectivity diagnostic

New environment `stage-2-lte-connectivity`: AT preflight (10 attempts, no PWRKEY fallback); query `AT+NETOPEN?`; if closed, issue `AT+NETOPEN` once; resolve `mqtt.endyarfian.web.id` using `AT+CDNSGIP`; open TCP to resolved IP port 8883 with `AT+CIPOPEN`; close socket 0 with `AT+CIPCLOSE`. Network service remains open; no `AT+NETCLOSE`.

No APN/operator changes, PWRKEY/RESET, GPIO0/GNSS changes, TLS handshake, MQTT credentials or payload. `NETOPEN` activates PDP socket service and may consume a small amount of data. TCP success proves TCP reachability only, not TLS/MQTT/backend. GPIO21 remains LOW/OFF; OEM starter relay path stays physically disconnected.

Build/upload:
```powershell
cd "D:\DIY PROJECT\A.T.O.M\FLEET-DEVICE"
git pull origin main
cd firmware
pio run -e stage-2-lte-connectivity
pio run -e stage-2-lte-connectivity -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter time
```

**Status: source/environment implemented; build, upload and physical execution PENDING.** Capture the complete log. If AT preflight fails, stop; this environment will not toggle modem power.


## 22. Read-only Telkomsel operator availability scan

The dedicated PlatformIO environment `stage-2-operator-scan` performs an AT preflight and then sends only `AT+COPS=?`. Its purpose is to determine whether PLMN `51010` (Telkomsel) is visible at the device's current location.

Safety and scope:
- GPIO21 / `RELAY_CTRL` remains LOW/OFF.
- GPIO42 is HIGH and modem DTR GPIO7 is LOW.
- Modem UART is Serial1, ESP32 RX GPIO5 / TX GPIO4, 115200 baud.
- No PWRKEY or RESET pin is configured, driven, or pulsed by this diagnostic.
- No `AT+COPS=` operator-selection command is sent; no manual lock, deregistration, APN/PDP modification, PDP activation, DNS, socket, or user payload.
- AT preflight stops after 10 unsuccessful probes; it has no automatic PWRKEY recovery.
- `AT+COPS=?` is a read-only test command. SIMCom A76XX documentation lists a maximum response time of 60 seconds; firmware allows 75 seconds and captures up to 8191 response characters.
- A network scan can temporarily affect service. Run it when a short interruption of the current XL roaming connection is acceptable.
- In the returned operator tuple, status 0=unknown, 1=available, 2=current, 3=forbidden. Check the raw tuple for PLMN `51010`; presence alone does not mean Java Mifi authorizes that roaming partner.
- A scan result is location/time dependent. Not seeing Telkomsel once does not prove it is permanently unavailable.

Build and upload from PowerShell:
```powershell
cd "D:\\DIY PROJECT\\A.T.O.M\\FLEET-DEVICE"
git pull origin main
cd firmware
pio run -e stage-2-operator-scan
pio run -e stage-2-operator-scan -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter time
```

Expected console markers:
- `[LTE-OPSCAN][AT] PASS`
- `[LTE-OPSCAN][RAW-BEGIN]` / `[LTE-OPSCAN][RAW-END]`
- `[LTE-OPSCAN][TELKOMSEL] PLMN 51010 FOUND` or `NOT FOUND`

Do not manually send `AT+COPS=1,2,"51010"` yet. First share the complete scan result (redact IMEI/IMSI/ICCID and phone numbers). We will inspect the status tuple and then decide whether a controlled Telkomsel selection test is justified.


## 25. Controlled Telkomsel manual-selection test

Environment: `stage-2-telkomsel-select`. This is a one-shot diagnostic per firmware boot.

- AT preflight: up to 10 probes; no PWRKEY/RESET fallback.
- Requests manual numeric operator selection with `AT+COPS=1,2,"51010"`. No access-technology restriction is supplied.
- Waits up to 180 seconds for the modem command to finish, then checks `AT+COPS?` and `AT+CEREG?` every 10 seconds for up to 120 seconds.
- PASS requires serving PLMN 51010 and EPS registration status 1 (home) or 5 (roaming).
- If the modem rejects/times out the selection, or Telkomsel is not selected and EPS-registered within 120 seconds, firmware requests automatic selection using `AT+COPS=0`, then records `COPS?` and `CEREG?` for recovery review.
- A successful `AT+COPS=0` response confirms the automatic-selection command was accepted, not that service has fully re-registered. Review the final status queries.
- No APN/PDP changes, packet activation, DNS, sockets, data payload, PWRKEY/RESET, or GNSS GPIO changes. GPIO21 / RELAY_CTRL remains LOW/OFF.

**Warning:** manual selection may interrupt the current XL/CMLink connection. The Java Mifi SIM must permit Telkomsel roaming; network visibility in `AT+COPS=?` is not proof of SIM authorization. A PASS here proves operator selection and EPS registration only, not packet attachment, internet, TLS, or MQTT.

Build/upload:
```powershell
cd "D:\DIY PROJECT\A.T.O.M\FLEET-DEVICE"
git pull origin main
cd firmware
pio run -e stage-2-telkomsel-select
pio run -e stage-2-telkomsel-select -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter time
```

Capture the complete log from the start. Redact IMEI/IMSI/ICCID, phone numbers, and credentials.


## 26. Telkomsel packet-attachment and PDP status (read-only)

Environment: `stage-2-telkomsel-data-status`.

This diagnostic is intended to run after the controlled Telkomsel selection test. It performs an AT preflight (10 attempts maximum, then stops) and sends only:

- `AT+CPIN?`
- `AT+CFUN?`
- `AT+CSQ`
- `AT+COPS?`
- `AT+CEREG?`
- `AT+CGATT?`
- `AT+CGACT?`
- `AT+CGPADDR=1`
- `AT+CGDCONT?`

It does not configure or pulse PWRKEY, does not use RESET, does not change operator/APN/PDP settings, does not activate PDP, and does not open DNS/socket/ping/data sessions. GPIO21 remains LOW/OFF; GNSS GPIOs are untouched. This is a status snapshot only, not an internet-connectivity test.

Build/upload:
```powershell
cd "D:\DIY PROJECT\A.T.O.M\FLEET-DEVICE"
git pull origin main
cd firmware
pio run -e stage-2-telkomsel-data-status
pio run -e stage-2-telkomsel-data-status -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter time
```


## 27. Public API endpoint DNS and TCP reachability diagnostic (2026-12-27)

The `stage-2-lte-connectivity` environment now targets the backend API host `api.beejourney.net` on TCP port 443, not the legacy MQTT hostname. This is intentionally a **DNS + TCP-only** test:
- `AT+NETOPEN?` checks socket-service state; if closed, the diagnostic attempts `AT+NETOPEN` once.
- `AT+CDNSGIP="api.beejourney.net"` resolves the API hostname.
- `AT+CIPOPEN` attempts TCP to the resolved IPv4 address on port 443.
- `AT+CIPCLOSE=0` closes the test socket. The modem socket service is not explicitly shut down.
- On failure, the diagnostic prints the raw modem response so the actual error can be reviewed.

No TLS handshake, HTTP request, API authentication, MQTT connection, credentials, or application payload is sent. A TCP PASS proves only that a TCP connection to the API host's port 443 can be established; it does not prove TLS certificate validation or API functionality. The API hostname is not assumed to be the MQTT broker hostname.

Safety: no PWRKEY/RESET, no APN/operator/PDP configuration changes, no GNSS GPIO changes; GPIO21 remains LOW/OFF and the OEM starter relay path remains physically disconnected. `AT+NETOPEN` may activate the modem's socket service and consume a small amount of data; the test does not send `AT+NETCLOSE`.

Build/upload:
```powershell
cd "D:\DIY PROJECT\A.T.O.M\FLEET-DEVICE"
git pull origin main
cd firmware
pio run -e stage-2-lte-connectivity
```

Only if the build succeeds:
```powershell
pio run -e stage-2-lte-connectivity -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter time
```

**Status:** source updated; build/upload/physical execution PENDING. Preserve the complete log, especially the raw response if `AT+NETOPEN` fails. Do not run a modem power cycle or PWRKEY/RESET recovery as part of this diagnostic.


## 28. A7670 SSL/TLS capability and certificate-store probe (read-only)

Environment: `stage-2-tls-capability`.

This diagnostic performs an AT preflight (maximum 10 attempts; no PWRKEY/RESET fallback), then sends only these read/test queries:
- `AT+CSSLCFG=?` — supported SSL context configuration parameters.
- `AT+CCERTLIST` — list certificate files already stored in the modem.
- `AT+CCHSET=?` — supported SSL socket reporting modes.
- `AT+CCHMODE?` — current SSL socket data mode.

No SSL context is modified; no certificate is uploaded/deleted; no PDP activation, TLS handshake, HTTP request, MQTT connection, credentials, or payload is sent. GPIO21 remains LOW/OFF. GPIO42 is HIGH and DTR GPIO7 is LOW. This stage only checks whether the installed A7670 firmware exposes the documented SSL command family and whether a CA certificate is already stored.

Build/upload:
```powershell
cd "D:\DIY PROJECT\A.T.O.M\FLEET-DEVICE"
git pull origin main
cd firmware
pio run -e stage-2-tls-capability
```

Only after a successful build:
```powershell
pio run -e stage-2-tls-capability -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter time
```

Capture complete responses, especially `AT+CSSLCFG=?` and `AT+CCERTLIST`. Do not manually send `AT+CCERTDOWN`, `AT+CSSLCFG=...`, `AT+CCHSTART`, or `AT+CCHOPEN` yet. The next TLS test requires selecting and provisioning the correct public CA certificate and configuring peer verification; a TLS connection with verification disabled is not an acceptable production acceptance test.

**Status:** source and environment committed; build/upload/physical validation PENDING.

## 29. Controlled A7670X modem recovery (2026-12-27)

Dedicated PlatformIO environment: `stage-2-modem-recovery`.

This is a bounded recovery procedure for a modem that previously responded to AT but currently has no NETLIGHT and no UART response.

Sequence:
1. Configure modem UART at 115200 (ESP32 RX GPIO5 / TX GPIO4), GPIO42 HIGH (power-save disabled), GPIO7 DTR LOW (keep awake), and GPIO0 HIGH (restore external GNSS shield wake request).
2. Set GPIO46 PWRKEY idle LOW and wait 1.5 seconds.
3. Send up to 10 initial `AT` probes, each with a 1.5-second response timeout and 300 ms gap.
4. If any probe returns a valid `OK`, stop without pulsing PWRKEY.
5. Only if all 10 initial probes fail, issue exactly one LilyGO vendor-sequence PWRKEY pulse: LOW for 100 ms, HIGH for 100 ms, then LOW.
6. Wait 3 seconds for modem startup, then send up to 10 more `AT` probes with the same timeout/gap.
7. Stop on the first valid `OK`, or fail permanently after the post-pulse probe limit. No second pulse or RESET is issued.

**PWRKEY caution:** PWRKEY is a toggle control. If the modem is powered on but its UART is unresponsive, the single pulse could turn it off. This procedure was explicitly authorized for this recovery attempt. Do not manually press PWRKEY or run another power-cycle diagnostic during the same session.

No ATI/IMEI query, SIM query, operator selection, APN/PDP modification or activation, DNS/socket, TLS, MQTT, credentials, or payload is sent. GPIO21 / RELAY_CTRL remains LOW/OFF. GNSS UART is untouched; GPIO0 is restored HIGH. No `hardware-design/` files are changed.

Build and upload from PowerShell:
```powershell
cd "D:\\DIY PROJECT\\A.T.O.M\\FLEET-DEVICE"
git pull origin main
cd firmware
pio run -e stage-2-modem-recovery
```

Only after a successful build:
```powershell
pio run -e stage-2-modem-recovery -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter time
```

Acceptance:
- `[MODEM-RECOVERY][RESULT] Initial AT PASS`: modem was already responsive; PWRKEY was not pulsed.
- `[MODEM-RECOVERY][RESULT] Post-PWRKEY AT PASS`: modem responded after the one recovery pulse.
- `[MODEM-RECOVERY][FATAL]`: no response after one pulse and bounded retries; stop and inspect hardware power path. Do not repeat PWRKEY attempts.

This test proves AT responsiveness only, not SIM readiness, Telkomsel registration, packet data, TLS, or MQTT. Capture the complete serial log. Redact SIM/device identifiers and credentials.

## 30. Final scope decision — Stage 2 GNSS + LTE only (2026-12-27)

**Authoritative scope decision:** Stage 2 is limited to GNSS functional validation and LTE network/data-connectivity validation. MQTT, MQTTS, SSL/TLS configuration, certificate provisioning/validation, TLS handshake, broker authentication, publish, and subscribe are explicitly deferred to Stage 3. This section supersedes older Stage 2 notes below that describe TLS capability work as a Stage 2 activity; those records remain historical evidence only.

### Stage 2 acceptance boundary

| Area | Required evidence | Current evidence / interpretation |
|---|---|---|
| External GNSS | L76K NMEA reception, valid outdoor position fix, loss/reacquisition, PPS behavior | Operator logs previously confirmed indoor NMEA, outdoor quality-1 fix, loss/reacquisition, and PPS wake recovery. GNSS functional validation PASS for the tested assembly. |
| LTE registration | SIM ready, modem functional, operator/roaming registration | Read-only modem logs showed CFUN:1, CEREG:0,5 (registered while roaming), and XL PLMN 51011. |
| Packet service | Packet attachment and active PDP context/address | Logs showed CGATT:1, CGACT:1,1, and PDP address 10.177.158.110. |
| Internet path | DNS resolution and outbound TCP reachability to the public API endpoint | api.beejourney.net resolved to 188.166.240.184; TCP connection to port 443 opened and closed successfully. |

The DNS/TCP result proves only name resolution and TCP reachability to the API host on port 443. It does not prove HTTPS/TLS, HTTP/API authentication, MQTT, or MQTTS. api.beejourney.net is not to be assumed to be the MQTT broker.

### Stage 2 excluded activities

The following are not Stage 2 acceptance criteria and must not block Stage 2 closure:
- SSL context configuration or SSL/TLS parameter writes;
- CA certificate upload, certificate-store management, or certificate validation;
- TLS handshake, HTTPS requests, or API authentication;
- MQTT/MQTTS broker connection, username/password authentication, publish, or subscribe.

The successful isolated AT+CSSLCFG=? capability probe is retained as a modem capability observation only. It is not evidence of TLS operation and is not a Stage 2 pass criterion. The older stage-2-tls-capability and stage-2-ssl-cfg-probe artifacts are retained for traceability; do not run them as part of Stage 2 closure.

### Stage 3 handoff

Stage 3 will own end-to-end MQTT/MQTTS integration, including:
1. Confirm the exact broker hostname/IP and port with the backend owner; do not infer it from the public API hostname.
2. Obtain the public root CA certificate (ca.crt) and verify the broker certificate chain and DNS/IP SAN match the chosen connection endpoint.
3. Confirm device identity and provisioned broker credentials through the backend's secure channel. Never commit passwords, private keys, or production secrets to this repository.
4. Configure the A7670G-LLSE SSL context for TLS 1.2 and server authentication with CA validation; enable SNI when connecting by DNS hostname and keep certificate time validation enabled after modem clock synchronization.
5. Validate TLS handshake and certificate verification before enabling MQTT authentication or application payloads.
6. Validate broker connect, controlled publish, subscribe/receive, reconnect behavior, and telemetry delivery with non-sensitive test payloads.

Do not weaken peer verification (for example, authmode=0, ignore-CN, or ignore-local-time) to obtain a passing connection. Do not write SSL settings or upload certificates until the broker endpoint, CA file, and certificate identity have been reviewed.

### Safety constraints carried forward

- GPIO21 / RELAY_CTRL remains LOW/OFF throughout diagnostics; OEM starter relay path remains physically disconnected.
- No PWRKEY or RESET action without a separately reviewed plan and explicit operator authorization. The prior one-time recovery pulse is historical and does not authorize another pulse.
- Preserve GNSS shield wake GPIO0 HIGH after GNSS tests; do not power down/reset while it is LOW.
- Keep Stage 2 GNSS/LTE evidence immutable. Record later corrections as dated addenda rather than rewriting prior operator logs.

**Stage 2 disposition:** scope is frozen to GNSS + LTE connectivity. Existing operator evidence supports GNSS functional PASS and LTE data-path PASS through DNS + TCP to the API endpoint. MQTT/TLS readiness is intentionally not assessed until Stage 3.
