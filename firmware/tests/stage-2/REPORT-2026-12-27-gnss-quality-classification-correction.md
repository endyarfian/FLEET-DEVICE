# Stage 2 — GNSS GGA quality classification correction

**Date:** 2026-12-27  
**Result:** Firmware source correction committed; build and hardware retest PENDING.

## Finding

Review of `firmware/src/app/gnss_diagnostic.cpp` found that the prior parser accepted every GGA quality value from 1 through 8 as a position fix. This incorrectly allowed quality 6 (estimated/dead reckoning), quality 7 (manual), and quality 8 (simulation) to satisfy the live GNSS fix gate.

## Correction

The parser now preserves the reported GGA quality code and applies this acceptance policy:

| GGA quality | Meaning | Accepted as position fix |
|---:|---|---|
| 0 | Invalid / no fix | No |
| 1 | GPS fix | Yes |
| 2 | Differential GPS | Yes |
| 3 | PPS fix | Yes |
| 4 | RTK fixed | Yes |
| 5 | RTK float | Yes |
| 6 | Estimated / dead reckoning | No |
| 7 | Manual input | No |
| 8 | Simulation | No |
| Other / out of range | Unknown | No |

When no valid position fix is available, the status line now prints the quality code and descriptive label, for example `NO_FIX quality=6(ESTIMATED_DEAD_RECKONING)`. A valid fix still requires fresh accepted GGA position data and a fresh active RMC sentence.

## Source change

- File: `firmware/src/app/gnss_diagnostic.cpp`
- Commit: `2986f7b20c1b64609c14551a0bdf518ecd7a9ce7`
- No pin mapping, UART configuration, GNSS wake behavior, relay behavior, or `hardware-design/` file changed.

## Validation status

- Source review: PASS — the acceptance predicate is now restricted to quality 1–5.
- PlatformIO build: NOT RUN by repository integration; operator build required.
- Upload and physical quality-6 rejection test: PENDING.
- Existing outdoor quality-1 acquisition evidence remains valid for the prior firmware build; it is not a test of this correction.

## Next operator validation

1. Pull the latest `main`.
2. Build `stage-2-gnss`.
3. Upload and inspect startup/heartbeat and outdoor quality-1 fix.
4. Confirm any quality-6 sample is reported as `NO_FIX quality=6(ESTIMATED_DEAD_RECKONING)`, never `VALID`.
5. Then proceed to a separately controlled GNSS-stop / modem-AT verification.

## Safety

GPIO21 / `RELAY_CTRL` must remain LOW/OFF, and the OEM starter relay path must remain physically disconnected. Stop on abnormal heating/current, brownout, reset loops, UART contention, or unexpected output state.
