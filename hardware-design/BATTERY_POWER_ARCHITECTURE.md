# Battery & power architecture — FLEET DEVICE carrier Rev 1.2D (external BMS removed, 2026-12-25)

## 1. Decision
- **The external 1S BMS strip (U2, DW01A + FS8205A, footprint `Fleet_Device:BMS_1S_Strip_30x3.7mm`) is removed** from the schematic, PCB and BOM.
- The single 18650 cell sits in the carrier holder **BT1** (Keystone 1042). This holder replaces the LilyGO onboard 18650 holder, which was removed for mechanical reasons.
- **Charging:** LilyGO U6 **CN3165** (unchanged, on the module).
- **Cell protection:** LilyGO U7 **SGM41101** (unchanged, on the module).
- **No other battery may be connected.** The LilyGO onboard holder stays empty or removed, and the LilyGO header pin J1-16 BAT stays DNC.

## 2. LilyGO topology (verified from the official schematic)
Source: LilyGO `T-A7670X-S3-Standard_Rev1.0.pdf` (Xinyuan-LilyGO/LilyGo-Modem-Series, `schematic/standard/`), sheet 3/5 "POWER".

| Node | Connection on the LilyGO |
|---|---|
| BT1 **+** | net **BAT**. It connects to CN3165 BAT/FB (U6 pins 5/8), the BAT_ADC divider R21/R26, and the common pin of **SW3** (K3-1391D). |
| SW3 other pin | net **VBAT**, the system rail. VBAT then feeds VSYS through the D1 power-path MOSFET (VBUS has priority). |
| BT1 **−** | **U7 SGM41101 BATN** (pin 5). |
| U7 PCKN (pin 2) | **GND**. |
| U7 PCKP (pin 1) | BAT through R22 1 kΩ (sense). |

- U7 is a **low-side** protector: the cell's negative terminal reaches the board GND only through U7.
- Consequence: **cell − must never be connected to GND anywhere**, or U7 is bypassed.
- LilyGO README:
  - "Battery Protector": over-charge current 3.6 A, over-discharge current 4.6 A.
  - The protector starts in **ship mode** and must be activated by USB-C (ESP-USB) or solar input after a battery is fitted.

## 3. Carrier topology after the change

```
BT1 + ──VBAT_RAW── J8.1 ═ latching power button ═ J8.2 ──VBAT_PROT──┬── J9.1 ──wire──> LilyGO former BT1 + pad (net BAT)
(carrier holder)                                                    ├── C1 1000 µF + C2 100 nF (at J9)
                                                                    ├── MC34063A boost U3 (+ Rsc, C3/C4)
                                                                    ├── buzzer BZ1, button LED via R3
                                                                    └── TP101 / TP204 (BAT test pads)
BT1 − ──BAT_NEG── J9.2 ──wire──> LilyGO former BT1 − pad (U7 BATN)          (BAT_NEG has NO connection to carrier GND)

Carrier GND = LilyGO GND (J1-2, J2-4, J2-15) = U7 PCKN
```

| J9 pin | Net | Goes to (LilyGO) | Polarity |
|---|---|---|---|
| 1 | VBAT_PROT (cell + after J8) | former BT1 **+** pad (net BAT) | + |
| 2 | BAT_NEG (cell −) | former BT1 **−** pad (U7 BATN) | − |

- **Protection path:** every carrier load is referenced to carrier GND, so its return current flows through LilyGO GND → U7 PCKN → U7 FET → BATN → cell −. The carrier therefore draws **no current that bypasses U7**. The positive side is the cell + in any case, because U7 is low-side.
- **J8 (latching power button) keeps its function.** It is the master battery switch in the cell + line:
  - OFF: the LilyGO has no battery (it still runs from USB) and all carrier loads on VBAT_PROT are unpowered.
  - ON: the cell is connected to the LilyGO BAT node and to the carrier VBAT_PROT loads.
- **LilyGO SW3:** it switches only BAT → VBAT on the module, and the carrier loads sit on BAT (before SW3). Keep SW3 **ON** and use J8 as the master switch. With SW3 OFF and J8 ON, the boost converter and buzzer circuit still draw quiescent current from the cell through U7. K1 stays off because IO21 is unpowered.
- **Charging:** the cell is charged by CN3165 through J9 when J8 is ON and USB-C (or the J7 VBUS extender) is present. With J8 OFF there is no charging; this is unchanged from the previous design.

## 4. Copper on the carrier
- **VBAT_RAW** (BT1 + → J8.1): F.Cu 2.5 mm from BT1+ to the former U2 B+/P+ area, then via (57.0, 89.5) and B.Cu 2.5 mm to J8.1. This is the former BMS_P+ copper, renamed, plus one new 2.5 mm F.Cu link where U2 was.
- **BAT_NEG** (BT1 − → J9.2): F.Cu 2.5 mm from BT1− to (74.5, 92.0), via (72.0, 92.5), then B.Cu 2.5 mm along y = 92.5 to x = 27. The last 3 mm into J9.2 is 1.5 mm wide, to keep 0.4 mm from the J9.1 pad. Battery class clearance 0.4 mm.
  - To make room, 6 GND stitching vias were removed: 5 at y = 92.5 (x 35–45), and the one at (22.5, 92.5) that touched the J9.2 pad.
  - Estimated capacity (IPC-2221, 2 oz, 10 °C rise): ≈ 7.7 A at 2.5 mm and ≈ 5.3 A at 1.5 mm. This is above the 1.5–2 A LTE burst current.
- **J9 cable:** keep the existing recommendation, AWG20/22, < 10 cm.
- **Silkscreen:** J9 now reads "1 BAT+ / 2 BAT-" and J8 pin 1 reads "1 BAT+". The U2 pad labels and the "BMS 1S – NO COPPER UNDER STRIP" note were removed.

## 5. BOM change
| Ref | Before | After |
|---|---|---|
| U2 | BMS_1S_Strip (DW01A + FS8205A, 30 × 3.7 mm, unbranded) | **removed** |
| BT1 | 18650 holder Keystone 1042 | unchanged. Description: "replaces the LilyGO onboard BT1" |
| J9 | B2B-XH-A, VBAT_PROT / GND | unchanged part; **pin 2 = BAT_NEG (cell −)** |
| J8 | B4B-XH-A, pin 1 = BMS_P+ | unchanged part; **pin 1 = VBAT_RAW (cell +)** |

The project has no separate BOM file. The BOM is generated from the schematic fields, which carry the change.

## 6. Not verified / limits (do not read as a safety claim)
- The SGM41101 thresholds (over-charge / over-discharge voltage, short-circuit and over-current trip, delay) were **not** checked against the SGM41101 datasheet. Only the LilyGO README figures (3.6 A / 4.6 A) are quoted.
- **No safety standard or certification** (IEC 62133, UN 38.3, automotive standards) is claimed for the LilyGO protection or this battery arrangement.
- See `REV_1.2D_REVIEW.md` §10 for the items that need bench verification.
