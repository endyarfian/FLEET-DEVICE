# Fleet Device Carrier SMD — Fabrication / Manufacturing Audit

## Rev 1.2D update (2026-12-22)

KiCad 10.0.8 DRC with `--schematic-parity --severity-all` on the Rev 1.2D board: **0 violations, 0 unconnected pads, 0 parity issues**
(`DRC_Report_Rev1.2D_2026-12-22.rpt`). The fab-rule numbers in the 2026-12-19 table below are unchanged (no copper, pad, via or zone geometry was modified in Rev 1.2D).

### Copper thickness — PENDING VERIFICATION (designer decision required)
- The `.kicad_pcb` contains **no board stackup section**, so no copper weight is specified anywhere in the fabrication data. Fab houses will use their default (commonly 1 oz / 35 µm outer) unless told otherwise.
- Rev 1.2D adds a note on layer **Cmts.User** below the board outline: *"FAB NOTE (Rev 1.2D): COPPER THICKNESS NOT YET SPECIFIED. Designer must select and document outer-layer copper weight (e.g. 1 oz / 2 oz) before ordering."* The note is not on a copper, mask or silkscreen layer and does not affect fabrication output.
- Action before ordering: choose the copper weight, enter it in Board Setup → Physical Stackup, and state it on the order.

### Current-carrying paths (measured from the board; capacities are estimates)
Capacities below are **IPC-2221 external-layer estimates for 1 oz copper and 10 °C rise**, per layer. They are estimates only; a wide track or zone does not by itself prove adequate current capacity — the copper weight above, the connector/terminal ratings and the actual load current must also be confirmed.

| Path | Net(s) | Copper on board | Est. capacity (1 oz, ΔT 10 °C) | Load current | Status |
|---|---|---|---|---|---|
| 18650 / BMS / battery link | VBAT_RAW, BAT_NEG, BMS_P+ | 2.5 mm tracks | ≈ 4.6 A per layer | LTE TX bursts 1.5–2 A (LilyGO; per schematic note, not measured here) | Plausible; PENDING copper weight |
| Battery to loads | VBAT_PROT | 2.5 / 2.0 / 1.5 / 1.0 mm main path; 0.6 / 0.4 mm branches | 0.4 mm ≈ 1.2 A, 1.0 mm ≈ 2.4 A | per branch — PENDING branch-by-branch review | PENDING |
| MC34063A inductor / sense | Net-(U3-Ipk) | 1.5 mm (L3 ↔ Rsc bank); 0.4 mm only to U3 pin 7 sense input (no load current) | ≈ 3.2 A | ≤ 1.41 A peak (current-limit max), ≈ 0.6 A rms (estimate) | OK by estimate |
| MC34063A switch node | Net-(D8-A) | 1.0 / 1.5 mm, ≈ 21 mm | ≈ 2.4 A | same pulses as above | OK by estimate |
| Boost output | VBOOST_12V6 | 1.5 mm | ≈ 3.2 A | K1 coil ≈ 46 mA | OK |
| Starter control | STARTER_COM, STARTER_NO | zones on F.Cu + B.Cu, ≈ 5 mm minimum neck, tinned mask openings, 23 + 35 stitching vias 1.6/0.8 mm; THT pads J10/J11 2.7 mm / 1.7 mm drill, K1 3.0 / 1.3 mm | ≈ 7.7 A per layer | **OEM starter relay coil current — PENDING measurement** (the board does not carry solenoid current) | Capacity margin expected to be large but unproven |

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

No DRC or ERC **exclusions** are stored in the project (both lists empty).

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
