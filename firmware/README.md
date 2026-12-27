# Fleet Device — Firmware

Firmware untuk **Fleet Device Main Board Rev 1.2D** berbasis LilyGO T-A7670X-S3 Standard (ESP32-S3), dikembangkan menggunakan PlatformIO dan Arduino framework.

> **Safety baseline:** selama seluruh diagnostic firmware, GPIO21 / `RELAY_CTRL` wajib berada pada kondisi LOW/OFF. Starter relay harus tetap terputus secara fisik. Diagnostic firmware tidak boleh mengaktifkan ignition atau starter.

## 1. Hardware and toolchain

| Item | Baseline |
|---|---|
| MCU board | LilyGO T-A7670X-S3 Standard |
| Modem | SIMCom A7670G-LLSE (H799) |
| GNSS | External Quectel L76K shield |
| PlatformIO platform | `espressif32@6.12.0` |
| Framework | Arduino |
| Board ID | `esp32-s3-wroom-1-n16r2` |
| C++ standard | GNU++17 |
| Serial monitor | 115200 baud |
| Upload | 460800 baud |

The exact module marking and PCB revision remain the authority for hardware compatibility. Do not infer an interface from a product-family name alone.

## 2. Repository layout

| Path | Purpose |
|---|---|
| `platformio.ini` | PlatformIO toolchain, shared flags, and isolated test environments |
| `src/main.cpp` | Firmware entry point and safe diagnostic-mode selection |
| `src/app/` | Diagnostic implementations, separated by subsystem |
| `include/app/` | Application interfaces and declarations |
| `include/config/` | Pin mapping and display configuration |
| `docs/` | Development baseline, hardware compatibility, pin mapping, and test plan |
| `tests/` | Stage procedures, test evidence, and report templates |
| `memory.md` | Append-only project engineering history and handover notes |

Hardware source files and PCB design remain in the repository-level `hardware-design/` directory. Do not move or edit them as part of firmware-only work unless explicitly requested.

## 3. Validation stages

| Stage | Scope | Reference |
|---|---|---|
| Stage 0 | Safe GPIO/input baseline | `tests/stage-0/` |
| Stage 1 | TFT/display diagnostics | `tests/stage-1/` |
| Stage 2 | GNSS and LTE connectivity only | `tests/stage-2/` |
| Stage 3 | TLS/MQTTS and MQTT application integration | `tests/stage-3/` |

Stage 2 is explicitly limited to GNSS and LTE connectivity. TLS configuration, CA-certificate provisioning/validation, TLS handshake, MQTT/MQTTS broker authentication, publish/subscribe, and backend persistence are Stage 3 work. Older SSL capability probes may remain in the repository as historical diagnostic artifacts; they are not Stage 2 acceptance criteria.

## 4. Build and upload

Run commands from the `firmware/` directory in PowerShell.

List available environments:

```powershell
pio project config
```

Build a specific diagnostic environment:

```powershell
pio run -e stage-0
pio run -e stage-1
pio run -e stage-2-gnss
pio run -e stage-2-lte-connectivity
```

Upload only after reviewing the matching test procedure and confirming the physical setup:

```powershell
pio run -e <environment> -t upload --upload-port COM8
pio device monitor -b 115200 --port COM8 --filter time
```

Replace `<environment>` with the exact environment selected for the test. Do not upload an exploratory or recovery environment merely because it compiles.

The default PlatformIO environment is `stage-1`; always specify `-e` explicitly for controlled tests.

## 5. Safety and diagnostic rules

- Keep GPIO21 / relay command LOW/OFF. Keep the starter relay physically disconnected during diagnostics.
- Do not issue modem RESET or PWRKEY actions unless the specific test procedure has been reviewed and the operator explicitly authorizes the action.
- GNSS shield wake GPIO0 must be restored HIGH for normal operating state; do not leave it LOW during reset or power-down.
- Do not change modem persistent configuration, APN, operator selection, PDP, TLS, or certificate settings outside the corresponding approved test.
- Do not treat DNS/TCP reachability as proof of HTTPS, TLS, MQTT, or backend delivery.
- Redact ICCID, IMSI, IMEI, device keys, credentials, and precise location from shared logs.
- A successful compile is not evidence of electrical, RF, vehicle, or production readiness.

## 6. Documentation and evidence

Before changing firmware, review:

1. `docs/DEVELOPMENT_BASELINE.md`
2. `docs/HARDWARE_PIN_MAPPING.md`
3. `docs/HARDWARE_COMPATIBILITY_REVIEW.md`
4. The relevant stage procedure under `tests/`

Record the firmware commit, PlatformIO environment, build/upload result, serial evidence, physical observations, and unresolved blockers. Keep dated test reports as immutable evidence; update a template only when its structure or acceptance criteria need correction.

