# HARDWARE_CORRECTION_CHANGELOG — Rev 1.2D / sensing Rev B.1 (2026-12-22)

Repository: `D:\DIY PROJECT\FLEET-DEVICE\hardware-design` (branch `main`, HEAD 71156dd). **Not committed, not pushed.**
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
