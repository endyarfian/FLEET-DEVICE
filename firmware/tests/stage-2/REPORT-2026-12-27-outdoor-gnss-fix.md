# Stage 2 — external L76K outdoor GNSS fix acceptance

**Date:** 2026-12-27  
**Result:** PASS — outdoor position fix acquired and maintained in the supplied serial sample.

## Hardware and firmware context

- Target: LilyGO T-A7670X-S3 Standard, H799 / A7670G-LLSE.
- Receiver path: external Quectel L76K.
- Firmware environment: `stage-2-gnss`.
- GNSS UART: 9600 baud, ESP32 RX GPIO45 / TX GPIO48.
- PPS input: GPIO17.
- Relay command: FORCED LOW / OFF.
- Evidence source: operator-supplied ESP-USB serial log. No independent instrument trace or raw NMEA sentence dump was supplied.

## Observed result

The supplied excerpt begins with a no-fix status and then transitions to valid fix:

| Observation | Result |
|---|---:|
| First visible NO_FIX status | 2,234 sentences; 219 GGA; 219 RMC; PPS 0 |
| First visible VALID status | 2,296 sentences; 224 GGA; 224 RMC; PPS 1 |
| Last visible status | 2,750 sentences; 259 GGA; 259 RMC; PPS 36 |
| GGA quality | 1 (valid GPS fix) |
| Satellites | 8–9 |
| Latitude range | -7.614391 to -7.614318 |
| Longitude range | 110.373993 to 110.374081 |
| Checksum errors | 1 cumulative |
| Last cumulative checksum-valid count | 2,749 |

At the first valid report, the receiver provided latitude -7.614384, longitude 110.374043, UTC 17:41:03, date 2026-12-26. The final report provided latitude -7.614318, longitude 110.373993, UTC 17:41:38, date 2026-12-26.

PPS rose from 1 to 36 across the excerpt, consistent with recurring one-pulse-per-second events. The displayed counter is cumulative since diagnostic start; this excerpt alone does not establish the precise time-to-first-fix.

## Acceptance matrix

| Test | Result | Evidence / boundary |
|---|---|---|
| NMEA reception | PASS | Counters continue increasing; GGA and RMC parsed |
| Outdoor satellite acquisition | PASS | GGA quality 1; 8–9 satellites |
| Valid position fields | PASS | Coordinates present and geographically plausible; small variation across samples |
| Active RMC / fresh GGA fix | PASS | Firmware reports VALID with UTC/date |
| PPS detection | PASS | Counter increases from 1 to 36 |
| Continuous fix in supplied excerpt | PASS | Repeated VALID reports across the visible sample |
| Checksum handling | PASS with one rejected sentence | One cumulative checksum error; subsequent valid data continues |
| Loss-of-fix and reacquisition cycle | NOT TESTED | Initial NO_FIX precedes acquisition, but no deliberate signal interruption/reacquisition test |
| Modem AT after GNSS stop | NOT TESTED | No post-GNSS modem AT test supplied |
| GPIO21 physical relay voltage/contact state | NOT MEASURED | Firmware reports forced LOW/OFF; no physical measurement in this log |

## Conclusion

The supplied outdoor log establishes that the external L76K path can acquire a valid GPS fix, report 8–9 satellites, provide changing but stable coordinates, and generate detectable PPS events. This closes the outdoor acquisition/position-fix test for this session.

This report does not claim completion of the entire Stage 2 qualification. Deliberate loss-of-fix/reacquisition, GNSS stop followed by modem AT verification, and physical relay-output measurement remain outstanding. Do not infer physical relay contact state solely from the firmware banner.

## Safety and scope

- GPIO21 / RELAY_CTRL must remain LOW/OFF.
- OEM starter relay path must remain physically disconnected during diagnostics.
- No MQTT, TLS, backend, geofence, or access-control behavior was tested.
- No `hardware-design/` files were changed.
