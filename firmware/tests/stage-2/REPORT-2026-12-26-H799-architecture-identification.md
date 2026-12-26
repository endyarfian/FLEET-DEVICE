# Stage 2 — H799 GNSS Architecture Identification

- Date: 2026-12-26
- Repository: endyar fian/FLEET-DEVICE
- Scope: vendor documentation review and operator-provided modem SKU identification
- Firmware source changes: none
- Hardware-design changes: none
- Build/upload/physical test: not performed

## Result

**GNSS architecture selected: external Quectel L76K. Internal A7670 GNSS is not supported on H799.**

The operator identified the installed modem SKU as **H799** and supplied the official LilyGO T-A7670X-S3 Standard guide.

The official guide maps H799 to A7670G-LLSE, lists no built-in GPS and identifies Quectel L76K as the external GPS option. It explicitly states that H799 GPS orders use the external GPS shield example and that other GPS examples are not applicable. H799-01 is a separate variant without the GPS module option.

## Vendor implementation constraints

- Required example: `examples/S3_StandardSeries_External_GPS_Shield/S3_StandardSeries_External_GPS_Shield.ino`.
- GPS UART: ESP32 GPIO48 / GPIO45.
- GPS PPS: GPIO17.
- External GPS shield wake: GPIO0; LOW = standby, HIGH = operating according to the board guide.
- GPIO48/45 are also associated with modem RTS/CTS pads. The guide describes board solder-pad routing changes for hardware flow control; exact PCB revision and pad topology must be inspected before enabling GPS UART.
- The vendor example explicitly says the modem GPS connection must be disconnected from the ESP for this external-GPS shield example.
- The example's actual `SerialGPS.begin` call uses 9600 baud. Verify the populated L76K's actual output rather than relying on a conflicting nearby comment.
- Do not use internal-GNSS A7670 AT-command examples for H799.
- Do not issue internal-GNSS antenna power configuration commands unless a specific H799 vendor instruction explicitly requires them.

## What is identified vs still unverified

| Item | Status | Evidence |
|---|---|---|
| Modem SKU | IDENTIFIED: H799 | Operator statement |
| Modem model | A7670G-LLSE | Official LilyGO SKU table |
| Internal GNSS | NOT SUPPORTED | Official LilyGO SKU table |
| Intended GNSS option | External Quectel L76K | Official LilyGO SKU table |
| Physical L76K populated on this board | NOT YET VERIFIED | Requires physical inspection |
| GNSS antenna and connector | NOT YET VERIFIED | Requires physical inspection |
| Exact LilyGO PCB revision | NOT YET RECORDED | Operator confirmation needed |
| GPIO48/45 solder-pad topology | NOT YET VERIFIED | Inspect exact board revision |
| Modem AT prerequisite | PENDING | Need repeatable AT and AT+SIMCOMATI evidence |
| GNSS firmware/build/test | NOT STARTED | Deliberately gated |

## Remaining prerequisite before Stage 2 implementation

1. Complete modem AT validation: repeatable `AT`, `ATI` / `AT+SIMCOMATI`, repeated requests, controlled restart and recovery.
2. Record exact LilyGO PCB revision.
3. Physically confirm L76K module marking/population and GNSS antenna connection.
4. Inspect rear solder bridges/pads for GPS UART versus modem RTS/CTS routing.
5. Confirm external shield wake connection and reset/strapping implications for GPIO0.

Until these checks pass, do not initialize GPIO48, GPIO45, GPIO17 or GPIO0, and do not create/enable the Stage 2 GNSS firmware environment.

## Safety

GPIO21 / RELAY_CTRL remains LOW/OFF. OEM starter relay path remains disconnected. No source code, PlatformIO environment, wiring or hardware-design files were changed.
