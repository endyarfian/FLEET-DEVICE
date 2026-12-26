# Stage 2 — GNSS standby request and modem AT interaction

**Date:** 2026-12-27  
**Target:** LilyGO T-A7670X-S3 Standard / ESP32-S3 + A7670G-LLSE + external L76K  
**Serial:** ESP USB, COM8, 115200 baud  
**Firmware environment:** `stage-2-gnss`  
**Relay safety:** GPIO21 / RELAY_CTRL reported LOW/OFF; OEM starter relay path must remain physically disconnected.

## Objective

Determine whether the external L76K shield wake request (GPIO0 LOW) interferes with modem UART AT communication, while avoiding modem PWRKEY and RESET operations during the standby test.

## Evidence and sequence

### 1. Live GNSS baseline without a PWRKEY pulse

The operator ran `MODEM_AT_LIVE_TEST` with GPIO0 HIGH. AT returned no response within the diagnostic timeout; ATI was skipped. GNSS continued producing valid quality-1 fixes with 5–6 satellites, PPS increments and increasing NMEA/GGA/RMC counters.

Result: **AT FAIL in this modem state; GNSS remained operational.**

### 2. One-shot vendor PWRKEY wake while GNSS remained live

The operator ran `MODEM_AT_WAKE_TEST`. Firmware sent exactly one LilyGO vendor PWRKEY sequence (LOW 100 ms → HIGH 100 ms → LOW), waited 3 seconds, then issued bounded AT probes. Attempts 1 and 2 had no response; a `+CPIN: READY` unsolicited response appeared during attempt 3; AT returned `OK` on attempt 4. ATI returned:

- Manufacturer: SIMCOM INCORPORATED
- Model: A7670G-LLSE
- Revision: V1.11.2

The unique IMEI is intentionally omitted from this report. GPIO0 remained HIGH; no RESET pulse was sent. GNSS returned to VALID quality 1 with 5 satellites, then 5–6 satellites in subsequent reports.

Result: **AT PASS and ATI PASS after one vendor PWRKEY sequence.** The sequence supports modem startup/readiness as the explanation for the earlier no-response condition; it does not establish the exact internal cause.

### 3. AT test while GPIO0 requested L76K standby

After modem AT/ATI had passed, the operator ran `GNSS_AT_TEST`. Firmware drove GPIO0 LOW, waited 1.2 seconds, opened modem UART Serial1 at 115200 baud, and sent AT then ATI. Both returned OK. Firmware then restored GPIO0 HIGH. No PWRKEY or RESET pulse was sent.

The supplied log confirms:
- AT: PASS while GPIO0 LOW.
- ATI: PASS while GPIO0 LOW; identity remained A7670G-LLSE, V1.11.2.
- GPIO0 restored HIGH after the test.
- Following report showed GNSS VALID, quality 1, 7 satellites; NMEA counters continued (1,432 sentences, 1,429 checksum-valid, 3 checksum-invalid; GGA 119, RMC 119) and PPS 91.
- Heartbeat continued and reported relay OFF.

Result: **Modem AT/ATI communication PASS while the L76K standby request was asserted.**

## Acceptance interpretation

This test demonstrates that asserting GPIO0 LOW for the documented L76K standby request does not prevent modem AT/ATI communication on the tested assembly and firmware state.

It does **not** independently prove:
- the L76K entered a verified low-power electrical state;
- GNSS receiver current decreased;
- NMEA output ceased specifically because standby was entered (the firmware's synchronous diagnostic pauses normal GNSS parsing during the AT transaction);
- a production GNSS stop/power-down sequence or modem/GNSS concurrent long-duration operation is qualified.

The strongest supported diagnosis is that the initial live-GNSS AT failures occurred before the modem had completed its PWRKEY startup/readiness sequence. The unsolicited `+CPIN: READY` before AT success is consistent with modem initialization progressing, but does not alone establish SIM/network registration.

## Result matrix

| Item | Result |
|---|---|
| Live GNSS, AT without PWRKEY | FAIL (no response) |
| One vendor PWRKEY sequence, live GNSS | PASS (AT and ATI) |
| GPIO0 LOW standby request, modem AT | PASS |
| GPIO0 LOW standby request, modem ATI | PASS |
| GPIO0 restored HIGH | PASS (reported by firmware) |
| GNSS valid after wake request restored | PASS (quality 1, 7 satellites) |
| Verified standby current reduction | NOT TESTED |
| Verified NMEA cessation during standby | NOT TESTED |
| LTE registration / data connectivity | NOT TESTED |
| Controlled modem restart/recovery | NOT TESTED |
| Physical relay voltage/contact measurement | NOT INCLUDED in this log |

## Safety and next step

GPIO21 remains required LOW/OFF. Keep the OEM starter relay path physically disconnected. Do not repeat the one-shot PWRKEY command in the same boot. No hardware-design files were changed.

**Recommended next diagnostic:** do not add further modem power cycling. First add/execute a non-invasive, timestamped GNSS standby observation that can distinguish GPIO0 command assertion from actual receiver output cessation and wake recovery, while keeping the modem AT interface available. Any current measurement or receiver shutdown qualification must be a separate explicitly reviewed test.

