# Fleet Device Rev 1.2 SMD — Rev 1.2D hardware review (sensing Rev B.1)

> **UPDATE 2026-12-22 (revision 2) — supersedes the parts of this review noted below.** Details: `MC34063A_BOOST_VALIDATION.md` (rev. 2), `HARDWARE_CORRECTION_CHANGELOG.md`.
> - **§2 L3 → FIXED.**
>   - L3 is the user-confirmed **Sumida CDRH104RNP-101NC** (100 µH ±30 %, ferrite drum core — not metal-composite).
>   - Schematic and PCB fields are updated, and footprint `Fleet_Device:L_Sumida_CDRH104R` (Sumida land pattern) is assigned.
>   - L3 moved +0.25 mm in X; Net-(U3-Ipk) and Net-(D8-A) were re-terminated. The provisional footprint is removed.
>   - The "Isat ≥ 1.5 A" requirement in §2.2 is withdrawn. The confirmed part (Isat 1.33 A) is retained; the start-up peak is a measurement item (T2), not a reason to change L3 or Rsc.
> - **§5 ERC → FIXED (documented exclusion).**
>   - U3 pin 2 SwE → GND was confirmed as the intended boost connection.
>   - A single ERC exclusion with a comment was added for the U3 pin 2 / #FLG202 marker. Symbol pin types and the pin matrix are unchanged.
>   - ERC: 0 errors, 0 warnings, 1 excluded.
> - **§7 Copper → DECIDED.** Outer copper is 2 oz (70 µm), defined in the board stackup and the Cmts.User fab note.
> - **Relay identity:** K1 = Omron G2R-1-12VDC (confirmed by you; matches the schematic). The G2RL question is closed.
> - **New finding (§4.4 of the validation document):** Omron's maximum coil voltage derates to 110 % (13.2 V) at 70 °C. The worst-case boost output of 13.25 V touches it at ≈ 69.7 °C ambient — verify with test T1.
> - Fresh reports: `DRC_Report_Rev1.2D_2026-12-22_L3-CDRH104R.rpt` (0/0/0) and `ERC_Report_Rev1.2D_2026-12-22_L3-CDRH104R.rpt` (0 errors, 0 warnings, 1 excluded).


Date: 2026-12-22. Tool: KiCad 10.0.8 (CLI). Scope: local repository `D:\DIY PROJECT\FLEET-DEVICE\hardware-design` (branch `main`, HEAD 71156dd). **Nothing committed or pushed.**
Backup of every edited file: `drafts/backup-before-hw-correction-20261222/`. This document replaces the earlier Rev 1.2D review (its copy is in that backup); the earlier proposal of an external high-current starter relay is **withdrawn** — it was based on the incorrect assumption that the board carries solenoid current.

Status keys: FIXED · VERIFIED · PENDING VERIFICATION · REQUIRES DESIGN DECISION · NOT MODIFIED.

## 1. Revision designation — FIXED
Evidence: schematic sheets carried rev 1.2 (root) / 1.2B (sub-sheets); released PDFs are Rev 1.2 → 1.2B → 1.2C; the design changed after 1.2C (2512 resistor bank, LilyGO rotation, C3, J8, silk, these corrections); the review/report set was already named 1.2D. "REV 1.3 SMD" on the silkscreen appears in every board draft back to the first SMD layout and has no supporting record in the project history.
Action: all four sheet title blocks rev = **1.2D**; PCB title-block rev = 1.2D; silkscreen "FLEET TELEMATICS CARRIER  REV 1.2D SMD"; sensing sub-revision stays **Rev B.1**. The root-sheet header "SYSTEM ARCHITECTURE & NET CONVENTIONS (Rev 1.2)" and its "REV 1.2:" history line are kept as history. The keypad sub-PCB is unaffected.

## 2. L3 — 100 µH power inductor (MC34063A boost)

### 2.1 Footprint — NOT MODIFIED on the board / PENDING VERIFICATION
| | Current board (`Fleet_Device:L_Sumida_CDRH127`) | Sumida CDRH104R datasheet | Ichibot "1040 SMD Power Inductor 100 µH" |
|---|---|---|---|
| Body | 12.3 × 12.3 mm (Fab), courtyard 13.2 × 13.3 | 10.0 × 10.2 mm ±0.3 (10.5 × 10.3 × 4.0 max), 13.5 mm max diagonal | 10 × 10 × 4 mm (product photo dimensions only) |
| Terminals / pads | 2 pads 5.4 × 2.9 mm at y = ±4.95 (9.9 mm pitch) | electrodes 3.0 mm wide on two chamfered **corners**; land 3.2 × 1.6 mm, **7.3 mm inner gap** (8.9 mm pitch), pad axis on the body **diagonal** | formed metal tabs on two **opposite faces**, offset toward the corners (photo) — no drawing, no dimensions |
| Electrical | — | 100 µH ±30 %, DCR 304 mΩ max / 225 typ, Isat 1.33 A (L −35 %), ΔT40 current 1.42 A, −40…+100 °C, **ferrite drum** | 100 µH, −40…+125 °C; DCR, Isat, Irms, tolerance **not published** |

Conclusions:
- The CDRH127 footprint is incompatible with a ~10 × 10 mm part (pads too long, wrong pitch, outline 2.3 mm too large).
- The Ichibot photo shows a moulded body with face-mounted formed tabs, which is **not** the CDRH104R terminal construction. "CDRH104R size class" therefore does not establish the land pattern.
- A provisional library footprint was created, built strictly to the Sumida CDRH104R drawing: `Fleet_Device:L_10x10_PROVISIONAL_Sumida_CDRH104R_LandPattern` (description and Fab text marked PROVISIONAL, no 3D model). **It is not assigned to L3**: assigning it would move the L3 pads and require rerouting of Net-(U3-Ipk) and Net-(D8-A) (critical boost nets), which needs your authorisation and a confirmed land pattern.
- No Sumida electrical figure has been attributed to the Ichibot part.

### 2.2 Electrical requirement (derived) — VERIFIED derivation, part PENDING
Sources: TI MC34063A datasheet SLLS636N — VIpk(sense) 250 / 300 / 350 mV (min/typ/max, 25 °C), ISW abs max 1.5 A, MC34063A ambient 0…70 °C. Rsc = R4 ‖ R21 ‖ R22 ‖ R23 = 4 × 1 Ω 1 % = 0.25 Ω. R5 = 56 Ω (non-Darlington drive, VCE(sat) ≤ 0.7 V at 1 A).
- Current-limit peak: 0.25/0.25 = **1.00 A**, 0.30/0.25 = **1.20 A**, 0.35/0.2475 = **1.41 A** worst case (VIpk max, Rsc −1 %). Limit temperature drift is not specified → extra margin needed.
- Load: K1 coil (schematic: G2R-1 12 V, 275 Ω) at 12.61 V → 45.9 mA. Design peak from the MC34063 boost equation at VBAT 3.0 V: Ipk = 2·Iout·(ton/toff + 1) = 2 × 0.0459 × (4.40 + 1) ≈ **0.50 A**.
- Estimated input current at 3.0 V (efficiency 70 % assumed): 0.28 A; inductor rms ≤ √(Ipk,max · Iavg) ≈ **0.62 A** (bound, estimate).
- Requirements for the purchased L3:
  - L = 100 µH; tolerance ±20 % preferred, ±30 % acceptable (the timing note only needs ≥ 49 µH).
  - **Isat ≥ 1.5 A** (above the 1.41 A worst-case current limit, so the inductor does not saturate during start-up or overload when the limit is reached). The earlier "Isat ≥ 2.1 A" was the CDRH127's rating, **not** a derived requirement.
  - Irms (heat) ≥ 0.8 A (estimate-based, with margin over 0.62 A).
  - DCR ≤ ~0.5 Ω (≤ ~0.2 W loss at 0.62 A rms) — lower is better for efficiency at low VBAT.
  - Operating range ≥ the product's environment (Ichibot states −40…+125 °C).
- Observation: even the genuine CDRH104RNP-101NC (Isat 1.33 A) is below the 1.41 A worst-case limit — acceptable only if you accept the limit rarely being reached, or Rsc is raised (design decision, not changed).
- Observation: the worst-case current limit (1.41 A) is within 6 % of the MC34063A switch abs-max (1.5 A). Not changed — REQUIRES DESIGN DECISION.
- Observation: MC34063A is specified for 0…70 °C ambient only (TI); MC33063A is −40…+85 °C. For an excavator environment this REQUIRES DESIGN DECISION. Not changed.
- Note: the request names the relay load "Omron G2RL 12 V"; the schematic/PCB K1 is **Omron G2R-1 12 VDC** (footprint `Relay_SPDT_Omron_G2R-1`). G2R and G2RL have different coils and footprints — REQUIRES DESIGN DECISION (which relay is fitted). The calculation above uses the schematic G2R-1 coil.

### 2.3 Fields — FIXED
L3 Description = "100 µH metal-composite power inductor — MPN and electrical ratings pending verification. Footprint L_Sumida_CDRH127 is a PLACEHOLDER…"; Manufacturer = PENDING VERIFICATION; MPN = "PENDING VERIFICATION (candidate: Ichibot 1040 SMD 100uH)"; LCSC empty. Same text on the PCB footprint (parity clean). Boost note now reads "(VIpk 0.25-0.35 V -> 1.0-1.41 A; ISW max 1.5 A; L3 Isat >= 1.5 A)".

## 3. Starter circuit — wording FIXED, topology NOT MODIFIED
Actual function (confirmed by you): key START → J10.3 STARTER_COM → K1 COM–NO (closed only when IO21 energises K1) → J10.4 STARTER_NO → **OEM starter relay coil** → OEM relay contacts → starter solenoid. J11 (latching emergency bypass switch, NO contact) is in parallel with K1 COM–NO. F2 taps STARTER_NO for BYPASS_SENSE. The board never carries solenoid current.
Corrected texts: power sheet ("Input = OEM starter-relay-coil side…", "J10.4 STARTER_NO (to OEM starter relay coil)"); sense/relay sheet (path header, K1 rating note, "OEM relay-coil line live…", "Button contacts + wiring carry OEM starter-relay COIL current (PENDING measurement)", "-> J10.4: OEM starter relay coil"); root sheet architecture notes (removed obsolete LM2596/J12/SMBJ5364B text, J11 pin numbers corrected to 1 = STARTER_NO, 2 = STARTER_COM). No net, symbol or footprint changed (netlist connectivity identical before/after: 66 nets).

K1 reassessment (Omron G2R datasheet, standard 1-pole): DC ratings 10 A at 30 VDC resistive, **5 A at 30 VDC inductive (L/R = 7 ms)**, max switching 125 VDC / 300 W, contact resistance ≤ 30 mΩ, electrical life 100,000 ops at rated load. A relay coil is an inductive load, so the 5 A inductive figure applies. Typical vehicle relay coils draw far less, but **no measurement exists**, so suitability is PENDING VERIFICATION, not confirmed. 12 V and 24 V systems (≤ 28.8 V) are within the 30 VDC rating voltage. No external relay is recommended — no documented limitation justifies one.

PENDING (evidence required): OEM starter-relay coil current at 12 V and at 24 V (steady state and inrush, measured with a DC clamp meter or shunt); coil L/R or a scope capture of the turn-off transient across K1; whether the OEM relay has an internal diode or suppression resistor (datasheet or measurement — if it has a diode, the coil is polarity-sensitive); actual system voltage range; bypass switch make/model and its DC inductive rating; harness wire gauge and VH terminal part number.

## 4. Sensing — documentation FIXED (Rev B.1 active)
`REV_B_SENSING_NOTES.md` rewritten: active 4 × 330 Ω (1,320 Ω) Rev B.1 chain verified from the netlist, recalculated currents/dissipation at 9 / 12 / 24 / 28.8 V with stated assumptions, ISO 7637-2 / ISO 16750-2 non-qualification stated; the 2 × 680 Ω design moved to a HISTORICAL section. Summary: IF ≈ 5.5 / 7.8 / 16.9 / 20.5 mA nominal; worst-case 21.7 mA and 0.148 W per resistor (14.7 % of rating) at 28.8 V. Below ≈ 9 V input IF falls under the 5 mA CTR test point — PENDING bench test.

## 5. ERC — U3 pin 2 vs PWR_FLAG — REQUIRES DESIGN DECISION (not suppressed)
- U3 = MC34063ADR2G boost controller. Pin 2 = SwE (output-switch emitter), pin type **open emitter** in the KiCad library symbol `Regulator_Switching:MC34063AD` — correct for the device.
- In the boost topology SwE is tied to **GND** (correct per the datasheet boost application). The GND net (43 pins) is driven for ERC purposes by PWR_FLAG **#FLG202** (power output, power sheet at 81.28, 68.58 mm). KiCad's default pin matrix flags open-emitter ↔ power-output as an error. The connection is electrically correct; the error is a pin-type matrix artefact.
- No safe, unambiguous schematic correction exists: removing #FLG202 would leave the GND power-input pins undriven (new error); changing the library pin type or the project pin matrix alters configuration to silence the check. Options for you: (a) a single ERC exclusion on this marker with a comment (recommended, keeps every other check active), (b) local symbol edit SwE → passive, (c) matrix change (not recommended — global). **Left pending.**

## 6. BT2 — CR2032 THT holder — PENDING VERIFICATION
- Footprint `Fleet_Device:BatteryHolder_CR2032_Generic_P20.0mm`: pad 1 (+, rect) and pad 2 (−, round), Ø3.0 mm pads, Ø1.5 mm drills, 20.0 mm pitch; at (91.3, 84.5) rot 180. Not modified.
- KLS5-CR2032-01 STEP (third-party): leads measured in the file — round pin Ø1.0 at x = +8.0, flat tab 0.4 × 1.0 mm at x = −12.2 → **20.2 mm**. KLS distributor data states 20 mm. Whether 20.2 is a modelling error or the real part cannot be decided without the KLS drawing (the drawing PDF could not be retrieved). Either way the 0.10 mm/side offset fits inside the Ø1.5 mm drills.
- MPN field now "PENDING VERIFICATION - CR2032 THT holder (generic BS-1 type, 20.0 mm pin pitch assumed) + CR2032 3 V cell" (schematic + PCB).
- Evidence required: purchased holder MPN + drawing (pitch, lead cross-section, height, insertion direction) or caliper measurements of a sample.

## 7. Manufacturing — FIXED (note) / PENDING (decision)
- No copper thickness anywhere in the fab data (no stackup in the board). A Cmts.User note was added; see `FabRules_Audit.md`.
- Ignored checks reviewed and documented in `FabRules_Audit.md`; none currently hides a real issue (all footprints have courtyards).

## 8. Validation (actual runs, KiCad 10.0.8)
- DRC (`DRC_Report_Rev1.2D_2026-12-22.rpt`, `--schematic-parity --severity-all`): **0 violations, 0 unconnected pads, 0 parity issues**. Same as the previous reports (FabRules, Res2512, LilyGO_Rot180, Rev1.2D of 01:39).
- ERC (`ERC_Report_Rev1.2D_2026-12-22.rpt`): **1 error** (U3 pin 2 / #FLG202, §5), identical to the previous report; 0 warnings.
- No DRC/ERC exclusions exist. Ignored check classes are listed in both reports and assessed in `FabRules_Audit.md`.
- Netlist connectivity before/after: identical (66 nets). Footprint/schematic parity: 0 issues.
