# MC34063A Boost Converter Validation — FLEET DEVICE Rev 1.2D

Date: 2026-12-22 · Scope: validation only — **no schematic, PCB, topology or value change was made.** Not committed, not pushed.
Classification: **CONDITIONAL PASS** (calculated + behavioural-model validation; **no physical testing has been performed**).

---

## 1. Circuit as read from the current schematic (power.kicad_sch / sense_relay.kicad_sch, netlist exported 2026-12-22)

```
VBAT_PROT ─┬─ C3 220µ/25V ─┬─ C4 100n ── GND          (also C1 1000µ, C2 100n at J9 on the same rail)
           ├─ U3.6 VCC
           └─ Rsc = R4‖R21‖R22‖R23 (4 × 1 Ω 1 %) ─┬─ U3.7 Ipk sense
                                                   ├─ R5 56 Ω ── U3.8 driver collector
                                                   └─ L3 100 µH ── SW node ─┬─ U3.1 switch collector
                                                                            └─ D8 SS14 (A→K) ── VBOOST_12V6
U3.2 switch emitter = GND, U3.4 GND, U3.3 CT = C5 470 pF C0G
VBOOST_12V6 ─┬─ C6 220µ/25V ─ C7 100n ─ GND
             ├─ R6 10k ── U3.5 Vfb ── R7 1k ── R20 100 Ω ── GND
             └─ K1 coil pin 1 … K1 pin 5 ── Q2 MMBT2222A (C) ── GND ; D9 M7 across the coil (flyback)
```
- The inductor current flows through Rsc in both switch phases (Rsc is between VBAT_PROT and L3).
- VBOOST_12V6 has **no load other than the K1 coil, the feedback divider and C6/C7** (verified from the netlist). The boost never drives the starter, solenoid or OEM relay.
- Non-Darlington drive: R5 (56 Ω) from the driver collector (pin 8) to the Ipk node.

## 2. Component and datasheet reference table

| Ref | Value / part (schematic) | Manufacturer / MPN | Datasheet values used | Source |
|---|---|---|---|---|
| U3 | MC34063ADR2G, SOIC-8 | onsemi MC34063ADR2G | VIpk(sense) 250 / 300 / 350 mV (25 °C); Ichg 24 / 35 / 42 µA; Idischg 140 / 220 / 260 µA; ratio 5.2 / 6.5 / 7.5; fosc 24 / 33 / 42 kHz at CT = 1 nF; Vth 1.225–1.275 V (25 °C), 1.21–1.29 V (full range); VCE(sat) 0.45 typ / 0.7 V max at ISW = 1 A, forced β ≈ 20; hFE ≥ 50 at 1 A; ISW abs max 1.5 A; IC(driver) abs max 100 mA; ICC ≤ 4 mA; VCC min 3.0 V; RθJA (SOIC) 160 °C/W; TA **0…+70 °C** (MC34063A grade); design table CT = 4.0·10⁻⁵·ton, Ipk(switch) = 2·Iout·(ton/toff + 1), Rsc = 0.3/Ipk | onsemi MC34063A/D datasheet |
| L3 | 100 µH | **Sumida CDRH104RNP-101NC** (confirmed by you for this validation) | 100 µH ±30 % (100 kHz); DCR 304 mΩ max / 225 typ; Isat 1.33 A (1.66 A typ), defined at L −35 %; temperature-rise current 1.42 A (ΔT 40 °C); −40…+100 °C incl. self-heating; L(I) and ΔT(I) curves (graph 18) | Sumida CDRH104R datasheet, revision 6-Jan-17 (the 2024-03 PDF could not be downloaded — values should be re-checked against it) |
| R4, R21, R22, R23 | 1 Ω 1 %, 1206 | UNI-ROYAL 1206W4F100KT5E | 0.25 W each; Rsc = 0.25 Ω (0.2475–0.2525 Ω) | schematic fields |
| R5 | 56 Ω, 1206 | UNI-ROYAL 1206W4F560JT5E | 0.25 W | schematic fields |
| R6 / R7 / R20 | 10 k / 1 k / 100 Ω, 1 % | UNI-ROYAL | Vout = Vth·(1 + R6/(R7+R20)) | schematic fields |
| C5 | 470 pF C0G 1206 | YAGEO CC1206JKNPOZBN471 | ±5 % | schematic fields |
| D8 | SS14, SMA | MDD SS14 (LCSC C2480) | VRRM 40 V; IF(AV) 1 A; IFSM 25 A; VF 0.55 V max at 1 A; IR 0.3 mA (25 °C) / 10 mA (100 °C) at 40 V; RθJA 90 °C/W | MDD datasheet (via LCSC) |
| C6 | 220 µF / 25 V, 8×10.5 | Honor Elec RVT1E221M0810 | 25 V; −55…+105 °C, 2000 h at 105 °C; tanδ 0.18 (120 Hz); ripple 175 mA at **120 Hz**, 105 °C; **ESR and ripple at 100 kHz not published** | Honor datasheet (via LCSC) |
| C7 | 100 nF 50 V X7R 1206 | Samsung CL31B104KBCNNNC | — | schematic fields |
| C3 / C4 | 220 µF 25 V / 100 nF | Honor RVT1E221M0810 / Samsung | boost input bulk + HF bypass | schematic fields |
| K1 | G2R-1 12 VDC | Omron G2R-1-12VDC | Standard DC coil 12 V: rated current 43.6 mA, coil resistance 275 Ω **±10 % at 23 °C**, must-operate ≤ 70 % (8.4 V), must-release ≥ 15 % (1.8 V), max voltage 170 % (20.4 V) at 23 °C, power ≈ 0.53 W | Omron G2R datasheet (k013), coil ratings table |
| Q2, R16, D9 | MMBT2222A, 470 Ω, M7 | CJ / UNI-ROYAL / generic | low-side coil switch + flyback diode (not part of the boost; checked only for the load) | schematic fields |

## 3. Assumptions (explicit — not documented in the project)
1. **Battery range** (1S Li-ion 18650; the cell and BMS part numbers are not documented):
   - full charge 4.20 V; nominal 3.70 V; **minimum analysed 3.00 V**.
   - 3.0 V is used because it is the MC34063A minimum specified VCC. Behaviour between 3.0 V and the (unknown) BMS over-discharge cut-off is **not specified** by the datasheet.
2. Ambient 0…+70 °C (MC34063A rating). The relay coil is analysed from 0 °C (cold) to 85 °C coil temperature (hot).
3. Copper coil resistance tempco +0.393 %/K. Scaling the must-operate voltage with coil resistance is a standard approximation, not an Omron figure.
4. SS14 VF ≈ 0.30 V + 0.20…0.25 Ω·I (matches 0.55 V max at 1 A).
5. Switch VCE(sat) ≈ 0.15 V + 0.30 Ω·I (typical) and 0.30 V + 0.40 Ω·I (worst; 0.7 V at 1 A).
6. C6 ESR at the switching frequency 0.3 Ω (typical) / 0.5 Ω (worst) — **assumed**, not published. C7 was neglected (conservative for ripple).
7. Current-limit response delay 0.3 µs (typical) / 0.5 µs (worst) — **not specified** in the onsemi datasheet.
8. Oscillator: CT swing 0.892 V, derived from the onsemi fosc/Ichg/Idischg figures, so that ton = CT·ΔV/Ichg reproduces the datasheet rule CT = 4·10⁻⁵·ton.
9. The coil inductance used for the switch-on transient (0.98 H) is the Omron table value for the G2R quick-connect 12 VDC coil. It is used for the transient only; the PCB-type inductance is not listed.

## 4. Calculations

### 4.1 Output voltage and relay coil
$$V_{out} = V_{th}\left(1+\frac{R_6}{R_7+R_{20}}\right) = 1.25\,(1+\tfrac{10\,k}{1.1\,k}) = 12.61\ \text{V}$$

Tolerance range (Vth 1.21–1.29 V full temperature, resistors ±1 %): **11.99 V … 13.25 V**.

| Relay coil case | Coil R | Current | Power |
|---|---|---|---|
| Nominal: 12.61 V, 275 Ω at 23 °C | 275 Ω | **45.9 mA** | 0.579 W |
| Maximum: 13.25 V, −10 %, 0 °C | 225 Ω | **58.9 mA** | 0.780 W |
| Minimum: 11.99 V, +10 %, coil at 85 °C | 376 Ω | 31.9 mA | 0.382 W |

- Supply vs must-operate: 11.99 V minimum supply vs 8.4 V (23 °C) or ≈ 10.45 V (85 °C coil, scaled) → margin ≥ 1.5 V (≈ 13 %) at the hottest corner.
- Max applied 13.25 V = 110 % of rated, vs the 170 % limit → OK.
- Must-release ≥ 15 % (1.8 V): brief supply sags do not drop the relay.

### 4.2 Output power and current (DC)
$$P_{out} = \frac{V_{out}^2}{R_{coil}} + \frac{V_{out}^2}{11.1\,k\Omega}$$

- 0.593 W nominal (Iout = 47.0 mA incl. 1.1 mA divider).
- 0.796 W worst (Iout = 60.1 mA).

### 4.3 Input current (DC), efficiency sensitivity
$$I_{in} = \frac{P_{out}}{\eta\,V_{bat}}$$

| Vbat | η = 60 % | η = 75 % | η = 86 % (model) | worst Pout, η = 60 % |
|---|---|---|---|---|
| 3.0 V | 329 mA | 264 mA | 230 mA | 442 mA |
| 3.7 V | 267 mA | 214 mA | 186 mA | 359 mA |
| 4.2 V | 235 mA | 188 mA | 164 mA | 316 mA |

The model's 80–89 % efficiency excludes switch transition losses, so 70–85 % is the realistic expectation. Inductor average current = DC input current (Rsc and L3 carry the whole input current).

### 4.4 Oscillator, switching frequency and duty cycle
$$t_{on} = \frac{C_T\,\Delta V}{I_{chg}},\qquad t_{off} = \frac{t_{on}}{(I_{dis}/I_{chg})-1}$$

| Corner | ton | toff | f (free-running) | Max duty |
|---|---|---|---|---|
| Typical (35 µA, ratio 6.3) | 11.98 µs | 2.27 µs | **70.2 kHz** | 0.84 |
| Fast (42 µA, ratio 5.2) | 9.98 µs | 2.38 µs | 80.9 kHz | 0.81 |
| Slow (24 µA, ratio 7.5) | 17.47 µs | 2.69 µs | 49.6 kHz | 0.87 |

Required duty (onsemi step-up formula):
$$\frac{t_{on}}{t_{off}} = \frac{V_{out}+V_F-V_{in}}{V_{in}-V_{sat}}$$

- 3.0 V: 3.95 (D = 0.80); 3.7 V: 2.88 (D = 0.74); 4.2 V: 2.36 (D = 0.70).
- The oscillator's maximum duty (0.81–0.87) exceeds the requirement except at the stacked corner "3.0 V, fast oscillator, Vth max". There the output becomes duty-limited (≈ 12.5 V instead of 13.0 V) — see case E.
- At this light load the MC34063A runs in pulse-skipping (burst) mode: effective switching pulse rate 33–80 kHz in the model.

### 4.5 Design peak, current limit, switch current
- onsemi design rule:
  $$I_{pk(switch)} = 2\,I_{out}\left(\frac{t_{on}}{t_{off}}+1\right)$$
  This gives 0.45 A at 3.0 V, 0.36 A at 3.7 V and 0.31 A at 4.2 V with Iout = 45.9 mA. This is the design requirement for regulation.
- Current-limit threshold:
  $$I_{lim} = \frac{V_{IPK(sense)}}{R_{sc}}$$
  This is **0.99 A** (250 mV, Rsc +1 %), **1.20 A** typical, **1.41 A** (350 mV, Rsc −1 %).
- The current limit is a protection threshold, **not** an operating current. In steady state it is reached only at start-up (charging C6) or under fault/overload. The steady-state peaks below stay well under it.
- MC34063A switch current = inductor current during ton.
  - Steady-state switch peak: 0.47–0.95 A (model).
  - Absolute maximum observed: 1.45 A, at start-up only, in the stacked worst corner F (350 mV, Rsc −1 %, 0.5 µs limit delay, L −30 % with the 105 °C curve).
  - This is 3 % below the 1.5 A ISW absolute maximum. Typical start-up peak is 1.21 A (19 % margin).
- Driver: Ib ≈ (Vbat − I·Rsc − 1.15 V)/56 Ω = 27 mA (3.0 V, 1 A) … 50 mA (4.2 V) — below the 100 mA driver abs max.
  - The forced β at 3.0 V is ≈ 33–50 near the current limit, which is weaker drive than the datasheet's β ≈ 20 VCE(sat) test condition. So VCE(sat) may exceed 0.7 V near the limit at low battery (modelled with the worst VCE(sat) line). **Measure.**

### 4.6 Inductor ripple, peak, saturation margin
Ripple per on-pulse:
$$\Delta I_L = \frac{(V_{in}-V_{sat})\,t_{on}}{L}$$

This is ≈ 0.41 A at 3.7 V typical, and up to ≈ 0.95 A at 4.2 V with L −30 % and the slow oscillator (each burst pulse starts near zero — discontinuous conduction).

| Quantity | Typical (3.7 V) | Worst steady state | Start-up / current limit | CDRH104RNP-101NC rating |
|---|---|---|---|---|
| Peak | 0.59 A | 0.95 A (case F) | 1.21 A typ, 1.45 A worst | Isat 1.33 A (L −35 %), 1.66 A typ |
| L at that current (datasheet curve) | ≈ 97 µH | ≈ 93 µH (20 °C) / 94 µH (105 °C) | at 1.45 A: ≈ 78 µH (20 °C) / 66 µH (105 °C) | — |
| Steady-state saturation margin | 2.3× | **1.40×** | — | — |

At the worst start-up corner the peak (1.45 A) exceeds the 1.33 A Isat definition by 9 %. The curve shows a soft roll-off, not a hard knee: the model includes the reduced inductance and the current limit still terminates each pulse.

This transient-only condition is **acceptable** and does **not** by itself justify changing L3 or the MC34063A (per the review brief). It is listed for bench verification.

### 4.7 Inductor RMS current and temperature rise
- Irms (model): 0.21–0.28 A typical; **0.40 A** worst (case G, 3.0 V stress corner).
- Copper loss:
  $$P_{DCR} = I_{rms}^2\,R_{DCR} = 0.40^2 \times 0.304 = 49\ \text{mW}$$
- Datasheet ΔT curve: ≈ 2–3 °C at 0.4 A (vs the 1.42 A ΔT 40 °C rating). Start-up at the current limit lasts ≤ 8 ms → no thermal effect.
- Core loss is not published by Sumida; with a ≤ 1 A ripple at 50–80 kHz it is expected to be small but is **not verified**.

### 4.8 Diode D8 (SS14)
- Average current = Iout = 46–57 mA (vs 1 A rated); RMS 0.12–0.18 A; repetitive peak ≤ 0.95 A steady / 1.45 A start-up (vs IFSM 25 A).
- Reverse voltage = Vout ≤ 13.25 V plus switching overshoot (vs 40 V VRRM; ≈ 3× margin before overshoot).
- Leakage is up to 10 mA at 100 °C and 40 V (less at 13 V). That is extra output load and ≈ 0.1 W at worst — acceptable; it also adds standby drain.
- Dissipation ≈ 0.45 V × 0.057 A + leakage ≈ 30–90 mW → < 10 °C rise.

### 4.9 Output capacitor C6 (220 µF / 25 V)
- Voltage: 13.25 V max = 53 % of rating (OK).
- RMS ripple current (model, C7 neglected): 0.11–0.17 A. Honor rates 175 mA only at **120 Hz / 105 °C**. The 100 kHz rating and the frequency multiplier are not published.
  - Margin is unproven but likely positive (electrolytic ripple ratings normally rise with frequency, and the ambient is below 105 °C).
  - **PENDING:** manufacturer 100 kHz rating or a temperature-rise measurement.
- Output ripple: 0.14–0.35 V p-p in the model (ESR 0.3–0.5 Ω assumed). This is irrelevant for a relay coil.
- Life: 2000 h at 105 °C. At an internal 60–70 °C the usual ×2 per 10 K rule gives > 20,000 h (estimate).

### 4.10 Rsc, R5
- Rsc bank: Irms² × Rsc ≤ 0.40² × 0.25 = 40 mW total → ≤ 10 mW per 0.25 W resistor.
- R5: ≈ (50 mA)² × 56 Ω × on-fraction ≈ 0.06 W worst (0.25 W part).

### 4.11 Start-up and relay energisation (model)
- At power-up (power button), VBOOST pre-charges to ≈ Vbat − VF through L3/D8. The converter then runs at its current limit (1.0–1.45 A peak) for ≈ 4.4–7.7 ms until C6 reaches regulation (plot below).
- K1 is energised only by firmware (IO21 → Q2), long after the boost has settled (ESP32 boot ≫ 10 ms).
- Relay switch-on step: the coil current rises with L/R ≈ 3.6 ms; VBOOST droop is only 7–12 mV in the model.
- Turn-off energy is absorbed by D9 (not by the boost).
- Relay off (standby): the boost still runs. Battery draw ≈ 2–4 mA (model, divider + leakage) + ≤ 4 mA ICC → **≈ 6–8 mA continuous** whenever VBAT_PROT is on (battery-life item, not a suitability issue).

![MC34063A boost behavioural model](plots/MC34063A_boost_validation_sim.png)

### 4.12 Thermal (MC34063A, SOIC-8, RθJA 160 °C/W onsemi)
- IC loss = VCE(sat)·ISW (model 0.03–0.09 W) + driver (≈ 0.02–0.03 W) + ICC·VCC (≤ 0.017 W) + switching transitions (estimated ≈ 0.04–0.08 W, not modelled).
- Totals: ≈ 0.12 W typical → +19 °C; ≈ 0.2 W worst → +32 °C → Tj ≈ 102 °C at TA = 70 °C (limit 150 °C).
- **Limitation:** MC34063A is rated only for 0…+70 °C ambient. Operation of the enclosure below 0 °C or above 70 °C is outside the datasheet. MC33063A (−40…+85 °C) and NCV33063A (−40…+125 °C) are pin-compatible variants — noted only, **not** recommended as a change without your decision.

## 5. Worst-case corner results (behavioural cycle-by-cycle model)
The model is a Python implementation of the MC34063A oscillator / SR-latch / comparator / current-limit logic with the Sumida L(I) curve, DCR, Rsc, switch and diode drops, C6 + ESR, and the K1 coil (R + L). It is **not** a vendor SPICE model. Script: `analysis/mc34063a_boost_model.py`.

Corner definitions:
- **A–D:** typical parts at 4.2 / 3.7 / 3.3 / 3.0 V.
- **E:** weakest delivery — 3.0 V, VIpk 250 mV, Rsc +1 %, L −30 % (105 °C curve), fast oscillator (ratio 5.2), Vth 1.29 V, cold coil −10 %, worst drops, ESR 0.5 Ω.
- **F / G:** maximum stress — VIpk 350 mV, Rsc −1 %, 0.5 µs limit delay, L −30 % (105 °C curve), slow oscillator (ratio 7.5), Vth 1.29 V, cold coil −10 %, at 4.2 V / 3.0 V.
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

Key observations:
- All corners keep VBOOST ≥ 12.49 V, so the relay always has ≥ 2 V above its hot must-operate estimate.
- Case E cannot reach its 13.0 V set-point (duty-limited at 0.81) and settles at 12.49 V. This is functionally harmless.
- The highest current anywhere is the 1.45 A start-up peak in case F. In steady state no corner exceeds 0.95 A.

## 6. Conclusion — **CONDITIONAL PASS**
The existing MC34063A boost (L3 = CDRH104RNP-101NC, Rsc = 0.25 Ω, CT = 470 pF, R5 = 56 Ω, D8 = SS14, C6 = 220 µF/25 V) is **adequate by calculation** to drive the Omron G2R-1-12VDC coil across 3.0–4.2 V battery and the stated tolerances. No electrical or thermal limit is exceeded in any analysed corner, and no change to topology or component values is proposed.

Conditions / limitations (must be closed by test or decision):
1. **Start-up peak switch current:** 1.21 A typical, 1.45 A at the fully stacked worst corner — within 3 % of the 1.5 A ISW absolute maximum and above the 1.33 A Isat definition (soft roll-off). Verify by measurement (test T2). *If* a measured peak exceeds ≈ 1.4 A, the smallest corrective change would be to omit one Rsc resistor (3 × 1 Ω → 0.333 Ω, limit 0.74–1.06 A). That still exceeds the 0.45 A design peak, but it needs re-validation and your approval. **Not applied.**
2. **C6 ripple-current rating at 50–80 kHz** is not published (model 0.17 A max vs 0.175 A at 120 Hz). Obtain the Honor frequency multiplier or measure the C6 temperature rise (test T5).
3. **Temperature grade:** MC34063A 0…+70 °C ambient. Outside this range the design is not covered by the datasheet (design decision).
4. **Battery below 3.0 V:** not specified for the MC34063A; the BMS cut-off voltage is undocumented. Relay behaviour there is fail-secure (de-energised = starter disabled) but unverified.
5. **No over-voltage protection:** an open feedback resistor would let VBOOST rise until the switch/diode limits (> 25 V C6 rating, > 20.4 V coil max). This is a single-fault observation only.
6. **Documentation sync:** schematic/PCB L3 fields still say "PENDING VERIFICATION (candidate: Ichibot 1040)" and the board footprint is the CDRH127 placeholder.
   - Since L3 is now confirmed as CDRH104RNP-101NC, the fields should be updated and the CDRH104R land pattern assigned.
   - The provisional library footprint `L_10x10_PROVISIONAL_Sumida_CDRH104R_LandPattern` follows the Sumida drawing.
   - This requires rerouting Net-(U3-Ipk) / Net-(D8-A) → **needs your approval**; not done in this validation.
7. All results are theoretical (datasheet + behavioural model). **Not production-validated.**

## 7. Required hardware verification tests

| # | Test | Method | Pass criterion |
|---|---|---|---|
| T1 | Output voltage & regulation | Lab supply on VBAT_PROT at 3.0 / 3.3 / 3.7 / 4.2 V; K1 energised and de-energised; DMM on VBOOST_12V6 | 11.99–13.25 V; K1 pulls in at every Vbat |
| T2 | Start-up & steady-state inductor/switch peak | Current probe (≥ 20 MHz) on L3, or differential probe across the Rsc bank (I = V/0.25 Ω); power-up at 4.2 V and 3.0 V, cold (0 °C) and room | Peak < 1.4 A (≥ 7 % below the 1.5 A ISW abs max); steady peak < 1.0 A |
| T3 | Switch saturation at low battery | Scope U3 pin 1 vs GND at 3.0 V near the current limit | VCE(sat) ≤ ≈ 1 V; no oscillation / incomplete turn-off |
| T4 | Input current | DMM in series with VBAT_PROT at 3.0 / 3.7 / 4.2 V, relay on/off | ≤ 330 mA (relay on, 3.0 V); standby ≤ ≈ 10 mA |
| T5 | Thermal | Thermocouple / IR camera on U3, L3, D8, C6 after 1 h with relay on, at max ambient (70 °C chamber if available) | U3 case rise < 40 K; C6 < 95 °C absolute; L3 rise < 10 K |
| T6 | Relay pull-in margin | Reduce the boost output (temporarily via a lab supply on VBOOST) hot and cold | Must-operate ≤ 8.4 V at 23 °C coil; record hot value |
| T7 | Ripple & switching node | Scope VBOOST (20 MHz BW) and pin 1 | Ripple < 0.5 V p-p; SW-node overshoot < 30 V |
| T8 | Low-battery behaviour | Ramp Vbat 3.2 → 2.5 V with K1 energised | Document where VBOOST/relay drop out; confirm fail-secure release |
| T9 | Relay cycling | 1000 on/off cycles via IO21 | No boost latch-up, no D9/Q2 overheating |
