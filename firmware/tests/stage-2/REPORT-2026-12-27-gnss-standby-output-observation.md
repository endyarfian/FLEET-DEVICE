# GNSS standby output observation — physical result

**Date:** 2026-12-27  
**Target:** LilyGO T-A7670X-S3 Standard / external Quectel L76K  
**Firmware command:** `GNSS_STANDBY_OBSERVE`  
**Serial:** ESP USB, COM8, 115200 baud  
**Result:** PASS — NMEA output cessation during GPIO0 LOW request and NMEA output resumption after GPIO0 HIGH request observed.

## Safety state
- Diagnostic explicitly reported GPIO21 LOW/OFF throughout.
- No PWRKEY or RESET pulse was issued by this observation.
- GPIO0 was automatically restored HIGH at the end of the 10-second LOW phase and remained HIGH.
- Heartbeat continued; no reset or relay activation is visible in the supplied excerpt.
- OEM starter relay path must remain physically disconnected.

## Phase measurements

| Phase | GPIO0 | Duration | NMEA | Checksum OK | Checksum bad | GGA | RMC | PPS |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Baseline | HIGH | 10,000 ms | 120 | 120 | 0 | 10 | 10 | 10 |
| Standby request | LOW | 10,000 ms | 0 | 0 | 0 | 0 | 0 | 1 |
| Wake request | HIGH | 20,000 ms | 235 | 234 | 1 | 20 | 19 | 0 |

## Observations
1. Before the command, the receiver reported VALID, GGA quality 1, five satellites.
2. During baseline GPIO0 HIGH, NMEA/GGA/RMC and PPS counters advanced normally.
3. During GPIO0 LOW, no NMEA sentence, GGA, or RMC was received for the full reported 10-second interval. PPS increased by one edge during the interval.
4. After GPIO0 returned HIGH, NMEA traffic resumed: 235 sentences in 20 seconds, including 234 checksum-valid and one checksum-invalid sentence. GGA increased by 20 and RMC by 19.
5. The GNSS parser did not report a valid position fix during the 20-second wake interval or in the subsequent supplied log. Status changed to NO_FIX, first with stale/invalid quality-1 data and then quality 0 / INVALID_NO_FIX, zero satellites. NMEA output recovery is therefore demonstrated, but reacquisition of a valid satellite fix is not.
6. Heartbeat continued and reported relay OFF. No MCU restart is evident in the supplied excerpt.

## Conclusion and limits
- **GPIO0 standby-request behavioral result: PASS.** On this tested assembly, asserting GPIO0 LOW coincided with complete cessation of NMEA/GGA/RMC output for the observed 10 seconds.
- **GPIO0 wake-request behavioral result: PASS.** Returning GPIO0 HIGH was followed by resumed NMEA/GGA/RMC output.
- **Valid-fix reacquisition after wake: NOT YET PASS / PENDING.** Output resumed, but no VALID fix was observed in the supplied post-wake interval.
- **Verified low-power state and current reduction: NOT TESTED.** No supply-current measurement was taken. Output cessation alone does not prove a specific receiver power state or quantify power saving.
- PPS had one additional edge during the LOW phase and none during the 20-second HIGH wake phase. Do not claim PPS stopped exactly at the GPIO0 transition or use PPS as the sole standby indicator.
- The test does not establish GNSS backup retention, TTFF after wake, LTE registration, modem data connectivity, or modem restart/recovery.

## Follow-up
1. Keep GPIO0 HIGH and allow the receiver more time outdoors; capture the first subsequent VALID fix and elapsed time from wake if possible.
2. If a valid fix does not return, perform a separately controlled outdoor reacquisition observation without changing wiring or issuing PWRKEY/RESET pulses.
3. If power-saving qualification is required, measure L76K/shield supply current in baseline and standby using a suitable instrument and a defined measurement point.

No `hardware-design/` files were changed. GPIO21 remains LOW/OFF; OEM starter relay path remains physically disconnected.
