# Stage 2 — GNSS GGA quality classification physical validation

**Date:** 2026-12-27  
**Result:** PASS — corrected parser behavior observed on the device.

## Evidence

Operator supplied serial monitor output from COM8 at 115200 baud after deploying the corrected `stage-2-gnss` firmware.

| Sample | GGA quality | Firmware result | Satellites |
|---|---:|---|---:|
| Initial | 0 | `NO_FIX quality=0(INVALID_NO_FIX)` | 0 |
| Intermediate | 6 | `NO_FIX quality=6(ESTIMATED_DEAD_RECKONING)` | 5 |
| Subsequent | 1 | `VALID quality=1` | 5–7 |

Additional observations:
- Valid coordinates remained around latitude `-7.614427..-7.614458` and longitude `110.374028..110.374042` in the supplied excerpt.
- PPS counter advanced from 0 to 17.
- NMEA counters increased from 105 to 464 sentences; GGA from 9 to 39; RMC from 8 to 38.
- One cumulative checksum error was reported; checksum-valid sentences continued increasing.
- Heartbeat continued during the excerpt.
- Firmware startup report showed relay command forced LOW/OFF. This is a firmware status only, not a physical voltage/contact measurement.
- Startup banner and input report repeated during startup. Source review confirms this is the designed five-report startup sequence at 2-second intervals, not evidence by itself of repeated MCU resets.

## Acceptance matrix

| Test | Result | Basis |
|---|---|---|
| Quality 0 rejected | PASS | Explicit NO_FIX quality 0 |
| Quality 6 rejected | PASS | Explicit NO_FIX quality 6 / estimated dead reckoning |
| Quality 1 accepted | PASS | Repeated VALID quality 1 reports |
| Fresh GGA + active RMC gate | PASS | VALID status emitted after both streams became fresh |
| NMEA stream continuity | PASS | Sentence/GGA/RMC counters increased |
| PPS detection | PASS | Counter increased to 17 |
| Heartbeat continuity | PASS | Heartbeat messages continued |
| Quality 2–5 behavior | NOT TESTED | No such samples in supplied log |
| Quality 7–8 rejection | NOT TESTED | No such samples in supplied log |
| GNSS stop then modem AT | NOT TESTED | Separate test remains |
| Physical GPIO21 voltage/contact state | NOT MEASURED | Firmware banner is not an electrical measurement |

## Conclusion

The corrected firmware was deployed and its critical quality-6 rejection behavior was physically observed. Quality 6 remained NO_FIX, while quality 1 produced VALID after fresh GGA/RMC data. This closes the targeted parser-correction validation for quality 0, 6 and 1. It does not qualify unobserved quality codes 2–5 or 7–8, nor modem operation after GNSS stop.

## Safety and scope

GPIO21 / `RELAY_CTRL` must remain LOW/OFF. Keep the OEM starter relay path physically disconnected. No hardware-design files were changed.
