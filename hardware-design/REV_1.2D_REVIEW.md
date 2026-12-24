# Fleet Device Rev 1.2 SMD — Rev 1.2D hardware review (sensing Rev B.1)

**Document revision 6 — 2026-12-24.** This text describes the **current** design state: git `main` at f257227 plus the 2026-12-24 corrections (L3 documentation, TP203 label, starter-path review). It replaces document revisions 1–5. Their superseded statements are summarised in §9; the full texts are in git history and in the `drafts/backup-*` folders. Tool: KiCad 10.0.8 (CLI).

Status keys: FIXED · VERIFIED · PENDING VERIFICATION · REQUIRES DESIGN DECISION · NOT MODIFIED.

## 1. Revision designation — FIXED
- Schematic sheets carried rev 1.2 (root) / 1.2B (sub-sheets). The released PDFs run Rev 1.2 → 1.2B → 1.2C, and the design changed after 1.2C.
- "REV 1.3 SMD" on the silkscreen had no supporting record in the project history.
- Now set: all four sheet title blocks rev = **1.2D**; PCB title block rev = 1.2D; silkscreen "REV 1.2D SMD"; sensing sub-revision **Rev B.1**. The keypad sub-PCB is unaffected.

## 2. L3 — 100 µH boost inductor (MC34063A)

### 2.1 Current state
| Item | Value | Status |
|---|---|---|
| Fitted part | **100 µH nominal, 1040 package (≈ 10 × 10 × 4 mm), WE-HCI 1040 compatible footprint.** Manufacturer: **Pending confirmation**. MPN: **Pending confirmation**. | PENDING VERIFICATION (maker/MPN) |
| PCB footprint | **`Inductor_SMD:L_Wuerth_HCI-1040`** (KiCad 10 stock library): two 3.5 × 4.0 mm pads at ±4.0 mm (8.0 mm pitch) | NOT MODIFIED (kept as approved) |
| Placement | Centre (52.25, 65.95), rotation 270°; pad 1 = Net-(U3-Ipk) at (52.25, 61.95), pad 2 = Net-(D8-A) at (52.25, 69.95) | VERIFIED (DRC, netlist) |
| Schematic | `power.kicad_sch` L3: Value 100uH; Footprint `Inductor_SMD:L_Wuerth_HCI-1040`; Manufacturer / MPN = "Pending confirmation"; Description = 1040-package, WE-HCI 1040 compatible footprint | FIXED (2026-12-24) |
| 3D model | Stock `${KICAD10_3DMODEL_DIR}/Inductor_SMD.3dshapes/L_Wuerth_HCI-1040.step` (10.2 × 10.2 × 4.0 mm body, axis-aligned, rotation/offset 0); file present in the KiCad 10 installation | NOT MODIFIED |
| Mechanical | The model body lies inside the footprint courtyard; DRC shows no courtyard conflict around L3 (nearest: D8 ≈ 1.0 mm courtyard gap) | VERIFIED in KiCad (no physical part yet) |

- **No Würth part number is assigned.** The Würth WE-HCI design kit 744355 lists 1040-size values only up to 5.6 µH. A Würth WE-HCI 1040 at 100 µH could therefore not be confirmed. The footprint is used as the land pattern for the user's 100 µH 1040-package part.
- **Before ordering:** compare the purchased part's recommended land pattern and terminal drawing with the HCI-1040 pads (3.5 × 4.0 mm at ±4.0 mm). A different terminal layout would need a footprint change; none is made now.
- The Sumida CDRH104RNP-101NC is **no longer the documented L3 part** (see §9). Its datasheet values remain in `MC34063A_BOOST_VALIDATION.md` only as the historical basis of the analytical model and are labelled as such there.

### 2.2 Functional acceptance (boost converter) — PENDING hardware test
L3 only has to let the existing converter do its job. The practical acceptance criteria are:
1. VBOOST_12V6 reaches ≈ 12 V (design 12.61 V; test window 11.99–13.2 V at TP206).
2. K1 (Omron G2R-1-12VDC) pulls in consistently at the lowest intended battery voltage (3.0 V).
3. K1 stays energised without unintended release during long ON periods.
4. No abnormal heating of L3, U3, D8 or C6 in normal operation.

None of these has been tested on hardware yet.

### 2.3 Electrical — NOT MODIFIED (frozen design)
- Value, topology, Rsc (4 × 1 Ω = 0.25 Ω), R5 (56 Ω), C3/C4/C6/C7 are unchanged.
- Converter analysis: `MC34063A_BOOST_VALIDATION.md` (CONDITIONAL PASS).

## 3. Starter control path — wording FIXED, topology NOT MODIFIED, layout reviewed 2026-12-24

### 3.1 Function and trace (VERIFIED against schematic netlist and PCB pads)
- Key START → J10.3 STARTER_COM → K1 COM–NO (closed only when IO21 energises K1) → J10.4 STARTER_NO → **OEM starter relay coil** → OEM relay contacts → starter solenoid. **The board never carries starter-motor or solenoid current.**
- Netlist: `STARTER_COM` = J10.3, J11.2, K1.4 (COM); `STARTER_NO` = J10.4, J11.1, K1.3 (NO), F2.1. K1.2 (NC) is unconnected.
- J11 (JST VH 2-pin) is the **external latching emergency bypass switch**, electrically in parallel with K1 COM–NO. With the bypass latched ON, the key START works even if this board fails. Latching behaviour unchanged.
- F2 (T2A) taps STARTER_NO into the U7 sensing string (BYPASS_IN → D5 → 4 × 330 Ω → U7 LED). The logic-side output is BYPASS_SENSE (TP203 "BYPASS").
- The PCB pad nets match the schematic: DRC with schematic parity is clean.
- The J10/J11 Description fields wrongly read "Generic screw terminal, 01x02/01x04". They now describe the JST VH headers and their pin functions in both the schematic and the PCB (FIXED 2026-12-24). Pin assignments are unchanged.

### 3.2 Copper and connectors (measured from the current board)
| Element | Measured | Rating / estimate | Source |
|---|---|---|---|
| STARTER_COM zone (F.Cu + B.Cu, solid pad connection, 23 stitching vias 1.6/0.8 mm) | Narrowest neck J10.3 → K1.4: **≈ 3.1 mm per layer**; J11.2 → K1.4 ≈ 4.75 mm | ≈ 9 A per layer (IPC-2221 external, 2 oz, ΔT 10 °C; [CALC]) | erosion analysis of the filled zones |
| STARTER_NO zone (F.Cu + B.Cu, solid, 35 stitching vias) | Narrowest neck J10.4/J11.1 → K1.3: ≈ 12 mm | ≫ 10 A ([CALC]) | same |
| Mask | STARTER zones have tinned (mask-open) areas | — | plot `renders/starter_path_FCu_Rev1.2D.png` |
| J10 / J11 pads | THT 2.7 mm pad, 1.7 mm drill; JST B4P-VH / B2P-VH | JST VH: **10 A max with AWG 16**, 7 A with AWG 18 (shrouded header); 250 V. The actual rating depends on the terminal (SVH-21T-P1.1: AWG 22–18; SVH-41T-P1.1: AWG 20–16) and the wire | JST VH catalogue (jst-mfg.com) |
| K1 contacts | THT 3.0 mm pad, 1.3 mm drill | Omron G2R-1: 10 A at 30 VDC resistive, **5 A at 30 VDC inductive (L/R = 7 ms)** | Omron G2R datasheet |

- **Assessment:** for a relay-coil load, the governing limit is **K1's DC inductive rating (5 A at 30 VDC, L/R 7 ms)**, not the copper or the VH header. The copper (≈ 3.1 mm × 2 layers, 2 oz) and the VH header have more capacity than that contact limit. The layout is reasonable **provided** the OEM coil current is well below 5 A.
- The earlier figure "≈ 5 mm min neck" (FabRules audit, 2026-12-19) was measured before the connector reposition. It is corrected to ≈ 3.1 mm. The conclusion does not change.
- No copper, connector or topology change was made.

### 3.3 External verification required (PENDING — values are not invented)
| Item | Needed evidence | Acceptance |
|---|---|---|
| OEM starter relay coil current, steady and inrush, at the system voltage (12 V or 24 V) | OEM relay datasheet, or a clamp/shunt measurement on the machine | Well below 5 A. Inductive turn-off (coil L/R) ≤ 7 ms, or derate K1 per Omron |
| OEM relay coil suppression (internal diode/resistor?) | OEM datasheet or a scope capture of the turn-off spike | Spike within K1/J11 switch and VH voltage limits; affects contact life |
| Bypass switch DC rating | Make/model of the latching switch | DC rating ≥ coil current at the system voltage (inductive) |
| Harness wire gauge and VH terminal part number | Harness drawing | Terminal matches the wire; VH current at that gauge ≥ coil current |
| System voltage range | Machine documentation | Within K1 30 VDC contact rating and VH 250 V |

## 4. Sensing — documentation FIXED (Rev B.1 active)
- `REV_B_SENSING_NOTES.md`: 4 × 330 Ω (1,320 Ω) per channel.
- Currents: IF ≈ 5.5 / 7.8 / 16.9 / 20.5 mA nominal at 9 / 12 / 24 / 28.8 V; worst-case 21.7 mA and 0.148 W per resistor.
- Not ISO 7637-2 / ISO 16750-2 qualified.
- Low-voltage (< 9 V) detection: PENDING bench test.

## 5. ERC — U3 pin 2 / #FLG202 — FIXED (documented exclusion)
- U3 (MC34063ADR2G) pin 2 SwE is tied to GND, as in the onsemi step-up application. The GND net is driven by PWR_FLAG #FLG202. KiCad's pin matrix flags open-emitter vs power-output, which is a pin-type artefact, not a wiring fault.
- **One** exclusion is stored in `Fleet_Device_Carrier_SMD_2Layer.kicad_pro` (`erc.erc_exclusions`, 1 entry, with an engineering comment), scoped to this exact marker.
- The global symbol pin type and the pin-conflict matrix are **unchanged**.

## 6. BT2 — CR2032 THT holder — PENDING VERIFICATION (physical confirmation required)
- **Footprint** `Fleet_Device:BatteryHolder_CR2032_Generic_P20.0mm`: Ø3.0 mm pads, Ø1.5 mm drills, **20.0 mm pitch**. Not modified.
- **3D model** (third-party KLS5-CR2032-01 STEP): leads measured in the file at 20.2 mm centre-to-centre.
- KLS lists stamped brass sheet terminals, 8.70 mm height and a 20 mm pitch (distributor data). The STEP already differs from that terminal description, so the 0.2 mm is most likely a **model approximation**. Even if it were real, it fits inside the Ø1.5 mm drills.
- **Required:** caliper measurement of the purchased holder, or its manufacturer drawing. No footprint change until then.

## 7. Manufacturing
- **Copper:** 2 oz (70 µm) outer copper on both layers, defined in the board stackup (F.Mask 0.01, F.Cu 0.070, FR-4 core 1.44, B.Cu 0.070, B.Mask 0.01 = 1.60 mm nominal) and in the Cmts.User fab note.
- **Fab capability check:** against JLCPCB's published 2-layer capabilities, assuming JLCPCB because no manufacturer has been named. Details are in `FabRules_Audit.md`.
- Ignored check classes are documented in `FabRules_Audit.md`.

## 8. Validation (actual runs, KiCad 10.0.8, files of 2026-12-24)
- **ERC** (`ERC_Report_Rev1.2D_2026-12-24_FinalCorrections.rpt`, `--severity-all --severity-exclusions`): **0 errors; 1 warning, which is the excluded U3 pin 2 / #FLG202 marker** (§5). KiCad's summary line counts it as "Errors 0, Warnings 1".
- **DRC — current** (`DRC_Report_Rev1.2D_2026-12-24_J3J6-Clearance.rpt`, `--schematic-parity --severity-all`, after the J3/J6 fix in §8a): **0 errors, 0 unconnected pads, 0 footprint/schematic-parity errors, 1 warning**:
  - `lib_footprint_issues`: the `logo` footprint library is not in the project library table (logo footprint G***, a board-only graphic). Not a manufacturing issue. Register the library or ignore it.
- DRC before the J3/J6 fix (`DRC_Report_Rev1.2D_2026-12-24_FinalCorrections.rpt`) had 5 findings: the J6/J3 courtyard overlap error, 3 J3/J6 B.Silkscreen overlaps, and the `logo` warning. The first four are resolved (§8a).
- Netlist connectivity is identical to the previous netlist: 66 nets, same nodes. Only field text changed.
- 3D: L3 model path resolves; L3 body inside its courtyard.

## 8a. J3 / J6 connector clearance — FIXED 2026-12-24 (physical verification still required)
- **Problem:** the bottom-side JST-XH headers J6 (R503, B6B-XH-A) and J3 (TFT, B9B-XH-A) had overlapping courtyards (≈ 0.94 mm, along J3 pins 1–3). The J6 pin-6 end wall sat ≈ 0.1 mm from J3's long side.
- **Fix:** J6 moved **−1.75 mm in X**: (146.5, 52.5) → **(144.75, 52.5)**, 0°, bottom side. **J3 unchanged** at (165.0, 55.0), 90°, bottom side. Footprints, MPNs, orientation, pinout and nets are unchanged.
- **Why only 1.75 mm:** the move left is bounded by two existing constraints:
  - the `NO_COMPONENTS_UNDER_LILYGO` keepout (x ≤ 141.692 mm). J6's courtyard is now 0.063 mm inside the allowed side.
  - the H8 M2.5 standoff screw head on the bottom side. The J6 body is 3.26 mm from the H8 centre, i.e. ≈ 0.76 mm from a Ø5.0 pan head.

  J3 cannot move: the board edge is 2.6 mm from its body, with a VCC_3V3 track beside it.
- **Result (measured on the board):**
  - J6 ↔ J3 courtyard gap: **0.81 mm** (was −0.94 mm overlap).
  - Header body gap: ≈ **1.81 mm** between the J6 pin-6 end wall and J3's long side (was ≈ 0.1 mm).
  - J6 courtyard to the LilyGO keepout: 0.063 mm.
  - DRC: no courtyard or silkscreen findings.
- **Routing changed (minimal, all 45°, widths kept):**
  - VBAT_PROT (B.Cu, 1.0 mm): the vertical run moved from x = 143.8 to **x = 142.7** between y = 47.0 and 56.3, to clear the J6 pin-1 pad. It runs outside the H8 copper keepout (≥ 0.2 mm).
  - VCC_3V3 (F.Cu): pin-1 drop (0.8 mm), pin-1 ↔ pin-6 link at y = 54.3 (0.6 mm), and pin-6 → J3.1 feed (0.6 mm) re-terminated on the new pads.
  - FP_TXD_IO11 (B.Cu), FP_RXD_IO12 (B.Cu), FP_WAKE_IO44 (F.Cu): last segments re-terminated (0.35 mm).
  - Zones refilled.
  - No other part or net was touched.
- **Silkscreen:** the J6 pin labels ("1 3V3" … "6 3V3"), "J6 FP R503" (B.Silkscreen) and "R503 FP (XH 6P)" (F.Silkscreen) moved −1.75 mm with the connector. J3 labels unchanged. No silkscreen DRC findings.
- **Cable-housing access (assessment, not proven):** JST XH: header 7.0 mm high; mated height 9.8 mm; the XHP housing sits inside the header shroud, so ≈ 2.8 mm of housing stands above the header for gripping.
  - **J6** can be gripped on both long sides, which are free on the bottom side, and removed without touching J3.
  - **J3** can be gripped along its inner long side at pins 4–9 (y ≈ 32.6–49.1, no bottom-side neighbour) and at its two short ends. Only the pin 1–3 stretch of that side faces J6, 1.8 mm away. The outer side is 2.6 mm from the board edge.
  - The ≈ 1.8 mm gap between J6's end and J3 is enough for a fingernail or tweezer tip, not for fingers.
  - **PENDING physical verification:** fit both mating housings (XHP-6, XHP-9) on an assembled board and unplug each with the other in place. Check the enclosure clearance below the bottom side (no enclosure model exists), cable bend radius and the H8 screw head.
- Render: `renders/J3_J6_bottom_3d_Rev1.2D.png`.

## 10. External BMS removed — FIXED 2026-12-25 (bench verification required)
Details: `BATTERY_POWER_ARCHITECTURE.md`.

- **Removed:**
  - U2 BMS strip (DW01A + FS8205A) and its footprint, including the rule areas inside the footprint;
  - net BMS_P+;
  - the U2 P− → GND connection;
  - silkscreen "BMS 1S – NO COPPER UNDER STRIP" and the U2 "P+" / "B−" labels.
- **Kept:**
  - BT1 (carrier 18650 holder), which now replaces the LilyGO onboard holder;
  - J8 latching power button, still the master switch, now in the cell + line;
  - C1/C2, the boost converter, buzzer and test pads on VBAT_PROT.
- **J9 (B2B-XH-A):**
  - pin 1 = VBAT_PROT → LilyGO former BT1 + (net BAT);
  - **pin 2 = BAT_NEG (cell −) → LilyGO former BT1 − (U7 BATN)**. It was GND.
- **LilyGO topology verified** from `T-A7670X-S3-Standard_Rev1.0.pdf`, POWER sheet:
  - BT1+ = BAT (CN3165 BAT, SW3 common);
  - BT1− = U7 SGM41101 BATN, with PCKN = GND;
  - SW3 switches BAT → VBAT.

  U7 is a low-side protector. Cell − is therefore kept off carrier GND, and every carrier load returns through LilyGO GND and U7. No path bypasses U7. LilyGO header J1-16 (BAT) stays DNC, so there is no parallel battery path.
- **ERC** (`ERC_Report_Rev1.2D_2026-12-25_BMS-Removed.rpt`): 0 errors; 1 warning = the existing excluded U3 / #FLG202 marker (#FLG202 is kept on GND).
- **DRC** (`DRC_Report_Rev1.2D_2026-12-25_BMS-Removed.rpt`, `--schematic-parity --severity-all`): 0 errors, 0 unconnected pads, 0 parity errors, 1 warning (`logo` library, pre-existing).
- **Netlist:** 66 → 65 nets. Only BMS_P+ (removed), VBAT_RAW (BT1.1 + J8.1), BAT_NEG (BT1.2 + J9.2) and GND (minus J9.2 and U2.3) changed.

**Bench verification still required (PENDING):**
1. **Ship mode:** after fitting the cell, activate the LilyGO protector with USB-C (ESP-USB) before battery operation, as described in the LilyGO README. Repeat after each cell replacement.
2. **Inrush at J8 ON:** closing J8 charges C1 (1000 µF) and C3 (220 µF) through U7. Confirm that U7 does not trip on short-circuit or over-current detection.
3. **Total load through U7:** LilyGO LTE bursts (1.5–2 A), plus the boost start-up peak (≤ ≈ 1.45 A [MODEL]), plus the buzzer must stay below the U7 trip level (README: over-discharge current 4.6 A). Confirm on the bench.
4. **J9 wiring:** confirm J9.1 → LilyGO BT1 + pad and J9.2 → BT1 − pad with a meter before inserting a cell. A reversed connection puts the cell across the LilyGO in reverse.
5. **LilyGO SW3:** keep it ON (J8 is the master switch). With SW3 OFF and J8 ON, the carrier boost and buzzer circuits still draw quiescent current.
6. **SGM41101 thresholds** (OVP/UVP voltages, trip currents) not checked against the SGM41101 datasheet. **No safety standard or certification is claimed.**

## 9. Superseded statements (history)
- **L3 history:**
  1. CDRH127 placeholder (rev. 1).
  2. Sumida CDRH104RNP-101NC on `Fleet_Device:L_Sumida_CDRH104R` (rev. 2).
  3. Sumida on `Inductor_SMD:L_Changjiang_FXL1040` (rev. 3, commit 00a3d05).
  4. Sumida on `Inductor_SMD:L_Wuerth_HCI-1040` (rev. 4).
  5. User's 100 µH 1040-package part on HCI-1040, maker/MPN pending (rev. 5, kept now).

  Each Sumida-specific statement (Isat 1.33 A, DCR 304 mΩ, electrodes on the body diagonal, 45° body, CDRH104R STEP/WRL models) applies only to the superseded Sumida option. `Fleet_Device:L_Sumida_CDRH104R` and its 3D models stay in the project library, unused.
- Rev. 3/4 routing notes:
  - D8 moved to (56.0, 74.75).
  - GND via (50.0, 67.5) moved to (50.0, 66.8).
  - L3 tracks end at (52.25, 61.2) / (52.25, 70.7), inside the current pads.

  These are still the current geometry.
- Rev. 1 said "no copper thickness specified" and "ERC error pending". **Superseded** by the 2 oz stackup (§7) and the documented exclusion (§5).
- TP203 silkscreen "START" (2026-12-22) → **"BYPASS"** (2026-12-24), footprint/symbol value `DIAG_START` → `DIAG_BYPASS`. Same net (BYPASS_SENSE).
- "≈ 5 mm" starter neck → ≈ 3.1 mm after the connector reposition (§3.2).
- External 1S BMS U2 (DW01A + FS8205A) removed 2026-12-25 (§10). All earlier statements about "BMS P+ / P−" and the U2 keep-out are superseded.
- Keypad sub-PCB revised separately to **Rev 1.4** (2026-12-25; Rev 1.3 superseded): soldered wire harness to J4 (XHP-5 cable end), 50 × 50 mm fitted to `svg/DESAIN-KEYPAD.svg` (case wall + seal), 4 × M2.5 at 43.0 × 43.0 mm. Carrier J4 and the main board are unchanged. See `Keypad_SubPCB/KEYPAD_README.md`.
