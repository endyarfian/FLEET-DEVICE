# Fleet Keypad Sub-PCB — Rev 1.3 (Prototype RC, 2026-12-25)

Project: `Keypad_SubPCB/Fleet_Keypad_SubPCB.kicad_pro` (separate KiCad project, KiCad 10.0.8).
Function: 2 × 2 navigation keypad (UP / DOWN / OK / BACK) for the FLEET DEVICE carrier board, connected to carrier **J4** (JST XH 5P, unchanged).
Previous revision: 1.2 (onboard JST XH header, 67 × 58 mm, M3). Backup of the 1.2 files: `drafts/backup-before-keypad-rc-20261225/`.

Status: **prototype release candidate — geometry checked in KiCad (ERC/DRC clean, 3D models aligned). Not yet checked against an enclosure model and not built.**

---

## 1. What changed from Rev 1.2

| Item | Rev 1.2 | Rev 1.3 |
|---|---|---|
| Board connector | KP_J1 = JST B5B-XH-A (male header on the keypad) | KP_J1 = 5 solder-wire pads (no connector on the keypad) |
| Cable | XH-to-XH harness | AWG26 wires soldered to KP_J1; JST **XHP-5** housing (female) on the far end, plugs into carrier J4 |
| Board size | 67.0 × 58.0 mm | **38.0 × 49.5 mm** (−51 % area) |
| Mounting | 4 × M3, Ø3.2 mm holes at the corners | **4 × M2.5, Ø2.7 mm NPTH**, outside the keycap outline |
| Strain relief | none | 2 × Ø3.0 mm NPTH cable-tie holes (KP_TIE1/KP_TIE2) |
| Switch pitch | 19.05 mm (1u) | 19.05 mm (1u), unchanged |
| Tracks | 0.5 mm signal, GND pour F.Cu + B.Cu, 1 via | 0.5 mm signal, GND pour F.Cu + B.Cu, no vias |
| 3D | placeholder `SW_Cherry_MX_with_XDA_1u.wrl` | repository models: Outemu MX switch + DSA 1u keycap (§6) |

Unchanged: switch count and layout (2 × 2), net names, pin assignment, signal polarity (active-low to GND), footprint of the switches (`Button_Switch_Keyboard:SW_Cherry_MX_1.00u_PCB`), carrier board (no file of the main board was modified).

## 2. Wire pinout (KP_J1 → carrier J4, 1:1)

| KP_J1 pad | Net | Function | XHP-5 pin | Carrier J4 pin | ESP32-S3 | Silkscreen (rear) |
|---|---|---|---|---|---|---|
| 1 (square pad) | BTN_1_UP | UP / PREV | 1 | 1 | IO38 | UP |
| 2 | BTN_2_DOWN | DOWN / NEXT | 2 | 2 | IO39 | DN |
| 3 | BTN_3_OK | OK / ENTER | 3 | 3 | IO40 | OK |
| 4 | BTN_4_BACK | BACK / CANCEL | 4 | 4 | IO47 | BK |
| 5 | GND | switch common | 5 | 5 | GND | GND |

- Each switch connects its BTN net to GND when pressed. Pull-ups (INPUT_PULLUP) and the 100 nF debounce capacitors C_BTN1–4 remain on the carrier at J4; the keypad has no passives.
- Polarity: pin 1 of the XHP-5 housing (marked ▲ on the housing) must carry the UP wire, pin 5 GND. Wiring pin *n* of KP_J1 to contact *n* of the housing reproduces the Rev 1.2 interface exactly. A reversed harness would put GND on IO38 and BTN_4 on GND — not damaging (all signals are 3.3 V logic / GND, no supply on the cable), but the keys would read wrongly.
- Front silkscreen: "J1 WIRES: 1 UP 2 DN 3 OK 4 BK 5 GND"; rear silkscreen: per-pad labels and "KEYPAD J1 -> MAIN J4 (XHP-5), TIE WIRES".

## 3. Cable specification

| Item | Specification | Source / status |
|---|---|---|
| Housing (cable end) | JST **XHP-5** (2.50 mm, 5 way) | Mates with carrier J4 B5B-XH-A |
| Contacts | JST **SXH-001T-P0.6** (or SXH-002T-P0.6), 5 pcs | JST XH datasheet: AWG 28–22, insulation OD 0.9–1.9 mm |
| Wire | **AWG26** stranded, 5 conductors, ≥ 60 °C rated (UL1007 or equivalent) | Chosen; within the contact range and the keypad pad drill |
| Length | **PENDING** — set from the enclosure layout. Existing carrier note: harness < 30 cm | Must be confirmed with the enclosure |
| Colour code (suggestion) | 1 UP, 2 DN, 3 OK, 4 BK = distinct colours; 5 GND = black | Not mandatory |

Crimp the contacts with a JST-compatible crimper (WC-110 or equivalent); do not solder the XH contacts.

## 4. Assembly and strain relief

1. Strip ≈ 2.5 mm, pre-tin the wire.
2. **Insert each wire from the rear (B side)** into its KP_J1 hole (Ø0.7 mm drill, Ø1.7 mm pad, 4.0 mm pitch) and solder on the front (switch side). Keep the solder fillet low: the pad row (y = 62.75 mm) lies 0.6 mm inside the outline of the lower keycaps, whose skirt is ≥ 7.2 mm above the PCB even when pressed, so a normal fillet (< 1 mm) does not touch anything. No wire insulation may run on the front side.
3. Dress the bundle along the rear towards the lower edge and fix it with **one 2.5 mm cable tie** through KP_TIE1 and KP_TIE2 (Ø3.0 mm NPTH at (29.6, 66.5) and (48.4, 66.5), 18.8 mm apart). The strap crosses the front between the two holes, 3.1 mm below the keycap outline and clear of the switches. Alternatively, use one tie per hole wrapped round the lower board edge (holes are 3.0 mm from the edge).
4. The tie, not the solder joints, must take any pull on the cable. Leave a small service loop between the tie and the pads.
5. Install the switches (5-pin PCB-mount MX, soldered) before the wires if a switch has to sit flat on the board; the wire pads are not under any switch body.

Troubleshooting: every BTN net can be probed at its KP_J1 pad on the rear, and at the switch pins.

## 5. Mechanical data

Board origin in the KiCad file: outline (20.0, 20.0) → (58.0, 69.5) mm.

| Feature | Position (KiCad mm) | Size |
|---|---|---|
| Outline | 38.0 × 49.5 mm, 1.6 mm FR-4, 2 layers | |
| Key field centre | (39.0, 44.75) | 2 × 2 at 19.05 mm pitch |
| Switch centres SW1 / SW2 / SW3 / SW4 | (29.475, 35.225) / (48.525, 35.225) / (29.475, 54.275) / (48.525, 54.275) | MX 14 × 14 mm housing |
| M2.5 holes KP_H1–H4 | (23.25, 23.0), (54.75, 23.0), (23.25, 66.5), (54.75, 66.5) — 31.5 × 43.5 mm pattern | Ø2.7 mm NPTH (`MountingHole:MountingHole_2.7mm_M2.5`) |
| Cable-tie holes KP_TIE1/2 | (29.6, 66.5), (48.4, 66.5) | Ø3.0 mm NPTH (`Fleet_Keypad:CableTie_Hole_NPTH_3.0mm`) |
| Wire pads KP_J1 1–5 | y = 62.75, x = 31 / 35 / 39 / 43 / 47 | Ø1.7 pad, Ø0.7 drill |

Mounting-hole clearances (checked in KiCad):
- Hole centre to board edge: 3.25 mm (x), 3.0 mm (y); drill edge to board edge 1.9 / 1.65 mm.
- A Ø5.0 mm washer (ISO 7089 M2.5) or a Ø4.5–5.0 mm screw head stays on the board and 0.6 mm outside the keycap outline in plan view; vertically the keycap skirt is ≥ 7.2 mm above the PCB, against ≤ 2 mm for an M2.5 pan/button head.
- Screw head to nearest switch housing: ≥ 2.7 mm. To the nearest cable-tie hole: 6.35 mm centre-to-centre.
- No copper within the DRC hole clearance (copper pours are cleared by the zone rules; DRC clean).

Heights (from the 3D models; PCB top = 0):

| Item | Height |
|---|---|
| Switch top housing | 10.95 mm |
| Switch stem top (released) | 14.96 mm |
| Keycap seat (skirt bottom, released) | 11.25 mm |
| **Keycap top (released)** | **≈ 19.5 mm** |
| Keycap skirt bottom, fully pressed (4 mm travel) | ≈ 7.25 mm |
| Switch pins below the PCB bottom | ≈ 1.7 mm (plus solder) |
| Rear: wire joints + AWG26 bundle + tie head | ≈ 3–4 mm, PENDING enclosure check |

Keycap spacing: 18.20 mm caps on a 19.05 mm pitch leave **0.85 mm** between caps; the keycap pair spans 37.25 mm inside the 38.0 mm board, so the caps do not overhang the board edge.

## 6. 3D models used (from the repository `3D` folder)

| Part | Model file | Placement in KiCad |
|---|---|---|
| MX switch | `3D/outemu-mx-switch-1.snapshot.2/mxstp.stp` (Outemu MX) | offset (−2.54, −5.08, 5.85) mm, rotation (0, 0, 0) |
| Keycap | `3D/Keycaps DSA/Keycaps DSA 1u.step` (DSA 1u) | offset (−2.54, −5.08, 11.25) mm, rotation (−90, 0, 0) |

Paths are stored as `${KIPRJMOD}/../3D/...`. The offsets move the model origin (switch centre) from the footprint origin (pin 1) to the switch centre. Checks done on the models (FreeCAD measurement + KiCad renders):
- Switch: centre post Ø3.85 mm at (0, 0), pins at (−3.81, +2.54) and (+2.54, +5.08) mm relative to centre — match the footprint; housing seat at model z = −5.85 → offset +5.85 places it on the PCB.
- Keycap: model is Y-up, 18.20 × 18.20 × 8.22 mm, stem socket ≈ 4.7 mm deep. KiCad applies the rotation as the inverse transform, so (−90, 0, 0) turns the model's +Y to board +Z (upright). Seat height 11.25 mm = stem shoulder of the Outemu model.
- Renders: `Keypad_SubPCB/renders/keypad_rev1.3_iso.png`, `keypad_rev1.3_top.png`, `keypad_rev1.3_bottom.png`, `keypad_rev1.3_side.png`.

The DSA keycap model has no cross-socket clearance data checked against the stem; the fit is a nominal model alignment, not a verified mating check.

## 7. Validation (KiCad 10.0.8 CLI, run on the final files)

- ERC: `Keypad_SubPCB/ERC_Report_Keypad_Rev1.3_2026-12-25.rpt` — **0 errors, 0 warnings**, no exclusions.
- DRC (`--schematic-parity --severity-all`, zones refilled): `Keypad_SubPCB/DRC_Report_Keypad_Rev1.3_2026-12-25.rpt` — **0 violations, 0 unconnected items, 0 parity issues**. (Rev 1.2 had 9 field-mismatch parity warnings; fixed by synchronising the footprint fields.)
- Project rule severities set to *ignore* (unchanged from Rev 1.2): footprint_filters_mismatch, footprint_type_mismatch, missing_courtyard, track_not_centered_on_via, tuning_profile_track_geometries. None of them hides a manufacturing defect on this board (every footprint here has a courtyard; there are no vias).
- Nets: KP_J1 pads 1–5 = BTN_1_UP / BTN_2_DOWN / BTN_3_OK / BTN_4_BACK / GND; each switch pin 1 = its BTN net, pin 2 = GND. All signal tracks 0.5 mm (Default class 0.5 mm / 0.3 mm clearance; board minimum 0.3 / 0.25 mm), unchanged from Rev 1.2.

## 8. Known limitations / pending

1. **Enclosure fit not verified** — no enclosure model exists in the repository. The new M2.5 hole pattern (31.5 × 43.5 mm) and 38 × 49.5 mm outline must be transferred to the enclosure/front panel (bosses, keycap cut-outs ≥ 19 mm square per key, 0.85 mm gap between caps).
2. Cable length and exit direction pending the enclosure layout.
3. Switch and keycap models are nominal; check a physical Outemu switch + DSA cap for height and keycap clearance to the panel.
4. Board is plate-less (PCB-mount 5-pin switches). If 3-pin plate-mount switches are used, a switch plate is required.
5. Carrier schematic notes still describe the keypad link as "KP_J1 JST XH 5P" (`Fleet_Device_Carrier_SMD_2Layer.kicad_sch`, `sense_relay.kicad_sch`). These are text notes on the main board and were deliberately **not** edited (main board out of scope); the electrical interface at J4 is unchanged.
