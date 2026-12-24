# Fleet Device Rev 1.2 SMD - Revision 1.2D review: L3, BT2, Starter/Bypass, cleanup

Branch: `rev-1.2d-l3-bt2-starter` (from `main` 6807da3). Nothing committed or pushed - awaiting approval.
Source of truth: local KiCad project `Fleet_Device_Carrier_SMD_2Layer` (KiCad 10.0.8). Project revision number NOT changed
(the repository has no revision-management convention requiring it; the board silkscreen still reads "REV 1.3 SMD" while the
project/PDFs say "Rev 1.2/1.2C" - flagged for a user decision, not changed).

Status legend: DONE = changed and verified; PENDING = blocked by missing data; PROPOSED = not implemented.

## 1. L3 - MC34063A boost inductor (PENDING footprint)

| Item | Current design | Status |
|---|---|---|
| Value | 100 uH | kept (schematic note requires L >= 49 uH) |
| Footprint | `Fleet_Device:L_Sumida_CDRH127`: 2 SMD pads 5.4 x 2.9 mm at (0, +/-4.95) -> 9.9 mm centre spacing, 12.8 mm outer pad extent; Fab body 12.3 x 12.3; courtyard 13.2 x 13.3 | **PLACEHOLDER** - does not represent a 10 x 10 mm part |
| 3D model | `${KIPRJMOD}/Fleet_Device.3dshapes/L_Sumida_CDRH127.wrl` (simple placeholder box, not exported to STEP) | PLACEHOLDER |
| PCB placement | (52.0, 66.0) 0 deg; pad 1 = Net-(U3-Ipk), pad 2 = Net-(D8-A); courtyard 0.11 mm from D8 and 0.26 mm from C3 (no overlap) | unchanged |
| BOM fields (before) | Manufacturer Sumida, MPN CDRH127/LDNP-101MC, LCSC C278371 | contradicted the confirmed 10 x 10 mm part |
| BOM fields (now) | Manufacturer TBD, MPN "TBD (10x10 mm metal-composite 100uH, Isat > 1.2 A)", LCSC empty, Description states the footprint is a placeholder | DONE (schematic + PCB, parity clean) |

Why the footprint was NOT changed: no part number, datasheet or measured sample exists in the repository or project.
Metal-composite 10 x 10 mm inductors from different vendors use different terminal/land geometries, so pad size and spacing
cannot be derived from the body size. Per the review instructions the land pattern is left pending.

Electrical requirements the replacement must meet (from the existing circuit, power.kicad_sch):
- L = 100 uH (any value >= 49 uH satisfies the existing timing note; keep 100 uH unless re-calculated).
- Peak current limit: Ipk = Vsense / Rsc = 0.30 V / 0.25 ohm = 1.2 A (Rsc = R4 || R21 || R22 || R23 = 4 x 1 ohm).
  MC34063A Vipk(sense) has a min/typ/max spread (typ 0.30 V; check the exact datasheet limits) -> choose Isat with margin above
  the max-threshold current (recommend Isat >= 1.5 A).
- Irms (heat) >= the converter's RMS inductor current at minimum battery voltage (to be calculated with the chosen part).
- DCR as low as practical (boost efficiency at VBAT 3.0-4.2 V).
- Height: must clear nothing above it (L3 is outside the LilyGO outline), but record it for the enclosure.
- The old schematic note "< 2.1 A L3 Isat" referred to the CDRH127 and was replaced by "L3 Isat must be > 1.2 A".

Information required to finish L3: manufacturer + exact MPN; datasheet with body L x W x H, terminal dimensions,
recommended land pattern, Isat, Irms, DCR; a STEP model (vendor or measured).
Examples found during research (NOT verified as the user's part; for orientation only):
Vishay IHLP-4040DZ-01 100 uH (metal composite, 10.92 x 10.3 x 4.0 mm, Isat ~2.25 A per distributor data);
Bourns SRU1038-101Y (10.0 x 10.0 x 3.8 mm, Isat ~1.1 A - below the 1.2 A limit, and ferrite, not metal-composite).

## 2. BT2 - CR2032 THT holder (CONFIRMED, docs corrected)

- Schematic (mcu.kicad_sch): Value "CR2032 holder THT P20mm", footprint `Fleet_Device:BatteryHolder_CR2032_Generic_P20.0mm`,
  MPN "generic BS-1 type, pin pitch 20.0 mm", note "BT2 CR2032 -> pin 14 VBAT directly". Section title "ON-BOARD RTC DS3231SN + CR2032".
- PCB: BT2 at (91.3, 84.5) rot 180, pad 1 (rect, +) = RTC_VBAT, pad 2 (round, -) = GND. THT pads 3.0 mm / drill 1.5 mm at +/-10.0 mm (pitch 20.0 mm).
  Courtyard 28.6 x 24.0 mm; nearest courtyards BT1 0.68 mm, U8 1.11 mm, U2 1.31 mm; outside the LilyGO outline. Circuit topology unchanged.
- 3D: KLS5-CR2032-01 holder STEP + CR2032 cell STEP. Holder STEP pin pitch measured 20.2 mm vs 20.0 mm pads (0.10 mm per side);
  body centred on the pads. Distributor listings state 20 mm pitch and 8.70 mm height for KLS5-CR2032-01; the footprint description says H 7.6 mm.
- CR1220 references: the Lianxin BS-1220-2 (CR1220 SMD) section in `REV_B_SENSING_NOTES.md` is now marked SUPERSEDED.
  The unused footprint `Fleet_Device:BatteryHolder_Lianxin_BS-1220-2_CR1220_SMD` remains in the local library (not used on the board; delete on approval).
  Old drafts `*-revdraft.kicad_sch` still contain CR1220/68 uH text - they are historical drafts, not part of the project hierarchy.
- 3D audit regenerated from the current board (`3D_model_alignment_audit.md`).

Missing to fully verify BT2: actual holder manufacturer/MPN and its drawing (pin pitch and pin diameter -> drill, body outline, height,
cell insertion direction and finger clearance). Until then the THT footprint is kept unchanged and the 3D model is representative only.

## 3. Starter / emergency bypass current path (REVIEW - not safe to declare)

### 3.1 Topology (traced from schematic and PCB)
- J10 (JST VH B4P-VH): 1 IGN_IN, 2 GND_VEH (opto LED return only), 3 STARTER_COM (start feed from key START), 4 STARTER_NO (to solenoid).
- K1 Omron **G2R-1 12VDC** (not G2RL as stated in the request): pin 4 COM = STARTER_COM, pin 3 NO = STARTER_NO, pin 2 NC unconnected,
  coil pins 1 (VBOOST_12V6) / 5 (Q2 collector via D9 flyback).
- J11 (JST VH B2P-VH): 1 STARTER_NO, 2 STARTER_COM -> emergency latching button NO contact in PARALLEL with K1 COM-NO.
- F2 T2A taps STARTER_NO -> BYPASS_IN -> D5 -> 4 x 330 R -> U7 opto -> BYPASS_SENSE (IO41, active LOW).
- The starter return current does NOT pass through the board (solenoid returns via chassis); GND_VEH carries only opto LED current.
- Fail-secure: K1 de-energised -> COM-NO open -> starter disabled. The emergency button intentionally overrides this by hardware;
  firmware can only detect it while START is live (BYPASS_SENSE LOW with K1 not commanded).

Conclusion: with the current harness, the emergency bypass path (J11 contacts, button, wiring, both STARTER zones and J10.3/J10.4)
carries the full solenoid current whenever the button is used - the same current K1 carries in normal operation.

### 3.2 Verified ratings (manufacturer sources)
| Item | Verified rating | Source |
|---|---|---|
| Omron G2R-1 (1-pole standard) | 10 A @ 30 VDC resistive; **5 A @ 30 VDC inductive (L/R = 7 ms)**; rated carry 10 A; max switching 10 A, 125 VDC, 300 W; contact resistance 30 mOhm max; electrical life 100,000 ops at rated load | Omron G2R datasheet (k013_g2r_pcb_power_relay_datasheet_en.pdf) |
| JST VH | 10 A AC/DC with AWG 16 and standard header; 7 A with AWG 18 and shrouded header; 250 V; -40..+105 C incl. temperature rise; contact resistance 10 mOhm initial / 20 mOhm after test; SVH-21T-P1.1 = AWG 22-18, SVH-41T-P1.1 = AWG 20-16; JST warns against paralleling contacts to exceed the rating | JST eVH.pdf |
| Bypass button | **unknown** - no make/model in the project | - |
| PCB copper | STARTER_COM and STARTER_NO zones on F.Cu and B.Cu (~5 mm minimum neck), tinned mask openings, 23 + 35 stitching vias 1.6/0.8 mm. **Copper weight is not defined in the board stackup** (fab default, usually 1 oz) | measured from .kicad_pcb |

A solenoid is an inductive DC load, so the relevant K1 limit is the 5 A inductive rating, not the 10 A resistive or any AC figure.

### 3.3 Estimates (clearly estimates, 1 oz copper assumed)
- Each leg (J10.3 -> K1.4, K1.3 -> J10.4) is ~24 mm. At 5 mm x 35 um per layer: R ~ 2.4 mOhm per layer, ~1.2 mOhm both layers.
  At the 10 A relay carry rating (reference point only): ~12 mV and ~0.12 W per leg - copper is not the limiting element.
- IPC-2221 external-layer estimate, 5 mm x 1 oz: ~7.7 A per layer for 10 C rise, ~10 A per layer for 20 C rise.
- All end points are plated THT pads (J10, J11, K1), so both layers are joined at every pad; stitching vias only balance the layers.
- Worst-case contact losses at 10 A: K1 up to 3 W (30 mOhm max), each VH contact up to 1-2 W (10-20 mOhm). Real values are usually lower; measure.
=> The weakest links are the K1 inductive rating (5 A), the VH contact/wire rating (<= 10 A, AWG 16 only), and the unknown button.

### 3.4 Assessment
Safe operation cannot be confirmed: solenoid pull-in/hold current, system voltage and cranking duty are unknown. The board path is suitable only if the
measured solenoid (or existing starter-relay coil) current is below the G2R-1 inductive rating with margin, the harness uses AWG 16 with SVH-41T
terminals, and the button is DC-rated for that inductive current. Directly switching an excavator starter solenoid is likely to exceed this - must be measured.

### 3.5 Proposed architecture (PROPOSED, not implemented)
External automotive starter relay K_EXT, coil voltage matching the machine (12 or 24 V), contacts rated above the measured solenoid pull-in current:
- START feed (fused) -> K_EXT 30; K_EXT 87 -> solenoid. J10.3 STARTER_COM = START feed (small fused branch); J10.4 STARTER_NO -> K_EXT coil 86; coil 85 -> chassis.
- K1 and the J11 button then switch only K_EXT coil current; suppression diode or resistor across the K_EXT coil (or a relay with one built in).
- Fail-secure preserved: K1 off -> no coil current -> solenoid open. Bypass still works by energising K_EXT. BYPASS_SENSE still sees the coil feed.
- New failure mode: welded K_EXT contacts silently defeat the interlock; optional later: sense K_EXT 87.
- PCB/schematic impact: no copper or netlist change needed - only harness and documentation. The 5 mm tinned strips could later be narrowed, but are kept.

### 3.6 Measurements / data required
1. Machine system voltage (12 or 24 V) and what the START wire drives (solenoid directly or an existing starter relay).
2. Solenoid (or relay coil) pull-in and hold current at nominal and maximum voltage, inrush waveform, and the max crank duration / repetition.
3. Bypass button make/model with DC inductive rating; whether it latches (a latched button permanently defeats the immobiliser).
4. Harness wire gauge and VH terminal part number (SVH-41T-P1.1 for AWG 16).
5. Copper weight to specify in the fab order (1 oz or 2 oz).

## 4. Cleanup ("remove unused logo or text")
- Orphan `logo` footprint (no reference, 114.5, 84.5) present in the repository copy is absent from the current board - removed from the branch by syncing the board.
- No other logos/images remain on the board (footprints without pads: 0).
- Stale front-silk J8 label "PWR BTN: P+ VBAT LED+ LED-" corrected to "PWR BTN: P+ VBAT LED+ GND" (J8 pin 4 is GND since the XH change).
- All other silk texts reference existing connectors/parts and were kept.

## 5. Verification (KiCad 10.0.8 CLI on the revised files)
- DRC with schematic parity, all severities: 0 violations, 0 unconnected pads, 0 parity issues (`DRC_Report_Rev1.2D.rpt`). Previous reports (FabRules, Res2512, LilyGO_Rot180): also 0/0/0.
- ERC: 1 error, pre-existing and identical on the unmodified schematic: U3 pin 2 (SwE, open-emitter pin type) on the same net as PWR_FLAG #FLG202 (`ERC_Report_Rev1.2D.rpt`).
  It is a pin-type conflict, not a wiring fault; fix by removing #FLG202 or excluding the check (not changed - user decision).
- Project ignores some checks (no courtyard, footprint filters, etc.) - listed in the reports.
- 3D: 76 footprints, 75 model entries, 0 missing files; only H1-H4 unmodelled; L3 and K1 are WRL placeholders.
