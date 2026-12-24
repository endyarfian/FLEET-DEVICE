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

---

## Contact pads — MAINT / DIAG test points (2026-12-22, branch `hw/maintenance-diag-contact-pads`)

Base: `main` @ 00a3d05. Scope: diagnostic and maintenance access only. **No frozen circuit was changed** (MC34063A boost and values, L3 Sumida CDRH104RNP-101NC on `L_Changjiang_FXL1040`, IGN/STARTER sensing Rev B.1, J11 latching bypass, K1 Omron G2R-1 12 V, battery/BMS, connector pin assignments, 2 oz copper, existing track widths/clearances).

| File | Change |
|---|---|
| `mcu.kicad_sch` | MAINT block: TP101 (VBAT_PROT), TP102 (GND), TP103 (VCC_3V3), `Connector:TestPoint`, footprint `TestPoint:TestPoint_Pad_D2.0mm`, excluded from BOM/POS; note on why TX/RX/EN/BOOT are not exposed. J1 pin 9 (IO0) stays DNC. |
| `sense_relay.kicad_sch` | DIAG block: TP201 (RELAY_CTRL), TP202 (IGN_SENSE), TP203 (BYPASS_SENSE), TP204 (VBAT_PROT), TP205 (GND), TP206 (VBOOST_12V6); notes. |
| `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb` | 9 test pads at x 107.80 / 112.88 / 117.96, y 78.90 / 85.00 / 92.20; PCB groups `MAINTENANCE` / `DIAGNOSTIC` with silkscreen labels and frames. New copper: VBAT_PROT 0.6 mm stub + TP101→TP204 link; VCC_3V3 0.5 mm from its existing diagonal; IGN_SENSE 0.35 mm from C14.1 (between the R15/C15 pads); BYPASS_SENSE 0.35 mm from C15.1; VBOOST_12V6 0.6 mm from D9.1; RELAY_CTRL 0.35 mm stub + **1 new via** at (107.8, 89.8) on its existing B.Cu track. No existing track, via, pad or footprint was moved, cut or narrowed. Zones refilled. |
| `Fleet_Device_Carrier_SMD_2Layer.net` | Re-exported from the schematic (66 nets, 85 components). |
| `CONTACT_PAD_PINOUT.md` (new) | Technician pinout, levels, safety, procedure, unavailable signals. |
| `renders/contact_pads_*.png` (new) | KiCad 2D plot (plain + refs annotated), 3D top / close-up / iso. |
| `ERC_Report_Rev1.2D_2026-12-22_ContactPads.rpt`, `DRC_Report_Rev1.2D_2026-12-22_ContactPads.rpt` (new) | ERC 0 errors (1 pre-existing excluded warning); DRC 0 violations, 0 unconnected, parity clean. |

Side effect recorded: C14.2 (IGN debounce cap GND) now reaches GND through the adjacent existing GND via at (119.5, 65.0) into the B.Cu plane instead of through the F.Cu pour (its F.Cu pour piece is 20 mm²). Electrically connected (DRC); noted for review.

Not exposed (see `CONTACT_PAD_PINOUT.md` §5): UART TX/RX (IO43/IO44 used by TFT_MISO / FP_WAKE), EN (not on the LilyGO headers), BOOT/IO0 (on J1-9, but no short route to an accessible spot; use the module's BOOT button).


---

## L3 land pattern → Würth HCI-1040 and corrected L3 3D model (2026-12-23, branch `hw/maintenance-diag-contact-pads`)

User request: "use L_Wuerth_HCI-1040 and fix the 3D image".

| File | Change |
|---|---|
| `power.kicad_sch` | L3 Footprint field `Inductor_SMD:L_Changjiang_FXL1040` → `Inductor_SMD:L_Wuerth_HCI-1040`; Description updated (fitted part still Sumida CDRH104RNP-101NC). Value/MPN/Manufacturer unchanged. |
| `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb` | L3 footprint swapped in place (same centre (52.25, 65.95), rotation 270°, reference, symbol link, pad nets). Model → `${KIPRJMOD}/Fleet_Device.3dshapes/L_Sumida_CDRH104R.step`. GND stitching via (50.0, 67.5) → (50.0, 66.8) for pad-2 clearance. Zones refilled. No track changed. |
| `Fleet_Device.3dshapes/L_Sumida_CDRH104R.step`, `L_Sumida_CDRH104R.FCStd` (new) | Coloured dimensioned CDRH104R model from the Sumida drawing (electrodes on the body diagonal, 13.5 mm max diagonal, 4.0 mm max height), in the HCI-1040 footprint frame. |
| `Fleet_Device_Carrier_SMD_2Layer.net` | Re-exported (L3 footprint field). |
| `REV_1.2D_REVIEW.md`, `3D_model_alignment_audit.md`, `FabRules_Audit.md` | Revision-4 notes; §2 of the review updated with the HCI-1040 compatibility check. |
| `renders/L3_HCI1040_closeup_iso.png`, `renders/L3_HCI1040_closeup_top.png` (new); `renders/contact_pads_3d_top.png`, `renders/contact_pads_3d_iso.png` (regenerated) | KiCad 3D renders with the new L3 model. |
| `DRC_Report_Rev1.2D_2026-12-23_L3-HCI1040.rpt`, `ERC_Report_Rev1.2D_2026-12-23_L3-HCI1040.rpt` (new) | DRC 0 violations / 0 unconnected / parity clean; ERC 0 errors (1 pre-existing excluded warning). |

Notes: The Würth WE-HCI 1040 size tops out at a few µH (design kit 744355: max 5.6 µH), so no Würth HCI-1040 part can be the 100 µH L3. The footprint is used only as a land pattern. HCI-1040 pads cover the Sumida electrodes at every tolerance extreme: ≥ 1.45 mm on the inner side, ≥ 0.40 mm beyond the outer electrode edge, ≥ 0.45 mm at the sides. Pad area is 2.7× Sumida's recommended land, so a reduced paste aperture is still recommended.


### Revision 5 (2026-12-23): L3 fitted part = 100 µH 1040-package inductor on HCI-1040 (user-specified)
- `power.kicad_sch` L3: Value 100uH, Footprint `Inductor_SMD:L_Wuerth_HCI-1040` (unchanged), Manufacturer/MPN → PENDING VERIFICATION, Datasheet cleared, Description lists the boost requirements (Isat ≥ 1.5 A, Irms ≥ 0.4 A, DCR ≤ 0.30 Ω, shielded). Boost note on the sheet: "L3 CDRH104RNP-101NC" → "L3 100 uH 1040 on HCI-1040 pads, Isat >= 1.5 A".
- PCB L3: fields mirrored; 3D model → stock `L_Wuerth_HCI-1040.step`. No pad, track, via or zone change versus revision 4.
- DRC 0 violations / 0 unconnected / parity clean; ERC 0 errors (reports `*_2026-12-23_L3-HCI1040.rpt` regenerated). Netlist re-exported. Renders regenerated.
- Open item: purchased part MPN and datasheet (Isat, DCR, terminal geometry vs HCI-1040 pads).

### LilyGO module 3D colour (2026-12-23)
- New `3D/T-A7670X-S3-Standard/T-A7670X-S3-Standard_no_18650_holder_black.step`: copy of the LilyGO STEP with the module PCB recoloured green → black solder mask, and pad metal yellow → ENIG gold. No geometry change.
- `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb`: J1 3D model path → the `_black.step` copy. Offset/rotation unchanged. No copper change. DRC 0 violations / 0 unconnected / parity clean.
- Render: `renders/lilygo_black_iso.png`.
- Superseded the same day by `T-A7670X-S3-Standard_no_18650_holder_real.step`, a per-part recolour of the LilyGO STEP matching the real product photo (see `3D_model_alignment_audit.md`). J1 now points to it. The intermediate `_black.step` was removed. Render: `renders/lilygo_real_iso.png` (replaces `lilygo_black_iso.png`). DRC 0 / 0 / parity clean.


### K1 relay 3D model (2026-12-23)
- New `Fleet_Device.3dshapes/Relay_Omron_G2R-1.step` (FreeCAD source `Relay_Omron_G2R-1.FCStd`): detailed Omron G2R-1 12 VDC model, black case with OMRON / G2R-1 / 12VDC / ratings print, terminal diagram on top, blade pins on the pad centres.
- `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb` K1 and `Fleet_Device.pretty/Relay_SPDT_Omron_G2R-1.kicad_mod`: 3D model → the new STEP (was the placeholder WRL). No footprint, pad, copper or schematic change.
- DRC 0 violations / 0 unconnected / parity clean (`DRC_Report_Rev1.2D_2026-12-23_K1-G2R1-3D.rpt`). Render: `renders/relay_g2r1_board_iso.png`.

---

# Revision 6 — 2026-12-24 (final Rev 1.2D corrections: L3 documentation, TP203 label, starter-path review)

Starting point: `main` @ f257227 **plus the user's uncommitted board edits present at 23:28**: a second logo footprint (`logo:logo_ruby_5x5`); the existing logo moved (145 → 152, 115.5); five GND stitching vias removed near (157–167, 112–117) (GND vias 325 → 320). Track geometry is unchanged: per-net track lengths are identical, and the file diff there is only item reordering. These edits are kept as found; they are not part of this revision's work. Backup of every file edited here: `drafts/backup-before-final-corrections-20261224/`.

## Files modified

| File | Exact change | Reason |
|---|---|---|
| `power.kicad_sch` | L3: Manufacturer "PENDING VERIFICATION" → "Pending confirmation"; MPN → "Pending confirmation"; Description → "100 uH nominal, 1040 package, WE-HCI 1040 compatible footprint (Inductor_SMD:L_Wuerth_HCI-1040), maker/MPN pending". J10 Description "Generic screw terminal, 01x02" → JST VH 4-pin header with pin functions | Task 1 wording; wrong connector description |
| `sense_relay.kicad_sch` | TP203 Value `DIAG_START` → `DIAG_BYPASS`; J11 Description "Generic screw terminal, 01x04" → JST VH 2-pin, latching bypass in parallel with K1 COM–NO | Task 2; wrong connector description |
| `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb` | Same field changes mirrored on L3, J10, J11, TP203; F.Silkscreen text at (117.96, 86.85) `START` → `BYPASS`. **No copper, pad, via, zone, footprint position or 3D model changed.** | Tasks 1–2; schematic/PCB parity |
| `Fleet_Device_Carrier_SMD_2Layer.net` | Re-exported (field text only; 66 nets, connectivity identical) | Sync |
| `CONTACT_PAD_PINOUT.md` | TP203 label BYPASS in all tables, notes and procedure; bypass check procedure; branch/report references | Task 2 |
| `REV_1.2D_REVIEW.md` | Rewritten as document revision 6: current L3 state, functional boost acceptance, starter-path trace and copper review (§3), DRC findings, history | Tasks 1–3 |
| `MC34063A_BOOST_VALIDATION.md` | "Current L3 status" block; Sumida values labelled as the historical reference; functional acceptance criteria; §10 rewritten. Analysis and CONDITIONAL PASS unchanged | Task 1 |
| `3D_model_alignment_audit.md` | Current-L3 header; L3 rows → HCI-1040 STEP; malformed K1 row in the verification table and the stale K1 WRL row corrected | Task 1 / sync |
| `FabRules_Audit.md` | Current-state block; starter row re-measured (≈ 3.1 mm STARTER_COM neck, ≈ 9.0 A/layer estimate, K1 5 A DC inductive as the governing limit) | Task 3 |
| `renders/contact_pads_pcb_2d.png`, `renders/contact_pads_pcb_2d_refs.png`, `renders/contact_pads_3d_closeup.png`, `renders/contact_pads_3d_top.png` | Regenerated from the current board (show BYPASS) | Task 2 |
| `renders/starter_path_FCu_Rev1.2D.png` (new) | F.Cu/F.Mask plot of the starter zones | Task 3 |
| `DRC_Report_Rev1.2D_2026-12-24_FinalCorrections.rpt`, `ERC_Report_Rev1.2D_2026-12-24_FinalCorrections.rpt` (new) | Fresh reports | Validation |

## Validation (KiCad 10.0.8 CLI, actual runs)
- ERC: 0 errors; 1 warning = the excluded U3 pin 2 / #FLG202 marker.
- DRC (`--schematic-parity --severity-all`): 0 unconnected, 0 parity/footprint errors, **5 findings, identical to the baseline run before any edit**:
  - courtyard overlap J6/J3 (error; bottom-side connectors, ≈ 0.94 mm; placement from f257227);
  - 3 J3/J6 bottom-silk overlaps;
  - `logo` library not in the project table.

  **The J6/J3 overlap needs a design decision before fabrication.**
- Netlist: 66 nets, identical nodes. STARTER_COM = J10.3/J11.2/K1.4; STARTER_NO = J10.4/J11.1/K1.3/F2.1; BYPASS_SENSE includes TP203.

## Items still pending
- L3 maker/MPN and datasheet; compare its land pattern with the HCI-1040 pads.
- OEM starter relay coil current (steady and inrush) at the system voltage, its L/R and suppression; bypass-switch DC rating; harness gauge and VH terminal part number.
- J6/J3 courtyard overlap — design decision.
- Prototype tests: boost ≈ 12 V, K1 pull-in at 3.0 V, hold without release, temperature; bypass function; enclosure fit.
- BT2 holder drawing.

---

# Revision 7 — 2026-12-24 (fix(pcb): resolve J3 J6 connector clearance)

Starting point: `main` @ 080c6e8, working tree clean apart from `.history`.

| Item | Before | After |
|---|---|---|
| J6 (R503, B6B-XH-A, bottom) | (146.5, 52.5), 0° | **(144.75, 52.5), 0°** |
| J3 (TFT, B9B-XH-A, bottom) | (165.0, 55.0), 90° | unchanged |
| J6 ↔ J3 courtyard | −0.94 mm (overlap) | **+0.81 mm** |
| J6 ↔ J3 header body gap | ≈ 0.1 mm | ≈ 1.81 mm |
| DRC | 1 error, 4 warnings | **0 errors, 1 warning (`logo` library)**, 0 unconnected, parity clean |

- **Limits of the move:** the J6 courtyard must stay outside the `NO_COMPONENTS_UNDER_LILYGO` keepout (0.063 mm margin) and the J6 body must clear the H8 M2.5 screw head (≈ 0.76 mm to a Ø5.0 head). J3 is bounded by the board edge.
- **Routing (minimal, 45°, widths unchanged):**
  - VBAT_PROT B.Cu 1.0 mm: the vertical run moved x 143.8 → 142.7 (y 47.0–56.3), clear of the H8 copper keepout.
  - VCC_3V3 F.Cu: J6.1 drop, J6.1–J6.6 link and the J6.6 → J3.1 feed re-terminated.
  - FP_TXD_IO11 / FP_RXD_IO12 (B.Cu) and FP_WAKE_IO44 (F.Cu) end segments re-terminated.
  - Zones refilled.
- **Silkscreen:** the J6 pin labels and "J6 FP R503" (B.Silk) and "R503 FP (XH 6P)" (F.Silk) moved with the connector.
- **Unchanged:** nets, pinouts, footprints and MPNs of J3/J6; schematic; every other part; stackup; outline.
- **Files:**
  - `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb`
  - `DRC_Report_Rev1.2D_2026-12-24_J3J6-Clearance.rpt` (new)
  - `renders/J3_J6_bottom_3d_Rev1.2D.png` (new)
  - `REV_1.2D_REVIEW.md` (§8, new §8a)
  - `FabRules_Audit.md`
  - this changelog
- **Pending:** physical plug/unplug test of the XHP-6 and XHP-9 housings with the other connector mated; enclosure clearance below the bottom side; H8 screw-head clearance with the real screw.

---

# Revision 8 — 2026-12-25 (external 1S BMS removed; battery via J9 to the LilyGO former BT1 pads)

Starting point: `main` @ 0d9c2c2, working tree clean apart from `.history`. Backup: `drafts/backup-before-bms-removal-20261225/`.

| File | Change |
|---|---|
| `power.kicad_sch` | U2 (BMS_1S_Strip) deleted, along with its BMS_P+ label, the P− stub wire and junction. B+ and P+ points joined, so VBAT_RAW (BT1+) → J8.1. BAT_NEG wire shortened to its label. J9.2: GND symbol and wire replaced by a BAT_NEG label. #FLG202 (GND PWR_FLAG used by the ERC exclusion) kept. Notes, J8/J9 pin text, and J9/BT1 Description updated |
| `Fleet_Device_Carrier_SMD_2Layer.kicad_sch`, `sense_relay.kicad_sch` | Power-net and layout notes: no external BMS; protection = LilyGO U7, charger = LilyGO U6 |
| `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb` | U2 footprint deleted. BMS_P+ copper → VBAT_RAW, plus F.Cu (49.5, 92) → (55, 92) → (57, 90) 2.5 mm. J8.1 → VBAT_RAW. J9.2 → BAT_NEG. New BAT_NEG route: F.Cu (74.5, 92) → (72, 92.5), via (72, 92.5), B.Cu y = 92.5 to x = 27 (2.5 mm), then 1.5 mm to J9.2. 6 GND stitching vias removed. Silkscreen: U2 "P+/B−" and "BMS 1S" note removed; J9 "1 BAT+ / 2 BAT-"; J8 "1 BAT+"; "PWR BTN: BAT+ VBAT LED+ GND". Zones refilled. Nothing else changed (checked against HEAD: only U2/J8/J9 footprints and the VBAT_RAW/BAT_NEG/BMS_P+/GND copper differ) |
| `Fleet_Device_Carrier_SMD_2Layer.net` | Re-exported (65 nets) |
| `Fleet_Device.pretty/BMS_1S_Strip_30x3.7mm.kicad_mod`, `Fleet_Device.3dshapes/BMS_1S_Strip_30x3.7mm.wrl` (deleted), `Fleet_Device.kicad_sym` (symbol `BMS_1S_Strip` removed), `power.kicad_sch` cached lib symbol removed | No unused external-BMS footprint, model or symbol left in the project libraries. Copies in the backup folder and in git history; old backup schematics/boards carry their own embedded copies |
| `BATTERY_POWER_ARCHITECTURE.md` (new) | Power and battery-connection architecture, verified LilyGO topology, BOM delta, limits |
| `REV_1.2D_REVIEW.md` (§10), `FabRules_Audit.md`, `3D_model_alignment_audit.md`, `CONTACT_PAD_PINOUT.md`, `MC34063A_BOOST_VALIDATION.md` | BMS references updated |
| `ERC_Report_Rev1.2D_2026-12-25_BMS-Removed.rpt`, `DRC_Report_Rev1.2D_2026-12-25_BMS-Removed.rpt` (new) | ERC 0 errors (1 excluded); DRC 0 errors / 0 unconnected / parity clean / 1 warning (`logo` library) |

Unchanged: LilyGO charger (CN3165) and protector (SGM41101) — on the module; IGN/STARTER sensing; MC34063A boost; L3; K1; J11; LilyGO pinout; board outline.
Pending (bench): LilyGO ship-mode activation; C1 inrush through U7 at J8 ON; total load vs U7 trip; J9 polarity at the LilyGO pads; SGM41101 thresholds (datasheet not checked).


# Revision 9 — 2026-12-25 (Fleet Keypad sub-PCB Rev 1.2 → 1.3, prototype release candidate)

Starting point: `main` @ 714eae5. Backup of the keypad files: `drafts/backup-before-keypad-rc-20261225/`. Scope: `Keypad_SubPCB/` only — **no main-board file changed**. Full description: `Keypad_SubPCB/KEYPAD_README.md`.

| File | Change |
|---|---|
| `Keypad_SubPCB/Fleet_Keypad_SubPCB.kicad_sch` | KP_J1: B5B-XH-A header → `Connector_Wire:SolderWire-0.15sqmm_1x05_P4mm_D0.5mm_OD1.5mm` (Value KEYPAD_WIRE_5P; cable = XHP-5 + 5 × SXH-001T-P0.6, AWG26). KP_H1–H4: M3 → M2.5 (`MountingHole:MountingHole_2.7mm_M2.5`). New KP_TIE1/KP_TIE2 (cable-tie NPTH, no net, excluded from BOM). Switch note XDA → DSA keycap. Notes and title block → rev 1.3, 2026-12-25. Nets and pin assignment unchanged |
| `Keypad_SubPCB/Fleet_Keypad_SubPCB.kicad_pcb` | Outline 67 × 58 → 38 × 49.5 mm. Switches re-placed at 19.05 mm pitch around (39, 44.75). M2.5 holes at (23.25/54.75, 23.0/66.5). Tie holes at (29.6, 66.5), (48.4, 66.5). KP_J1 wire pads at y 62.75. All 4 signal nets rerouted at 0.5 mm (UP/DOWN on B.Cu, OK/BACK on F.Cu), via removed; GND pours on both layers re-outlined and refilled. Silkscreen rev 1.3 + wire legends. 3D: placeholder XDA WRL → repository Outemu MX STEP + DSA 1u STEP. Footprint fields synchronised with the schematic |
| `Keypad_SubPCB/Fleet_Keypad.pretty/CableTie_Hole_NPTH_3.0mm.kicad_mod`, `Keypad_SubPCB/fp-lib-table` (new) | Project footprint library `Fleet_Keypad` with the cable-tie hole |
| `Keypad_SubPCB/KEYPAD_README.md` (new) | Wiring/pinout, cable spec, assembly and strain relief, dimensions, M2.5 hole data, 3D models and heights, validation, limitations |
| `Keypad_SubPCB/ERC_Report_Keypad_Rev1.3_2026-12-25.rpt`, `Keypad_SubPCB/DRC_Report_Keypad_Rev1.3_2026-12-25.rpt` (new) | ERC 0; DRC 0 violations / 0 unconnected / 0 parity (Rev 1.2: 9 parity field warnings) |
| `Keypad_SubPCB/renders/keypad_rev1.3_*.png` (new) | iso / top / bottom / side renders |
| `3D/Keycaps DSA/` (existing, previously untracked) | Referenced by the keypad board; must be added to git with this revision |

Electrical interface: KP_J1 pad n = XHP-5 pin n = carrier J4 pin n (1 BTN_1_UP, 2 BTN_2_DOWN, 3 BTN_3_OK, 4 BTN_4_BACK, 5 GND) — identical to Rev 1.2.
Pending: enclosure fit (no enclosure model), cable length/exit direction, physical switch/keycap check. Carrier schematic notes still say "KP_J1 JST XH 5P" (text only, main board intentionally not edited).


# Revision 10 — 2026-12-25 (Fleet Keypad sub-PCB Rev 1.3 → 1.4, fitted to svg/DESAIN-KEYPAD.svg)

Starting point: `main` @ 9a292bf (Rev 1.3 committed). Backup: `drafts/backup-before-keypad-rev1.4-20261225/`. Scope: `Keypad_SubPCB/` only — **no main-board file changed**. Details: `Keypad_SubPCB/KEYPAD_README.md`.

Reason: Rev 1.3 (38 × 49.5 mm) left no room for the case wall, seal and corner screws drawn in `svg/DESAIN-KEYPAD.svg`, and its Ø3.0 tie holes would have sat under the seal. The SVG was scaled to the 18.2 mm DSA keycap model and used for proportions only (not its canvas or PCB square).

| File | Change |
|---|---|
| `Keypad_SubPCB/Fleet_Keypad_SubPCB.kicad_pcb` | Outline 38 × 49.5 → **50 × 50 mm**. Switches kept 2 × 2 at 19.05 mm, re-centred (45, 45). M2.5 Ø2.7 NPTH holes moved to the case-wall corners, **43.0 × 43.0 mm** pattern. KP_J1 wire pads moved between the key rows (y 45). KP_TIE1/2 → 3.0 × 1.4 mm NPTH slots at (40/50, 68.2), outside the seal. Case-wall outline (opening 39.25 mm, wall 1.75 mm) on Dwgs.User, seal centreline on Cmts.User, 4 F.Cu keep-out rule areas under the wall (no tracks/vias/pads). All 4 signals rerouted, 0.5 mm, no vias; GND pours re-outlined and refilled. Silkscreen rev 1.4 and rear wiring legend. KP_J1 3D model turned to the rear. Mounting-hole/tie Description fields synced |
| `Keypad_SubPCB/Fleet_Keypad_SubPCB.kicad_sch` | Rev 1.4; layout note; KP_H1–H4 and KP_TIE1/2 Description; KP_TIE1/2 footprint → `Fleet_Keypad:CableTie_Slot_NPTH_1.4x3.0mm`. Nets and pin assignment unchanged |
| `Keypad_SubPCB/Fleet_Keypad.pretty/CableTie_Slot_NPTH_1.4x3.0mm.kicad_mod` (new) | Oval NPTH tie slot. `CableTie_Hole_NPTH_3.0mm` kept in the library (no longer used) |
| `Keypad_SubPCB/KEYPAD_README.md` | Rewritten for Rev 1.4 (SVG interpretation, pinout diagram, cable, assembly, clearances, models, validation, pending) |
| `Keypad_SubPCB/ERC_Report_Keypad_Rev1.4_2026-12-25.rpt`, `Keypad_SubPCB/DRC_Report_Keypad_Rev1.4_2026-12-25.rpt` (new) | ERC 0; DRC 0 violations / 0 unconnected / 0 parity. Rev 1.3 reports kept |
| `Keypad_SubPCB/renders/keypad_rev1.4_*.png` (new) | iso / top / bottom / side renders and plan-view clearance figure. Rev 1.3 renders kept |

Electrical interface unchanged: KP_J1 pad n = XHP-5 pin n = carrier J4 pin n (1 BTN_1_UP, 2 BTN_2_DOWN, 3 BTN_3_OK, 4 BTN_4_BACK, 5 GND).
Pending: enclosure dimensions (wall, seal, boss, wall height), keycap corner radius, cable length, physical switch/keycap fit; no IP rating claimed.
