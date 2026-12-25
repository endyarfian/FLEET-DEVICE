# Stage 2 — GPS / GNSS Test Session Report

> Copy for each session. Do not overwrite previous evidence. Remove or redact SIM/network identifiers and personal location details before sharing.

## Session information
- Session ID:
- Date/time and timezone:
- Operator:
- LilyGO board marking / PCB revision:
- Modem SKU:
- Modem firmware (`AT+SIMCOMATI`):
- GNSS architecture: internal modem GNSS / external L76K / no GNSS / unknown
- Carrier PCB revision:
- GNSS module marking (if external):
- Firmware Git commit:
- PlatformIO environment:
- Build result:
- Upload result:
- Serial port / baud:

## Prerequisite gate — modem AT
- Modem power-up sequence verified:
- ESP USB used for firmware console:
- Modem UART pins/flow control verified:
- LTE antenna connected:
- SIM state (record only what is necessary):
- `AT` response:
- `ATI` / `AT+SIMCOMATI` output:
- Repeated AT requests stable:
- Controlled modem restart/recovery:
- Gate result: PASS / FAIL / BLOCKED

## GNSS hardware setup
- Internal GNSS or external L76K:
- Vendor document / exact SKU-specific example:
- GNSS antenna model/type:
- Correct antenna connector confirmed:
- Antenna power requirement and implementation:
- GPS UART / PPS / wake pins used:
- RTS/CTS conflict reviewed:
- Power source / measured voltage:
- Outdoor test location description (avoid publishing precise personal location):
- Sky-view / antenna placement:

## Test cases

| Test ID | Action / command | Expected result | Actual evidence | Status |
|---|---|---|---|---|
| S2.1 | Identify board, modem SKU and GNSS path | One supported architecture identified | | PENDING |
| S2.2 | Verify antenna/module and power requirements | Correct hardware path ready | | PENDING |
| S2.3 | Enable GNSS using SKU-specific method | GNSS enabled response | | PENDING |
| S2.4 | Query GNSS status | Parseable status | | PENDING |
| S2.5 | Capture NMEA / parsed data | Valid data stream | | PENDING |
| S2.6 | Outdoor acquisition / TTFF | Valid fix; TTFF recorded | | PENDING |
| S2.7 | Validate coordinates, fix, satellites, timestamp | All fields plausible | | PENDING |
| S2.8 | Test loss-of-fix and reacquisition | Invalid state then valid new fix | | PENDING |
| S2.9 | Stop GNSS and query modem AT | Modem remains responsive | | PENDING |

## Raw serial / NMEA evidence

```text
Paste relevant unmodified output here. Redact SIM identifiers, subscriber identifiers, and precise location before sharing.
```

## Measurements and observations
| Item | Result | Notes |
|---|---|---|
| TTFF | | |
| Satellites used / visible | | |
| Fix validity | | |
| GNSS timestamp | | |
| Supply voltage | | |
| Abnormal heating / reset / brownout | | |

## Fault and recovery
- Symptom:
- First observed:
- Recovery:
- Persistent configuration changed:
- Result:

## Stage summary
```text
TEST STAGE-2 SUMMARY
[PASS] / [FAIL] / [BLOCKED] S2.x — evidence
STAGE RESULT: PASS | FAIL | BLOCKED
```

## Conclusion
- Verified:
- Not verified:
- Open blockers:
- Next permitted action:
