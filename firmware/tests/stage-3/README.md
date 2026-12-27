# Stage 3 — MQTT / MQTTS Integration

**Status: NOT STARTED.** Stage 3 begins after Stage 2 GNSS and LTE connectivity validation is accepted. Stage 2 is intentionally limited to GNSS and LTE; no MQTT/TLS result is required for its closure.

## 1. Objective

Validate secure end-to-end telemetry communication from the Fleet Device modem (LilyGO T-A7670X-S3 Standard, SIMCom A7670G-LLSE) to the backend MQTT broker. The target is MQTTS with server-certificate verification, followed by broker authentication and controlled publish/subscribe tests.

## 2. Entry criteria and required backend handoff

Do not begin modem SSL writes or broker connection attempts until all of the following are confirmed:

- Exact MQTTS broker DNS hostname (preferred) or fixed IP address.
- Broker TCP port; do not assume the API port 443 is the MQTT port.
- Public root CA certificate file (ca.crt) used to validate the broker certificate chain.
- Broker certificate SAN covers the exact DNS hostname/IP used by the device.
- Device identity/topic convention and broker-side provisioning are confirmed.
- Per-device username/password are provisioned through a secure channel. Do not paste credentials into chat or commit them to Git.
- Modem clock can be synchronized sufficiently for certificate validity checks.

api.beejourney.net:443 is the HTTPS API endpoint tested during Stage 2. It is not presumed to be an MQTT broker.

## 3. Modem capability baseline

A read-only AT+CSSLCFG=? probe on the installed A7670G-LLSE returned OK and advertised SSL context parameters including sslversion, authmode, ignorelocaltime, cacert, and enableSNI. This confirms that the modem firmware reports the SSL configuration command family; it does not establish a successful TLS handshake or certificate validation.

A previous read-only AT+CCERTLIST response returned OK without a confirmed CA filename. Treat the modem CA store as unprovisioned until verified. The historical probe is retained at firmware/tests/stage-2/30-ssl-cfg-single-probe.md.

## 4. Planned test sequence

1. Endpoint and certificate review: verify broker DNS/IP, port, certificate chain, SAN, CA provenance, and certificate validity window.
2. Clock validation: query modem date/time and establish a safe time synchronization method before enabling certificate-time checks.
3. CA provisioning: upload only the public root CA to the modem using the documented A7670 command sequence; verify the stored filename. Never upload a CA private key.
4. SSL context configuration: configure TLS 1.2, server authentication using the trusted CA, SNI for DNS hostname connections, and certificate-time validation. Keep CN/hostname verification enabled. Confirm exact parameter semantics against the installed modem firmware/manual before writes.
5. TLS-only handshake: connect to the broker endpoint with certificate verification enabled, without MQTT credentials or application payload. Capture modem result and certificate-validation evidence.
6. MQTT authentication: use the provisioned per-device identity and credentials; do not print secrets in serial logs.
7. Publish/subscribe: use a dedicated non-production test topic and harmless test payload; verify broker acknowledgement and subscriber receipt.
8. Resilience: test bounded reconnect after transient network loss, session behavior, keepalive, and orderly socket close.
9. Backend confirmation: verify that the expected device telemetry appears in the backend/Supabase pipeline without exposing credentials or personal identifiers.

## 5. Security requirements

- Require server authentication with CA validation; do not use authmode=0 as a shortcut.
- Do not disable hostname/CN validation or certificate-time validation to make a test pass.
- Enable SNI when using a DNS hostname if required by the broker's certificate/virtual hosting.
- Never commit passwords, client private keys, CA private keys, production tokens, or device secrets.
- Do not put secrets in source code, PlatformIO build flags, serial logs, screenshots, or test reports.
- Redact ICCID, IMSI, IMEI, phone numbers, access tokens, and credentials from evidence.
- Do not attempt repeated PWRKEY/RESET recovery as a TLS troubleshooting shortcut. Any modem power action requires a separately reviewed procedure and explicit operator authorization.
- GPIO21 / RELAY_CTRL must remain LOW/OFF; OEM starter relay path remains physically disconnected during all Stage 3 bench diagnostics.

## 6. Stage 3 acceptance criteria

Stage 3 PASS requires all of the following, with retained logs:

- Broker endpoint and certificate identity verified.
- CA certificate provenance and fingerprint recorded; public CA installed successfully.
- TLS 1.2 handshake succeeds with server certificate and hostname validation enabled.
- Invalid/untrusted or hostname-mismatched certificate is rejected (negative verification test).
- Broker rejects invalid credentials and accepts the provisioned device credentials.
- Publish succeeds and the expected subscriber receives the exact test message.
- Reconnect and keepalive behavior are stable under the documented test conditions.
- Backend confirms expected telemetry ingestion.
- No relay activation, unexpected reset, or safety-state violation occurs.

A TCP socket opening alone is not TLS success. A TLS handshake alone is not MQTT authentication. A broker PUBACK alone is not proof of downstream backend persistence.

## 7. Evidence template

Record date/time (WIB), firmware commit, PlatformIO environment, modem firmware, SIM roaming operator, broker hostname/port (no secrets), CA subject/issuer/fingerprint, modem clock status, SSL context settings (excluding secrets), TLS result, MQTT CONNACK result, publish topic (non-sensitive), PUBACK/receive evidence, reconnect result, and backend ingestion confirmation. Store credentials outside the repository and redact all unique device/SIM identifiers.
