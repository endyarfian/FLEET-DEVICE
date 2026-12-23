# Fleet Device Rev 1.2 SMD — Rev 1.2D hardware review (sensing Rev B.1)

> **Revision 5 — 2026-12-23:** L3 fitted part changed by the user to a 100 µH inductor in the 1040 package on the `Inductor_SMD:L_Wuerth_HCI-1040` land pattern (maker/MPN PENDING); 3D model = stock Würth HCI-1040 STEP. No copper change from revision 4.
>
> **Revision 4 — 2026-12-23:** L3 land pattern changed to `Inductor_SMD:L_Wuerth_HCI-1040` (user request); fitted part unchanged (Sumida CDRH104RNP-101NC); new dimensioned STEP model `Fleet_Device.3dshapes/L_Sumida_CDRH104R.step`; one GND stitching via moved. See §2.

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
| Fitted part | **100 µH inductor in the 1040 package (10 × 10 × 4 mm) on the Würth HCI-1040 land pattern — user-specified 2026-12-23 (revision 5). Maker/MPN PENDING.** Required (from `MC34063A_BOOST_VALIDATION.md`): 100 µH (±30 % acceptable), Isat ≥ 1.5 A (start-up peak model 1.45 A), Irms ≥ 0.4 A, DCR ≤ 0.30 Ω, magnetically shielded. Note: Würth's own WE-HCI 1040 series has no 100 µH value, so the part is not a WE-HCI. Superseded: Sumida CDRH104RNP-101NC (revisions 3–4). |
| PCB footprint | **`Inductor_SMD:L_Wuerth_HCI-1040`** (KiCad 10 stock library; revision 4, 2026-12-23, user request), used as a geometrically compatible land pattern for the Sumida part, cross-checked in §2.2. **The Würth WE-HCI 1040 size has no 100 µH value (series maximum ≈ 5.6 µH, Würth design kit 744355), so the fitted part remains the Sumida.** Superseded: `Inductor_SMD:L_Changjiang_FXL1040` (revision 3) |
| Schematic | Footprint field = `Inductor_SMD:L_Wuerth_HCI-1040`; Value = 100uH; Manufacturer = PENDING VERIFICATION; MPN = PENDING VERIFICATION (100 µH 1040 package); Datasheet empty; the Description lists the requirements above |
| Placement | Centre (52.25, 65.95), footprint rotation 270°: pads vertical, **pad 1 (Net-(U3-Ipk)) at (52.25, 61.95) on top**, **pad 2 (Net-(D8-A)) at (52.25, 69.95) below** — same centre, orientation and pin assignment as revision 3 |
| 3D model | Revision 5: stock `${KICAD10_3DMODEL_DIR}/Inductor_SMD.3dshapes/L_Wuerth_HCI-1040.step` (10.2 × 10.2 × 4.0 mm, axis-aligned, as defined by the library footprint), matching the user's 1040-package part. The project models `Fleet_Device.3dshapes/L_Sumida_CDRH104R.step` (revision 4) and `L_Sumida_CDRH104R.wrl` remain in the library, unused |

### 2.2 Terminal compatibility — applies to the superseded Sumida CDRH104R option only (revisions 3–4)
> Revision 5: the fitted part is now a 1040-package inductor chosen for the HCI-1040 land pattern. Its terminal drawing has not been seen: **check the purchased part's datasheet land pattern against the HCI-1040 pads (3.5 × 4.0 mm at ±4.0 mm) before ordering.**

- **Pad layout, along the pad axis from the part centre (revision 4):**
  - HCI-1040 pads: 3.5 (along) × 4.0 (across) mm at ±4.00 mm → copper from 2.25 to 5.75 mm, ±2.00 mm across.
  - CDRH104R electrodes (Sumida drawing): inner span 7.7 ± 0.3 mm, depth 1.2 ± 0.15 mm, width 3.0 ± 0.1 mm → electrode from 3.70–4.00 mm (inner edge) to at most 5.35 mm (outer edge), ±1.55 mm across.
  - Sumida recommended land (3.2 × 1.6 mm, 7.3 mm gap → 3.65–5.25 mm along, ±1.6 mm across) lies entirely inside each HCI-1040 pad.
- **Result (revision 4):** at every tolerance extreme the electrodes lie entirely on the pads, with ≥ 1.45 mm copper on the inner (body) side, ≥ 0.40 mm beyond the outer electrode edge and ≥ 0.45 mm at each side. Electrically compatible; pin 1/2 assignment unchanged. (Revision 3 FXL1040 figures, superseded: 4.1 × 4.1 mm pads at ±4.75 mm.)
- **DFM observations (no change made):**
  1. The pads are larger than Sumida's recommended land: 14.0 mm² vs 5.1 mm² each (≈ 2.7×; FXL1040 was 3.3×). Full-aperture paste can still let the part float or skew during reflow. Consider a reduced stencil aperture, or check placement after reflow / hand soldering.
  2. The CDRH104R electrodes are on the body diagonal, so the real body sits at 45° on this pattern. Its 13.5 mm diagonal extends past the HCI-1040 courtyard (±5.35 mm body square) perpendicular to the pad axis. The body centre is unchanged, so the earlier real-outline check still holds: C3 0.33 mm, C5 0.91 mm, D8 1.97 mm, all others > 5 mm. There is no physical interference, but KiCad's courtyard check does not represent this body. The new STEP model shows the real outline in the 3D viewer.
  3. The HCI-1040 silkscreen outline (10.2 × 10.2 mm axis-aligned) does not trace the real 45° body.

### 2.2a Revision 4 routing impact (2026-12-23)
- L3 tracks unchanged: their existing end points (52.25, 61.2) and (52.25, 70.7) lie inside the new pads (pad 1 copper y 60.20–63.70, pad 2 y 68.20–71.70).
- One GND stitching via moved **(50.0, 67.5) → (50.0, 66.8)**. The HCI pad reaches 0.45 mm further towards the body centre than the FXL pad, which left 0.07 mm to that via (rule 0.40 mm). No tracks attach to it.
- Margins after the change (DRC 0 violations): L3 pad 1 ↔ VBAT_PROT trunk 1.45 mm (was 0.40); L3 pad 1 ↔ GND via (52.5, 65.0) 0.55 mm; L3 pad 2 ↔ moved GND via 0.67 mm; L3 ↔ D8 courtyards ≈ 1.0 mm (was 0.005). D8 stays at (56.0, 74.75).
- Reports: `DRC_Report_Rev1.2D_2026-12-23_L3-HCI1040.rpt` (0 violations, 0 unconnected, parity clean) and `ERC_Report_Rev1.2D_2026-12-23_L3-HCI1040.rpt` (0 errors; 1 excluded warning, §5).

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
