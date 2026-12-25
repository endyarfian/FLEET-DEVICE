# Stage 2 — GNSS Preparation Record

- Date: 2026-12-26
- Repository: endyarfian/FLEET-DEVICE
- Scope: documentation and test planning only
- Firmware source changes: none
- Hardware-design changes: none

## Preparation status

**PREPARED; execution BLOCKED pending prerequisites.**

Stage 2 is designated GPS/GNSS validation in the existing hardware test plan. The operational firmware sequence has diverged from the draft numbering: the completed Stage 1 in the repository is TFT, while the draft plan's Stage 1 is modem AT validation. The TFT PASS does not establish modem AT readiness.

## Required prerequisites

1. Record exact LilyGO T-A7670X-S3 PCB revision and modem SKU.
2. Complete modem AT validation: power-up, repeatable `AT`, `ATI` / `AT+SIMCOMATI`, repeated requests and controlled restart/recovery.
3. Positively identify internal GNSS versus external Quectel L76K versus no GNSS.
4. Verify correct GNSS antenna/module, connector, antenna power requirements and any GPS UART / RTS-CTS pin conflict.
5. Use only the vendor-supported GNSS method for the identified SKU.

The repository compatibility review lists multiple A7670 SKU variants with different GNSS capability. No particular variant is assumed in this preparation record.

## Planned validation

- GNSS enable and status response.
- NMEA or parsed location data.
- Outdoor sky-view acquisition and TTFF.
- Coordinate, fix-validity, satellite and timestamp plausibility.
- Loss-of-fix and reacquisition.
- GNSS stop/disable followed by modem AT responsiveness check.

Indoor no-fix alone is not a failure. No MQTT, TLS, backend, geofence, or access-control tests are included.

## Safety

GPIO21 / RELAY_CTRL remains LOW/OFF. OEM starter relay path remains disconnected. No source code, pin assignment, wiring, or hardware-design files were changed.

## Next action

Obtain the exact board revision, modem SKU and `AT+SIMCOMATI` output. Then choose the correct internal-GNSS or external-L76K implementation before creating a Stage 2 PlatformIO environment or enabling GNSS pins.
