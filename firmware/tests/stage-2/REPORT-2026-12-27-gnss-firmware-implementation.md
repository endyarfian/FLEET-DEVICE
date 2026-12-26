# Stage 2 — External GNSS diagnostic firmware implementation

**Implementation status: committed. Build, upload, and physical GNSS execution: PENDING.**

## Hardware evidence used

- The operator supplied a photograph of the LilyGO T-A7670X-S3 Standard assembly with the external daughterboard installed.
- The visible receiver module marking reads **L76K**; an RF coax connector and attached coax lead are visible. This is visual evidence for the external Quectel L76K path, not proof of antenna performance or GNSS fix.
- The modem AT prerequisite was previously accepted PASS: A7670G-LLSE / H799, firmware revision V1.11.2 and build A124B02A7670M7.
- No further photographs are required to prepare or compile the diagnostic firmware.

## Firmware added

- PlatformIO environment: `stage-2-gnss`.
- New class: `GnssDiagnostic` in `include/app/gnss_diagnostic.hpp` and `src/app/gnss_diagnostic.cpp`.
- External GPS UART: `Serial2`, 9600 baud, ESP RX GPIO45 and TX GPIO48. This follows the actual argument order in LilyGO's `S3_StandardSeries_External_GPS_Shield` example: `SerialGPS.begin(9600, SERIAL_8N1, MODEM_GPS_TX_PIN, MODEM_GPS_RX_PIN)`, where the vendor macros are GPS_RX=48 and GPS_TX=45.
- External shield wake: GPIO0 HIGH, configured only after ESP32 startup because GPIO0 is a strapping pin.
- PPS: GPIO17 input, rising edges counted by polling.
- Modem DTR GPIO7 LOW and power-save GPIO42 HIGH. No PWRKEY or RESET pulse is issued.
- GPIO21 / RELAY_CTRL remains LOW/OFF before peripheral initialization and throughout the diagnostic.
- NMEA parser validates checksums and parses GGA/RMC. A valid fix is reported only when GGA fix quality and coordinates are valid and a fresh active RMC sentence is also present. Stale data is reported as NO_FIX.
- Serial status is printed every 5 seconds, including sentence/checksum counters, PPS count, fix quality, satellites, coordinates, UTC time and date when valid.
- No TinyGPS++ or other additional library dependency was introduced.

## Important hardware routing note

LilyGO documents GPIO48/GPIO45 as shared GPS UART / modem RTS-CTS-associated nets and requires the modem GPS connection to be disconnected from ESP when using the external GPS shield example. This firmware intentionally uses the vendor GPS UART mapping. Do not enable modem hardware flow control on those nets. The exact board solder-pad configuration is not proven by the supplied photo; this remains a hardware routing qualification item before interpreting a missing NMEA stream as an L76K fault.

## Validation boundary

- Source implementation: committed.
- PlatformIO build: NOT RUN by the repository integration.
- ESP-USB upload: NOT RUN.
- Indoor NMEA reception: NOT TESTED.
- Outdoor GNSS fix / TTFF: NOT TESTED.
- PPS operation: NOT TESTED.
- Modem AT responsiveness after GNSS session: NOT TESTED.
- No claim of GNSS functional PASS is made.

## Vendor references

- [LilyGO external GPS shield example](https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series/blob/main/examples/S3_StandardSeries_External_GPS_Shield/S3_StandardSeries_External_GPS_Shield.ino)
- [LilyGO T-A7670X-S3 Standard pin guide](https://github.com/Xinyuan-LilyGO/LilyGo-Modem-Series/blob/main/docs/en/esp32s3/a7670x-s3-standard/README.MD)
