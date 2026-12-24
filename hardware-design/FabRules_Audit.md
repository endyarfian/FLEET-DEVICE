# Fleet Device Carrier SMD — Fabrication / Manufacturing Audit

> **2026-12-25 — external BMS removed:**
> - U2 deleted. BMS_P+ copper renamed VBAT_RAW, plus a 2.5 mm link at the former U2 pads.
> - New BAT_NEG route to J9.2 (B.Cu y = 92.5, via (72.0, 92.5)).
> - 6 GND stitching vias removed (5 at y = 92.5, x 35–45; 1 at (22.5, 92.5)).
>
> DRC `DRC_Report_Rev1.2D_2026-12-25_BMS-Removed.rpt`: 0 errors, 0 unconnected, parity clean, 1 warning (`logo` library). See `BATTERY_POWER_ARCHITECTURE.md`.
>
> **Current state (2026-12-24):**
> - **No copper, pad, via or zone was changed** by the 2026-12-24 corrections (L3 fields, TP203 silkscreen "START" → "BYPASS", J10/J11 descriptions).
> - **J3/J6 clearance fixed (2026-12-24):** J6 moved −1.75 mm in X, and VBAT_PROT/VCC_3V3/FP_* tracks re-terminated (see `REV_1.2D_REVIEW.md` §8a).
> - DRC `DRC_Report_Rev1.2D_2026-12-24_J3J6-Clearance.rpt`: **0 errors, 0 unconnected, parity clean, 1 warning** (`logo` library not registered).
> - Starter-path copper re-measured: the narrowest STARTER_COM neck is ≈ 3.1 mm per layer (J10.3 → K1.4), not ≈ 5 mm (table below updated).
> - L3 = `Inductor_SMD:L_Wuerth_HCI-1040`; the FXL1040 / Sumida sections below are history.

> **Update 2026-12-23 (rev. 4):** L3 → `Inductor_SMD:L_Wuerth_HCI-1040`: two 3.5 × 4.0 mm roundrect pads, 8.0 mm pitch, rotation 270°, centre (52.25, 65.95). GND via (50.0, 67.5) moved to (50.0, 66.8). DRC `DRC_Report_Rev1.2D_2026-12-23_L3-HCI1040.rpt`: 0 violations, 0 unconnected, parity clean. L3 pad 1 ↔ VBAT_PROT trunk margin now 1.45 mm (was 0.40 mm).

## Rev 1.2D update (2026-12-22, revision 3: L3 footprint → Inductor_SMD:L_Changjiang_FXL1040)

- **DRC result.** KiCad 10.0.8 DRC with `--schematic-parity --severity-all` on the final board: **0 violations, 0 unconnected pads, 0 parity issues** (`DRC_Report_Rev1.2D_2026-12-22_L3-FXL1040.rpt`).
- **Fab-rule table.** The numbers in the 2026-12-19 table below still apply.
- **Copper changes since then:**
  - Rev. 2: L3 CDRH127 pads → Sumida CDRH104R pads.
  - **Rev. 3:**
    - L3 → `Inductor_SMD:L_Changjiang_FXL1040`: two 4.1 × 4.1 mm roundrect pads, 9.5 mm pitch, footprint rotation 270°, centre (52.25, 65.95).
    - Six short L3 pad re-terminations with 45° bends.
    - **D8 moved +0.25 mm in Y**, its two vertical tracks following.
    - Zones refilled.
  - The fitted part remains the Sumida CDRH104RNP-101NC; see `REV_1.2D_REVIEW.md` §2.
- **Tightest margins after the change:**
  - L3 pad 1 ↔ VBAT_PROT track: 0.40 mm (rule 0.40, Battery/Power12).
  - L3 pad 2 ↔ GND via: 0.40 mm (rule 0.40).
  - L3 ↔ D8 courtyards: 0.005 mm; D8 ↔ C6 courtyards: 0.01 mm.

### Fabrication capability check — JLCPCB (assumed manufacturer; confirm)
No manufacturer is named for this board. JLCPCB was used for the parts check earlier in the project, so its published capabilities page (jlcpcb.com/capabilities/pcb-capabilities, read 2026-12-22) was used:

| Item | JLCPCB 2-layer limit | This board | Result |
|---|---|---|---|
| Outer copper options | 1 / 2 / 2.5 / 3.5 / 4.5 oz | 2 oz | OK |
| Min. track width / spacing at 2 oz | 0.16 / 0.16 mm (6.5 / 6.5 mil) | 0.30 / 0.30 mm min (project rules) | OK |
| PTH annular ring at 2 oz | ≥ 0.254 mm | vias 1.5 / 0.8 mm → 0.35 mm; smallest THT ring 0.35 mm | OK |
| Min. via hole / diameter | 0.15 / 0.25 mm | 0.8 / 1.5 mm (Starter 0.8 / 1.6) | OK |
| Via hole-to-hole | 0.2 mm | ≥ 0.5 mm (rule) | OK |
| Pad hole-to-hole | 0.45 mm | ≥ 0.5 mm (rule) | OK |
| Soldermask bridge at 2 oz | min. pad spacing 0.20 mm | smallest SMD pad gap 0.656 mm (SOT-23) | OK |
| Board thickness | 1.6 mm standard (±10 % for ≥ 1.0 mm) | 1.60 mm nominal | OK |
| Average hole plating | 18 µm | — | used for via current estimates |

- The KiCad stackup (1.44 mm core, 2 × 0.070 mm copper, 2 × 0.010 mm mask) is a **nominal design stackup**. JLCPCB builds its own 1.6 mm 2 oz stackup, which is acceptable because no impedance control is required.
- **Fab compatibility is confirmed only for JLCPCB's published limits.** If a different manufacturer is used, repeat this check against its capability sheet.

### Copper thickness — DECIDED: 2 oz outer copper (updated 2026-12-22, revision 2)
- **Agreed external copper weight: 2 oz (70 µm) on F.Cu and B.Cu.** This replaces the earlier undecided / 1 oz assumption.
- The board file now contains a **physical stackup**: F.Mask 0.01 mm, F.Cu 0.070 mm, FR-4 core 1.44 mm (εr 4.5), B.Cu 0.070 mm, B.Mask 0.01 mm → 1.60 mm total. KiCad reloads it as a 1.6 mm board with a stackup.
- The Cmts.User fabrication note now reads: *"FAB NOTE (Rev 1.2D): OUTER COPPER 2 oz (70 um) BOTH LAYERS - AGREED, see board stackup. 1.6 mm FR-4, 2 layers. Order with 2 oz finished outer copper; confirm the fab's minimum track/space for 2 oz (board min 0.30/0.30 mm)."*
- **Action when ordering:**
  - Select 2 oz outer copper.
  - Confirm the fab's 2 oz minimum track/space and annular ring. Many fabs require ≥ 0.2–0.25 mm at 2 oz; this board's minimum is 0.30/0.30 mm.
  - Confirm 2 oz is available with 0.8 mm vias.
- KiCad's DRC does not check the fab's 2 oz process limits.

### Current-carrying paths (measured from the board; capacities are estimates)
- Capacities are **IPC-2221 external-layer estimates for 2 oz copper and a 10 °C rise**, per layer. The 1 oz figures are shown for reference.
- A wide track or zone alone does not prove capacity. Connector/terminal ratings and the actual load current still govern.

| Path | Net(s) | Copper on board | Est. capacity 2 oz (1 oz) | Load current | Status |
|---|---|---|---|---|---|
| 18650 / battery link (external BMS removed 2026-12-25) | VBAT_RAW (BT1+ → J8.1), BAT_NEG (BT1− → J9.2), VBAT_PROT (J8.2 → J9.1) | 2.5 mm tracks; BAT_NEG 1.5 mm for the last 3 mm into J9.2 | ≈ 7.7 A (4.6 A) | LTE TX bursts 1.5–2 A (LilyGO, per schematic note; not measured) | Margin by estimate |
| Battery to loads | VBAT_PROT | 2.5 / 2.0 / 1.5 / 1.0 mm main path; 0.6 / 0.4 mm branches | 0.4 mm ≈ 2.0 A (1.2 A); 1.0 mm ≈ 3.9 A (2.4 A) | per branch — PENDING branch-by-branch review | PENDING |
| MC34063A inductor / sense | Net-(U3-Ipk) | 1.5 mm (L3 ↔ Rsc); 0.4 mm only to U3 pin 7 sense input | ≈ 5.3 A (3.2 A) | ≤ 1.45 A peak start-up [model], ≤ 0.4 A rms | OK by estimate |
| MC34063A switch node | Net-(D8-A) | 1.0 / 1.5 mm | ≈ 3.9 A (2.4 A) | same pulses | OK by estimate |
| Boost output | VBOOST_12V6 | 1.5 mm | ≈ 5.3 A (3.2 A) | K1 coil 32–59 mA | OK |
| Starter control | STARTER_COM, STARTER_NO | zones on F.Cu + B.Cu (solid pad connection), min neck ≈ 3.1 mm STARTER_COM (J10.3→K1.4), ≈ 12 mm STARTER_NO; tinned mask openings, 23 + 35 stitching vias 1.6/0.8 mm; THT pads J10/J11 2.7/1.7 mm, K1 3.0/1.3 mm (re-measured 2026-12-24) | ≈ 9.0 A per layer (5.4 A) at the 3.1 mm neck | OEM starter-relay coil current — PENDING measurement (board does not carry solenoid current). Governing limit is K1: 5 A at 30 VDC inductive (L/R 7 ms); JST VH ≤ 10 A (AWG 16) | Margin expected, unproven |

### Ignored checks (project settings) and relevance
| Check (DRC) | Effect | Matters for manufacturing? |
|---|---|---|
| missing_courtyard | footprints without a courtyard are not reported | Currently none — all 76 footprints have courtyards, so nothing is hidden. Re-enable before adding new parts. |
| footprint_filters_mismatch | symbol footprint filters vs assigned footprint | No (library hygiene only). |
| footprint_type_mismatch | SMD/THT attribute vs pad types | Low — can affect pick-and-place file inclusion; review the CPL file. |
| track_not_centered_on_via | cosmetic | No. |
| tuning_profile_track_geometries | length tuning | No (no tuned nets). |
| Custom rule `LilyGO standoff vs header socket courtyard` (.kicad_dru, severity ignore) | H5–H8 vs J1/J2 courtyard clearance not checked | Mechanical: documented 0.8 mm physical clearance of the hex standoff; verify with real standoffs. |

| Check (ERC) | Matters? |
|---|---|
| single_global_label, four_way_junction, simulation_model_issue, footprint_filter | No for manufacturing (readability / simulation / library hygiene). |

**Exclusions:** DRC exclusions — none stored. ERC exclusions — **exactly one**, stored in `Fleet_Device_Carrier_SMD_2Layer.kicad_pro` → `erc.erc_exclusions`. It covers the `pin_to_pin` marker U3 pin 2 (SwE, open emitter) / `#FLG202` pin 1 (power output) on sheet 2, with an engineering comment. It is scoped to that single marker by its sheet path and pin UUIDs. The global symbol pin type and the ERC pin matrix are unchanged. Confirmed present in the project file and reported as "excluded" in `ERC_Report_Rev1.2D_2026-12-22_L3-FXL1040.rpt`.

---

## 2026-12-19 fab-rule audit (still valid for Rev 1.2D geometry)


Board: Fleet_Device_Carrier_SMD_2Layer.kicad_pcb · KiCad 10.0.8 DRC (`--severity-all --schematic-parity`):
**0 violations, 0 unconnected, 0 parity issues** → DRC_Report_FabRules.rpt
Backup: drafts/before-20261219-fabrules/ (kicad_pro, kicad_pcb, kicad_dru)

| Metric | Fab limit | Actual board minimum | Changed / relocated / removed | Result |
|---|---|---|---|---|
| Track width | ≥ 0.30 mm | 0.35 mm | 0 widened needed; signal/VCC nets re-routed for big vias; no net narrowed | PASS |
| Copper clearance (track/pad/via/zone) | ≥ 0.30 mm | 0.35 mm | rules: min_clearance 0.25→0.30 | PASS |
| Via drill | ≥ 0.80 mm | 0.80 mm | 486 vias were 0.40/0.50/0.60 → all 0.80 | PASS |
| Via outer diameter | ≥ 1.40 mm | 1.50 mm (Starter 1.60) | 386 × 1.50/0.80, 58 × 1.60/0.80 | PASS |
| Via annular ring | ≥ 0.30 mm | 0.35 mm | — | PASS |
| Via pitch (GND stitching / Starter) | ≥ 1.9–2.2 / ≥ 2.2–2.5 mm | 2.5 / 2.5 mm (any via pair 2.0) | GND stitching 384→337, signal vias 102→49 | PASS |
| PTH pad drill | ≥ 0.80 mm | 0.95 mm | 0 (already compliant) | PASS |
| PTH annular ring | ≥ 0.30 mm | 0.35 mm (J7/J9 XH) | 0 | PASS |
| NPTH drill | ≥ 0.80 mm | 2.39 mm | 0 | PASS |
| Hole clearance | ≥ 0.30 mm | 0.30 mm (H1 NPTH ↔ GND pour) | rule 0.25→0.30 | PASS |
| Hole-to-hole | ≥ 0.50 mm | 1.40 mm | rule 0.25→0.50 | PASS |
| Copper-to-edge | ≥ 0.50 mm | 0.50 mm | — | PASS |
| Zone clearance / min width (GND, GND_VEH) | ≥ 0.30 mm | 0.35 / 0.30 mm | unchanged, refilled | PASS |
| Zone clearance / min width (STARTER) | ≥ 0.30 mm | 1.0 / 0.5 mm | unchanged, refilled | PASS |
| Thermal gap / spoke | ≥ 0.30 mm | 0.50 / 0.50 mm | unchanged | PASS |
| GND_VEH isolation | ≥ 3.0 mm | ≥ 3.0 mm (DRC rule "Vehicle isolation 3 mm", 0 violations) | unchanged | PASS |
| Vias in BMS_NO_COPPER keepout | 0 | 0 (DRC keepout check) | — | PASS |
| Components on B.Cu | 0 | 0 (72 footprints all F.Cu) | — | PASS |
| 3D models linked | 0 lost | 71 / 71 identical to backup (paths, offsets, rotations) | 0 | PASS |
| SMD intra-footprint pad gap | ≥ 0.30 mm | 0.656 mm (Q1/Q2 SOT-23); SOIC U3/U8 0.67; SMDIP-4 U6/U7 0.76 | report only, no pad edits | PASS |

Project rules (.kicad_pro): min track 0.30, min clearance 0.30, min via Ø 1.50, annular 0.30, min THT hole 0.80,
hole clearance 0.30, hole-to-hole 0.50, edge 0.50. Via presets 1.50/0.80 and 1.60/0.80.
Net classes: Default/Rail/Ground/Battery/Power12 vias 1.50/0.80, Starter 1.60/0.80; track widths and class clearances unchanged.

Notes
- Vias are tented both sides (board setup), including all vias under the LilyGO module (allowed by NO_COMPONENTS_UNDER_LILYGO).
- RELAY_CTRL (R16 escape) and IGN_SENSE (R13–C14–U6) were hand-routed on F.Cu to fit the 1.5 mm vias; VBAT_PROT via moved to (77.6, 66.9).
- STARTER_COM / STARTER_NO copper (≥5 mm zones, tinned mask openings, 58 stitching vias at 2.5 mm pitch) was not altered other than drill already 0.80.
