# Fleet Device Carrier SMD — Fab-Rule Audit (2-layer, 0.30/0.30/0.80)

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
