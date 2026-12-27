# Stage 2 — GNSS and LTE Connectivity Test Report

> Copy this template for each test session. Do not overwrite previous evidence. Stage 2 scope is limited to GNSS and LTE connectivity. MQTT/MQTTS, TLS configuration, CA certificate provisioning, broker authentication, publish, and subscribe belong to Stage 3.
>
> Before sharing logs, redact SIM identifiers (ICCID/IMSI), IMEI, device keys, credentials, and precise personal location details.

## Session information

- Session ID:
- Date/time and timezone:
- Operator:
- LilyGO board marking / PCB revision:
- Modem SKU:
- Modem firmware (`AT+SIMCOMATI`):
- GNSS architecture: internal modem GNSS / external L76K / no GNSS / unknown
- External GNSS module marking (if applicable):
- Firmware Git commit:
- PlatformIO environment:
- Build result:
- Upload result:
- Serial port / baud:

## Safety and test setup

- Starter relay physically disconnected (diagnostic tests):
- GPIO21 relay control confirmed LOW/OFF:
- GPIO0 GNSS shield wake state confirmed HIGH when required:
- Modem UART pins / baud verified:
- LTE antenna connected:
- GNSS antenna connected (if applicable):
- Power source:
- Supply voltage (only if measured; do not estimate):
- Test location description (do not publish precise personal location):
- Environmental / sky-view notes:

> Do not activate ignition or starter outputs during Stage 2 diagnostics. Do not issue modem RESET or PWRKEY commands unless a separately approved recovery procedure explicitly authorizes them.

---

# Part A — GNSS

## GNSS hardware and configuration

- GNSS path: external Quectel L76K / internal modem GNSS / other:
- GNSS antenna model/type:
- Correct antenna connector confirmed:
- Antenna power requirement and implementation:
- GNSS UART pins / baud:
- PPS pin and edge (if used):
- GNSS shield wake pin / expected state:
- UART pin conflicts reviewed:
- Vendor document / exact module example:
- Outdoor test location and sky-view notes:

## GNSS test cases

| Test ID | Action | Expected result | Actual evidence / log reference | Status |
|---|---|---|---|---|
| S2.1 | Identify board, modem SKU, and GNSS architecture | Hardware path identified and documented | | PENDING |
| S2.2 | Verify GNSS module, antenna, connector, and power requirements | Correct hardware path ready | | PENDING |
| S2.3 | Verify GNSS UART communication | Valid module response / NMEA stream | | PENDING |
| S2.4 | Verify GNSS enable / operating state | GNSS enters operating state | | PENDING |
| S2.5 | Capture and parse NMEA / GNSS data | Valid, parseable data | | PENDING |
| S2.6 | Outdoor acquisition / TTFF | Valid fix; TTFF recorded | | PENDING |
| S2.7 | Validate coordinates, fix quality, satellites, and timestamp | Fields are valid and plausible | | PENDING |
| S2.8 | Test loss-of-fix and reacquisition (if applicable) | Invalid state then a new valid fix | | PENDING |
| S2.9 | Verify PPS behavior (if wired/implemented) | Expected pulse/interrupt behavior | | PENDING |

## GNSS raw serial / NMEA evidence

```text
Paste relevant unmodified output here. Redact precise coordinates and personal location details before sharing.
```

## GNSS measurements

| Item | Result | Notes |
|---|---|---|
| TTFF | | |
| Satellites visible / used | | |
| Fix validity / fix quality | | |
| Latitude / longitude | | Redact in shared report |
| GNSS timestamp | | |
| PPS result | | |
| Supply voltage | | Only if measured |
| Abnormal heating / reset / brownout | | |

---

# Part B — LTE connectivity

## Modem and SIM/network status

Record only the information needed to establish connectivity. Redact ICCID, IMSI, IMEI, phone number, and any credentials.

| Check | AT command | Expected / interpretation | Actual result |
|---|---|---|---|
| Modem responsiveness | `AT` | `OK` consistently | |
| Modem identity | `ATI` / `AT+SIMCOMATI` | SKU and firmware recorded | |
| SIM readiness | `AT+CPIN?` | `READY` | |
| Signal quality | `AT+CSQ` | Record raw value and interpretation | |
| Operator selection | `AT+COPS?` | Operator and access technology recorded; roaming may be expected | |
| EPS registration | `AT+CEREG?` | Registered; status 1 (home) or 5 (roaming) | |
| Packet attachment | `AT+CGATT?` | `+CGATT: 1` | |
| PDP context | `AT+CGDCONT?` | APN/context recorded with sensitive values redacted if needed | |
| PDP activation | `AT+CGACT?` | Intended context active | |
| Assigned IP | `AT+CGPADDR=<cid>` | Non-empty PDP IP address | |

## LTE data connectivity test cases

| Test ID | Action / command | Expected result | Actual evidence / log reference | Status |
|---|---|---|---|---|
| S2.10 | Verify modem AT responsiveness | Stable AT responses | | PENDING |
| S2.11 | Verify SIM readiness | SIM ready | | PENDING |
| S2.12 | Verify signal and operator | Signal recorded; serving operator identified | | PENDING |
| S2.13 | Verify LTE/EPS registration | Registered on home or roaming network | | PENDING |
| S2.14 | Verify packet attachment | Packet service attached | | PENDING |
| S2.15 | Verify PDP context and activation | Correct APN/context active | | PENDING |
| S2.16 | Verify assigned PDP IP address | Valid non-empty IP address | | PENDING |
| S2.17 | Verify DNS resolution for approved API hostname | Hostname resolves to an IP address | | PENDING |
| S2.18 | Verify outbound TCP to approved API endpoint and port | TCP connection opens and closes cleanly | | PENDING |
| S2.19 | Verify modem remains responsive after data test | AT responds; no unexpected modem reset | | PENDING |

### DNS and TCP test record

- Target hostname:
- Resolved IP address:
- DNS command / method:
- DNS result:
- TCP destination port:
- TCP open command / method:
- TCP open result:
- TCP close result:
- AT responsiveness after test:
- Notes:

> A successful DNS lookup and TCP connection prove name resolution and transport-layer reachability to that host/port only. They do not prove HTTPS, API authentication, TLS certificate validation, or MQTT/MQTTS connectivity.

## LTE raw serial evidence

```text
Paste relevant unmodified AT output here. Redact ICCID, IMSI, IMEI, phone number, device keys, usernames/passwords, and other secrets.
```

## LTE observations

| Item | Result | Notes |
|---|---|---|
| Serving operator / PLMN | | |
| Registration state | | Home / roaming |
| RAT / access technology | | |
| Signal quality (CSQ) | | |
| Packet attachment | | |
| PDP context / APN | | Redact if sensitive |
| Assigned PDP IP | | |
| DNS resolution | | |
| TCP destination and port | | |
| TCP open / close | | |
| Modem stability after test | | |

---

# Faults and recovery

- Symptom:
- First observed:
- Relevant test ID:
- Raw log reference:
- Recovery action:
- Was RESET or PWRKEY used? If yes, cite the separately authorized procedure:
- Persistent configuration changed:
- Result:
- Follow-up required:

# Stage 2 result

Mark each test case PASS / FAIL / BLOCKED / NOT APPLICABLE and link its evidence. Do not mark a test PASS without recorded evidence.

```text
STAGE 2 — GNSS AND LTE CONNECTIVITY

GNSS:
[PASS] / [FAIL] / [BLOCKED] — test IDs and evidence

LTE:
[PASS] / [FAIL] / [BLOCKED] — test IDs and evidence

STAGE 2 OVERALL:
[PASS] / [FAIL] / [BLOCKED]

Verified:
- GNSS hardware communication and acquisition (as applicable).
- LTE network registration and packet-data connectivity.
- DNS and outbound TCP reachability to the explicitly tested endpoint, if tested.

Not verified by Stage 2:
- HTTPS/API response and API authentication.
- TLS handshake and certificate-chain validation.
- MQTT/MQTTS broker connection or authentication.
- MQTT publish, subscribe, telemetry delivery, or backend persistence.

Next stage:
Stage 3 — TLS/MQTTS and MQTT application-level integration.
```

## Conclusion

- Verified:
- Not verified:
- Open blockers:
- Firmware / hardware issues:
- Evidence files or log locations:
- Recommended next action:
- Stage 3 prerequisites (broker hostname, port, server certificate/CA chain, and provisioned device credentials):
