# Fleet Device carrier — Maintenance & Diagnostic contact pads

**Board:** `Fleet_Device_Carrier_SMD_2Layer` (Rev 1.2D baseline + contact pads), KiCad 10.0.8
**Branch:** `main` (pads added on `hw/maintenance-diag-contact-pads` from 00a3d05, since merged)
**Date:** 2026-12-22, label update 2026-12-24 (TP203 `START` → `BYPASS`)

Status keys: **KiCad-verified** = checked by ERC/DRC/netlist in KiCad. **3D-checked** = clearance judged from the KiCad 3D model only. **NOT hardware-verified** = no measurement on an assembled board has been made yet.

> This document is the technician reference for the test pads. File location note: the task asked for `hardware/CONTACT_PAD_PINOUT.md`; this repository keeps all hardware files in `hardware-design/` (the old `hardware/` folder was deleted in commit 10c4d78), so the document is placed beside the KiCad project.

---

## 1. Overview

| Group | Silkscreen | Refs | Pads | Location |
|---|---|---|---|---|
| **MAINTENANCE** | `MAINT` | TP101–TP103 | 3 | Logic side, open area right of the CR2032 holder (BT2) |
| **DIAGNOSTIC** | `DIAG` | TP201–TP206 | 6 | Directly below the MAINT group, same area |

- Footprint for all pads: KiCad stock `TestPoint:TestPoint_Pad_D2.0mm`. This is a **2.0 mm round SMD pad** on F.Cu with the solder mask opened over it. It has **no paste**, so it is not soldered at assembly, and it is excluded from the BOM and pick-and-place files.
- Grid: 5.08 mm in X (columns at 2 × 2.54 mm). **Copper gap between neighbouring pads: 3.08 mm.**
- All nine pads are on the **logic (battery) side** of the opto-isolation barrier. **No vehicle-side node is exposed.**
- Each group is a KiCad PCB group (`MAINTENANCE`, `DIAGNOSTIC`). The group contains the footprints, the silkscreen labels and the frame.

![Contact pad field — KiCad plot of F.Cu / F.Mask / F.Silkscreen](renders/contact_pads_pcb_2d.png)

![Same plot with reference designators added](renders/contact_pads_pcb_2d_refs.png)

![3D close-up](renders/contact_pads_3d_closeup.png)

---

## 2. Pinout

Coordinates are KiCad board coordinates (mm). The board outline runs from (20, 20) to (170, 120). The "from board corner" column is measured from the top-left corner of the outline.

### 2.1 MAINT — maintenance / firmware

| Label | Ref | Net | Level (vs GND) | Purpose | KiCad (x, y) | From board corner |
|---|---|---|---|---|---|---|
| BAT | TP101 | `VBAT_PROT` | 3.0–4.2 V while the power switch is ON (0 V when OFF) | 1S cell + after the J8 power switch (no external BMS; cell protection = LilyGO U7 SGM41101 in the GND return) | (107.80, 78.90) | (87.80, 58.90) |
| GND | TP102 | `GND` | 0 V | Logic/battery ground reference | (112.88, 78.90) | (92.88, 58.90) |
| 3V3 | TP103 | `VCC_3V3` | 3.3 V nominal | LilyGO 3.3 V output (logic supply) | (117.96, 78.90) | (97.96, 58.90) |
| TX | — | — | — | **Not available**, see §5 | — | — |
| RX | — | — | — | **Not available**, see §5 | — | — |
| EN | — | — | — | **Not available**, see §5 | — | — |
| BOOT | — | — | — | **Not implemented**, see §5 | — | — |

### 2.2 DIAG — power & troubleshooting

| Label | Ref | Net | Level (vs GND) | Purpose | KiCad (x, y) | From board corner |
|---|---|---|---|---|---|---|
| RELAY | TP201 | `RELAY_CTRL` | 0 V = relay command OFF (or IO21 high-Z), ≈3.3 V = relay command ON | ESP32 IO21 relay command, **logic side of R16 470 Ω** (before Q2 base) | (107.80, 85.00) | (87.80, 65.00) |
| IGN | TP202 | `IGN_SENSE` | ≈3.3 V = ignition OFF · ≤0.4 V = ignition ON (active-low) | U6 (LTV-817S) collector, R13 10 kΩ pull-up, C14 100 nF, ESP32 IO1 | (112.88, 85.00) | (92.88, 65.00) |
| BYPASS | TP203 | `BYPASS_SENSE` | ≈3.3 V = STARTER_NO dead · ≤0.4 V = STARTER_NO live (active-low) | U7 (LTV-817S) collector, R15 10 kΩ pull-up, C15 100 nF, ESP32 IO41 | (117.96, 85.00) | (97.96, 65.00) |
| BAT | TP204 | `VBAT_PROT` | 3.0–4.2 V while ON | Protected battery rail (same net as TP101) | (107.80, 92.20) | (87.80, 72.20) |
| GND | TP205 | `GND` | 0 V | Measurement reference for the DIAG group | (112.88, 92.20) | (92.88, 72.20) |
| 12V | TP206 | `VBOOST_12V6` | 12.61 V nominal. The design analysis gives 11.99 V minimum, and test T1 requires ≤ 13.2 V | MC34063A boost output = Omron G2R-1 (K1) coil supply (D9 cathode / K1 pin A1) | (117.96, 92.20) | (97.96, 72.20) |

Notes on the signal meaning:
- **TP203 "BYPASS" is the BYPASS_SENSE output** (silkscreen was "START" until 2026-12-24; renamed because it could be read as the key-START request). U7 senses **STARTER_NO**, the OEM-starter-relay-coil side of K1 and J11. It goes LOW whenever STARTER_NO is energised: key START held with K1 closed, **or** the emergency bypass J11 closed. It does **not** see the key-START request upstream of K1 (STARTER_COM); this board has no sensor on STARTER_COM. Firmware reads it as **bypass active** when STARTER_NO is live while K1 is **not** commanded (TP201 ≈ 0 V); with K1 commanded ON, a LOW on TP203 only means the starter feed is live through K1.
- **TP201 "RELAY"** is the logic command, not the coil node. The coil switching node (Q2 collector / K1 pin A2 / D9 anode, net `Net-(D9-A)`) was deliberately **not** exposed: it swings 0 V ↔ 12.6 V plus the flyback clamp and has no diagnostic need beyond TP201 + TP206.
- With IO21 in high-Z (reset/boot), TP201 reads ≈0 V because R17 10 kΩ pulls the base node to GND through R16.

---

## 3. Measurement reference and safety

### 3.1 Which ground?
- **TP102 / TP205 = logic GND** (= LilyGO GND = U7 SGM41101 PCKN). **Not** the cell negative: BAT_NEG (J9.2) is separated from GND by the LilyGO protector U7.
- The vehicle ground **GND_VEH (J10 pin 2) is galvanically isolated** from logic GND by the optocouplers U6/U7 and the K1 relay contacts, behind a ≥3 mm copper barrier (silkscreen "ISOLATION >= 3 mm").
- Measure every pad in this document **against TP102 or TP205**. Never against the vehicle chassis or J10.2.

### 3.2 Vehicle-side voltages (9–28.8 V system): WARNING
- The pads **do not** carry vehicle voltage. IGN_IN, IGN_FUSED, STARTER_COM, STARTER_NO, BYPASS_IN, the 4 × 330 Ω strings, the opto LED nodes and GND_VEH have **no test pad**.
- If a vehicle-side measurement is needed, measure **at the J10/J11 connector terminals with a CAT-rated multimeter referenced to GND_VEH (J10.2)**. Use a meter only; do not use the test-pad group.
- **Never connect an oscilloscope ground clip to any vehicle-side node** while the probe or the scope also touches the logic side: this bridges the isolation barrier.
- A mains-earthed scope may be clipped to TP102/TP205, because the logic side floats with respect to the vehicle. Expect the logic GND to take the scope's earth potential.
- Do not let probes, tweezers or clips touch the yellow tinned starter zones (STARTER_COM/NO) on the right of the board. They carry the OEM starter-relay-coil current.

### 3.3 Do not inject signals
- **TP201 RELAY:** do not drive it from a supply or a jumper. Forcing it high energises K1, which closes STARTER_COM–STARTER_NO, so the starter path is enabled while the key START is held. It would also fight the ESP32 IO21 output driver. Relay tests are a firmware command, done with J10 unplugged or the machine secured.
- **TP202 / TP203:** read-only. Shorting one to GND simulates "ignition ON" / "starter feed live" to the firmware.
- **TP206 12V:** a short to GND overloads the MC34063A switch (cycle-by-cycle current limit ≈ 1.0–1.4 A peak). Never bridge TP206 to TP205.
- **TP101/TP204 BAT:** a short to GND is a short of the 18650 cell through the LilyGO protector U7 (SGM41101). Its short-circuit protection should trip, but avoid it. TP101 is 3.08 mm from TP102 GND, so place probes deliberately.
- **ESP32 GPIO absolute maximum is 3.6 V.** Never bridge BAT (4.2 V) or 12V to RELAY / IGN / BYPASS / 3V3. The layout keeps the 12V pad 5.2 mm (copper gap) from every 3.3 V logic pad. BAT is never next to 12V or 3V3.
- ESD: these pads go directly to ESP32 GPIOs (IO1, IO41, IO21) with only the existing 100 nF (IO1/IO41) or 470 Ω (IO21) in the path. Use ESD precautions (wrist strap) when probing.

### 3.4 Correct probe connection procedure
1. Power the board as needed (J8 power switch ON; or USB on the LilyGO). Decide whether the vehicle harness (J10/J11) needs to be connected; for supply checks it does not.
2. Connect the meter COM / scope ground to **TP205** (DIAG) or **TP102** (MAINT).
3. Touch the probe tip **vertically** onto the centre of the pad (Ø2.0 mm). A sharp probe tip is fine: the pad is unsoldered copper with the PCB finish.
4. Read the level against the tables above.
5. For the oscilloscope: use the probe's short ground spring on TP205 where possible. Bandwidth is not critical; all signals here are DC or slow.

| Check | Probe | Expected |
|---|---|---|
| Battery after J8 switch | TP204 → TP205 | 3.0–4.2 V (0 V = J8 OFF or LilyGO U7 tripped / in ship mode) |
| Logic supply | TP103 → TP102 | ≈3.3 V |
| K1 coil supply | TP206 → TP205 | ≈12.6 V (11.99–13.2 V window) |
| Ignition sensing | TP202 → TP205 | key OFF ≈3.3 V; key ON ≤0.4 V |
| Bypass / starter-feed sensing | TP203 (BYPASS) → TP205 | STARTER_NO dead ≈3.3 V; live ≤0.4 V. Bypass check: K1 OFF (TP201 ≈0 V), bypass latched ON, key START held → ≤0.4 V |
| Relay command | TP201 → TP205 | OFF ≈0 V; ON ≈3.3 V (firmware command) |

---

## 4. Firmware / UART connection
- **Flashing and serial console: use the LilyGO's own USB-C port.** It is the ESP32-S3 native USB (USB-Serial/JTAG, IO19/IO20). `esptool` resets into the bootloader automatically over this interface.
- **Never connect the J7 VBUS USB-C extender and the LilyGO USB port at the same time:** both drive the same VBUS (schematic note on J7).
- A USB-to-UART adapter **cannot** be used on this carrier: no TX/RX pads exist (see §5). TP102/TP205 can serve as the common ground if any other instrument has to share ground with the board.

## 5. Signals NOT exposed: reasons

| Signal | Status | Evidence / reason |
|---|---|---|
| TX / RX (UART0) | **Not available** | UART0 = IO43/IO44. On this carrier IO43 is **TFT_MISO** (J3 pin 9) and IO44 is **FP_WAKE**, driven by the R503 CMOS output (J6 pin 5). An adapter's TX on IO44 would fight the R503 output, and a TX/RX pair on these nets is not a usable console. Every other LilyGO header GPIO is used or marked DNC (GNSS IO17/45/48, modem IO4-7/46, USB IO19/20, straps IO0/IO3). The schematic note already states: "UART0 console no longer available: use USB-CDC". |
| EN (reset) | **Not available** | EN/RST is **not on either LilyGO 2 × 16 header** (header map from the LilyGO T-A7670X-S3-Standard schematic, also LilyGO docs). Use the **RST button on the LilyGO module**. |
| BOOT (GPIO0) | **Not implemented** | IO0 *is* on J1 pin 9 (unused, DNC). The shortest route found to any probe-able spot outside the module footprint was **42 mm with one via**, ending 1.3 mm from the module edge. The pad would sit under the 10.9 mm-high module overhang zone. Routing it to the pad field needs ≈100 mm and 3 vias through the RTC area. A long stub on a strap pin, for a pad that is hard to reach, was judged a worse trade than using the module's own button. Use the **LilyGO BOOT button (IO0)**. |

**Manual bootloader entry (only if USB auto-reset fails):** hold the LilyGO **BOOT** button (pulls IO0 low; active-low), press and release **RST**, then release BOOT. The ESP32-S3 samples IO0 only at reset release. If the module's buttons are not reachable in the enclosure, the alternative is to hold BOOT and power-cycle with the J8 power switch.

---

## 6. Physical, manufacturing and environmental notes

**Accessibility (3D-checked, NOT checked in the enclosure).** No enclosure model exists in the repository. In the KiCad 3D model the pad field is an open well of about 21 × 22 mm between courtyards, with nothing overhanging it. Its neighbours:

| Side | Neighbour | Gap from pad copper |
|---|---|---|
| Left | CR2032 holder BT2 | 3.5 mm to courtyard |
| Below | 18650 holder BT1 with cell | 3.9 mm to courtyard |
| Right | G2R relay K1 (tall body) | 5.6 mm to courtyard |
| Above | LilyGO module edge | 22.7 mm |

- Vertical probing from above with the lid open is unobstructed.
- Angled probes and scope ground leads are limited by the tall K1 and the 18650 cell.
- Confirm on the real enclosure: lid opening, display/cable routing over this area, and pogo-fixture clearance.

**Pogo-pin fixture.** The pads lie on a regular grid, with columns 5.08 mm apart and rows at y = 78.90 / 85.00 / 92.20 mm. A fixture must clear BT1/K1/BT2 heights. It cannot reach the pads from below; they are top side only.

**Surface finish.** The repository does not specify a finish. ENIG is preferred for unsoldered test pads (flat, oxidation-resistant); HASL is acceptable. **Set this at fab order.**

**Conformal coating.** The repository has no coating plan. If the board is coated, **mask the rectangle x 104–121 mm, y 77–95 mm** (the silkscreen frames) during coating, or the pads will not make contact. Coating over the pads afterwards is not recommended; pierce-through probing damages the coating.

**Creepage/clearance.** Exposed pad-to-pad gap is ≥3.08 mm at ≤12.6 V. That is far above the IPC-2221B uncoated external spacing for 0–15 V (0.1 mm), and above the tip size of normal probes. New copper is ≥3.36 mm from all vehicle-side copper and zones (project rule ≥3.0 mm, checked by DRC).

---

## 7. Verification record

| Group | Test point | Net | Ref | KiCad-verified (sch net = PCB net, DRC/ERC) | Physical access (3D) | Hardware-verified |
|---|---|---|---|---|---|---|
| MAINT | BAT | VBAT_PROT | TP101 | Yes | Yes (model only) | **No** |
| MAINT | GND | GND | TP102 | Yes | Yes (model only) | **No** |
| MAINT | 3V3 | VCC_3V3 | TP103 | Yes | Yes (model only) | **No** |
| MAINT | TX | — | — | Not available | — | — |
| MAINT | RX | — | — | Not available | — | — |
| MAINT | EN | — | — | Not available | — | — |
| MAINT | BOOT | — | — | Not implemented | — | — |
| DIAG | GND | GND | TP205 | Yes | Yes (model only) | **No** |
| DIAG | BAT | VBAT_PROT | TP204 | Yes | Yes (model only) | **No** |
| DIAG | 12V | VBOOST_12V6 | TP206 | Yes | Yes (model only) | **No** |
| DIAG | IGN | IGN_SENSE | TP202 | Yes | Yes (model only) | **No** |
| DIAG | BYPASS | BYPASS_SENSE | TP203 | Yes | Yes (model only) | **No** |
| DIAG | RELAY | RELAY_CTRL | TP201 | Yes | Yes (model only) | **No** |

Reports:
- Original pad addition (2026-12-22): `ERC_Report_Rev1.2D_2026-12-22_ContactPads.rpt`, `DRC_Report_Rev1.2D_2026-12-22_ContactPads.rpt` (ERC 0 errors, 1 excluded; DRC 0 / 0 / parity clean at that time).
- Label update (2026-12-24): `ERC_Report_Rev1.2D_2026-12-24_FinalCorrections.rpt` (0 errors; 1 warning = the excluded U3/#FLG202 marker) and `DRC_Report_Rev1.2D_2026-12-24_FinalCorrections.rpt` (0 unconnected, parity clean; 5 findings, all from the J3/J6 bottom-side connector placement and the unregistered `logo` library, none at the test pads; see `REV_1.2D_REVIEW.md` §8). The `BYPASS` text raises no silkscreen finding.

**Hardware bring-up checklist (to do on the first assembled board):** measure each row of the table in §3.4, toggle ignition and the starter feed, and command the relay from firmware. Record the readings here.
