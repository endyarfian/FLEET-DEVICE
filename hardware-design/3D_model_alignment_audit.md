# 3D model alignment audit — Fleet_Device_Carrier_SMD_2Layer (Rev 1.2D, updated 2026-12-24: L3 = 100 µH 1040-package part on `L_Wuerth_HCI-1040`, maker/MPN pending)

> **Current L3 (2026-12-24):**
> - Footprint `Inductor_SMD:L_Wuerth_HCI-1040` at (52.25, 65.95, 270°).
> - Model: stock `${KICAD10_3DMODEL_DIR}/Inductor_SMD.3dshapes/L_Wuerth_HCI-1040.step`, rotation 0 0 0, offset 0 0 0; the file is present in the KiCad 10 installation.
> - The 10.2 × 10.2 × 4.0 mm body sits inside the courtyard, and DRC shows no courtyard conflict at L3.
> - This is a generic package model, not a model of the purchased part (maker/MPN pending).
> - Statements below that describe L3 as a Sumida CDRH104R (WRL/STEP placeholders, FXL1040 land pattern, 45° body) are **historical**.
> - `Fleet_Device.3dshapes/L_Sumida_CDRH104R.*` remain in the repository, unreferenced.

> **Update 2026-12-23 (LilyGO colours, final):** J1's module model → `${KIPRJMOD}/3D/T-A7670X-S3-Standard/T-A7670X-S3-Standard_no_18650_holder_real.step`. This is the LilyGO STEP recoloured part by part in FreeCAD to match LilyGO's product photo:
> - black PCB;
> - ESP32-S3-WROOM-1: silver shield with dark marking, black module PCB, gold pins;
> - A7670: white label, gold pads, dark substrate (was blue);
> - black IC/diode bodies;
> - yellow-orange tantalum caps with a brown polarity band;
> - silver USB-C/SIM/TF shells with black inserts;
> - black slide switch and side SH connectors (were orange);
> - cream JST-PH and SH1.0 housings;
> - off-white camera FPC body with gold contacts;
> - gold header pins.
>
> Geometry and assembly placement are unchanged (same J1 offset). The original LilyGO STEP is kept unmodified. Silkscreen, the red SIMCom label stripe and the antenna sticker are not modelled.

> **Update 2026-12-23 (rev. 5):** L3 model → stock `${KICAD10_3DMODEL_DIR}/Inductor_SMD.3dshapes/L_Wuerth_HCI-1040.step` (offset/rotation 0), matching the user's 100 µH 1040-package part. The rev. 4 Sumida STEP below is no longer referenced.
>
> **Update 2026-12-23 (rev. 4):** L3 footprint → `Inductor_SMD:L_Wuerth_HCI-1040` at (52.25, 65.95, 270°). Model → `${KIPRJMOD}/Fleet_Device.3dshapes/L_Sumida_CDRH104R.step` (new coloured STEP built from the Sumida CDRH104R drawing in the footprint frame, rotation 0 0 0, offset 0 0 0; source `L_Sumida_CDRH104R.FCStd`). It now appears in STEP exports. The WRL placeholder is no longer referenced. Still not a vendor model. Rows below describing L3 refer to rev. 3.

Regenerated 2026-12-22 from the current `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb` (KiCad 10.0.8). Supersedes all earlier versions of this audit.

- Footprints: 76; model entries: 75; **missing model files: 0** (every path resolves; `${KIPRJMOD}/3D/...` files are tracked in this repository).
- Footprints without a model: H1–H4 (M3 mounting holes, intentional).
- Rev. 3 changes: L3 footprint → `Inductor_SMD:L_Changjiang_FXL1040` at (52.25, 65.95, 270°), model rotation set so the placeholder body sits on the new pad axis; the library's Changjiang STEP was not used (it models a different part). D8 moved to (56, 74.75). No other footprint, pad or model offset changed.

## Models that need actual-component verification

| Ref | Issue | Evidence needed to close |
|---|---|---|
| L3 | 100 µH 1040-package part on `L_Wuerth_HCI-1040`; model = stock HCI-1040 package STEP (generic 10.2 × 10.2 × 4.0 mm body), not a model of the purchased part | Maker/MPN and drawing of the purchased inductor; if its body or terminals differ, a matching model/footprint |
| K1 | Detailed Omron G2R-1 STEP drawn from the datasheet (not an Omron-supplied model); pins on the pad centres | Omron STEP or a check against the purchased relay |
| U2 | PLACEHOLDER WRL for the unbranded 30 × 3.7 mm BMS strip | Measured module dimensions / supplier drawing |
| BT2 | Holder STEP lead pitch 20.2 mm vs PCB pads 20.0 mm (0.10 mm per side); third-party model; holder MPN unknown | Manufacturer drawing of the purchased holder (pitch, lead section, height) |
| BT1, J1 (LilyGO), J10, J11, F1, F2, H5–H8 | Third-party / snapshot STEP files, alignment previously checked against pads but not against manufacturer drawings | Manufacturer STEP or drawing for each, if exact mechanical fit matters |

BT2 note: 0.10 mm per-side offset leaves the leads inside the Ø1.5 mm drills (tab half-diagonal 0.54 mm + 0.10 mm < 0.75 mm), so even if the model is accurate it is not a fit blocker — but the real holder is unverified.

## Full table

| Ref | Footprint | Position (mm, deg) | 3D file | Exists | Rotate (deg) | Offset (mm) | Notes |
|---|---|---|---|---|---|---|---|
| BT1 | Battery:BatteryHolder_Keystone_1042_1x18650 | 73, 108, 0 | ${KIPRJMOD}/3D/18650-retainers-1.snapshot.4/keystone_1042-Mod.stp | yes | 270 0 90 | -2.652 8.352 10.15 | Keystone 1042 retainer + TR18650 cell, third-party STEP (18650-retainers-1.snapshot.4). |
| BT1 | Battery:BatteryHolder_Keystone_1042_1x18650 | 73, 108, 0 | ${KIPRJMOD}/3D/18650-retainers-1.snapshot.4/TR18650.stp | yes | 0 90 0 | 34.29 0.027 9.05 | Keystone 1042 retainer + TR18650 cell, third-party STEP (18650-retainers-1.snapshot.4). |
| BT2 | Fleet_Device:BatteryHolder_CR2032_Generic_P20.0mm | 91.3, 84.5, 180 | ${KIPRJMOD}/3D/kls5-cr2032-01-battery-holder-1.snapshot.5/KLS5-CR2032-01 battery holder.stp | yes | 0 0 180 | -2.1 0 0 | Holder STEP: leads measured in the file at x=+8.0 (round pin, dia 1.0) and x=-12.2 (0.4x1.0 tab) -> 20.2 mm lead pitch vs 20.0 mm pads; body centred (offset -2.1). Third-party model; KLS distributor data states 20 mm pitch, H 8.70 mm. Actual holder MPN PENDING. 2nd entry = CR2032 cell. |
| BT2 | Fleet_Device:BatteryHolder_CR2032_Generic_P20.0mm | 91.3, 84.5, 180 | ${KIPRJMOD}/3D/cr-2032-coin-cell-battery-1.snapshot.1/CR-2032 v1.step | yes | 90 0 0 | -2.1 0 4.95 | Holder STEP: leads measured in the file at x=+8.0 (round pin, dia 1.0) and x=-12.2 (0.4x1.0 tab) -> 20.2 mm lead pitch vs 20.0 mm pads; body centred (offset -2.1). Third-party model; KLS distributor data states 20 mm pitch, H 8.70 mm. Actual holder MPN PENDING. 2nd entry = CR2032 cell. |
| BZ1 | Buzzer_Beeper:Buzzer_12x9.5RM7.6 | 146, 40.5, 0 | ${KICAD10_3DMODEL_DIR}/Buzzer_Beeper.3dshapes/Buzzer_12x9.5RM7.6.step | yes | 0 0 0 | 0 0 0 |  |
| C1 | Capacitor_SMD:CP_Elec_10x10.5 | 42.8, 83.8, 0 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/CP_Elec_10x10.5.step | yes | 0 0 0 | 0 0 0 |  |
| C14 | Capacitor_SMD:C_1206_3216Metric | 121, 65.5, 180 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| C15 | Capacitor_SMD:C_1206_3216Metric | 121, 72.5, 180 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| C16 | Capacitor_SMD:C_1206_3216Metric | 82, 64.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| C2 | Capacitor_SMD:C_1206_3216Metric | 24, 38.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| C3 | Capacitor_SMD:CP_Elec_8x10.5 | 39, 61, 0 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/CP_Elec_8x10.5.step | yes | 0 0 0 | 0 0 0 |  |
| C4 | Capacitor_SMD:C_1206_3216Metric | 76, 64.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| C5 | Capacitor_SMD:C_1206_3216Metric | 62, 68.5, 0 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| C6 | Capacitor_SMD:CP_Elec_8x10.5 | 60, 81, 0 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/CP_Elec_8x10.5.step | yes | 0 0 0 | 0 0 0 |  |
| C7 | Capacitor_SMD:C_1206_3216Metric | 68.5, 81, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| C_BTN1 | Capacitor_SMD:C_1206_3216Metric | 145, 31.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| C_BTN2 | Capacitor_SMD:C_1206_3216Metric | 147.5, 31.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| C_BTN3 | Capacitor_SMD:C_1206_3216Metric | 150, 31.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| C_BTN4 | Capacitor_SMD:C_1206_3216Metric | 152.5, 31.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| D1 | Diode_SMD:D_SOD-123 | 112, 74, 0 | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SOD-123.step | yes | 0 0 0 | 0 0 0 |  |
| D2 | Diode_SMD:D_SMA | 152.6, 72, 0 | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 0 0 0 | 0 0 0 |  |
| D5 | Diode_SMD:D_SMA | 142.5, 72, 0 | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 0 0 0 | 0 0 0 |  |
| D8 | Diode_SMD:D_SMA | 56, 74.75, 180 | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 0 0 0 | 0 0 0 |  |
| D9 | Diode_SMD:D_SMA | 121, 97.5, 90 | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 0 0 0 | 0 0 0 |  |
| F1 | Fuse:Fuse_Littelfuse_395Series | 157.9, 68, 90 | ${KIPRJMOD}/3D/litlefuse-radial-lead-fuses-te5-1.snapshot.4/Fuse 508 v1.step | yes | 0 0 0 | 2.54 0 0 | Littelfuse TE5 radial (395 series, 5.08 mm) third-party STEP. |
| F2 | Fuse:Fuse_Littelfuse_395Series | 167.5, 95, 90 | ${KIPRJMOD}/3D/litlefuse-radial-lead-fuses-te5-1.snapshot.4/Fuse 508 v1.step | yes | 0 0 0 | 2.54 0 0 | Littelfuse TE5 radial (395 series, 5.08 mm) third-party STEP. |
| H1 | MountingHole:MountingHole_3.2mm_M3 | 24, 24, 0 | — | — | — | — | mounting hole, no model |
| H2 | MountingHole:MountingHole_3.2mm_M3 | 166, 24, 0 | — | — | — | — | mounting hole, no model |
| H3 | MountingHole:MountingHole_3.2mm_M3 | 24, 116, 0 | — | — | — | — | mounting hole, no model |
| H4 | MountingHole:MountingHole_3.2mm_M3 | 166, 116, 0 | — | — | — | — | mounting hole, no model |
| H5 | MountingHole:MountingHole_2.7mm_M2.5 | 33.43, 24.71, 0 | ${KIPRJMOD}/3D/Standoff_M2.5/Standoff_M2.5_Hex5mm_L10.89mm_FF.step | yes | 0 0 30 | 0 0 0 | M2.5 hex standoff (LilyGO support), project STEP. |
| H6 | MountingHole:MountingHole_2.7mm_M2.5 | 33.43, 52.42, 0 | ${KIPRJMOD}/3D/Standoff_M2.5/Standoff_M2.5_Hex5mm_L10.89mm_FF.step | yes | 0 0 30 | 0 0 0 | M2.5 hex standoff, project STEP. |
| H7 | MountingHole:MountingHole_2.7mm_M2.5 | 138.99, 24.68, 0 | ${KIPRJMOD}/3D/Standoff_M2.5/Standoff_M2.5_Hex5mm_L10.89mm_FF.step | yes | 0 0 30 | 0 0 0 | M2.5 hex standoff, project STEP. |
| H8 | MountingHole:MountingHole_2.7mm_M2.5 | 138.99, 52.44, 0 | ${KIPRJMOD}/3D/Standoff_M2.5/Standoff_M2.5_Hex5mm_L10.89mm_FF.step | yes | 0 0 30 | 0 0 0 | M2.5 hex standoff, project STEP. |
| J1 | Connector_PinSocket_2.54mm:PinSocket_1x16_P2.54mm_Vertical | 134.42, 23.46, -90 | ${KICAD10_3DMODEL_DIR}/Connector_PinSocket_2.54mm.3dshapes/PinSocket_1x16_P2.54mm_Vertical.step | yes | 0 0 0 | 0 0 0 | 2nd entry = LilyGO T-A7670X-S3-Standard (18650 holder removed), third-party STEP, seated on the sockets. |
| J1 | Connector_PinSocket_2.54mm:PinSocket_1x16_P2.54mm_Vertical | 134.42, 23.46, -90 | ${KIPRJMOD}/3D/T-A7670X-S3-Standard/T-A7670X-S3-Standard_no_18650_holder.step | yes | 0 0 0 | -240.815 -191.01 10.89 | 2nd entry = LilyGO T-A7670X-S3-Standard (18650 holder removed), third-party STEP, seated on the sockets. |
| J10 | Connector_JST:JST_VH_B4P-VH_1x04_P3.96mm_Vertical | 165.5, 70, -90 | ${KIPRJMOD}/3D/jst-vh-serie-crimp-connectors-1.snapshot.1/stp/B4P-VH.stp | yes | 0 0 0 | 5.94 0 0 | JST B4P-VH vertical (third-party snapshot STEP). |
| J11 | Connector_JST:JST_VH_B2P-VH_1x02_P3.96mm_Vertical | 165.5, 100, -90 | ${KIPRJMOD}/3D/jst-vh-serie-crimp-connectors-1.snapshot.1/stp/B2P-VH.stp | yes | 0 0 0 | 1.98 0 0 | JST B2P-VH vertical (third-party snapshot STEP). |
| J2 | Connector_PinSocket_2.54mm:PinSocket_1x16_P2.54mm_Vertical | 134.42, 53.94, -90 | ${KICAD10_3DMODEL_DIR}/Connector_PinSocket_2.54mm.3dshapes/PinSocket_1x16_P2.54mm_Vertical.step | yes | 0 0 0 | 0 0 0 |  |
| J3 | Connector_JST:JST_XH_B9B-XH-A_1x09_P2.50mm_Vertical | 165, 55, 90 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B9B-XH-A_1x09_P2.50mm_Vertical.step | yes | 0 0 0 | 0 0 0 |  |
| J4 | Connector_JST:JST_XH_B5B-XH-A_1x05_P2.50mm_Vertical | 145, 25, 0 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B5B-XH-A_1x05_P2.50mm_Vertical.step | yes | 0 0 0 | 0 0 0 |  |
| J6 | Connector_JST:JST_XH_B6B-XH-A_1x06_P2.50mm_Vertical | 146.5, 52.5, 0 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B6B-XH-A_1x06_P2.50mm_Vertical.step | yes | 0 0 0 | 0 0 0 |  |
| J7 | Connector_JST:JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical | 24, 80, -90 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical.step | yes | 0 0 0 | 0 0 0 |  |
| J8 | Connector_JST:JST_XH_B4B-XH-A_1x04_P2.50mm_Vertical | 25.5, 60, -90 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B4B-XH-A_1x04_P2.50mm_Vertical.step | yes | 0 0 0 | 0 0 0 |  |
| J9 | Connector_JST:JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical | 24, 90, -90 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical.step | yes | 0 0 0 | 0 0 0 |  |
| K1 | Fleet_Device:Relay_SPDT_Omron_G2R-1 | 127, 101, 180 | ${KIPRJMOD}/Fleet_Device.3dshapes/Relay_Omron_G2R-1.step | yes | 0 0 0 | 0 0 0 | Detailed G2R-1 model (2026-12-23, see section below); replaced the placeholder WRL. |
| L3 | Inductor_SMD:L_Wuerth_HCI-1040 | 52.25, 65.95, 270 | ${KICAD10_3DMODEL_DIR}/Inductor_SMD.3dshapes/L_Wuerth_HCI-1040.step | yes | 0 0 0 | 0 0 0 | 100 µH 1040-package inductor, maker/MPN pending confirmation. Stock package model (10.2 x 10.2 x 4.0 mm), inside the courtyard. Updated 2026-12-24 (was the rev. 3 Sumida WRL row). |
| Q1 | Package_TO_SOT_SMD:SOT-23 | 112, 66, 90 | ${KICAD10_3DMODEL_DIR}/Package_TO_SOT_SMD.3dshapes/SOT-23.step | yes | 0 0 0 | 0 0 0 |  |
| Q2 | Package_TO_SOT_SMD:SOT-23 | 121, 104.5, 0 | ${KICAD10_3DMODEL_DIR}/Package_TO_SOT_SMD.3dshapes/SOT-23.step | yes | 0 0 0 | 0 0 0 |  |
| R1 | Resistor_SMD:R_1206_3216Metric | 112, 61.5, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R13 | Resistor_SMD:R_1206_3216Metric | 121, 62, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R15 | Resistor_SMD:R_1206_3216Metric | 121, 69, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R16 | Resistor_SMD:R_1206_3216Metric | 121, 109, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R17 | Resistor_SMD:R_1206_3216Metric | 121, 112, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R18 | Resistor_SMD:R_1206_3216Metric | 98.5, 63, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R19 | Resistor_SMD:R_1206_3216Metric | 101.5, 63, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R2 | Resistor_SMD:R_1206_3216Metric | 112, 70, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R20 | Resistor_SMD:R_1206_3216Metric | 74.5, 74, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R21 | Resistor_SMD:R_1206_3216Metric | 67, 59.5, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R22 | Resistor_SMD:R_1206_3216Metric | 70, 59.5, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R23 | Resistor_SMD:R_1206_3216Metric | 73, 59.5, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R24 | Fleet_Device:R_2512_6332Metric_UniRoyal | 152.35, 64.35, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 0 0 0 | 0 0 0 | Generic KiCad 2512 body on custom UNI-ROYAL footprint. |
| R25 | Fleet_Device:R_2512_6332Metric_UniRoyal | 148.15, 64.35, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 0 0 0 | 0 0 0 | Generic KiCad 2512 body on custom UNI-ROYAL footprint. |
| R26 | Fleet_Device:R_2512_6332Metric_UniRoyal | 141.6, 80.65, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 0 0 0 | 0 0 0 | Generic KiCad 2512 body on custom UNI-ROYAL footprint. |
| R27 | Fleet_Device:R_2512_6332Metric_UniRoyal | 137.4, 80.65, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 0 0 0 | 0 0 0 | Generic KiCad 2512 body on custom UNI-ROYAL footprint. |
| R28 | Fleet_Device:R_2512_6332Metric_UniRoyal | 143.95, 64.35, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 0 0 0 | 0 0 0 | Generic KiCad 2512 body on custom UNI-ROYAL footprint. |
| R29 | Fleet_Device:R_2512_6332Metric_UniRoyal | 139.75, 64.35, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 0 0 0 | 0 0 0 | Generic KiCad 2512 body on custom UNI-ROYAL footprint. |
| R3 | Resistor_SMD:R_1206_3216Metric | 34, 70, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R30 | Fleet_Device:R_2512_6332Metric_UniRoyal | 133.2, 80.65, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 0 0 0 | 0 0 0 | Generic KiCad 2512 body on custom UNI-ROYAL footprint. |
| R31 | Fleet_Device:R_2512_6332Metric_UniRoyal | 129, 80.65, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 0 0 0 | 0 0 0 | Generic KiCad 2512 body on custom UNI-ROYAL footprint. |
| R4 | Resistor_SMD:R_1206_3216Metric | 64, 59.5, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R5 | Resistor_SMD:R_1206_3216Metric | 73.5, 64.5, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R6 | Resistor_SMD:R_1206_3216Metric | 74.5, 69, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| R7 | Resistor_SMD:R_1206_3216Metric | 74.5, 71.5, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 0 0 0 | 0 0 0 |  |
| U2 | Fleet_Device:BMS_1S_Strip_30x3.7mm | 62, 92, 0 | ${KIPRJMOD}/Fleet_Device.3dshapes/BMS_1S_Strip_30x3.7mm.wrl | yes | 0 0 0 | 0 0 0 | PLACEHOLDER WRL for the 30x3.7 mm BMS strip (unbranded module). Not exported to STEP. |
| U3 | Package_SO:SOIC-8_3.9x4.9mm_P1.27mm | 68, 66, 0 | ${KICAD10_3DMODEL_DIR}/Package_SO.3dshapes/SOIC-8_3.9x4.9mm_P1.27mm.step | yes | 0 0 0 | 0 0 0 |  |
| U6 | Package_DIP:SMDIP-4_W9.53mm | 131.5, 63.5, 180 | ${KICAD10_3DMODEL_DIR}/Package_DIP.3dshapes/SMDIP-4_W9.53mm.step | yes | 0 0 0 | 0 0 0 |  |
| U7 | Package_DIP:SMDIP-4_W9.53mm | 131.5, 70.5, 180 | ${KICAD10_3DMODEL_DIR}/Package_DIP.3dshapes/SMDIP-4_W9.53mm.step | yes | 0 0 0 | 0 0 0 |  |
| U8 | Package_SO:SOIC-16W_7.5x10.3mm_P1.27mm | 90, 66, 0 | ${KICAD10_3DMODEL_DIR}/Package_SO.3dshapes/SOIC-16W_7.5x10.3mm_P1.27mm.step | yes | 0 0 0 | 0 0 0 |  |


## K1 Omron G2R-1 detailed model (2026-12-23)
- New `Fleet_Device.3dshapes/Relay_Omron_G2R-1.step` (+ FreeCAD source `Relay_Omron_G2R-1.FCStd`) replaces the grey/blue placeholder `Relay_SPDT_Omron_G2R-1.wrl` (file kept, unused).
- Dimensions from the Omron G2R datasheet: 29 x 13 x 25.5 mm max outline (modelled 29.0 x 13.0 x 25.4 incl. 0.4 mm standoffs), Ø1.3 mm holes, pins 1/5 coil, 4 COM, 2 NC, 3 NO at the footprint pad positions.
- Appearance: black opaque case (the standard G2R-1 version), dark-grey base, tinned pins, white printing. Printing is representative, not a copy of a specific production lot; transparent-cover variants exist.
- Model built in the footprint frame (model Y = -footprint Y), offset/rotation 0. Library footprint `Fleet_Device.pretty/Relay_SPDT_Omron_G2R-1.kicad_mod` updated to the same model.
