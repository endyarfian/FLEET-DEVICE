# Fleet Device Rev 1.2 SMD – Rev B: Ignition & Starter/Bypass sensing

Schematic revision 1.2B. Cost-optimised, minimal-component sensing. **No TVS and no buck converter on the two sense channels, by explicit design choice.**

## Circuit (both channels identical)

| Channel | Path | Output |
|---|---|---|
| IGNITION | J10.1 IGN_IN → F1 T2A → D2 M7 (K) → R24 680R → R25 680R → IGN_OPTO_A → U6.1 (LED anode) · U6.2 (cathode) → GND_VEH | U6.4 collector → IGN_SENSE / IO1, R13 10k to VCC_3V3, C14 100 nF; U6.3 emitter → GND |
| STARTER/BYPASS | STARTER_NO → F2 T2A → D5 M7 (K) → R26 680R → R27 680R → BYP_OPTO_A → U7.1 · U7.2 → GND_VEH | U7.4 → BYPASS_SENSE / IO41, R15 10k to VCC_3V3, C15 100 nF; U7.3 → GND |

Logic: active-LOW. Input absent → GPIO HIGH; input present → GPIO LOW.

Pinout checked against the Lite-On LTV-817 datasheet and the KiCad `Isolator:LTV-817S` symbol graphics: 1 = anode, 2 = cathode, 3 = emitter, 4 = collector. Footprint `Package_DIP:SMDIP-4_W9.53mm`, pads numbered the same way.

Reference designators: R1–R4 are already used (buzzer base, pull-down, button LED, MC34063 sense), so the new resistors are **R24–R27**.

## Removed (verified not used by any other circuit)
U4, U5 (LM2596S-ADJ), D3, D6 (SMBJ30A), D4, D7 (SS34), L1, L2 (68 µH), R8–R11 (feedback), C8–C13 (buck input/output caps), and **R12, R14** (560R opto LED resistors fed from the removed 5 V rails; they are replaced by the 680R pairs). Nets VCC_5V_IGN and VCC_5V_BYPASS are gone. C6/C7 stay (they belong to the MC34063 12.6 V boost).

## New resistors
- MPN: **TA-I RM20JEN681**: RM20 = 2010 rated 3/4 W, J = ±5 %, E = embossed tape, N = normal, 681 = 680 Ω (TA-I RM-series spec TRM-XX0S010E).
- Ratings (TA-I): 0.75 W at 70 °C, linear derating to 0 W at 155 °C; max working voltage 200 V; max overload voltage 400 V; RCWV = √(P·R) = √(0.75 × 680) = 22.6 V.
- Not stocked at JLCPCB/LCSC. Equivalent stocked alternate recorded in fields Alt_MPN/Alt_LCSC: **UNI-ROYAL 201007J0681T4E, C621250** (680 Ω, 2010, 750 mW, ±5 %, 200 V). Its land pattern was **not** checked against the UNI-ROYAL drawing; check it before substituting.
- Footprint: `Resistor_SMD:R_2010_5025Metric`, with pads 1.225 × 2.65 mm, a 3.40 mm gap and 5.85 mm overall. The TA-I recommended land pattern for RM20 (page 11, drawing read) is gap a = 3.3–3.7, overall b = 5.7–6.5 and pad width c = 2.3–3.5 mm. **All three dimensions are inside the TA-I ranges.**

## Calculations
IF = (Vin − VF(M7) − VF(LED)) / 1360 Ω. VF are typical values read from the curves: M7 ≈ 0.6–0.7 V at 3–20 mA (reported from the datasheet curve); LTV-817 Fig. 4 ≈ 1.0 V at 1 mA up to 1.2 V at 20 mA. The worst case uses R ±5 %, VF(M7) ±0.1 V and VF(LED) +0.15 / −0.1 V.

| Vin | IF min / typ / max (mA) | P per 680R typ / max (mW) | P total max (mW) |
|---|---|---|---|
| 6 V | 2.8 / 3.2 / 3.5 | 7 / 8 | 16 |
| 9 V | 4.9 / 5.3 / 5.8 | 19 / 21 | 43 |
| 12 V | 7.0 / 7.5 / 8.1 | 38 / 42 | 84 |
| 14.4 V | 8.6 / 9.3 / 9.9 | 58 / 63 | 126 |
| 24 V | 15.3 / 16.3 / 17.3 | 180 / 193 | 386 |
| 28.8 V | 18.7 / 19.8 / 21.0 | 266 / 284 | 569 |
| 4.5 V (cold crank) | 1.8 / 2.1 / 2.3 | 3 / 4 | 7 |

**Margins at 28.8 V (worst case: 21 mA, 0.28 W per resistor, 13.6 V across each):**
- LTV-817 IF max 50 mA (datasheet Fig. 1: flat to 55 °C, then derating linearly to about 10 mA at 110 °C). Margin is ×2.4 up to 55 °C, ×1.34 at 85 °C, and reaches **×1.0 at about 95 °C ambient**. Above about 95 °C (sustained 28.8 V) the LED exceeds its derated rating.
- LED power: 21 mA × 1.2 V ≈ 25 mW, against 70 mW max.
- 680R: 0.28 W against 0.75 W (37 %); 0.62 W at 85 °C (46 %); 0.53 W at 95 °C (54 %). Estimated hot-spot rise ≈ 0.28 W × (85 K / 0.75 W) ≈ 32 K.
- Voltage per resistor: 13.6 V against an RCWV of 22.6 V and 200 V max working.
- M7: 21 mA against 1 A IF(AV); VRRM 1000 V, which blocks reverse polarity completely. The opto LED (VR max 6 V) therefore never sees reverse voltage.

**Output side:**
- Required collector current: (3.3 − 0.2) / 10 kΩ + 3.3 V / ≈45 kΩ (ESP32 internal pull-up) ≈ **0.38 mA**.
- LTV-817S-TA1-C is rank C: CTR 200–400 % at IF = 5 mA, VCE = 5 V, giving ≥ 10 mA at IF = 5 mA. The forced CTR needed is 7.8 % at 9 V, 5.5 % at 12 V and 2.1 % at 28.8 V, so there is a very large margin even after LED ageing. VCE(sat) ≤ 0.2 V is specified at IF = 20 mA, IC = 1 mA (forced CTR 5 %), which is comparable to this operating point.
- **Below about 9 V input, IF is under the 5 mA CTR test point.** At 6 V (≈ 2.8–3.5 mA) the forced CTR needed is about 13.5 %, and the typical CTR-vs-IF curve (Fig. 5) still gives about 80 % of the 5 mA value. This is *typical* behaviour, **not datasheet-guaranteed**: verify ignition/crank detection at 4.5–6 V on the bench (hot and cold) before relying on it.
- Isolation: the new vehicle-side copper is ≥ 6.5 mm from the nearest logic-side copper (the GND zone), against the ≥ 3 mm creepage target.

## Protection limits: MUST be read with this revision
- Intended for **nominal 12 V and 24 V signal detection under normal operating conditions** only.
- **Not qualified** to ISO 7637-2 or ISO 16750-2 transient immunity. **Load-dump survival is not guaranteed.**
- D2/D5 (M7) give **series reverse-polarity protection only**, not load-dump or surge protection.
- The 680R pairs limit normal LED current but do not guarantee survival of arbitrary vehicle transients. At 50 V: IF ≈ 37 mA and 0.9 W per resistor (over rating). An unsuppressed 12 V load dump (≈ 87–101 V) gives ≈ 66–76 mA and 2.8–3.7 W per resistor; a 24 V load dump (≈ 150–200 V) gives ≈ 115–153 mA and 8–15 W per resistor. Short-time overload in the TA-I spec is 2.5 × RCWV = 56 V per resistor for 2–5 s. **Damage is likely.**
- F1/F2 (T2A) **do not protect the LED or the resistors**: fault currents in this path are tens of mA, far below 2 A. The fuses only protect the vehicle harness if the board-side wiring shorts.
- Suggested hardening if field use needs it (not fitted in this revision): a TVS or MOV at the input, and a resistor across the LED (e.g. 4.7–10 kΩ) to shunt harness leakage/pickup so a floating input reads HIGH.

## Files
- Schematic sheets: `Fleet_Device_Carrier_SMD_2Layer.kicad_sch`, `power.kicad_sch`, `sense_relay.kicad_sch`, `mcu.kicad_sch` (rev field 1.2B only). `keypad.kicad_sch` is unchanged.
- Board: `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb`. KiCad 10 DRC with schematic parity: 0 errors, 0 unconnected, 0 parity. The warnings already existed: 1 dangling 2.5 mm VCC_3V3 stub at (123.5, 46.5), plus silkscreen warnings.
- `Fleet_Device_Schematic_Rev1.2B_SMD.pdf`, `Fleet_Device_Carrier_SMD_2Layer.net`, `renders/Fleet_Carrier_SMD_RevB_top.png`, `renders/RevB_sensing_area.png`.
- Pre-Rev-B backup: `drafts/pre-RevB-20261218-1045/`.
- The older `renders/Fleet_Carrier_SMD_*.png`, `3D/*.step` and `Fleet_Device_Schematic_Rev1.2_SMD.pdf` show the pre-Rev-B design.

## BT2 coin-cell holder change (after Rev B sensing)
> **SUPERSEDED (Rev 1.2D):** BT2 is a **CR2032 THT holder** (`Fleet_Device:BatteryHolder_CR2032_Generic_P20.0mm`, pads Ø3.0/1.5 mm at 20.0 mm pitch, placed at (91.3, 84.5) rot 180). The CR1220 / Lianxin BS-1220-2 SMD description below is historical only and does not describe the current board. See `REV_1.2D_REVIEW.md`.

- BT2: Keystone 3000 (THT) → **Lianxin BS-1220-2 SMD (XDCR-1220-006, LCSC C7498147)**, CR1220.
- New footprint `Fleet_Device:BatteryHolder_Lianxin_BS-1220-2_CR1220_SMD`, drawn from the Lianxin drawing (2023-12-25):
  two 4.5 × 2.3 mm pads, inner edges −5.9 / +6.3 mm from the cell centre (12.2 mm gap, 21.2 mm overall),
  2 × Ø1.2 mm locating holes at −3.7 / +3.8 mm. Pad 1 = + (Terminal-2, top clip) → RTC_VBAT (U8 pin 14), pad 2 = − (Terminal-1) → GND.
- Placed at (28.5, 86.5) rotated 90°, so the + pad is at the top. RTC_VBAT is re-routed to the + pad and stitching vias were removed from under the holder.
  C1 was moved 0.8 mm right (to x = 42.8) to clear the courtyard. The holder body is 1.15 mm inside the board edge.
- No 3D model is assigned to this footprint.
