# Fleet Device Rev 1.2 SMD — Rev 1.2D hardware review (sensing Rev B.1)

**Document revision 3 — 2026-12-22.** This text describes the **current** design state (git baseline ad06add plus the L3 footprint update in this revision). It replaces revisions 1 and 2 of this review. Their superseded statements are summarised in §9; the full texts are in git history and in `drafts/backup-before-hw-correction-20261222/` and `drafts/backup-before-L3-FXL1040-20261222/`. Tool: KiCad 10.0.8 (CLI).

Status keys: FIXED · VERIFIED · PENDING VERIFICATION · REQUIRES DESIGN DECISION · NOT MODIFIED.

## 1. Revision designation — FIXED
- Schematic sheets carried rev 1.2 (root) / 1.2B (sub-sheets). The released PDFs run Rev 1.2 → 1.2B → 1.2C, and the design changed after 1.2C.
- "REV 1.3 SMD" on the silkscreen had no supporting record in the project history.
- Now set: all four sheet title blocks rev = **1.2D**; PCB title block rev = 1.2D; silkscreen "FLEET TELEMATICS CARRIER  REV 1.2D SMD"; sensing sub-revision **Rev B.1**. The keypad sub-PCB is unaffected.

## 2. L3 — 100 µH boost inductor (MC34063A)

### 2.1 Current state — FIXED
| Item | Value |
|---|---|
| Fitted part | **Sumida CDRH104RNP-101NC**: 100 µH ±30 %, DCR 304 mΩ max (225 typ), Isat 1.33 A (L −35 %), ΔT40 current 1.42 A, ferrite drum core (shielded), body 10.0 × 10.2 mm ±0.3, 13.5 mm max diagonal, 4.0 mm max height |
| PCB footprint | **`Inductor_SMD:L_Changjiang_FXL1040`** (KiCad 10 stock library), used as a geometrically compatible land pattern — independently verified by the user, cross-checked below |
| Schematic | Footprint field = `Inductor_SMD:L_Changjiang_FXL1040`; Manufacturer = Sumida; MPN = CDRH104RNP-101NC; Value = 100uH; the Description states that the land pattern is the Changjiang one and the fitted part is the Sumida |
| Placement | Centre (52.25, 65.95), footprint rotation 270°: pads vertical, **pad 1 (Net-(U3-Ipk)) at (52.25, 61.20) on top**, **pad 2 (Net-(D8-A)) at (52.25, 70.70) below** — same orientation and pin assignment as before |
| 3D model | Board-instance model = `${KIPRJMOD}/Fleet_Device.3dshapes/L_Sumida_CDRH104R.wrl`, rotated 90° so its electrode tabs sit on the FXL1040 pads. It is a **dimensioned placeholder of the CDRH104R, not an official Sumida model**. The library's Changjiang STEP was removed from this instance because it depicts a different body (10.95 × 10 × 3.8 mm, axis-aligned) |

### 2.2 Terminal compatibility (cross-check of the user's verification) — VERIFIED with DFM notes
- **Pad layout, along the pad axis from the part centre:**
  - FXL1040 pads: 4.1 × 4.1 mm at ±4.75 mm → copper from 2.70 to 6.80 mm, ±2.05 mm across.
  - CDRH104R electrodes (Sumida drawing): inner span 7.7 ± 0.3 mm, depth 1.2 ± 0.15 mm, width 3.0 ± 0.1 mm → electrode from 3.70–4.00 mm (inner edge) to at most 5.35 mm (outer edge), ±1.55 mm across.
- **Result:** at every tolerance extreme the electrodes lie entirely on the pads, with ≥ 0.7 mm heel, ≥ 1.45 mm toe and ≥ 0.5 mm side copper. Electrically compatible; pin 1/2 assignment unchanged.
- **DFM observations (no change made):**
  1. The pads are much larger than Sumida's recommended land (3.2 × 1.6 mm, 7.3 mm gap): 16.8 mm² vs 5.1 mm² each. Full-aperture paste gives about 3× Sumida's solder volume, so the part can float or skew during reflow. Consider a reduced stencil aperture, or check placement after reflow / hand soldering.
  2. The CDRH104R electrodes are on the body diagonal, so the real body sits at 45° on this pattern. Its 13.5 mm diagonal extends ≈ 1.5 mm past the FXL1040 courtyard on each side, perpendicular to the pad axis. The real worst-case body outline was checked against the neighbouring parts' outlines (courtyard-sized): C3 0.33 mm, C5 0.91 mm, D8 1.97 mm, all others > 5 mm. There is no physical interference, but KiCad's courtyard check does not represent this body.
  3. The FXL1040 silkscreen outline (11 × 10 mm axis-aligned) does not trace the real 45° body.

### 2.3 Routing impact — minimal, documented
- Six short segments at the L3 pads were replaced with 45° re-terminations to the new pad centres, on two nets:
  - Net-(U3-Ipk): (54.5, 60.5) → (52.95, 60.5) → (52.25, 61.2), 1.5 mm.
  - Net-(D8-A): (54.5, 70.0) → (53.8, 70.7) → (52.25, 70.7), 1.0 mm; and (53.646, 71.814) → (52.532, 70.7) → (52.25, 70.7), 1.5 mm.
- **D8 was moved +0.25 mm in Y** (56.0, 74.5 → 56.0, 74.75), and its two vertical tracks follow (D8-A to (54.0, 74.75), VBOOST to (58.0, 74.75)).
  - Reason: the FXL1040 courtyard's pad tabs reach 7.05 mm from the centre. With L3 pad 1 held at the required 0.40 mm from the VBAT_PROT trunk (y = 58), the L3 and D8 courtyards would otherwise overlap by ≈ 0.25 mm.
- Zones refilled. No other part, track, via or zone was changed. Netlist connectivity is identical (66 nets).
- **Tightest resulting margins (all legal):**
  - L3 pad 1 ↔ VBAT_PROT track: 0.40 mm (rule 0.40).
  - L3 pad 2 ↔ GND via (50.0, 67.5): 0.40 mm (rule 0.40).
  - L3 ↔ D8 courtyards: 0.005 mm.
  - D8 ↔ C6 courtyards: 0.01 mm.

### 2.4 Electrical — NOT MODIFIED (frozen design)
- Value, topology, Rsc (4 × 1 Ω = 0.25 Ω), R5 (56 Ω), C3/C4/C6/C7 are unchanged.
- Converter analysis: `MC34063A_BOOST_VALIDATION.md` (CONDITIONAL PASS). Start-up peak (1.45 A worst-case **model** value vs 1.5 A ISW abs max and 1.33 A Isat) remains a hardware measurement item (T2), not grounds for a change.

## 3. Starter circuit — wording FIXED, topology NOT MODIFIED
- **Function (confirmed by you):** key START → J10.3 STARTER_COM → K1 COM–NO (closed only when IO21 energises K1) → J10.4 STARTER_NO → **OEM starter relay coil** → OEM relay contacts → starter solenoid.
  - J11 (latching emergency bypass, NO contact) is in parallel with K1 COM–NO.
  - F2 taps STARTER_NO for BYPASS_SENSE.
  - The board never carries solenoid current, and the boost converter supplies only the K1 coil.
- **K1 contacts:** Omron G2R-1-12VDC: 10 A at 30 VDC resistive, **5 A at 30 VDC inductive (L/R = 7 ms)**.
- **PENDING:** OEM relay coil current (12/24 V, inrush), coil L/R / turn-off transient, internal suppression, system voltage range, bypass-switch rating, harness gauge, VH terminal part number.

## 4. Sensing — documentation FIXED (Rev B.1 active)
- `REV_B_SENSING_NOTES.md`: 4 × 330 Ω (1,320 Ω) per channel.
- Currents: IF ≈ 5.5 / 7.8 / 16.9 / 20.5 mA nominal at 9 / 12 / 24 / 28.8 V; worst-case 21.7 mA and 0.148 W per resistor.
- Not ISO 7637-2 / ISO 16750-2 qualified.
- Low-voltage (< 9 V) detection: PENDING bench test.

## 5. ERC — U3 pin 2 / #FLG202 — FIXED (documented exclusion)
- U3 (MC34063ADR2G) pin 2 SwE is tied to GND, as in the onsemi step-up application. The GND net is driven by PWR_FLAG #FLG202. KiCad's pin matrix flags open-emitter vs power-output, which is a pin-type artefact, not a wiring fault.
- **One** exclusion is stored in `Fleet_Device_Carrier_SMD_2Layer.kicad_pro` (`erc.erc_exclusions`, 1 entry, with an engineering comment). It is scoped to this exact marker: sheet 2, U3 pin 2 UUID, #FLG202 pin 1 UUID.
- The global symbol pin type and the pin-conflict matrix are **unchanged**.

## 6. BT2 — CR2032 THT holder — PENDING VERIFICATION (physical confirmation required)
- **Footprint** `Fleet_Device:BatteryHolder_CR2032_Generic_P20.0mm`: Ø3.0 mm pads, Ø1.5 mm drills, **20.0 mm pitch**. Not modified.
- **3D model** (third-party KLS5-CR2032-01 STEP): leads measured in the file at 20.2 mm centre-to-centre — a Ø1.0 mm round pin and a 0.4 × 1.0 mm tab.
- **KLS's own product page:** terminals are stamped brass sheet — (+) 0.20 mm thick, (−) 0.40 mm thick — and the height is 8.70 mm. Distributor data gives a 20 mm pitch.
- **Assessment:** the STEP already differs from KLS's terminal description (round pin vs sheet), so the 0.2 mm is most likely a **model approximation**, not a footprint error.
  - Even if real, 0.10 mm per side fits inside the Ø1.5 mm drills.
  - The KLS drawing with tolerances could not be obtained, and the purchased holder's MPN is not confirmed (the MPN field still says PENDING VERIFICATION).
  - The footprint description's 7.6 mm height differs from KLS's 8.70 mm.
- **Required:** caliper measurement of the purchased holder (pin pitch, terminal cross-section, height) or its manufacturer drawing. No footprint change until then.

## 7. Manufacturing
- **Copper:** 2 oz (70 µm) outer copper on both layers, defined in the board stackup (F.Mask 0.01, F.Cu 0.070, FR-4 core 1.44, B.Cu 0.070, B.Mask 0.01 = 1.60 mm nominal) and in the Cmts.User fab note.
- **Fab capability check:** against JLCPCB's published 2-layer capabilities, assuming JLCPCB because parts were sourced there — no manufacturer has been named for this board. Details in `FabRules_Audit.md`.
- Ignored check classes are documented in `FabRules_Audit.md`; none currently hides a real issue.

## 8. Validation (actual runs, KiCad 10.0.8, final files of this revision)
- DRC (`DRC_Report_Rev1.2D_2026-12-22_L3-FXL1040.rpt`, `--schematic-parity --severity-all`): **0 violations, 0 unconnected pads, 0 schematic-parity issues**.
- ERC (`ERC_Report_Rev1.2D_2026-12-22_L3-FXL1040.rpt`, `--severity-all --severity-exclusions`): **0 errors, 0 warnings, 1 excluded** (U3 pin 2 / #FLG202, §5).
- Footprint resolution: L3 = `Inductor_SMD:L_Changjiang_FXL1040` in the netlist and on the board; no library-footprint DRC findings.
- 3D models: 75 entries on 76 footprints, **0 missing files**; H1–H4 (mounting holes) have none by design.
- Netlist connectivity identical to the pre-change netlist (66 nets).
- Earlier reports are kept as history (FabRules, Res2512, LilyGO_Rot180, Rev1.2D, Rev1.2D_2026-12-22, Rev1.2D_2026-12-22_L3-CDRH104R).

## 9. Superseded statements (history)
- Rev. 1 of this review said L3 was "NOT MODIFIED / PENDING" on the CDRH127 placeholder, with a provisional 10 × 10 footprint, an Ichibot candidate and a derived "Isat ≥ 1.5 A" requirement. **All superseded**: the part is the Sumida CDRH104RNP-101NC, the Isat requirement was withdrawn, and the Ichibot candidate is no longer relevant.
- Rev. 2 assigned `Fleet_Device:L_Sumida_CDRH104R` (Sumida-recommended land pattern) at (52.25, 66.0). **Superseded** by `Inductor_SMD:L_Changjiang_FXL1040` in this revision.
  - `Fleet_Device:L_Sumida_CDRH104R` stays in the project library, unused, as the manufacturer-recommended alternative.
- Rev. 1 said "no copper thickness specified" and "ERC error pending". **Superseded** by the 2 oz stackup (§7) and the documented exclusion (§5).
- Rev. 1 "G2RL vs G2R" question: closed — K1 = G2R-1-12VDC.
