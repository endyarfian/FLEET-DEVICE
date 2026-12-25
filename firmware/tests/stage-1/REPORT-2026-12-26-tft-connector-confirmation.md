# Stage 1 — TFT Connector Label and Order Confirmation

**Date:** 2026-12-26  
**Evidence:** operator confirmation after physical inspection  
**Result:** **CONNECTOR ORDER CONFIRMED — ELECTRICAL QUALIFICATION STILL PENDING**

## 1. Operator-confirmed module pin order

The operator checked both TFT modules and confirmed that the printed pin order is identical:

1. VCC
2. GND
3. CS
4. RST
5. DC
6. SDI
7. SCK
8. LED
9. SDO

This confirmation applies to the two controller module variants under consideration (ST7789 and ILI9341), as reported by the operator.

## 2. Mapping to Main Board Rev 1.2D

| Module label | Meaning from TFT module perspective | Carrier connection |
|---|---|---|
| VCC | Module supply | 3V3 rail (confirm module rating) |
| GND | Ground | GND |
| CS | SPI chip select | GPIO14 |
| RST | Hardware reset | GPIO15 |
| DC | Data/command | GPIO16 |
| SDI | SPI data input to TFT / host MOSI | GPIO35 |
| SCK | SPI clock | GPIO36 |
| LED | Backlight input | GPIO37 carrier backlight net; do not drive yet |
| SDO | SPI data output from TFT / host MISO | GPIO43 |

The GPIO assignments are from the carrier schematic/netlist mapping documented in firmware/docs/HARDWARE_PIN_MAPPING.md. The module connector order above is operator-confirmed; do not confuse the connector order with GPIO numbering.

## 3. What this confirmation establishes

- The physical connector label/order identification task is closed for the two modules inspected.
- Both module variants use the same label order, simplifying the wiring harness and common SPI connector mapping.
- SDI and SDO are interpreted from the display-module perspective: SDI connects to host MOSI; SDO connects to host MISO.

## 4. What remains unverified

This visual pin-label check does not independently establish:
- module VCC operating range or 3.3 V logic tolerance;
- electrical continuity or cable orientation at the carrier;
- whether SDO is actually connected internally/available for readback;
- LED/backlight current requirement, driver topology, or active polarity;
- panel offsets, inversion, RGB/BGR order, rotation or controller initialization behavior.

Do not connect the LED pin directly to an ESP32 GPIO. Keep GPIO37 undriven until the carrier backlight circuitry and safe control method are confirmed.

## 5. Safety and next action

- GPIO21 / RELAY_CTRL remains LOW/OFF.
- OEM starter relay path remains disconnected.
- GPIO37 remains undriven.
- Confirm the exact module model/revision and its supply/logic specifications; inspect the carrier LED/backlight circuit. Then perform a powered-off wiring/continuity review before upload.

**Conclusion:** Connector labels and order are confirmed by the operator for both modules. Electrical compatibility and backlight qualification remain pending; Stage 1 hardware validation is not yet passed.
