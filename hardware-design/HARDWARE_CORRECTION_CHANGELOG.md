# HARDWARE_CORRECTION_CHANGELOG — Rev 1.2D / sensing Rev B.1 (2026-12-22)

Repository: `D:\DIY PROJECT\FLEET-DEVICE\hardware-design` (branch `main`, starting HEAD 71156dd). Revision 1 was committed in d204e0a and pushed to `origin/main`; revisions 2 and 3 follow below.
Backup of every edited file (original state): `drafts/backup-before-hw-correction-20261222/`.

## Files modified

| File | Exact change | Reason |
|---|---|---|
| `Fleet_Device_Carrier_SMD_2Layer.kicad_sch` (root) | title-block rev 1.2 → 1.2D; sheet-2 summary "2x LM2596-ADJ 5 V (IGN / STARTER)." → "IGN + STARTER sense inputs (4x 330R)."; POWER NETS line for VCC_5V_IGN/LM2596 → IGN_OPTO_A/BYP_OPTO_A 4x330R strings; STARTER PATH line J12 → J10.3/J10.4, "-> solenoid" → "-> OEM starter relay coil"; EMERGENCY BYPASS J11 pins corrected (1 = STARTER_NO, 2 = STARTER_COM); STARTER SENSE path updated (no SMBJ5364B/LM2596) | Notes described removed parts (Rev B) and the wrong load |
| `power.kicad_sch` | rev 1.2B → 1.2D; BYPASS_IN note "solenoid side" → "OEM starter-relay-coil side"; J10 text "4 STARTER_NO (to OEM starter relay coil)"; boost note "(VIpk 0.25-0.35 V -> 1.0-1.41 A; ISW max 1.5 A; L3 Isat >= 1.5 A)"; L3 Description/Manufacturer/MPN = PENDING VERIFICATION wording | Correct load description; derived Isat requirement; no unverified MPN |
| `sense_relay.kicad_sch` | rev 1.2B → 1.2D; "HIGH-CURRENT PATHS" → "STARTER CONTROL PATHS"; K1 note: "Load = OEM starter relay COIL (current PENDING measurement)" (external-relay advice removed); "Solenoid line live" → "OEM relay-coil line live"; button note → coil current PENDING; "-> J10.4: OEM starter relay coil" | Board controls the OEM relay coil, not the solenoid |
| `mcu.kicad_sch` | rev 1.2B → 1.2D; BT2 MPN → "PENDING VERIFICATION - CR2032 THT holder (generic BS-1 type, 20.0 mm pin pitch assumed) + CR2032 3 V cell" | Holder MPN/drawing not confirmed |
| `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb` | L3 Description/Manufacturer/MPN and BT2 MPN mirrored from schematic; silkscreen "REV 1.3 SMD" → "REV 1.2D SMD"; title-block rev set to 1.2D; new text on **Cmts.User** below the outline: copper-thickness fab note | Revision alignment; fab note. **No copper, pad, via, zone, footprint position or 3D model changed.** |
| `Fleet_Device.pretty/L_10x10_PROVISIONAL_Sumida_CDRH104R_LandPattern.kicad_mod` (new) | Footprint per Sumida CDRH104R drawing: 2 × 3.2 × 1.6 mm pads, 7.3 mm inner gap; Fab octagon of the diagonal-mounted 10 × 10.2 body; courtyard 14.5 mm; marked PROVISIONAL; no 3D model | Requested provisional proposal. **Not assigned to any board footprint.** |
| `REV_1.2D_REVIEW.md` | Rewritten (previous version in backup) | Corrected starter function; withdrawn external-relay proposal; L3/ERC/BT2/revision findings |
| `REV_B_SENSING_NOTES.md` | Rewritten: active Rev B.1 4 × 330 Ω section with recalculation; old 680 Ω material moved under HISTORICAL | Obsolete calculations no longer appear to describe the PCB |
| `3D_model_alignment_audit.md` | Regenerated from the current board, plus verification list | Requested audit |
| `FabRules_Audit.md` | Rev 1.2D section added (copper thickness, current paths, ignored checks); 2026-12-19 table kept | Requested audit |
| `DRC_Report_Rev1.2D_2026-12-22.rpt`, `ERC_Report_Rev1.2D_2026-12-22.rpt` (new) | Fresh reports | Validation |

Not modified: `.kicad_pro`, `.kicad_dru`, `Fleet_Device.kicad_sym`, all other footprints/3D models, the keypad sub-PCB, the `*-revdraft.kicad_sch` historical drafts, old reports. Nothing was deleted.

## Electrical assumptions used
- Sensing: VF(M7) 0.65 V nominal (0.6–0.8 V corners, curve-based, PENDING for the purchased brand); VF(LED) 1.1 V nominal (1.0–1.4 V corners; 1.4 V = datasheet max at 20 mA); resistors ±5 %.
- Boost: VIpk 250–350 mV (TI datasheet, 25 °C); Rsc 0.25 Ω ±1 %; VBAT min 3.0 V; D8 SS14 VF ≈ 0.5 V; VCE(sat) 0.7 V max; efficiency 70 % (assumed) for the rms estimate; K1 coil 275 Ω per schematic.
- Current capacities: IPC-2221 external-layer formula, 1 oz copper, 10 °C rise — estimates only.

## Items still pending
1. L3: purchased part MPN, datasheet or measured terminal geometry, DCR/Isat/Irms/tolerance; then footprint assignment + reroute (needs authorisation) and a STEP model.
2. OEM starter relay coil: current at 12 V / 24 V, inrush, L/R or turn-off transient, internal suppression, system voltage range.
3. Emergency bypass switch: make/model and DC inductive rating; harness gauge; VH terminal part number.
4. BT2 holder MPN and drawing (20.0 vs 20.2 mm lead pitch, height, insertion clearance).
5. Copper thickness selection (stackup) before ordering.
6. ERC U3/#FLG202 resolution choice (exclusion vs symbol pin type).
7. Relay identity: G2R-1 (in design) vs G2RL (named in the request).
8. MC34063A temperature grade (0…70 °C) vs application environment; current-limit worst case 1.41 A vs 1.5 A ISW abs max.
9. Low-voltage (≤ 9 V) opto detection bench test; LED derating above ≈ 90–95 °C ambient at 28.8 V.
10. Unused library footprint `BatteryHolder_Lianxin_BS-1220-2_CR1220_SMD` — delete only on approval.

## Changes that could affect PCB manufacturing
- Silkscreen text change (revision string) — visible on F.SilkS output.
- New Cmts.User note — not on fabrication layers; exclude Cmts.User from Gerber plots (default) or keep it as a drawing note.
- Footprint property text changes (L3, BT2) — affect BOM/CPL fields only.
- No copper, drill, mask, paste or outline changes.


---

# Revision 2 — 2026-12-22 (boost validation review, L3 = CDRH104R, ERC exclusion, 2 oz copper)

Backup of every file edited in this revision: `drafts/backup-before-L3-CDRH104R-2oz-20261222/`. Starting point was git HEAD b4ecb1f (working tree clean). Committed in ad06add (`main`). The L3 footprint introduced here (`Fleet_Device:L_Sumida_CDRH104R`) is superseded by Revision 3.

## Files modified / added / removed

| File | Change | Reason |
|---|---|---|
| `power.kicad_sch` | L3 only: Footprint `Fleet_Device:L_Sumida_CDRH127` → `Fleet_Device:L_Sumida_CDRH104R`; Manufacturer → Sumida; MPN → CDRH104RNP-101NC; Datasheet → Sumida CDRH104R PDF; Description → part data. Value stays 100uH. Boost note "(… L3 Isat >= 1.5 A)" → "(… L3 CDRH104RNP-101NC)" | User-confirmed L3; withdraws an un-derived Isat requirement |
| `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb` | L3 footprint replaced (path/UUID link to the symbol preserved; nets on both pads); L3 at (52.25, 66.0), was (52.0, 66.0); pads now (52.25, 61.55) and (52.25, 70.45). Three segments replaced with 45° re-terminations: Net-(U3-Ipk) (54.5,60.5)→(53.45,61.55)→(52.25,61.55), 1.5 mm; Net-(D8-A) (54.5,70.0)→(54.05,70.45)→(52.25,70.45), 1.0 mm; Net-(D8-A) (53.646,71.814)→(52.282,70.45)→(52.25,70.45), 1.5 mm. Zones refilled. Physical **stackup added** (2 oz copper, 1.44 mm core, 1.6 mm total). Cmts.User fab note text → 2 oz agreed | User-authorised footprint correction and reroute of the affected boost nets only; 2 oz decision |
| `Fleet_Device_Carrier_SMD_2Layer.kicad_pro` | `erc.erc_exclusions`: one entry for the `pin_to_pin` marker U3 pin 2 / #FLG202 pin 1 (sheet 2), with an engineering comment. Nothing else in the file changed | Approved documented exclusion; global pin types and matrix untouched |
| `Fleet_Device.pretty/L_Sumida_CDRH104R.kicad_mod` (new) | Sumida land pattern: 2 × 3.2 × 1.6 mm pads, 7.3 mm inner gap; Fab/silk/courtyard for the 45°-rotated 10.0 × 10.2 mm body (13.5 mm max diagonal) | Official Sumida drawing |
| `Fleet_Device.3dshapes/L_Sumida_CDRH104R.wrl` (new) | Dimensioned placeholder body (4.0 mm high) + electrode tabs | No vendor model in the project or the KiCad library |
| `Fleet_Device.pretty/L_10x10_PROVISIONAL_Sumida_CDRH104R_LandPattern.kicad_mod` (**removed**) | Deleted after confirming no file references it | Superseded by `L_Sumida_CDRH104R` (identical pad geometry); created in the previous revision; restorable from git and from the backup folder |
| `MC34063A_BOOST_VALIDATION.md` | Rewritten as revision 2: evidence-class tags; corrected hot-coil pull-in (methods A/B, temperature table); new relay max-coil-voltage derating finding; start-up delay limitations and sensitivity; Rsc-removal suggestion withdrawn; C6 Honor frequency multiplier (×1.30 ≥ 10 kHz → 227.5 mA); model-limitations section; 2 oz copper; conclusion kept CONDITIONAL PASS | Review findings 1–8 |
| `FabRules_Audit.md` | Copper section → 2 oz decided, stackup and fab note; current table recomputed for 2 oz | Finding 8 |
| `3D_model_alignment_audit.md` | L3 rows updated (footprint, position, placeholder status); provisional-footprint row removed | Sync |
| `REV_1.2D_REVIEW.md` | Update block at the top superseding the L3/ERC/copper statements | Sync |
| `DRC_Report_Rev1.2D_2026-12-22_L3-CDRH104R.rpt`, `ERC_Report_Rev1.2D_2026-12-22_L3-CDRH104R.rpt` (new) | Fresh reports | Validation |
| `plots/L3_CDRH104R_layout.png` (new) | Layout snapshot of the L3 area | Documentation |

## Electrical intent and connectivity
- The netlist was exported before and after: **66 nets, connectivity identical**. Only L3's footprint and fields changed.
- No component value or topology changed.
- Sensing, emergency bypass and latching behaviour, and unrelated circuits are untouched.

## Validation results (KiCad 10.0.8 CLI, actual runs)
- DRC with `--schematic-parity --severity-all`: **0 violations, 0 unconnected pads, 0 parity issues**. Ignored check classes are unchanged (see `FabRules_Audit.md`).
- ERC with `--severity-all --severity-exclusions`: **0 errors, 0 warnings, 1 excluded** (U3 pin 2 / #FLG202, with comment).

## Items still pending (hardware / decisions)
- T1 VBOOST ≤ 13.2 V at 70 °C (relay max-coil-voltage derating).
- T2 measured start-up peak vs 1.5 A ISW abs max.
- T5 C6 ripple current and temperature.
- T6 hot-restart relay pull-in.
- T7 thermal.
- A vendor 3D model for CDRH104R, if a STEP assembly is required.
- The fab's 2 oz minimum track/space confirmation at order time.

## Note on the KiCad project file
- To keep KiCad from writing stale settings over the new ERC exclusion, I closed the PCB and schematic editors (both with no unsaved changes) before editing `.kicad_pro`.
- The KiCad project manager window was left open; it was running before the change.
- If the exclusion is missing after KiCad is closed, re-apply it in the ERC dialog (right-click → Exclude) or restore `.kicad_pro` from this revision's file.

---

# Revision 3 — 2026-12-22 (L3 footprint → L_Changjiang_FXL1040, documentation synchronisation)

Starting point: git HEAD ad06add on `main` (working tree clean). Backup of every edited KiCad/document file: `drafts/backup-before-L3-FXL1040-20261222/`.

## L3 decision
- Previous footprint: `Fleet_Device:L_Sumida_CDRH104R` (Sumida land pattern, 2 × 3.2 × 1.6 mm pads).
- New footprint: **`Inductor_SMD:L_Changjiang_FXL1040`** (KiCad 10 stock library; two 4.1 × 4.1 mm roundrect pads, 9.5 mm pitch).
- Fitted part (unchanged): **Sumida CDRH104RNP-101NC, 100 µH ±30 %**. The Changjiang footprint is used only as a geometrically compatible land pattern.
- Reason: user-verified geometric compatibility. Independent check: the CDRH104R electrodes (3.70–5.35 mm from centre, ±1.55 mm wide) lie fully on the FXL1040 pads (2.70–6.80 mm, ±2.05 mm).
- `Fleet_Device:L_Sumida_CDRH104R` stays in `Fleet_Device.pretty/` as an unused library footprint. It is not deleted, so the previous state can be restored.

## Files modified

| File | Exact change | Reason |
|---|---|---|
| `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb` | L3 footprint replaced (symbol path/UUID link kept; value 100uH and fields Sumida / CDRH104RNP-101NC / datasheet kept; Description states "Changjiang FXL1040 land pattern, Sumida CDRH104RNP-101NC fitted"). L3 at (52.25, 65.95), rotation 270° (was (52.25, 66.0), 0°): pad 1 Net-(U3-Ipk) at (52.25, 61.20), pad 2 Net-(D8-A) at (52.25, 70.70). Six L3 pad-termination segments replaced with 45° segments: Net-(U3-Ipk) (54.5,60.5)→(52.95,60.5)→(52.25,61.2), 1.5 mm; Net-(D8-A) (54.5,70)→(53.8,70.7)→(52.25,70.7), 1.0 mm, and (53.646,71.814)→(52.532,70.7)→(52.25,70.7), 1.5 mm. **D8 moved (56, 74.5) → (56, 74.75)** so the L3/D8 courtyards clear; its two track ends followed to (54, 74.75) and (58, 74.75). L3 reference text upright. L3 3D model: placeholder `${KIPRJMOD}/Fleet_Device.3dshapes/L_Sumida_CDRH104R.wrl`, rotated 90° about Z for the new pad axis. The library Changjiang STEP was **not** attached, because it models a different part. Zones refilled | Footprint change and the minimum re-routing it requires |
| `power.kicad_sch` | L3 Footprint field → `Inductor_SMD:L_Changjiang_FXL1040`; Description updated. Value, MPN, manufacturer and connections unchanged | Schematic/PCB parity |
| `REV_1.2D_REVIEW.md` | Rewritten as document revision 3 describing the current state; superseded L3 history moved to §9 | Remove statements that L3 is pending/unchanged |
| `FabRules_Audit.md` | Revision 3 header; JLCPCB 2-layer capability comparison; exclusion statement corrected to "exactly one ERC exclusion" | Stale exclusion statement; fab-capability check |
| `MC34063A_BOOST_VALIDATION.md` | Header commit statement corrected; §10 updated to the FXL1040 footprint, new position, D8 move and new report names. Analysis, evidence classes and CONDITIONAL PASS unchanged | Documentation sync |
| `3D_model_alignment_audit.md` | Header, L3 and D8 rows updated | Documentation sync |
| `HARDWARE_CORRECTION_CHANGELOG.md` | Stale "not committed" statements corrected; this section | Documentation sync |
| `DRC_Report_Rev1.2D_2026-12-22_L3-FXL1040.rpt`, `ERC_Report_Rev1.2D_2026-12-22_L3-FXL1040.rpt` (new) | Fresh reports on the final files; `*_L3-CDRH104R.rpt` kept as history | Validation |
| `plots/L3_FXL1040_layout.png` (new) | F.Cu/silk/courtyard/fab plot of the L3 area | Documentation |

## Electrical intent and connectivity
- Netlist exported before and after: **66 nets, connectivity identical**.
- No component value or topology changed. The boost converter, sensing, emergency bypass/latching and unrelated circuits are untouched.

## Validation (KiCad 10.0.8 CLI, actual runs on the final files)
- DRC `--schematic-parity --severity-all`: **0 violations, 0 unconnected pads, 0 parity issues**.
- ERC `--severity-all --severity-exclusions`: **0 errors, 0 warnings, 1 excluded** (U3 pin 2 / #FLG202; the single exclusion is present in `.kicad_pro` → `erc.erc_exclusions`).
- Footprint resolution: all footprints resolve. 3D: 75 model entries / 76 footprints, 0 missing files (H1–H4 have no model by design).
- Tight but passing clearances created by this change:
  - L3 pad 1 ↔ VBAT_PROT: 0.40 mm (rule 0.40).
  - L3 pad 2 ↔ GND via: 0.40 mm.
  - L3 ↔ D8 courtyards: 0.005 mm.
  - D8 ↔ C6 courtyards: 0.01 mm.
- Real CDRH104R body (45°, 13.5 mm diagonal) to the neighbouring bodies: C3 0.33 mm, C5 0.91 mm, D8 1.97 mm.

## Fabrication check (assumed fab: JLCPCB, public 2-layer capabilities; confirm at order time)
- 2 oz outer copper: min track/space 0.16/0.16 mm. Board min 0.30/0.30 mm → OK.
- PTH annular ring ≥ 0.254 mm at 2 oz; via min 0.15 mm drill / 0.25 mm pad → OK.
- Via hole-to-hole 0.2 mm; pad hole-to-hole 0.45 mm; solder-mask bridge (2 oz) 0.20 mm.
- Stackup: 1.6 mm ±10 %, built from 1.44 mm core, 70 µm outer copper and solder mask → consistent with the board file.

## BT2 (no change)
- KLS distributor data: pitch 20 mm, H 8.70 mm, brass terminals 0.20 mm (+) / 0.40 mm (−).
- The 20.2 mm lead pitch measured in the third-party STEP (round Ø1.0 pin + tab) is most likely a model approximation.
- Footprint unchanged. Physical/drawing confirmation of the purchased holder is still required.

## DFM notes for L3
- The FXL1040 pads (16.8 mm² each) are about 3× the Sumida land (5.1 mm²). Use a reduced paste aperture (e.g. a window pattern matching the Sumida electrode area) and inspect the first assemblies for float/skew.
- The FXL1040 silkscreen and courtyard do not trace the real 45° Sumida body.

## Items still pending
- Boost validation tests T1 (VBOOST ≤ 13.2 V at 70 °C), T2 (start-up / inductor peak vs 1.5 A), T5 (C6 ripple and temperature), T6 (hot-restart relay pull-in) and T7 (thermal). The MC34063A and relay are rated for a 0–70 °C ambient.
- OEM starter relay coil current, inrush and suppression.
- BT2 holder MPN/drawing.
- Vendor 3D model for CDRH104R.
- Paste-stencil decision for L3.
- Fab confirmation of 2 oz capabilities at order time.
