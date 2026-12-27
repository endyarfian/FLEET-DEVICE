# Stage 2 — GNSS and LTE Connectivity Test Report

> Use one copy of this report for each test session. Keep the original evidence; do not overwrite reports from earlier sessions.
>
> **Scope:** Stage 2 covers GNSS and LTE connectivity only. TLS configuration, CA-certificate provisioning and validation, MQTT/MQTTS, broker authentication, publish/subscribe, and backend delivery are deferred to Stage 3.
>
> **Before sharing:** redact ICCID, IMSI, IMEI, phone numbers, device keys, usernames, passwords, precise coordinates, and other sensitive information.

## 1. Test session

| Field | Value |
|---|---|
| Session ID | |
| Date and time (include timezone) | |
| Test operator | |
| Board marking / PCB revision | |
| Modem SKU | |
| Modem firmware (`AT+SIMCOMATI`) | |
| GNSS architecture (external L76K / modem GNSS / none / unknown) | |
| GNSS module marking (if applicable) | |
| Firmware commit | |
| PlatformIO environment | |
| Build result | |
| Upload result | |
| Serial port / baud rate | |

## 2. Safety and test setup

| Check | Result / notes |
|---|---|
| Starter relay physically disconnected | |
| GPIO21 relay control confirmed LOW (OFF) | |
| GPIO0 GNSS-shield wake state HIGH when required | |
| Modem UART pins and baud rate verified | |
| LTE antenna connected | |
| GNSS antenna connected (if applicable) | |
| Power source | |
| Supply voltage (measured only; do not estimate) | |
| Test area / environment (no precise personal location) | |
| Sky view / antenna placement | |

> **Safety:** Do not activate ignition or starter outputs during Stage 2 diagnostics. Do not issue modem RESET or PWRKEY commands unless a separate recovery procedure has been explicitly approved.

---

# Part A — GNSS

## A1. Hardware and configuration

| Item | Configuration / result |
|---|---|
| GNSS path (external Quectel L76K / modem GNSS / other) | |
| GNSS module marking | |
| Antenna model / type | |
| Antenna connector verified | |
| Antenna power requirement and implementation | |
| GNSS UART pins / baud rate | |
| PPS pin / edge (if implemented) | |
| GNSS-shield wake pin / required state | |
| UART pin conflicts reviewed | |
| Vendor document / module example used | |
| Test environment / sky-view notes | |

## A2. Test cases

Use **PASS**, **FAIL**, **BLOCKED**, or **N/A**. Every PASS must point to recorded evidence.

| ID | Test | Expected result | Evidence / log reference | Status |
|---|---|---|---|---|
| S2.1 | Identify board, modem SKU, and GNSS architecture | Hardware configuration is identified | | PENDING |
| S2.2 | Verify GNSS module, antenna, connector, and power requirements | Correct hardware path is ready | | PENDING |
| S2.3 | Verify GNSS UART communication | Valid module response or NMEA stream | | PENDING |
| S2.4 | Verify GNSS enable / operating state | GNSS enters its operating state | | PENDING |
| S2.5 | Capture and parse GNSS / NMEA data | Data is valid and parseable | | PENDING |
| S2.6 | Perform outdoor acquisition and record TTFF | Valid fix is acquired; TTFF is recorded | | PENDING |
| S2.7 | Validate position, fix quality, satellite data, and timestamp | Values are valid and plausible | | PENDING |
| S2.8 | Test loss of fix and reacquisition, if applicable | Loss is detected and a new valid fix is acquired | | PENDING |
| S2.9 | Verify PPS behavior, if wired and implemented | Expected pulse / interrupt behavior is observed | | PENDING |

## A3. GNSS measurements

| Measurement | Result | Notes |
|---|---|---|
| Time to first fix (TTFF) | | |
| Satellites visible / used | | |
| Fix validity / fix quality | | |
| Coordinates | | Redact before sharing |
| GNSS timestamp | | |
| PPS result | | |
| Supply voltage | | Record only if measured |
| Abnormal heating, reset, or brownout | | |

### GNSS raw serial / NMEA evidence

Paste relevant unmodified output below. Redact precise coordinates and personal location details before sharing.

```text
[Paste GNSS log here]
```

---

# Part B — LTE connectivity

## B1. Modem, SIM, and network status

Record only the information needed to establish connectivity. Redact SIM identifiers, IMEI, phone number, and credentials.

| Check | AT command | Expected result / interpretation | Actual result |
|---|---|---|---|
| Modem responsiveness | `AT` | Returns `OK` consistently | |
| Modem identity | `ATI` / `AT+SIMCOMATI` | SKU and firmware identified | |
| SIM readiness | `AT+CPIN?` | `READY` | |
| Signal quality | `AT+CSQ` | Raw value recorded and interpreted | |
| Operator / access technology | `AT+COPS?` | Serving operator and RAT identified; roaming may be expected | |
| EPS registration | `AT+CEREG?` | Registered: status 1 (home) or 5 (roaming) | |
| Packet attachment | `AT+CGATT?` | `+CGATT: 1` | |
| PDP context | `AT+CGDCONT?` | Intended context and APN confirmed | |
| PDP activation | `AT+CGACT?` | Intended PDP context is active | |
| Assigned PDP address | `AT+CGPADDR=<cid>` | Non-empty IP address is returned | |

## B2. LTE test cases

| ID | Test | Expected result | Evidence / log reference | Status |
|---|---|---|---|---|
| S2.10 | Verify modem AT responsiveness | Modem responds consistently | | PENDING |
| S2.11 | Verify SIM readiness | SIM is ready | | PENDING |
| S2.12 | Verify signal and serving operator | Signal is recorded and operator identified | | PENDING |
| S2.13 | Verify LTE / EPS registration | Registered on home or roaming network | | PENDING |
| S2.14 | Verify packet attachment | Packet service is attached | | PENDING |
| S2.15 | Verify PDP context and activation | Intended APN / context is active | | PENDING |
| S2.16 | Verify assigned PDP IP address | Non-empty IP address is assigned | | PENDING |
| S2.17 | Verify DNS for the approved API hostname | Hostname resolves to an IP address | | PENDING |
| S2.18 | Verify outbound TCP to the approved API endpoint and port | TCP connection opens and closes cleanly | | PENDING |
| S2.19 | Verify modem responsiveness after data testing | Modem still responds; no unexpected reset | | PENDING |

## B3. DNS and TCP test record

| Field | Result |
|---|---|
| Target hostname | |
| Resolved IP address | |
| DNS command / method | |
| DNS result | |
| TCP destination port | |
| TCP open command / method | |
| TCP open result | |
| TCP close result | |
| Modem AT response after test | |
| Notes | |

> A successful DNS lookup proves name resolution. A successful TCP connection proves transport-layer reachability to the tested host and port. Neither proves an HTTPS response, API authentication, TLS certificate validation, or MQTT/MQTTS connectivity.

## B4. LTE observations

| Item | Result | Notes |
|---|---|---|
| Serving operator / PLMN | | |
| Registration state | | Home / roaming |
| RAT / access technology | | |
| Signal quality (`CSQ`) | | |
| Packet attachment | | |
| PDP context / APN | | Redact if sensitive |
| Assigned PDP IP | | |
| DNS resolution | | |
| TCP destination / port | | |
| TCP open / close | | |
| Modem stability after test | | |

### LTE raw serial evidence

Paste relevant unmodified AT output below. Redact ICCID, IMSI, IMEI, phone number, device keys, usernames, passwords, and other secrets.

```text
[Paste LTE log here]
```

---

# Part C — Faults and recovery

Record each fault separately. Do not perform an unapproved recovery action.

| Field | Details |
|---|---|
| Symptom | |
| First observed (date / time) | |
| Related test ID | |
| Raw log reference | |
| Recovery action | |
| RESET / PWRKEY used? If yes, reference the separately approved procedure | |
| Persistent configuration changed | |
| Outcome | |
| Follow-up required | |

---

# Part D — Stage 2 result

## D1. Test summary

| Area | Result (PASS / FAIL / BLOCKED) | Test IDs and evidence |
|---|---|---|
| GNSS | | |
| LTE | | |
| Stage 2 overall | | |

Do not mark a test or area PASS without supporting evidence. Use **BLOCKED** when a required test could not be completed; use **N/A** only when the test genuinely does not apply and explain why.

## D2. Scope boundary

**May be verified in Stage 2**
- GNSS hardware communication, acquisition, and fix data, where GNSS is part of the hardware configuration.
- LTE network registration and packet-data connectivity.
- DNS resolution and outbound TCP reachability to the explicitly tested endpoint, if those tests were performed.

**Not verified in Stage 2**
- HTTPS response or API authentication.
- TLS handshake or certificate-chain validation.
- MQTT/MQTTS broker connection or authentication.
- MQTT publish / subscribe, telemetry delivery, or backend persistence.

## D3. Conclusion and handover

- Verified:
- Not verified:
- Open blockers:
- Firmware / hardware issues:
- Evidence files / log locations:
- Recommended next action:
- Stage 3 prerequisites (confirmed broker hostname and port, server certificate / CA chain, and provisioned device credentials):

**Next stage:** Stage 3 — TLS/MQTTS and MQTT application-level integration.
