# MC34063A Boost Converter Validation — FLEET DEVICE Rev 1.2D (revision 2)

Date: 2026-12-22 (revision 2 supersedes revision 1 of the same day). Scope: validation of the existing converter. **No topology or component value was changed.** Revision 2 was committed in ad06add (branch `main`). The L3 status and §10 were updated on 2026-12-24 (the analysis itself is unchanged).

**Classification: CONDITIONAL PASS.** Calculations and a behavioural model show adequate margin in every analysed corner, but **no hardware measurement exists**. The result stays CONDITIONAL PASS until start-up current, C6 ripple/temperature, relay pull-in margin and thermal behaviour are measured (§8). **Not production-ready.**

### Current L3 status (2026-12-24) — read this first
- **Current L3:** 100 µH nominal, 1040 package, on the WE-HCI 1040 compatible footprint `Inductor_SMD:L_Wuerth_HCI-1040`. **Manufacturer and MPN: pending confirmation.** No datasheet is on file for the fitted part.
- The L3 numbers below are **historical reference values** from the Sumida CDRH104RNP-101NC datasheet, the part assumed when this analysis was written: DCR 304 mΩ, Isat 1.33 A, the L(I) curve, the ΔT40 current. They show that a typical shielded 100 µH 10 × 10 mm inductor is adequate. **They are not verified for the fitted part.**
- Nothing in the converter was changed: topology, Rsc 4 × 1 Ω = 0.25 Ω, R5 56 Ω, C3/C6 220 µF/25 V, C4/C7 100 nF, output target ≈ 12.6 V.
- **Functional acceptance (practical criteria for prototype bring-up):**
  1. VBOOST_12V6 reaches ≈ 12 V (12.61 V design; window 11.99–13.2 V at TP206).
  2. K1 Omron G2R-1-12VDC pulls in consistently at the lowest battery voltage (3.0 V).
  3. K1 stays energised without unintended release.
  4. No abnormal heating of L3, U3, D8 or C6.

  These criteria map to tests T1–T7 in §8. **None has been tested on hardware yet.**
- If the purchased L3's datasheet becomes available, check two values against the analysis: saturation current (start-up peak ≤ ≈ 1.45 A [MODEL], ≤ 1.5 A ISW abs max) and DCR. A part with a much lower Isat or a much higher DCR than the Sumida reference would need the T2/T7 measurements before acceptance.

### Evidence classes used in this document
| Tag | Meaning |
|---|---|
| **[DS]** | Guaranteed manufacturer datasheet limit (min/max, under the stated test condition only) |
| **[DS-typ]** | Manufacturer typical value or characteristic curve — **not guaranteed** |
| **[CALC]** | Analytical calculation from [DS]/[DS-typ] values and stated assumptions |
| **[MODEL]** | Output of the Python behavioural model (`analysis/mc34063a_boost_model.py`). **Not** a vendor SPICE model, **not** a measurement |
| **[MEAS]** | Hardware measurement — **none exist yet** |

---

## 1. Circuit as read from the current schematic (netlist exported 2026-12-22)

```
VBAT_PROT ─┬─ C3 220µ/25V ─┬─ C4 100n ── GND            (C1 1000µ + C2 100n at J9 on the same rail)
           ├─ U3.6 VCC
           └─ Rsc = R4‖R21‖R22‖R23 (4 × 1 Ω 1 %) ─┬─ U3.7 Ipk sense
                                                   ├─ R5 56 Ω ── U3.8 driver collector
                                                   └─ L3 100 µH ── SW ─┬─ U3.1 switch collector
                                                                       └─ D8 SS14 ── VBOOST_12V6
U3.2 SwE = GND, U3.4 GND, U3.3 CT = C5 470 pF C0G
VBOOST_12V6 ─┬─ C6 220µ/25V, C7 100n ─ GND
             ├─ R6 10k ── U3.5 Vfb ── R7 1k ── R20 100 Ω ── GND
             └─ K1 (Omron G2R-1-12VDC) coil pin 1 … pin 5 ── Q2 MMBT2222A ── GND ; D9 M7 flyback
```
- The only load is the K1 coil (plus the 11.1 kΩ divider and C6/C7). The converter never supplies the starter, solenoid or OEM relay.
- Inductor current flows through Rsc in both switch phases.

## 2. Component and datasheet reference table

| Ref | Part (schematic) | Values used | Source |
|---|---|---|---|
| U3 | onsemi MC34063ADR2G (SOIC-8) | [DS] VIpk(sense) 250 / 300 / 350 mV **at TA = 25 °C, Ichg = Idischg** (no temperature or response-time limit given); Ichg 24–42 µA; Idischg 140–260 µA; ratio 5.2–7.5; Vth 1.21–1.29 V (full range); VCE(sat) 0.7 V max at ISW 1 A, forced β ≈ 20; hFE ≥ 50 at 1 A; **ISW 1.5 A abs max**; IC(driver) 100 mA abs max; ICC ≤ 4 mA; VCC ≥ 3.0 V; RθJA 160 °C/W (SOIC); **TA 0…+70 °C**; design table: CT = 4·10⁻⁵·ton, Ipk = 2·Iout·(ton/toff + 1) | onsemi MC34063A/D |
| L3 | **Current part: 100 µH 1040-package, maker/MPN pending.** Values in this row are the **historical Sumida CDRH104RNP-101NC reference** used by the model | [DS] 100 µH ±30 %; DCR 304 mΩ max (225 typ); Isat 1.33 A (L −35 %, Ta 20 °C); ΔT40 current 1.42 A; −40…+100 °C incl. self-heating. [DS-typ] L(I) and ΔT(I) curves (graph 18) | Sumida CDRH104R datasheet (rev. 6-Jan-17; land pattern identical in the 2024-03 issue) |
| R4, R21–R23 | 1 Ω 1 % 1206 (UNI-ROYAL 1206W4F100KT5E) | Rsc 0.2475–0.2525 Ω; 0.25 W each | schematic |
| R5 / R6 / R7 / R20 / C5 | 56 Ω / 10 k / 1 k / 100 Ω (1 %) / 470 pF C0G | as schematic | schematic |
| D8 | MDD SS14 | [DS] 40 V; 1 A avg; IFSM 25 A; VF 0.55 V max at 1 A; IR 0.3 mA (25 °C) / 10 mA (100 °C) at 40 V | MDD datasheet (via LCSC) |
| C6 | Honor RVT1E221M0810, 220 µF/25 V | [DS] 2000 h at 105 °C; tanδ ≤ 0.18 (120 Hz); ripple **175 mA rms at 120 Hz, 105 °C**; **frequency multipliers 50/60 Hz 0.80, 120 Hz 1.00, 1 kHz 1.20, ≥ 10 kHz 1.30**; surge 28.8 V; ESR at 100 kHz **not published** | Honor RVT series product data sheet (2023-07-27, via LCSC) |
| K1 | Omron G2R-1-12VDC (standard, DC coil) | [DS] 12 VDC: 43.6 mA, 275 Ω ±10 % at 23 °C coil; must-operate ≤ 70 % (8.4 V) and must-release ≥ 15 % at 23 °C; max voltage 170 % at 23 °C. [DS-typ] "Ambient temperature vs. maximum coil voltage" (DC: 170 % to 30 °C, linear to **110 % at 70 °C**) and "ambient temperature vs. must-operate voltage" (5-relay sample) | Omron G2R datasheet (k013) |

## 3. Assumptions not guaranteed by any datasheet
1. Battery: 1S Li-ion, 4.20 V full, 3.70 V nominal, **3.00 V minimum analysed** (= MC34063A minimum VCC; the cell cut-off is set by the LilyGO U7 SGM41101 protector since the external BMS was removed on 2026-12-25 — threshold not verified).
2. Copper coil tempco +0.393 %/K; must-operate voltage assumed to scale with coil resistance (approximation).
3. Relay coil temperature at pull-in: equal to ambient for a cold start; ambient + self-heating for a hot restart (self-heating is **not published** for G2R in this datasheet).
4. SS14 VF ≈ 0.30 V + 0.20…0.25 Ω·I; switch VCE(sat) ≈ 0.15 V + 0.30 Ω·I (typ) / 0.30 V + 0.40 Ω·I (worst).
5. C6 ESR at the switching frequency 0.3 Ω (typ) / 0.5 Ω (worst); C7 neglected; C6 capacitance fixed at 220 µF.
6. Current-limit response delay 0.3 µs (typ) / 0.5 µs (worst) — **not specified by onsemi** (see §5).
7. Oscillator swing 0.892 V, derived so that ton = CT·ΔV/Ichg reproduces CT = 4·10⁻⁵·ton.
8. Converter efficiency 70–86 % (the model excludes switching transitions).

## 4. Relay coil and output voltage

### 4.1 Output voltage [CALC]
$$V_{out} = V_{th}\left(1+\frac{R_6}{R_7+R_{20}}\right)$$
- 12.61 V nominal.
- **11.99 V min … 13.25 V max** (Vth 1.21–1.29 V over temperature [DS], resistors ±1 %).

### 4.2 Coil current and power [CALC from DS]
| Case | Coil R | Current | Power |
|---|---|---|---|
| Nominal: 12.61 V, 275 Ω, 23 °C | 275 Ω | 45.9 mA | 0.579 W |
| Max: 13.25 V, −10 %, 0 °C | 225 Ω | 58.9 mA | 0.780 W |
| Min: 11.99 V, +10 %, coil 85 °C | 376 Ω | 31.9 mA | 0.382 W |

### 4.3 Hot-coil must-operate voltage — corrected (finding 1)
Revision 1 stated ≈ 10.45 V at an 85 °C coil without showing how the coil-resistance tolerance was treated. Two interpretations, both shown:

- **Method A — datasheet per-unit interpretation [CALC from DS].**
  - Omron guarantees must-operate ≤ 70 % of rated voltage (8.4 V) for each relay at a 23 °C coil. The ±10 % resistance tolerance is a separate property of that same relay.
  - Pull-in is an ampere-turn (current) threshold, so a given relay's pull-in voltage scales with its own resistance ratio:
  $$V_{op}(T) = 8.4\ \text{V}\cdot\left[1+\alpha(T-23)\right]$$
  - The tolerance cancels: a +10 % relay at 23 °C is still guaranteed ≤ 8.4 V.
- **Method B — conservative bound (the review's 11.49 V) [CALC].**
  - Assume the operate current is fixed by a nominal 275 Ω coil:
  $$I_{op} = \frac{8.4\ \text{V}}{275\ \Omega} = 30.5\ \text{mA}$$
  - Apply it to a +10 % coil:
  $$V_{op}(T) = 30.5\ \text{mA}\cdot 302.5\ \Omega\cdot\left[1+\alpha(T-23)\right]$$
  - This double-counts the tolerance relative to the datasheet guarantee, but it is the bounding case if the 70 % figure is read as applying only to a nominal coil.

| Coil temperature | Method A V_op | Method B V_op | Margin at min boost output 11.99 V (A / B) | Margin at nominal 12.61 V (B) |
|---|---|---|---|---|
| 23 °C | 8.40 V | 9.24 V | 3.59 V / 2.75 V | 3.37 V |
| 70 °C (cold start at 70 °C ambient) | 9.95 V | 10.95 V | 2.04 V / 1.05 V | 1.67 V |
| 85 °C | 10.45 V | **11.49 V** | 1.55 V / **0.50 V (4.2 %)** | 1.12 V |
| 100 °C (hot restart) | 10.94 V | 12.04 V | 1.05 V / **−0.04 V** | 0.58 V |

- Under Method B the margin at minimum boost output falls to zero at a **98.8 °C coil**; under Method A at 131.8 °C.
- [DS-typ] Omron's 5-relay characteristic at 70 °C ambient shows must-operate at most ≈ 73 % (8.8 V) — well inside both methods. It is sample data, not a guarantee.
- **Conclusion:** positive pull-in margin at every cold-start condition within the relay's 70 °C ambient. A **hot restart** (re-energising K1 right after long energisation at high ambient) is the only case where the conservative bound runs out, because coil self-heating is unpublished. **Test T6 is required**: hot-coil pull-in voltage, measured after ≥ 1 h energised at the maximum enclosure temperature.

### 4.4 New finding — relay maximum coil voltage derates with ambient [DS-typ graph]
- Omron's DC-coil maximum voltage is 170 % up to 30 °C, falling linearly to **110 % (13.2 V) at 70 °C**.
- Nominal boost output 12.61 V = 105 %: OK at every ambient up to 70 °C.
- Worst-case 13.25 V = 110.4 % reaches the curve at **≈ 69.7 °C ambient** — 0.05 V over at exactly 70 °C.
- No change proposed: this needs the stacked worst-case reference and resistors at the ambient limit.
- **T1 must confirm VBOOST ≤ 13.2 V** on the built board; if it is higher, document a ≤ 65 °C ambient limit or review the feedback divider.

## 5. Start-up peak current — limitations (finding 2)

| Quantity | Value | Class |
|---|---|---|
| Current-limit threshold | 0.99 / 1.20 / 1.41 A (VIpk 250/300/350 mV, Rsc ±1 %) | [CALC from DS] — **25 °C only**; onsemi gives no temperature coefficient |
| MC34063A switch absolute maximum | 1.5 A | [DS] |
| L3 saturation | 1.33 A (L −35 %, 20 °C) | [DS]; roll-off shape [DS-typ] |
| Start-up inductor/switch peak | 1.21 A typical; 1.45 A at the stacked worst corner | **[MODEL]** |
| Measured start-up peak | — | **[MEAS] none** |

Why the 1.45 A figure is not a guaranteed value:
- **The response delay is assumed.** The onsemi datasheet specifies the current-limit sense **threshold** but not the **response delay** from the threshold to switch turn-off.
  - The overshoot above the threshold is
  $$\Delta I = \frac{V_{in}-V_{sat}}{L_{eff}}\cdot t_d$$
  - At 4.2 V, the peak for each delay is:

| L_eff | t_d = 0.1 µs | 0.3 µs | 0.5 µs | 1.0 µs | 2.0 µs |
|---|---|---|---|---|---|
| 99 µH (nominal) | 1.42 A | 1.42 A | 1.43 A | 1.45 A | 1.48 A |
| 70 µH (−30 %) | 1.42 A | 1.43 A | 1.44 A | 1.46 A | **1.51 A** |
| 46 µH (−30 % and 105 °C roll-off) | 1.42 A | 1.44 A | 1.45 A | 1.49 A | **1.56 A** |

- **The current at which delay stops mattering is not guaranteed either.** The 1.41 A threshold is itself a 25 °C limit. A real delay above ≈ 1–2 µs, or threshold drift at temperature, could reach the 1.5 A ISW absolute maximum at the stacked worst corner. A shorter delay keeps the peak near 1.42–1.44 A.
- **The model's inductance curve is typical.** It is a digitised typical curve with a uniform ±30 % scale, not a guaranteed L(I) curve.
- **When the high current occurs.** The condition lasts only while C6 charges (≈ 4–8 ms after power-up) or under fault. In steady state the model peak is ≤ 0.95 A.

**Decision:** L3 (CDRH104RNP-101NC) and Rsc (4 × 1 Ω) are **retained**. There is no hardware evidence of a problem, and this simulation alone does not justify removing an Rsc resistor or changing L3; the revision-1 suggestion to omit one Rsc resistor is **withdrawn**. Exceeding the 1.33 A Isat definition during start-up is a soft roll-off (≈ 78 µH at 1.45 A, 20 °C [DS-typ]) and is not by itself a failure. **Test T2 is mandatory** before any change is considered.

## 6. Other calculations (unchanged from revision 1 unless noted)

### 6.1 Input current and efficiency sensitivity [CALC]
$$I_{in} = \frac{P_{out}}{\eta V_{bat}}, \qquad P_{out}=0.593\ \text{W nominal},\ 0.796\ \text{W worst}$$

| Vbat | η 60 % | η 75 % | η 86 % | worst Pout, η 60 % |
|---|---|---|---|---|
| 3.0 V | 329 mA | 264 mA | 230 mA | 442 mA |
| 3.7 V | 267 mA | 214 mA | 186 mA | 359 mA |
| 4.2 V | 235 mA | 188 mA | 164 mA | 316 mA |

DC output current 46–60 mA. Inductor average current = DC input current. MC34063A switch peak ≠ current-limit threshold ≠ coil current.

### 6.2 Oscillator [CALC from DS]
- ton = 11.98 µs, toff = 2.27 µs → **70.2 kHz typical**, duty 0.84.
- Range 49.6–80.9 kHz; max duty 0.81–0.87.
- Required duty: 0.80 at 3.0 V, 0.74 at 3.7 V, 0.70 at 4.2 V.
- At light load the device pulse-skips ([MODEL] effective pulse rate 33–80 kHz).

### 6.3 Inductor ripple, RMS and temperature
- Ripple per pulse:
  $$\Delta I_L = \frac{(V_{in}-V_{sat})\,t_{on}}{L}$$
  This is ≈ 0.41 A typical, up to ≈ 0.95 A at the worst corner [CALC/MODEL].
- RMS current: 0.21–0.28 A typical, ≤ 0.40 A worst [MODEL] → winding loss ≤ 49 mW (DCR max) and ≈ 2–3 °C rise from the ΔT curve [DS-typ] (vs the 1.42 A ΔT40 rating).
- Core loss is not published.
- Steady-state saturation margin: 0.95 A worst vs 1.33 A → 1.40×.

### 6.4 Diode D8 [CALC from DS]
- Average current 46–57 mA vs 1 A.
- Peak current ≤ 1.45 A [MODEL] vs IFSM 25 A.
- Reverse voltage ≤ 13.25 V + overshoot vs 40 V.
- Leakage up to 10 mA at 100 °C.

### 6.5 Output capacitor C6 — ripple-current check (finding 3)
- **Frequency correction found.** Honor's RVT data sheet gives a ripple-current frequency multiplier of **1.30 for ≥ 10 kHz** [DS]. At the 50–80 kHz switching frequency the allowable ripple is **175 mA × 1.30 = 227.5 mA rms at 105 °C**.
- **Model ripple current.** The model's C6 RMS current is 0.11–0.17 A (worst 168 mA = 74 % of the corrected rating) [MODEL].
- **Uncertainty.**
  - The model ripple depends on assumed ESR and neglects C7.
  - Honor publishes no temperature multiplier below 105 °C, so no extra credit is taken for a cooler ambient.
- Voltage stress is 13.25 V on a 25 V part (53 %).
- **Status: margin positive by calculation, NOT validated.** Ripple current/temperature must be measured (test T5). The 120 Hz rating alone is not used as proof.

### 6.6 Start-up and energisation [MODEL]
- Regulation is reached 4.4–7.7 ms after power-up, with the inductor at its current limit during that time.
- K1 is switched only by firmware, long after the converter has settled. Its switch-on droop is 7–12 mV.
- Standby draw with the relay off: ≈ 6–8 mA (incl. ICC ≤ 4 mA).

### 6.7 Thermal [CALC]
- U3 dissipation ≈ 0.12 W typical / ≈ 0.2 W worst → rise of +19 / +32 °C (RθJA 160 °C/W) → Tj ≈ 102 °C at 70 °C ambient.
- MC34063A, G2R relay and SS14 leakage all limit the design to **≤ 70 °C ambient**; MC34063A is also limited to ≥ 0 °C.

### 6.8 Copper (finding 8)
- Outer copper is **2 oz (70 µm)** by agreement; it is now defined in the board stackup and the fabrication note.
- Boost tracks are 1.5 mm (inductor/Rsc) and 1.0–1.5 mm (switch node).
- IPC-2221 external estimates at 2 oz and 10 °C rise: ≈ 5.3 A and 3.9 A per track [CALC]. That is ≫ the ≤ 1.45 A peak / ≤ 0.4 A RMS.

## 7. Behavioural-model limitations (finding 4)
The model (`analysis/mc34063a_boost_model.py`) is a Python time-step implementation of the MC34063A oscillator, SR latch, comparator and current limit. It is **not** a vendor SPICE model and **not** a measurement. It omits or assumes:
- **Oscillator and control:**
  - The current-limit response delay (assumed).
  - The temperature dependence of VIpk, Ichg, Idischg and Vth.
  - Comparator offset and hysteresis.
  - The internal driver transistor and base-charge storage (switch turn-off delay).
- **Switching and parasitics:**
  - Switching transition losses and ringing.
  - Layout parasitics.
  - The supply impedance of the battery, the LilyGO U7 protector FET (in the GND return) and C1/C3 (treated as near-ideal).
- **Inductor:** the inductance curve is the digitised **typical** Sumida curve with a uniform tolerance scale; DCR is fixed.
- **Output capacitor:** C6 capacitance is fixed (no −20 % tolerance, ageing or temperature); ESR is assumed; C7 is neglected.
- **Relay coil:** the coil inductance is that of a related G2R variant, used for the switch-on transient only.
- **Integration step:** 40 ns, explicit Euler.

Results are therefore engineering estimates for corner comparison only. Every figure tagged [MODEL] must be confirmed by the tests in §8.

## 8. Required hardware verification tests ([MEAS] — none performed yet)

| # | Test | Method | Pass criterion |
|---|---|---|---|
| T1 | Output voltage | Lab supply on VBAT_PROT at 3.0/3.3/3.7/4.2 V, K1 on/off, 0 °C / 25 °C / 70 °C if possible | 11.99–13.25 V; **≤ 13.2 V at 70 °C** (relay max-voltage derating) |
| T2 | Start-up and steady-state switch/inductor peak | Current probe on L3 (or differential probe across the Rsc bank, I = V/0.25 Ω), power-up at 4.2 V and 3.0 V, cold and hot | Peak < 1.5 A ISW abs max with margin (target ≤ 1.4 A); steady peak < 1.0 A. Record t_d if visible |
| T3 | Switch saturation at 3.0 V near current limit | Scope U3 pin 1 | VCE(sat) ≲ 1 V; clean turn-off |
| T4 | Input current | Series DMM on VBAT_PROT | ≤ 330 mA (relay on, 3.0 V); standby ≤ ≈ 10 mA |
| T5 | C6 ripple and temperature | Current probe on C6 lead (or ESR-free estimate from VBOOST ripple), thermocouple on C6 after 1 h, relay on, maximum ambient | I_rms ≤ 227 mA; C6 case rise small (< 5 K typical for electrolytics); record values |
| T6 | Relay pull-in margin, cold and **hot restart** | Lab supply on the coil; after ≥ 1 h energised at max enclosure temperature, de-energise briefly and re-energise while ramping voltage | Hot pull-in ≤ 11.0 V (≥ 1 V below 11.99 V min boost output); record cold and hot values |
| T7 | Thermal | Thermocouple/IR on U3, L3, D8, C6 after 1 h, relay on, 70 °C chamber if available | U3 rise < 40 K; L3 rise < 10 K |
| T8 | Low battery | Ramp 3.2 → 2.5 V with K1 on | Document drop-out; confirm fail-secure release |
| T9 | Relay cycling | 1000 on/off cycles via IO21 | No latch-up, no overheating |

## 9. Simulated corners [MODEL] (unchanged from revision 1)
Corner definitions:
- **A–D:** typical parts at 4.2 / 3.7 / 3.3 / 3.0 V.
- **E:** weakest delivery (3.0 V, VIpk 250 mV, Rsc +1 %, L −30 % with the 105 °C curve, fast oscillator, Vth 1.29 V, cold coil −10 %, worst drops).
- **F / G:** maximum stress (VIpk 350 mV, Rsc −1 %, t_d 0.5 µs, L −30 % with the 105 °C curve, slow oscillator, Vth 1.29 V, cold coil −10 %) at 4.2 / 3.0 V.
- **H:** L +30 %.

| Case | Vout (V) | Iload (mA) | IL avg = Iin (mA) | IL rms (mA) | IL pk steady (A) | IL pk start-up (A) | ISW rms (mA) | ID avg (mA) | ID rms (mA) | IC6 rms (mA) | Ripple p-p (V) | Pulse rate (kHz) | η model (%) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| A  4.2 V full, typical | 12.61 | 46.4 | 153 | 214 | 0.47 | 1.21 | 180 | 46.4 | 117 | 108 | 0.14 | 70 | 89 |
| B  3.7 V nominal, typical | 12.62 | 46.4 | 180 | 254 | 0.59 | 1.21 | 220 | 46.5 | 129 | 120 | 0.18 | 52 | 86 |
| C  3.3 V, typical | 12.61 | 46.4 | 204 | 275 | 0.60 | 1.21 | 243 | 46.3 | 131 | 122 | 0.18 | 56 | 85 |
| D  3.0 V min, typical | 12.62 | 46.4 | 226 | 275 | 0.58 | 1.21 | 246 | 46.3 | 124 | 115 | 0.18 | 60 | 85 |
| E  3.0 V weakest delivery | 12.49 | 55.5 | 266 | 284 | 0.45 | 1.00 | 256 | 51.8 | 125 | 114 | 0.35 | 80 | 86 |
| F  4.2 V max stress | 13.02 | 57.3 | 206 | 340 | 0.95 | 1.45 | 291 | 57.3 | 178 | 168 | 0.29 | 33 | 84 |
| G  3.0 V max stress | 13.01 | 57.3 | 306 | 399 | 0.84 | 1.43 | 362 | 57.3 | 172 | 162 | 0.26 | 44 | 80 |
| H  3.7 V, L +30 % | 12.61 | 46.4 | 180 | 256 | 0.61 | 1.21 | 222 | 46.4 | 130 | 121 | 0.18 | 46 | 86 |

![MC34063A boost behavioural model](plots/MC34063A_boost_validation_sim.png)

## 10. Documentation synchronisation — current state (updated 2026-12-24)
- **L3 in the schematic and on the PCB:**
  - Value 100uH.
  - Footprint `Inductor_SMD:L_Wuerth_HCI-1040`: two 3.5 × 4.0 mm pads at ±4.0 mm, centre (52.25, 65.95), 270°.
  - Manufacturer / MPN = "Pending confirmation".
  - 3D model: stock `L_Wuerth_HCI-1040.step`.
- Pad 1 = Net-(U3-Ipk), pad 2 = Net-(D8-A); netlist connectivity unchanged (66 nets).
- **No Würth part number is assigned.** Würth's WE-HCI design kit 744355 lists 1040-size values only up to 5.6 µH, so a 100 µH WE-HCI 1040 could not be confirmed. Compare the purchased part's land pattern with the HCI-1040 pads before ordering.
- L3 history:
  1. CDRH127 placeholder.
  2. Sumida CDRH104RNP-101NC on `Fleet_Device:L_Sumida_CDRH104R`, then on `L_Changjiang_FXL1040` (commit 00a3d05), then on `L_Wuerth_HCI-1040`.
  3. Current 100 µH 1040-package part, maker pending.

  The earlier `*_L3-CDRH104R.rpt`, `*_L3-FXL1040.rpt` and `*_L3-HCI1040.rpt` reports are kept as history.
- **Current validation:**
  - ERC: 0 errors; 1 warning, which is the excluded U3 pin 2 / #FLG202 marker, `ERC_Report_Rev1.2D_2026-12-24_FinalCorrections.rpt`.
  - DRC: 0 unconnected and parity clean, `DRC_Report_Rev1.2D_2026-12-24_FinalCorrections.rpt`. Its 5 findings concern the J3/J6 connectors and the logo library, not the converter.

## 11. Conclusion
**CONDITIONAL PASS.** By datasheet limits and calculation, the converter supplies the G2R-1-12VDC coil across 3.0–4.2 V with positive margins. The remaining limitations are:
- the unspecified current-limit delay (start-up peak 1.45 A [MODEL] vs 1.5 A [DS]);
- the C6 high-frequency ripple rating, now documented (227.5 mA) but not measured;
- the hot-restart relay pull-in margin, which depends on unpublished coil self-heating;
- the relay's maximum coil voltage at 70 °C (worst-case 13.25 V vs 13.2 V);
- the 0…70 °C ambient range of the MC34063A and the relay;
- the absence of any hardware measurement.

No topology or value change is recommended on present evidence.
