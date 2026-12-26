# Stage 2 — modem power-up and AT prerequisite result

- Date: 2026-12-27
- Repository: endyarfian/FLEET-DEVICE
- Target: LilyGO T-A7670X-S3 Standard
- Test environment: `stage-2-at-prereq`
- Serial interface: ESP USB, COM8, 115200 baud
- Scope: guarded modem power-up and read-only AT identity checks
- GPIO21 / RELAY_CTRL: firmware banner reports FORCED LOW / OFF

## Result

**PASS — modem power-up, AT communication, and modem identity query.**

The operator supplied the complete serial sequence showing:

1. Initial AT probes 1/10 through 10/10 returned no valid response.
2. Firmware then executed exactly one vendor-defined PWRKEY pulse and waited for modem boot.
3. Post-power-on AT probes 1/10 and 2/10 returned no valid response.
4. Post-power-on AT probe 3/10 returned:
   ```text
   AT
   OK
   ```
5. `ATI` returned PASS and identified:
   - Manufacturer: SIMCOM INCORPORATED
   - Model: A7670G-LLSE
   - Revision: V1.11.2
6. `AT+SIMCOMATI` returned PASS and identified:
   - Manufacturer: SIMCOM INCORPORATED
   - Model: A7670G-LLSE
   - Revision: A124B02A7670M7
   - Build string: A7670M7_B02V01_251111
7. Operator confirms the returned IMEI matches the IMEI printed on the physical modem sticker. The unique IMEI is intentionally not duplicated in this report.
8. Heartbeat continued after the read-only identity sequence, with the relay reported remaining OFF.

## Acceptance matrix

| Check | Result | Evidence |
|---|---|---|
| Revised Stage 2 diagnostic firmware running | PASS | Runtime banner identifies `STAGE 2 — MODEM POWER-UP + AT PREREQUISITE` |
| Initial AT probe sequence | PASS | 10/10 no-response probes completed and correctly triggered the guarded power-up path |
| Single vendor-defined PWRKEY pulse | PASS | Firmware log confirms pulse complete |
| Post-power-up AT communication | PASS | Probe 3/10 returned `AT\nOK` |
| ATI identity query | PASS | Manufacturer, model and revision returned |
| AT+SIMCOMATI identity query | PASS | Manufacturer, model, revision and build string returned |
| Physical label cross-check | PASS | Operator confirms IMEI matches modem sticker |
| Relay safe state | PASS (reported) | Diagnostic banner and recurring heartbeat state relay FORCED LOW / OFF |
| Build output independently recorded | NOT RECORDED | User supplied runtime log; no separate `pio run` output in this evidence |
| Controlled restart/recovery test | NOT TESTED | Explicitly outside this initial read-only diagnostic |
| GNSS hardware population and acquisition | NOT TESTED | No GNSS test performed |

## Engineering interpretation

The initial absence of AT responses did not establish a failed modem. The diagnostic's one-time PWRKEY sequence brought the modem into a responsive state; AT communication was established on the third post-power-on probe. The SKU read from the modem is A7670G-LLSE, consistent with the H799 identification supplied for this assembly.

The identity query establishes modem family and firmware identity. It does not establish LTE registration, SIM readiness, data connectivity, GNSS availability, or external L76K population.

## Remaining gates before GNSS

- Record the exact LilyGO PCB revision.
- Physically verify whether the external Quectel L76K is populated, including module marking.
- Verify GNSS antenna, connector, and antenna path.
- Inspect GPIO48/GPIO45 solder-pad routing and any RTS/CTS conflict.
- Verify GPIO0 external shield wake topology and reset/strapping implications.
- Review a separate controlled restart/recovery procedure before performing that test.
- Only then proceed with the H799 external-L76K vendor example and GNSS validation.

## Safety and scope

- GPIO21 / RELAY_CTRL remained commanded LOW / OFF in the supplied diagnostic output.
- OEM starter relay path must remain disconnected.
- No modem reset, repeated power cycle, SIM/network configuration, GNSS command, MQTT, TLS, backend, geofence, or access-control test was performed.
- No `hardware-design/` files or carrier wiring were changed.
- This report records operator-supplied serial output and physical label cross-check; it is not an independent instrument measurement.

## Conclusion

**Modem AT prerequisite: PASS.** The H799 / A7670G-LLSE modem was brought up by one guarded PWRKEY pulse, answered AT, returned both identity queries, and matched the physical sticker's IMEI per operator confirmation.

**Stage 2 GNSS execution remains BLOCKED** until the external L76K hardware path and board-specific pin topology are physically verified. The separate controlled restart/recovery test also remains pending.
