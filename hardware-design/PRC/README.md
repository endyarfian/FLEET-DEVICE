# FLEET DEVICE — Prototype Release Candidate

**Documentation set:** PRC 1.0  
**Baseline recorded:** 2026-12-25  
**Repository branch:** `main`  
**Purpose:** one complete engineering prototype set for fabrication and physical validation.

> **Release status: DESIGN CANDIDATE / PENDING PHYSICAL VALIDATION.**  
> This documentation does not declare the hardware production-ready, automotive-qualified, certified, or validated on a fabricated assembly.

## 1. Candidate configuration

| Assembly | Current design baseline | KiCad project |
|---|---|---|
| Main carrier board | Rev **1.2D**, sensing **Rev B.1** | `../Fleet_Device_Carrier_SMD_2Layer.kicad_pro` |
| Keypad sub-board | Rev **1.4** | `../Keypad_SubPCB/Fleet_Keypad_SubPCB.kicad_pro` |

The keypad is a separate PCB connected to the unchanged Main Board J4 interface. The candidate uses direct-solder wire pads on the keypad and a JST XH 5-pin female cable-end housing.

## 2. Read this documentation in order

1. [Prototype validation checklist](PROTOTYPE_VALIDATION_CHECKLIST.md) — actions and evidence required before and after fabrication.
2. [Main Board review](../REV_1.2D_REVIEW.md) — design decisions, circuit review, ERC/DRC results and outstanding checks.
3. [Battery and power architecture](../BATTERY_POWER_ARCHITECTURE.md) — 18650 wiring, LilyGO charger/protector topology, J8/J9.
4. [Sensing notes](../REV_B_SENSING_NOTES.md) — IGNITION and STARTER/BYPASS input design and operating assumptions.
5. [Boost converter validation](../MC34063A_BOOST_VALIDATION.md) — analytical/model assessment and hardware acceptance tests.
6. [Keypad Sub-PCB README](../Keypad_SubPCB/KEYPAD_README.md) — dimensions, mounting, wiring, assembly, models and keypad checks.
7. [Maintenance contact-pad pinout](../CONTACT_PAD_PINOUT.md) — technician test-point reference.
8. [Fabrication rules audit](../FabRules_Audit.md) — stackup, copper, design-rule and manufacturer-capability assumptions.
9. [3D model alignment audit](../3D_model_alignment_audit.md) — model provenance and items needing real-part confirmation.

## 3. Current evidence snapshot

### Main Board
- Latest recorded ERC: `ERC_Report_Rev1.2D_2026-12-25_BMS-Removed.rpt` — **0 errors; 1 warning**, the documented U3 pin 2 / #FLG202 exclusion.
- Latest recorded DRC: `DRC_Report_Rev1.2D_2026-12-25_BMS-Removed.rpt` — **0 errors, 0 unconnected pads, 0 schematic-parity errors; 1 warning** for the unregistered board-only logo footprint library.
- External BMS strip U2 has been removed. The design relies on the LilyGO module's onboard SGM41101 low-side cell protector and CN3165 charger. J9 pin 2 is BAT_NEG and must not be tied to carrier GND.
- Boost converter and starter-control functional acceptance remain pending hardware measurements.
- L3 is documented as a nominal 100 µH, 1040-package part on `Inductor_SMD:L_Wuerth_HCI-1040`; actual manufacturer and MPN are still unconfirmed.

### Keypad Sub-PCB
- Latest recorded ERC: `Keypad_SubPCB/ERC_Report_Keypad_Rev1.4_2026-12-25.rpt` — **0 errors, 0 warnings, no exclusions**.
- Latest recorded DRC: `Keypad_SubPCB/DRC_Report_Keypad_Rev1.4_2026-12-25.rpt` — **0 violations, 0 unconnected pads, 0 schematic-parity issues**.
- Rev 1.4 is 50.0 × 50.0 mm, four M2.5 clearance holes on a 43.0 × 43.0 mm pattern, four MX switches in a 2 × 2 arrangement, DSA 1u keycaps and five direct-solder wire pads.
- The enclosure has no CAD model in the repository. Case-wall/seal relationships were checked from the concept drawing and plan geometry, not from a complete enclosure assembly.

These results are recorded tool outputs for the files/revisions named above. Re-run ERC/DRC after any subsequent design change and before generating manufacturing outputs.

## 4. Release gates

| Gate | Current state | What closes it |
|---|---|---|
| Design documentation | In progress / consolidated here | Review this index and linked engineering records for consistency |
| KiCad ERC/DRC | Tool results recorded for both boards | Re-run against the exact final fabrication files |
| 3D / mechanical review | Partial | Confirm actual parts and complete enclosure fit |
| Fabrication package | Not yet signed off here | Final Gerbers, drills, BOM/PnP as applicable, stackup and fab capability confirmation |
| Physical assembly | Pending | Assemble one Main Board + one Keypad set |
| Electrical bench validation | Pending | Complete checklist and record measured values |
| Enclosure / sealing validation | Pending | Fit real enclosure, verify seal compression and ingress strategy |
| Prototype acceptance | Pending | Review evidence and explicitly approve the assembled prototype |

## 5. Important design constraints

- Do not change Main Board J4 pinout or keypad signal order as part of the keypad revision.
- Keypad cable mapping is 1:1: UP, DOWN, OK, BACK, GND.
- Main Board starter output drives the **OEM starter-relay coil only**; it does not carry starter-solenoid or starter-motor current.
- The external latching emergency bypass J11 architecture remains as documented in the Main Board review.
- The Rev B.1 sensing design intentionally omits a buck converter and TVS. The design is **not** claimed to meet ISO 7637-2, ISO 16750-2 or any automotive transient qualification.
- The 2 oz outer-copper stackup and JLCPCB capability comparison are documented assumptions. Confirm the actual fabricator's process limits before ordering.
- The LED on the latching power button is optional; it is not a PRC acceptance gate.

## 6. File and revision policy

- Active design files remain in their existing locations under `hardware-design/`.
- Superseded drafts and historical reports are retained under [`archive/`](../archive/README.md); they are not the active fabrication baseline unless explicitly selected during review.
- Do not silently promote a historical file, old report or 3D placeholder to the current design.
- Keep measured results separate from calculations, simulations, CAD checks and assumptions.
- Do not mark a gate complete without recording the evidence, test setup, instrument and result.
