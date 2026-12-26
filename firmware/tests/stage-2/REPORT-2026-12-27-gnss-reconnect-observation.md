# Stage 2 — GNSS reconnect and post-restart recovery observation

**Date:** 2026-12-27  
**Result:** Recovery observed; controlled loss-of-fix/reacquisition test remains NOT TESTED.

## Evidence

Operator supplied serial log showed:

1. Before serial disconnect, repeated GPS fixes at GGA quality 1 with 8 satellites. PPS counter advanced from 191 to 201.
2. Serial monitor reported `ClearCommError failed (PermissionError(13...))`, then reconnected to COM8.
3. After reconnect, diagnostic counters restarted at 52 sentences and the firmware startup banner appeared again. This suggests an MCU/diagnostic restart, but the serial error alone does not establish its cause.
4. Receiver initially reported NO_FIX, then reported:
   - one GGA quality 6 sample with 5 satellites;
   - subsequent GGA quality 1 samples with 5, 6, and 7 satellites;
   - PPS counter advanced to 18;
   - last supplied coordinate: latitude `-7.614169`, longitude `110.374291`.

## Interpretation

- GPS fix before the COM disconnect: PASS.
- GPS fix after the apparent restart: PASS (quality 1, 5–7 satellites, repeated reports).
- GNSS recovery after diagnostic/MCU restart: OBSERVED.
- Deliberate loss-of-fix/reacquisition: NOT TESTED. The event coincided with a serial disconnect and apparent diagnostic restart, not a controlled antenna/signal interruption.
- Cause of COM disconnect or apparent restart: UNKNOWN; do not attribute it to GNSS without further evidence.
- GGA quality 6 is an estimated/dead-reckoning solution per NMEA quality coding, not a standard standalone GPS fix. It must not be accepted as equivalent to quality 1. The following quality 1 samples are the valid GPS-fix evidence.
- Checksum error count remained one; valid data continued afterwards.
- Relay banner reports forced LOW/OFF; physical output voltage/contact state was not measured.
- Inputs IGNITION and BYPASS_STARTER_FEED remained ACTIVE in the startup diagnostics. Keep OEM starter relay path physically disconnected.

## Follow-up firmware correction

Review the GNSS fix acceptance logic so GGA quality 1 is accepted as a standard GPS fix, while quality 6 is separately identified as estimated/dead reckoning and does not satisfy GPS-fix acceptance. Preserve other supported quality codes explicitly rather than silently treating every nonzero quality as a normal GPS fix.

## Scope

No hardware-design files changed. No LTE registration, MQTT, TLS, backend, geofence, or access-control tests were performed.
