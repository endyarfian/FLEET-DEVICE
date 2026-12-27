# GNSS standby / wake / PPS recovery — final physical observation

**Date:** 2026-12-27  
**Target:** LilyGO T-A7670X-S3 Standard, external Quectel L76K  
**Firmware environment:** `stage-2-gnss`  
**Console:** ESP USB, COM8, 115200 baud  
**Result:** **PASS — observable NMEA/PPS cessation and wake recovery**

## 1. Scope

This session validates the external L76K output behavior when the shield wake request GPIO0 is changed from HIGH to LOW and back HIGH. It observes NMEA sentence reception, GGA/RMC activity, PPS rising-edge interrupt counts, fix validity, and heartbeat continuity.

This is a behavioral output test. It does not measure supply current and does not independently prove a specified low-power electrical state.

## 2. Safety conditions

- Firmware reported GPIO21 / RELAY_CTRL remained LOW/OFF.
- No PWRKEY or RESET pulse was issued by `GNSS_STANDBY_OBSERVE`.
- The command automatically restored GPIO0 HIGH after the 10-second LOW phase and left it HIGH.
- The firmware warning not to power off/reset during the observation was followed in the supplied session.
- Physical relay voltage/contact state was not measured in this session; OEM starter relay path must remain physically disconnected.

## 3. Phase results

| Phase | GPIO0 | Duration | NMEA | Checksum OK | Checksum bad | GGA | RMC | PPS delta |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Baseline | HIGH | 10 s | 130 | 130 | 0 | 10 | 10 | 10 |
| Standby request | LOW | 10 s | 0 | 0 | 0 | 0 | 0 | 0 |
| Wake request | HIGH | 20 s | 251 | 251 | 0 | 19 | 19 | 6 |

### Baseline evidence

Before standby, the receiver reported `VALID quality=1`, GSA dimension 3D, and 14 satellites. PPS increased from 24 to 29 during the displayed five-second status interval. The phase summary recorded 10 PPS edges during the 10-second baseline.

### Standby-request evidence

During GPIO0 LOW, the phase summary recorded zero NMEA sentences, zero GGA, zero RMC, and zero PPS edges over 10 seconds. The main diagnostic heartbeat continued. GNSS fix status became stale/invalid while the receiver output was absent.

### Wake evidence

After GPIO0 returned HIGH, NMEA/GGA/RMC output resumed. During the 20-second wake phase, the summary recorded 251 NMEA sentences, 251 checksum-valid sentences, 19 GGA, 19 RMC, and 6 PPS edges.

The receiver returned to `VALID quality=1` with GSA_DIM=3D and 12 satellites by 18:06:00. PPS had not yet advanced at that sample; by 18:06:10 it had advanced from 30 to 35. It then continued increasing by five edges per five-second status interval:
- 18:06:10 — PPS=35
- 18:06:15 — PPS=40
- 18:06:20 — PPS=45
- 18:06:25 — PPS=50
- 18:06:30 — PPS=55

The continued 5-edge/5-second increments are consistent with approximately 1 Hz PPS after wake recovery. The 6-edge phase delta over the full 20-second wake interval shows PPS recovery occurred during that phase; it was not immediate at the first post-wake status sample.

## 4. Final interpretation

**PASS — observed on this assembly:**
1. Baseline NMEA and PPS activity with GPIO0 HIGH.
2. NMEA/GGA/RMC/PPS output cessation during the GPIO0 LOW request.
3. NMEA/GGA/RMC output resumption after GPIO0 HIGH.
4. Fresh GGA/RMC and GSA 3D with a valid quality-1 fix after wake.
5. PPS rising-edge interrupt count resumed during the wake phase and subsequently advanced consistently at approximately 1 Hz.
6. Heartbeat continued and firmware continued reporting relay command LOW/OFF.

**NOT TESTED / NOT CLAIMED:**
- Actual L76K/shield supply-current reduction during GPIO0 LOW.
- Verified electrical entry into a specific low-power mode.
- Physical relay contact/voltage measurement during this session.
- LTE registration/data service or modem AT recovery after stopping GNSS.
- Guaranteed wake time or guaranteed time-to-first-fix under other antenna/sky conditions.

The previous session's lack of observed PPS after wake is superseded for the tested firmware/conditions by this later successful observation. It remains preserved in its immutable report as historical evidence.

## 5. Next qualification

If standby power saving is a requirement, measure current at a defined GNSS/shield supply point with the same supply voltage and stable RF conditions, comparing GPIO0 HIGH operation against GPIO0 LOW request. Record meter placement, range, supply voltage, steady-state current, and measurement uncertainty. Do not infer receiver-only current from total USB input current unless all other loads are accounted for.

Keep GPIO21 LOW/OFF and the OEM starter relay path physically disconnected. Do not alter `hardware-design/` as part of this firmware qualification.
