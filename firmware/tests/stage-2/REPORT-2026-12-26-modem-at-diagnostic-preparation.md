# Stage 2 — Modem AT Prerequisite Diagnostic Preparation

- Date: 2026-12-26
- Repository: endyarfian/FLEET-DEVICE
- Target: LilyGO T-A7670X-S3 Standard, operator-identified SKU H799
- Scope: add a passive, read-only modem UART identity diagnostic
- Firmware update: NOT PERFORMED
- Modem reset / power-key operation: NOT PERFORMED
- Hardware test / build / upload: NOT PERFORMED

## Implementation

A dedicated PlatformIO environment, `stage-2-at-prereq`, was added. It initializes the documented modem UART at 115200 baud (ESP32 RX GPIO5, TX GPIO4) and performs this read-only sequence:

1. `AT` three times, requiring an `OK` response each time.
2. `ATI` to request modem identification.
3. `AT+SIMCOMATI` to request the SIMCom model / firmware / hardware identification.

The sequence is non-blocking in the main loop and prints raw modem responses to the ESP USB serial console at 115200 baud.

## Safety design

- GPIO21 / `RELAY_CTRL` is forced LOW/OFF before peripheral initialization.
- No PWRKEY GPIO46 pulse is generated.
- No modem RESET, DTR, RING, GPS UART, GPS PPS, or GPS shield wake GPIO is initialized or driven.
- No modem firmware, SIM, network registration, or persistent configuration is changed.
- No GNSS command is issued.
- No automatic baud scan or automatic modem power-on is attempted. If the modem is not already powered and responsive, the diagnostic stops at a failed AT probe for review rather than toggling hardware control signals.

## Vendor-derived interface

The LilyGO T-A7670X-S3 Standard guide identifies modem TX/RX as GPIO4/GPIO5, modem PWRKEY as GPIO46, and default modem UART baud as 115200 in the vendor ATdebug utilities. The implementation uses only the UART pins and deliberately omits PWRKEY control. The H799 model mapping remains A7670G-LLSE with external L76K GPS option; physical L76K population is still unverified.

Vendor references:
- https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series/blob/main/docs/en/esp32s3/a7670x-s3-standard/README.MD
- https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series/blob/main/examples/ATdebug/ATdebug.ino
- https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series/blob/main/examples/ATdebug/utilities.h

## Validation status

| Item | Status |
|---|---|
| Diagnostic source added | DONE |
| Dedicated PlatformIO environment added | DONE |
| Compile | NOT RUN |
| Upload | NOT RUN |
| UART / AT physical response | NOT RUN |
| ATI / AT+SIMCOMATI captured | NOT RUN |
| Modem restart / recovery | NOT RUN |
| GNSS | NOT STARTED |

This report records repository preparation only. It does not claim a build or hardware test passed.
