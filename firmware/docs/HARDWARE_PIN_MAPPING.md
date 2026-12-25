# FLEET DEVICE — Hardware Pin Mapping

**Status:** Draft 0.1 — schematic/netlist-derived  
**Hardware baseline:** Main Board Rev 1.2D, sensing Rev B.1; Keypad Sub-PCB Rev 1.4  
**Target module:** LilyGO T-A7670X-S3 Standard (ESP32-S3)  
**Source of truth:** `hardware-design/Fleet_Device_Carrier_SMD_2Layer.net`, `hardware-design/CONTACT_PAD_PINOUT.md`, and `hardware-design/Keypad_SubPCB/KEYPAD_README.md`.

> This document records connections that are explicitly present in the current hardware design. It does not assume unconnected ESP32 pins are available. Pin assignments must be rechecked against the exact LilyGO module revision and its onboard modem/peripheral wiring before those interfaces are initialized in firmware.

## 1. Confirmed carrier-board GPIO assignments

| Function | ESP32-S3 GPIO | Hardware net / connector | Direction at ESP32 | Active level / notes |
|---|---:|---|---|---|
| IGNITION sense | GPIO1 | `IGN_SENSE`, J1 pin 3, TP202 | Input | Active LOW: about 3.3 V = ignition OFF; <=0.4 V = ignition ON |
| BYPASS / starter-feed sense | GPIO41 | `BYPASS_SENSE`, J2 pin 7, TP203 | Input | Active LOW: about 3.3 V = STARTER_NO dead; <=0.4 V = STARTER_NO live |
| Relay K1 command | GPIO21 | `RELAY_CTRL`, J2 pin 14, TP201 | Output | HIGH ≈ 3.3 V commands relay ON; LOW / high impedance = OFF. Hardware pull-down keeps relay command inactive during reset |
| Keypad UP | GPIO38 | `BTN_1_UP_IO38`, J2 pin 10, J4 pin 1 | Input | Active LOW; use INPUT_PULLUP |
| Keypad DOWN | GPIO39 | `BTN_2_DOWN_IO39`, J2 pin 9, J4 pin 2 | Input | Active LOW; use INPUT_PULLUP |
| Keypad OK | GPIO40 | `BTN_3_OK_IO40`, J2 pin 8, J4 pin 3 | Input | Active LOW; use INPUT_PULLUP |
| Keypad BACK | GPIO47 | `BTN_4_BACK_IO47`, J1 pin 4, J4 pin 4 | Input | Active LOW; use INPUT_PULLUP |
| Buzzer driver | GPIO9 | `BUZZER_IO9`, J1 pin 6 | Output | Drives transistor Q1; determine active polarity from circuit before implementing tone/beep logic |
| Fingerprint UART — ESP TX | GPIO12 | `FP_RXD_IO12`, J1 pin 14, J6 sensor RXD | UART TX | ESP32 TX to R503 RXD |
| Fingerprint UART — ESP RX | GPIO11 | `FP_TXD_IO11`, J1 pin 13, J6 sensor TXD | UART RX | ESP32 RX from R503 TXD |
| Fingerprint wake | GPIO44 | `FP_WAKE_IO44`, J2 pin 2, J6 wake | Output / control | Confirm R503 wake polarity and timing from sensor documentation before enabling |
| RTC SDA | GPIO2 | `RTC_SDA_IO2`, J2 pin 5, U8 DS3231M | I²C SDA | Shared I²C bus only with devices actually connected to these nets |
| RTC SCL | GPIO13 | `RTC_SCL_IO13`, J1 pin 15, U8 DS3231M | I²C SCL | Shared I²C bus only with devices actually connected to these nets |
| TFT chip select | GPIO14 | `TFT_CS_IO14`, J1 pin 5, J3 | Output | SPI display |
| TFT reset | GPIO15 | `TFT_RST_IO15`, J2 pin 11, J3 | Output | Reset polarity/timing depends on display module |
| TFT data/command | GPIO16 | `TFT_DC_IO16`, J2 pin 12, J3 | Output | SPI display |
| TFT MOSI | GPIO35 | `TFT_MOSI_IO35`, J1 pin 8, J3 | SPI MOSI | Display data |
| TFT SCK | GPIO36 | `TFT_SCK_IO36`, J1 pin 7, J3 | SPI clock | Display clock |
| TFT backlight | GPIO37 | `TFT_BL_IO37`, J2 pin 13, J3 | Output / PWM candidate | Verify backlight driver polarity and current path before PWM setup |
| TFT MISO | GPIO43 | `TFT_MISO_IO43`, J2 pin 1 | SPI MISO | Confirm whether the selected display actually requires MISO |

## 2. Connector-level reference

### J1 — LilyGO left header

| J1 pin | Connected function |
|---:|---|
| 1 | 3V3 |
| 2 | GND |
| 3 | IGNITION sense — GPIO1 |
| 4 | Keypad BACK — GPIO47 |
| 5 | TFT CS — GPIO14 |
| 6 | Buzzer — GPIO9 |
| 7 | TFT SCK — GPIO36 |
| 8 | TFT MOSI — GPIO35 |
| 9–12 | No-connect in current netlist |
| 13 | Fingerprint UART: ESP RX — GPIO11 |
| 14 | Fingerprint UART: ESP TX — GPIO12 |
| 15 | RTC SCL — GPIO13 |
| 16 | No-connect in current netlist |

### J2 — LilyGO right header

| J2 pin | Connected function |
|---:|---|
| 1 | TFT MISO — GPIO43 |
| 2 | Fingerprint wake — GPIO44 |
| 3 | 3V3 |
| 4 | GND |
| 5 | RTC SDA — GPIO2 |
| 6 | No-connect in current netlist |
| 7 | BYPASS / starter-feed sense — GPIO41 |
| 8 | Keypad OK — GPIO40 |
| 9 | Keypad DOWN — GPIO39 |
| 10 | Keypad UP — GPIO38 |
| 11 | TFT reset — GPIO15 |
| 12 | TFT DC — GPIO16 |
| 13 | TFT backlight — GPIO37 |
| 14 | Relay K1 command — GPIO21 |
| 15 | GND |
| 16 | VBUS_CHG (carrier USB-C extender path; not a GPIO) |

### J3 — TFT connector

The carrier netlist connects the TFT signals listed above to J3. Confirm the physical pin order and the exact TFT module revision against the connector drawing before assembling the cable.

### J4 — Keypad connector

J4 is the unchanged JST XH 5-pin connection to Keypad Sub-PCB Rev 1.4.

| J4 pin | Signal | ESP32-S3 GPIO |
|---:|---|---:|
| 1 | UP | GPIO38 |
| 2 | DOWN | GPIO39 |
| 3 | OK | GPIO40 |
| 4 | BACK | GPIO47 |
| 5 | GND | — |

Each key shorts its signal to GND. The carrier includes 100 nF debounce capacitors; firmware should still implement software debounce.

### J6 — R503 fingerprint connector

The carrier netlist shows 3V3, GND, UART and wake connections. The connector is not a generic spare UART: reserve GPIO11/GPIO12/GPIO44 for the fingerprint subsystem.

## 3. Diagnostic pads

All readings below are referenced to logic GND (TP102 or TP205), **not** vehicle ground.

| Test point | Net | Expected meaning |
|---|---|---|
| TP201 | RELAY_CTRL | ≈0 V = relay command OFF; ≈3.3 V = relay command ON |
| TP202 | IGN_SENSE | ≈3.3 V = ignition OFF; <=0.4 V = ignition ON |
| TP203 | BYPASS_SENSE | ≈3.3 V = STARTER_NO dead; <=0.4 V = STARTER_NO live |
| TP101 / TP204 | VBAT_PROT | Protected 1S battery rail, 3.0–4.2 V while powered |
| TP102 / TP205 | GND | Logic ground reference |
| TP103 | VCC_3V3 | 3.3 V logic supply |
| TP206 | VBOOST_12V6 | ≈12.6 V boost rail for K1 coil only; never connect to an ESP32 GPIO |

**Important BYPASS interpretation:** GPIO41 senses the optocoupler output from STARTER_NO, not the upstream key START request at STARTER_COM. A LOW on GPIO41 while GPIO21 is commanded ON means the starter feed is live through K1. A LOW while GPIO21 is OFF indicates the emergency bypass path has energised STARTER_NO. Firmware must evaluate GPIO41 together with the relay command state.

## 4. Interfaces not yet assigned in this document

| Subsystem | Current status | Required action |
|---|---|---|
| A7670X modem UART / control | Onboard to the LilyGO T-A7670X-S3 module; carrier netlist does not describe its internal module connections | Confirm exact LilyGO board revision, vendor pin definitions and Arduino/PlatformIO integration. Do not allocate GPIOs by guess |
| GPS | Provided by the modem/module architecture; no separate GPS GPIO assignment in carrier netlist | Confirm modem GNSS command/API path and antenna arrangement |
| IMU / BNO085 | No confirmed connection in the current carrier netlist | Treat as not connected until the hardware design is updated or an actual connection is documented |
| External service UART | No TX/RX maintenance pads are provided on the carrier | Flash and use serial console through the LilyGO USB-C port |
| USB native interface | LilyGO USB-C; ESP32-S3 native USB uses GPIO19/GPIO20 | Do not repurpose these pins without checking USB/board configuration |
| Unused J1/J2 header positions | Explicit no-connect in current netlist | Not automatically available; verify module onboard routing and strapping constraints first |

## 5. Firmware safety rules derived from the circuit

1. Configure GPIO21 as output with the OFF state established as early as possible. The hardware pull-down is the reset-state safeguard; firmware must not issue a relay-ON pulse during boot.
2. Never treat GPIO41 as a direct key-START input. It reports whether STARTER_NO is electrically live.
3. IGNITION and BYPASS inputs are active-low optocoupler outputs. Use explicit names such as `ignitionActive()` and `starterFeedLive()`; avoid ambiguous names like `startButtonPressed()`.
4. Keypad inputs are active-low and share GND. Use pull-ups and non-blocking debounce.
5. Do not connect vehicle-side GND_VEH to logic GND for debugging. Observe the galvanic isolation barrier and the test-pad safety instructions.
6. TP206 is a 12.6 V power node, not a logic test point.
7. The relay switches the OEM starter relay coil circuit only; it does not switch starter-motor or solenoid current.
8. Firmware cannot compensate for absent hardware connections. GPS/modem/IMU features remain unimplemented until their exact interfaces are verified.

## 6. Source files and verification status

| Source | Use |
|---|---|
| `hardware-design/Fleet_Device_Carrier_SMD_2Layer.net` | Main Board connector pin-to-net mapping |
| `hardware-design/CONTACT_PAD_PINOUT.md` | GPIO1, GPIO21, GPIO41 diagnostic-pad functions and electrical levels |
| `hardware-design/Keypad_SubPCB/KEYPAD_README.md` | Keypad Rev 1.4 J4 pin order and active-low operation |
| `hardware-design/REV_1.2D_REVIEW.md` | Starter relay topology and hardware limitations |

This mapping is **schematic/netlist-derived, not yet bench-verified**. Before firmware release, verify every used GPIO against the exact T-A7670X-S3 Standard board schematic and perform continuity/voltage checks on the assembled carrier.
