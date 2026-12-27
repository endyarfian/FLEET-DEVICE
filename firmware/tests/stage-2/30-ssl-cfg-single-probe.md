# Historical diagnostic — isolated AT+CSSLCFG=? probe (deferred to Stage 3)

Environment: `stage-2-ssl-cfg-probe` (historical Stage 2-named environment; not part of Stage 2 acceptance).

Purpose: isolate the A7670G-LLSE modem response to exactly one SSL capability test command after a basic AT preflight.

## Command sequence

1. Configure modem UART at 115200 baud (ESP32 RX GPIO5 / TX GPIO4).
2. Set GPIO42 HIGH to disable modem power-save and GPIO7 DTR LOW to keep the modem awake.
3. Send up to three plain `AT` preflight probes (2.5 s each). If no AT response is obtained, stop. No PWRKEY/RESET recovery is attempted.
4. If AT responds, send exactly one `AT+CSSLCFG=?`.
5. Capture raw UART response for up to 15 seconds. Stop on `OK`, `ERROR`, or timeout.

## Current classification

Per the 2026-12-27 scope decision in firmware/tests/stage-2/README.md, SSL/TLS and MQTT testing are deferred to Stage 3. This file is retained as historical evidence of a read-only modem capability probe. Do not run it as part of Stage 2 closure. The successful AT+CSSLCFG=? response proves command capability reporting only; it does not prove TLS handshake, certificate validation, HTTPS, or MQTT.

## Safety and scope

- GPIO21 / RELAY_CTRL remains forced LOW/OFF by the main diagnostic startup.
- No PWRKEY or RESET is configured or pulsed.
- No operator/APN/PDP changes or activation.
- No certificate upload/deletion/listing.
- No SSL context configuration writes.
- No TLS socket, HTTP, MQTT, credentials, or payload.
- No GNSS GPIO changes.
- The only modem test command after AT preflight is `AT+CSSLCFG=?`.

A timeout means only that no terminal response was captured within 15 seconds. It does not, by itself, prove that the command is unsupported.

## Build and upload

From PowerShell, in `firmware/`:

```powershell
pio run -e stage-2-ssl-cfg-probe
```

Only after a successful build:

```powershell
pio run -e stage-2-ssl-cfg-probe -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter time
```

Capture the complete log, from the diagnostic banner through the final result. Redact device/SIM identifiers and credentials if any appear.

## Acceptance interpretation

- `[CSSLCFG-ONE][RESULT] MODEM_RETURNED_OK`: modem accepted the test command and returned a terminal OK; inspect the raw parameter list.
- `[CSSLCFG-ONE][RESULT] MODEM_RETURNED_ERROR`: modem returned ERROR; preserve the raw response.
- `[CSSLCFG-ONE][RESULT] TIMEOUT_AFTER_15000_MS`: no terminal response within the timeout; do not repeat commands or power-cycle the modem without reviewing the log.

This stage proves command response only, not TLS handshake, CA validation, HTTPS, or MQTT.
