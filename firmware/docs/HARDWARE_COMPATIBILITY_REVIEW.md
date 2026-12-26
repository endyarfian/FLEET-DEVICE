# Hardware Compatibility Review — Carrier Rev 1.2D + LilyGO T-A7670X-S3 Standard

**Status:** Review required before peripheral drivers are enabled  
**Scope:** Firmware-side compatibility assessment only. This document does not change hardware-design files.

## 1. Why this review exists

The carrier-board netlist assigns ESP32-S3 GPIOs to the TFT, keypad, fingerprint sensor, RTC, sensing inputs, and relay command. The LilyGO T-A7670X-S3 Standard also uses ESP32-S3 GPIOs for its modem, GPS interface, QWIIC I2C, SD socket, and optional camera interface.

A GPIO appearing in both designs is not automatically safe. It may be:
- a hard electrical conflict because both boards connect different signals to the same net;
- a conditional conflict when an optional onboard peripheral is populated or connected;
- a shared bus that needs a verified topology;
- a pin that is only software-reserved and may be reusable after checking the actual board revision.

Do not initialize a peripheral based only on the carrier netlist.

## 2. Known LilyGO Standard pin allocations

According to the LilyGO T-A7670X-S3 Standard documentation:

| Function | GPIO |
|---|---:|
| Modem UART TX/RX | 4 / 5 |
| Modem RING / DTR | 6 / 7 |
| Modem PWRKEY | 46 |
| GPS UART RX/TX | 48 / 45 |
| GPS PPS | 17 |
| GPS shield wake | 0 (external GPS variant only) |
| QWIIC I2C SDA/SCL | 3 / 2 |
| SD SCK / MISO / MOSI / CS | 12 / 13 / 11 / 10 |
| Power-save control | 42 |
| Optional camera interface | GPIO 1, 9, 14–16, 21, 35–41, 47, etc. |

The optional camera GPIOs may be repurposed only when the camera is not used and the exact module revision confirms no other connected load.

## 3. Carrier-to-module overlap review

| GPIO | Carrier function | LilyGO function | Assessment |
|---:|---|---|---|
| 1 | IGNITION sense | Camera SIOD | Conditional camera overlap; camera must remain unused and its power/interface state must be checked |
| 2 | RTC SDA | Fixed QWIIC SCL | **High-priority conflict.** Verify actual QWIIC connection and board schematic; do not start RTC test yet |
| 9 | Buzzer driver | Camera VSYNC | Conditional camera overlap; camera must remain unused |
| 11 | Fingerprint UART RX | SD MOSI | Conditional SD overlap; do not use SD socket while fingerprint UART owns this pin |
| 12 | Fingerprint UART TX | SD SCK | Conditional SD overlap; do not use SD socket while fingerprint UART owns this pin |
| 13 | RTC SCL | SD MISO | Conditional SD overlap; do not use SD socket while RTC owns this pin |
| 14–16 | TFT CS / RESET / DC | Camera interface | Conditional camera overlap; verify camera is absent/disabled |
| 21 | Relay K1 command | Camera XCLK | Conditional camera overlap; camera must remain unused; relay remains OFF during diagnostics |
| 35–40 | TFT / keypad signals | Camera interface | Conditional camera overlap; verify camera is absent/disabled |
| 41 | BYPASS sense | Camera SIOC | Conditional camera overlap; verify camera is absent/disabled |
| 43 | TFT MISO | Not listed in the Standard pin allocation table | Verify carrier/module revision and header routing |
| 45 / 48 | Not allocated by carrier mapping | GPS UART RX/TX; RTS/CTS pads may be associated | Reserve for GPS/modem interface |
| 46 | Not allocated by carrier mapping | Modem PWRKEY | Reserve for modem power sequencing |
| 47 | Keypad BACK | Camera Y4 | Conditional camera overlap; verify camera is absent/disabled |

The carrier also uses GPIO1 and GPIO41 for optocoupler sensing. These are not safe to repurpose for camera control when the carrier is connected.

## 4. Important RTC/QWIIC issue

The carrier mapping currently specifies:
- RTC SDA = GPIO2
- RTC SCL = GPIO13

LilyGO documents QWIIC I2C as:
- SDA = GPIO3
- SCL = GPIO2
- QWIIC I2C pins are fixed to I2C use.

Therefore GPIO2 has two documented roles in the combined design: carrier RTC SDA and LilyGO QWIIC SCL. This must be resolved from the exact LilyGO schematic and physical carrier/module interconnection before RTC firmware is written or powered.

Do not silently change the carrier pin assignment in firmware. Any change to the carrier wiring or PCB belongs in the hardware design review and requires explicit approval.

## 5. Modem and GPS variant gate

The product family has multiple modem SKUs:
- A7670E-FASE (H800): built-in GPS/GNSS.
- A7670SA-FASE (H801): built-in GPS/GNSS.
- A7670E-LASE (H800-01): no built-in GPS/GNSS.
- A7670SA-LASE (H801-01): no built-in GPS/GNSS.
- A7670G-LLSE (H799): no internal GPS; H799 GPS version uses external Quectel L76K and LilyGO's `S3_StandardSeries_External_GPS_Shield` example.
- A7670G-LLSE (H799-01): no GPS module option.

The operator has identified the installed modem SKU as **H799**. The selected GNSS architecture is therefore external L76K, not modem-internal GNSS. Physical presence/marking of the L76K and antenna connection still require visual verification; H799-01 must not be treated as equivalent.

Before GPS test firmware is enabled, identify the actual modem SKU using module label/order record and `AT+SIMCOMATI`. Do not assume that a GNSS antenna connector means the modem has a GNSS receiver.

For H799, follow LilyGO's `S3_StandardSeries_External_GPS_Shield` example only; the vendor says other GPS examples are not applicable. The example uses a separate GPS UART and GPS shield wake pin, not the modem-internal GNSS AT-command path. LilyGO documents GPS UART GPIO48/45, PPS GPIO17 and external shield wake GPIO0. GPIO48/45 are also associated with modem RTS/CTS pads; inspect the actual PCB revision and solder bridges before enabling either interface. The vendor example notes the modem GPS connection must be disconnected from the ESP for this shield example. Do not apply internal-GNSS antenna-power AT commands to the external L76K path unless a separate vendor instruction for H799 explicitly requires them.

## 6. Required evidence before enabling each peripheral

- Exact LilyGO board model and PCB revision.
- Actual modem SKU / `AT+SIMCOMATI` output.
- Confirmation whether camera and SD are physically installed/used.
- Carrier connector and signal continuity checks.
- Voltage-level checks with logic GND reference.
- Confirmation that no two active drivers share one GPIO.
- RTC bus topology and pull-up verification.
- TFT module controller, resolution, interface, and reset/backlight electrical details.
- Fingerprint sensor model, UART level, baud rate, and wake polarity.

## 7. Decision

The initial firmware must remain in safe diagnostic mode. Peripheral tests proceed only after the relevant row in this review is resolved. GPIO21 must remain LOW throughout all tests in this phase; no test may energize the starter relay.
