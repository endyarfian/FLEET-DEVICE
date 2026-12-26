# GNSS wake valid-fix reacquisition — follow-up result

**Date:** 2026-12-27  
**Target:** LilyGO T-A7670X-S3 Standard / external Quectel L76K  
**Firmware:** `stage-2-gnss`, command `GNSS_STANDBY_OBSERVE`  
**Serial:** ESP USB, COM8, 115200 baud  
**Result:** PASS — a fresh quality-1 valid fix was reacquired after GPIO0 HIGH wake request. PPS output did not resume in the supplied observation.

## Evidence

The preceding standby observation recorded:
- GPIO0 HIGH baseline, 10 s: 120 NMEA, 10 GGA, 10 RMC, 10 PPS.
- GPIO0 LOW standby request, 10 s: 0 NMEA, 0 GGA, 0 RMC, 1 PPS.
- GPIO0 HIGH wake interval, 20 s: 235 NMEA, 20 GGA, 19 RMC, 0 PPS.
- At the end of that 20-second interval, the receiver had resumed serial output but had not yet reacquired a valid fix.

The operator continued the same serial session with GPIO0 HIGH:
- NMEA continued increasing by approximately 60 sentences per 5-second status interval.
- At 01:37:17, GGA quality 1 was fresh but RMC was inactive/stale, so the parser correctly retained NO_FIX.
- At 01:37:22 and 01:37:27, GGA quality 6 was reported as estimated/dead reckoning and correctly rejected as a valid GPS fix.
- At 01:37:32.750, the receiver reported `VALID quality=1 satellites=6`, latitude `-7.614101`, longitude `110.374183`, UTC `183732.000`, date `261226`.
- At 01:37:37.750, another `VALID quality=1 satellites=6` report was observed at latitude `-7.614109`, longitude `110.374240`.
- GPIO0 remained HIGH. Heartbeat continued and firmware continued reporting relay OFF.

The wake phase began at 01:35:08.733. The first subsequent valid fix in the supplied continuation appeared at 01:37:32.750, approximately 144 seconds after the wake request began. This is an observed recovery interval for this session, not a guaranteed TTFF specification.

## PPS finding

The cumulative PPS counter was 23 at 01:35:02 and remained 23 through the final supplied status at 01:37:37. No new PPS edge was observed during the wake phase or the subsequent period in which valid fixes returned. Therefore:
- NMEA output wake recovery: PASS.
- Valid quality-1 fix reacquisition after wake: PASS.
- PPS wake recovery: NOT PASS / NOT OBSERVED; requires separate investigation.
- Do not assume that a valid NMEA position fix implies the PPS output is functioning.

## Updated interpretation

The combined physical evidence demonstrates that, on this tested assembly:
1. GPIO0 LOW request coincided with cessation of NMEA/GGA/RMC output.
2. GPIO0 HIGH request was followed by NMEA/GGA/RMC output resumption.
3. A fresh quality-1 fix eventually returned after a longer recovery period; quality 6 was correctly rejected during the transition.
4. PPS did not resume in the supplied post-wake session.

This remains a behavioral output test only. No receiver/shield supply-current measurement was taken, so verified low-power entry and quantified power saving are NOT TESTED. The cause of missing PPS after wake is not established; do not infer whether it is a receiver output configuration, pin routing, pulse polarity/width, or firmware edge-detection issue without further evidence.

## Safety and limits

- Firmware continued to report GPIO21 LOW/OFF.
- No PWRKEY or RESET pulse was issued in this observation.
- GPIO0 remained HIGH after the one-shot command.
- OEM starter relay path must remain physically disconnected.
- No `hardware-design/` files were changed.
- LTE registration/data connectivity and controlled modem restart/recovery remain outside this test.

## Next investigation

Keep GPIO0 HIGH. Review the L76K/PPS signal path and firmware edge detector against the vendor documentation and actual board routing before another physical test. Do not change wiring or issue PWRKEY/RESET pulses as part of this follow-up. If standby power qualification is required, separately measure receiver/shield supply current at a defined point.
