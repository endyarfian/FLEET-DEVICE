# Fleet Keypad Sub-PCB — Rev 1.4 (Prototype RC, 2026-12-25)

Project: `Keypad_SubPCB/Fleet_Keypad_SubPCB.kicad_pro` (separate KiCad project, KiCad 10.0.8).
Function: 2 × 2 navigation keypad (UP / DOWN / OK / BACK) for the FLEET DEVICE carrier board, wired to carrier **J4** (JST XH 5P, unchanged).
Mechanical reference: `svg/DESAIN-KEYPAD.svg` (PCB, 2 × 2 keycaps, case wall, seal, 4 screw points).
History: Rev 1.2 (onboard JST header, 67 × 58 mm, M3) → Rev 1.3 (commit 9a292bf: wire pads, 38 × 49.5 mm — too small for the case wall/seal) → **Rev 1.4** (this revision: geometry fitted to DESAIN-KEYPAD.svg).
Backups: `drafts/backup-before-keypad-rc-20261225/` (Rev 1.2), `drafts/backup-before-keypad-rev1.4-20261225/` (Rev 1.3).

Status: **prototype release candidate — checked in KiCad (ERC/DRC clean, 3D models aligned, plan-view clearances computed). No enclosure CAD model exists; not built.**

---

## 1. How the SVG was used

The SVG is a concept drawing (CorelDRAW, 1 unit = 0.001 in on its canvas), not a dimensioned drawing. Its canvas size and its blue PCB square were **not** copied. It was used for the arrangement and the proportions, scaled so that its keycap squares match the 18.20 mm DSA keycap model in `3D/` (scale ≈ 0.00985 mm per SVG unit):

| Feature (SVG colour) | SVG, scaled | Rev 1.4 value | How it was set |
|---|---|---|---|
| Keycaps (green) 2 × 2 | 18.2 mm caps, pitch 19.9 / 19.4 mm (uneven, sketch) | 18.2 mm caps, **19.05 mm pitch** (existing MX 1u layout, unchanged) | Existing design kept |
| Keycap → case-wall inner face | 0.99 mm | **1.0 mm** (opening 39.25 × 39.25 mm) | SVG ratio |
| Case wall (red) thickness | 1.74 mm, corner R 3.6 (outer) / R 1.8 (inner) | **1.75 mm**, outer 42.75 × 42.75 mm, R 3.5 / R 1.8 | SVG ratio |
| Seal (black) | 0.58 mm wide, centred in the wall | centred in the wall (PCB: whole wall footprint kept flat) | SVG |
| Screw points (orange) | at the outer corners of the wall, pattern 43.8 × 43.5 mm | **43.0 × 43.0 mm**, one at each wall corner | Wall corner + 0.125 mm |
| Screw → PCB edge | 3.0 – 3.7 mm | **3.5 mm** | Washer Ø5 stays 1.0 mm inside the edge |
| PCB (blue) | 50.2 mm square | **50.0 × 50.0 mm** | 43.0 + 2 × 3.5 |

The orange circles (Ø ≈ 4.3 mm scaled) were **not** taken as drill size.

Interpretation (please confirm with the enclosure design): the case wall is the rim of the keypad opening in the front housing; it stands on the PCB top with the seal between wall and PCB; the 4 M2.5 screws go from the PCB rear into bosses at the wall corners and compress the seal. Inside the wall = keycap side (exposed); outside the wall and the whole rear = inside the enclosure.

## 2. Changes from Rev 1.3

| Item | Rev 1.3 | Rev 1.4 |
|---|---|---|
| Outline | 38.0 × 49.5 mm | **50.0 × 50.0 mm** (KiCad (20, 20) → (70, 70)) |
| Switch layout | 2 × 2, 19.05 mm pitch | unchanged (re-centred on (45, 45)) |
| M2.5 holes | Ø2.7 NPTH, 31.5 × 43.5 mm pattern | Ø2.7 NPTH, **43.0 × 43.0 mm** pattern at the case-wall corners |
| KP_J1 wire pads | bottom edge under the keycaps (y = 62.75) | **between the key rows** (y = 45.0), wires on the rear |
| Strain relief | 2 × Ø3.0 mm NPTH holes (would sit in the seal area) | **2 × 3.0 × 1.4 mm NPTH slots outside the seal**, bottom margin |
| Seal area | none | wall footprint marked on Dwgs.User/Cmts.User + 4 F.Cu **keep-out rule areas** (no tracks/vias/pads) |
| Routing | 0.5 mm, UP/DOWN B.Cu, OK/BACK F.Cu | 0.5 mm, UP/OK/BACK F.Cu, DOWN B.Cu, no vias; GND pour both layers |
| Revision | 1.3 | 1.4 (title blocks, silkscreen) |

Unchanged: 4 switches, their functions and nets, active-low polarity, switch footprint `Button_Switch_Keyboard:SW_Cherry_MX_1.00u_PCB`, KP_J1 footprint and pin order, 3D models, carrier board (no main-board file touched).

## 3. Wire pinout (KP_J1 → carrier J4, 1:1)

```
 Keypad KP_J1 pad        wire (AWG26)        JST XHP-5 (cable end)     Main board J4 (B5B-XH-A)
  1  BTN_1_UP   ───────────────────────────────  pin 1  ──────────────►  1  BTN_1_UP   (IO38)
  2  BTN_2_DOWN ───────────────────────────────  pin 2  ──────────────►  2  BTN_2_DOWN (IO39)
  3  BTN_3_OK   ───────────────────────────────  pin 3  ──────────────►  3  BTN_3_OK   (IO40)
  4  BTN_4_BACK ───────────────────────────────  pin 4  ──────────────►  4  BTN_4_BACK (IO47)
  5  GND        ───────────────────────────────  pin 5  ──────────────►  5  GND
```

| KP_J1 pad (x, y) | Net | Key | XHP-5 pin | J4 pin | ESP32-S3 | Rear silkscreen |
|---|---|---|---|---|---|---|
| 1 (37, 45), square | BTN_1_UP | UP / PREV (SW1, top-left) | 1 | 1 | IO38 | UP |
| 2 (41, 45) | BTN_2_DOWN | DOWN / NEXT (SW2, top-right) | 2 | 2 | IO39 | DN |
| 3 (45, 45) | BTN_3_OK | OK / ENTER (SW3, bottom-left) | 3 | 3 | IO40 | OK |
| 4 (49, 45) | BTN_4_BACK | BACK / CANCEL (SW4, bottom-right) | 4 | 4 | IO47 | BK |
| 5 (53, 45) | GND | switch common | 5 | 5 | GND | GND |

- A key press connects its BTN net to GND. Pull-ups (INPUT_PULLUP) and the 100 nF debounce capacitors C_BTN1–4 remain on the carrier at J4; the keypad has no passives. Identical to Rev 1.2/1.3.
- Polarity: XHP-5 pin 1 (▲ on the housing) = UP wire, pin 5 = GND. Only 3.3 V logic and GND are on the cable; a reversed harness causes wrong key readings, not damage.
- Rear silkscreen: pad labels, "KEYPAD J1 -> MAIN J4 (JST XHP-5, PIN 1:1)", "1 UP 2 DN 3 OK 4 BK 5 GND", "TIE WIRE BUNDLE HERE".

## 4. Cable

| Item | Specification | Status |
|---|---|---|
| Cable-end housing | JST **XHP-5** (female, 2.50 mm) — mates with carrier J4 B5B-XH-A | Main-board connector unchanged |
| Contacts | JST **SXH-001T-P0.6** (or SXH-002T-P0.6) × 5, crimped | JST XH range: AWG 28–22, insulation OD 0.9–1.9 mm |
| Wire | AWG26 stranded, ≥ 60 °C (UL1007 or equivalent) | Fits KP_J1 pads (Ø0.7 mm drill, Ø1.7 mm pad, 4.0 mm pitch) |
| Length | **PENDING** (enclosure). Existing carrier note: harness < 30 cm | Confirm with enclosure |

## 5. Assembly, strain relief and service

1. Strip ≈ 2.5 mm and pre-tin. **Insert each wire from the rear** into its KP_J1 hole and solder on the front. The hole fills with solder, so it does not leave an open path through the PCB. Keep the front fillet low (< 1 mm). The keycap skirts are ≥ 7.2 mm above the PCB even when pressed.
2. Recommended order: solder the wires first, then fit and solder the 4 switches (their pins are on the rear, ≥ 2.6 mm from the wire pads). For rework with switches fitted, remove the keycaps; the pads are reachable between the switch flanges (gap ≈ 3.4 mm) or heated from the rear.
3. Run the bundle down the rear to the lower edge and fix it with **one 2.5 × 1.0 mm cable tie through KP_TIE1 and KP_TIE2** (3.0 × 1.4 mm NPTH slots at (40, 68.2) and (50, 68.2)). The strap crosses the front in the margin outside the case wall (1.1 mm from the wall, 1.1 mm from the board edge). Leave a small service loop between the tie and the pads. The cable leaves at the lower edge (towards the main board, as in Rev 1.2).
4. All wire joints and the tie are on the rear (inside the enclosure) and can be serviced after the keypad is unscrewed.

## 6. Mechanical data (KiCad coordinates, mm; board centre (45, 45))

| Feature | Position | Size |
|---|---|---|
| Outline | (20, 20) → (70, 70) | 50.0 × 50.0 mm, 1.6 mm FR-4, 2 layers |
| Switch centres SW1 / SW2 / SW3 / SW4 | (35.475, 35.475) / (54.525, 35.475) / (35.475, 54.525) / (54.525, 54.525) | MX 1u, 19.05 mm pitch |
| Case-wall opening (reference) | centred | 39.25 × 39.25 mm, R 1.8 |
| Case-wall outer (reference) | centred | 42.75 × 42.75 mm, R 3.5 (wall 1.75 mm) |
| M2.5 holes KP_H1–H4 | (23.5, 23.5), (66.5, 23.5), (23.5, 66.5), (66.5, 66.5) | Ø2.7 mm NPTH (`MountingHole:MountingHole_2.7mm_M2.5`), 43.0 × 43.0 mm pattern |
| Tie slots KP_TIE1/2 | (40.0, 68.2), (50.0, 68.2) | 3.0 × 1.4 mm oval NPTH (`Fleet_Keypad:CableTie_Slot_NPTH_1.4x3.0mm`) |
| Wire pads KP_J1 1–5 | y = 45.0, x = 37 / 41 / 45 / 49 / 53 | Ø1.7 pad, Ø0.7 drill |

M2.5 hole: Ø2.7 mm = ISO 273 medium clearance for M2.5 (fine 2.65 / coarse 3.0). Plated or not, it does not carry a net.

The case-wall footprint is drawn on Dwgs.User (inner and outer outline), the seal centreline on Cmts.User. A ring of 4 F.Cu keep-out rule areas `SEAL_LANDING_TOP/RIGHT/BOTTOM/LEFT` forbids tracks, vias and pads under the wall; the copper pour may run through it. DRC enforces this (tested with a deliberate track: KiCad reports "Items not allowed").

### Clearances (computed from the board geometry; plan view)

| Check | Result |
|---|---|
| Keycap → case-wall inner face | 1.0 mm along the sides; 1.0 mm at the corners with the keycap base corner R ≈ 0.8 mm (worst case, square keycap corner: 0.67 mm) |
| Keycap → keycap | 0.85 mm |
| Holes, pads, slots under the wall/seal band | none |
| M2.5 hole edge → wall footprint / seal band | 0.28 mm / 0.86 mm (hole is outside the seal) |
| M2.5 hole edge → PCB edge | 2.15 mm |
| Ø6 boss (assumed) → keycap | 1.4 mm; the boss does not intrude into the wall opening |
| Ø5 washer / M2.5 head on the rear → PCB edge | 1.0 mm (stays on the board) |
| Ø5 washer → nearest switch pin/hole (rear) | 8.1 mm |
| Tie slot → wall footprint / PCB edge | 1.1 mm / 1.1 mm |
| Wire pad → switch housing (14 mm) | 1.7 mm; → nearest switch pin 2.6 mm |
| Wall outer → PCB edge | 3.6 mm |

Plan view: `Keypad_SubPCB/renders/keypad_rev1.4_mechanical_plan.png`.

### Heights (from the 3D models; PCB top = 0)

| Item | Height |
|---|---|
| Switch top housing | 10.95 mm |
| Keycap skirt bottom (released / fully pressed, 4 mm travel) | 11.25 / ≈ 7.25 mm |
| **Keycap top (released)** | **≈ 19.5 mm** |
| Switch pins below the PCB | ≈ 1.7 mm (+ solder) |
| Rear: wire joints, AWG26 bundle, tie head, M2.5 screw head | ≈ 3–4 mm (head height depends on screw type) |

The wall height and the front-panel thickness are not defined in the SVG; the 1 mm keycap-to-wall clearance must be kept over the whole travel (wall height up to the keycap skirt or above).

## 7. 3D models (repository `3D` folder, unchanged from Rev 1.3)

| Part | Model | Placement |
|---|---|---|
| MX switch | `3D/outemu-mx-switch-1.snapshot.2/mxstp.stp` (Outemu MX) | offset (−2.54, −5.08, 5.85), rotation (0, 0, 0) |
| Keycap | `3D/Keycaps DSA/Keycaps DSA 1u.step` (DSA 1u, 18.2 × 18.2 × 8.22 mm) | offset (−2.54, −5.08, 11.25), rotation (−90, 0, 0) |
| KP_J1 wires | KiCad stock `Connector_Wire` STEP (rotated to show the wires on the rear) | **not shown**: the KiCad stock 3D library is not installed on the design PC |

Model checks: switch centre post Ø3.85 and pins at (−3.81, +2.54) / (+2.54, +5.08) from centre match the footprint; housing seat at model z −5.85 → on the PCB; keycap upright with the socket on the stem (seat 11.25 mm). Renders: `Keypad_SubPCB/renders/keypad_rev1.4_iso.png`, `keypad_rev1.4_top.png`, `keypad_rev1.4_bottom.png`, `keypad_rev1.4_side.png`. No collision between switches, keycaps, holes or slots. The case wall/enclosure is not in the 3D assembly (no model) — checked in plan view only.

## 8. Validation (KiCad 10.0.8 CLI, on the final files)

- ERC: `Keypad_SubPCB/ERC_Report_Keypad_Rev1.4_2026-12-25.rpt` — 0 errors, 0 warnings, no exclusions. The project leaves 4 ERC checks at "ignore" (global label once, four-point junction, SPICE model, footprint-filter mismatch) — unchanged, none relevant to this sheet.
- DRC (`--schematic-parity --severity-all`, zones refilled): `Keypad_SubPCB/DRC_Report_Keypad_Rev1.4_2026-12-25.rpt` — **0 violations, 0 unconnected, 0 parity issues**. Rule severities at "ignore" (unchanged): footprint_filters_mismatch, footprint_type_mismatch, missing_courtyard, track_not_centered_on_via, tuning_profile_track_geometries.
- Nets: KP_J1 1–5 = BTN_1_UP / BTN_2_DOWN / BTN_3_OK / BTN_4_BACK / GND; each switch pin 1 = its BTN net, pin 2 = GND. All tracks 0.5 mm (class Default 0.5 / 0.3 mm), copper-to-edge ≥ 0.5 mm.

## 9. Pending / physical verification

1. **Enclosure**: confirm the wall thickness (1.75 mm), opening (39.25 mm), corner radii, seal type/width and boss diameter (≤ Ø6 assumed) against the real housing; no enclosure model exists. The PCB keep-out covers the wall footprint as drawn.
2. Wall height vs keycap travel and the panel thickness (not in the SVG).
3. Real DSA keycap base corner radius (corner clearance 0.67–1.0 mm, see §6).
4. Sealing: the switches' NPTH holes (centre post, pegs) inside the wall are not sealed by the switch; the seal only closes the gap between wall and PCB. No IP rating is claimed.
5. Cable length and exit direction.
6. Physical fit of an Outemu switch + DSA cap (heights from nominal models).
7. Carrier schematic notes still say "KP_J1 JST XH 5P" (`Fleet_Device_Carrier_SMD_2Layer.kicad_sch`, `sense_relay.kicad_sch`): text only, main board intentionally not edited; the J4 interface is unchanged.
