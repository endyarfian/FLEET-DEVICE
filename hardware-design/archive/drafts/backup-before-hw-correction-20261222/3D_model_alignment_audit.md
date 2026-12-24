# 3D model alignment audit - Fleet_Device_Carrier_SMD_2Layer (Rev 1.2D, regenerated)

Regenerated 2026-12-22 directly from the current `Fleet_Device_Carrier_SMD_2Layer.kicad_pcb` (KiCad 10.0.8). Supersedes the previous audit, which still listed C3 6.3x7.7, J8 VH, R24-R27 2010 and no R28-R31.

Board footprints: 76; model entries: 75; missing model files: 0; footprints without a model: 4 (H1, H2, H3, H4 = M3 mounting holes, intentionally unmodelled).

Placeholders (render in KiCad but are WRL and are not exported to STEP): L3, K1. `${KIPRJMOD}/3D/...` files exist in the local project but are NOT in the Git repository (231 MB, third-party models) - see the Rev 1.2D review.

| Reference | Footprint | Position (mm, deg) | 3D file | Exists? | Scale | Rotate (deg) | Offset (mm) | Notes |
|---|---|---|---|---|---|---|---|---|
| BT1 | Battery:BatteryHolder_Keystone_1042_1x18650 | 73, 108, 0 | ${KIPRJMOD}/3D/18650-retainers-1.snapshot.4/keystone_1042-Mod.stp | yes | 1 1 1 | 270 0 90 | -2.652 8.352 10.15 | Keystone 1042 retainer + TR18650 cell (18650-retainers-1.snapshot.4) |
| BT1 | Battery:BatteryHolder_Keystone_1042_1x18650 | 73, 108, 0 | ${KIPRJMOD}/3D/18650-retainers-1.snapshot.4/TR18650.stp | yes | 1 1 1 | 0 90 0 | 34.29 0.027 9.05 | Keystone 1042 retainer + TR18650 cell (18650-retainers-1.snapshot.4) |
| BT2 | Fleet_Device:BatteryHolder_CR2032_Generic_P20.0mm | 91.3, 84.5, 180 | ${KIPRJMOD}/3D/kls5-cr2032-01-battery-holder-1.snapshot.5/KLS5-CR2032-01 battery holder.stp | yes | 1 1 1 | 0 0 180 | -2.1 0 0 | Holder model KLS5-CR2032-01: STEP pin pitch 20.2 vs footprint pads 20.0 (delta 0.20 mm, 0.10/side); distributor data states 20 mm pitch, H 8.70 mm vs footprint descr H 7.6 -> actual holder P/N unconfirmed. 2nd entry = CR2032 cell, + face up |
| BT2 | Fleet_Device:BatteryHolder_CR2032_Generic_P20.0mm | 91.3, 84.5, 180 | ${KIPRJMOD}/3D/cr-2032-coin-cell-battery-1.snapshot.1/CR-2032 v1.step | yes | 1 1 1 | 90 0 0 | -2.1 0 4.95 | Holder model KLS5-CR2032-01: STEP pin pitch 20.2 vs footprint pads 20.0 (delta 0.20 mm, 0.10/side); distributor data states 20 mm pitch, H 8.70 mm vs footprint descr H 7.6 -> actual holder P/N unconfirmed. 2nd entry = CR2032 cell, + face up |
| BZ1 | Buzzer_Beeper:Buzzer_12x9.5RM7.6 | 146, 40.5, 0 | ${KICAD10_3DMODEL_DIR}/Buzzer_Beeper.3dshapes/Buzzer_12x9.5RM7.6.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C1 | Capacitor_SMD:CP_Elec_10x10.5 | 42.8, 83.8, 0 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/CP_Elec_10x10.5.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C14 | Capacitor_SMD:C_1206_3216Metric | 121, 65.5, 180 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C15 | Capacitor_SMD:C_1206_3216Metric | 121, 72.5, 180 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C16 | Capacitor_SMD:C_1206_3216Metric | 82, 64.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C2 | Capacitor_SMD:C_1206_3216Metric | 24, 38.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C3 | Capacitor_SMD:CP_Elec_8x10.5 | 39, 61, 0 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/CP_Elec_8x10.5.step | yes | 1 1 1 | 0 0 0 | 0 0 0 | 220 uF / 25 V 8x10.5 (changed in Rev 1.2C) |
| C4 | Capacitor_SMD:C_1206_3216Metric | 76, 64.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C5 | Capacitor_SMD:C_1206_3216Metric | 62, 68.5, 0 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C6 | Capacitor_SMD:CP_Elec_8x10.5 | 60, 81, 0 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/CP_Elec_8x10.5.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C7 | Capacitor_SMD:C_1206_3216Metric | 68.5, 81, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C_BTN1 | Capacitor_SMD:C_1206_3216Metric | 145, 31.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C_BTN2 | Capacitor_SMD:C_1206_3216Metric | 147.5, 31.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C_BTN3 | Capacitor_SMD:C_1206_3216Metric | 150, 31.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C_BTN4 | Capacitor_SMD:C_1206_3216Metric | 152.5, 31.5, 90 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| D1 | Diode_SMD:D_SOD-123 | 112, 74, 0 | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SOD-123.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| D2 | Diode_SMD:D_SMA | 152.6, 72, 0 | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| D5 | Diode_SMD:D_SMA | 142.5, 72, 0 | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| D8 | Diode_SMD:D_SMA | 56, 74.5, 180 | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| D9 | Diode_SMD:D_SMA | 121, 97.5, 90 | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| F1 | Fuse:Fuse_Littelfuse_395Series | 157.9, 68, 90 | ${KIPRJMOD}/3D/litlefuse-radial-lead-fuses-te5-1.snapshot.4/Fuse 508 v1.step | yes | 1 1 1 | 0 0 0 | 2.54 0 0 |  |
| F2 | Fuse:Fuse_Littelfuse_395Series | 167.5, 95, 90 | ${KIPRJMOD}/3D/litlefuse-radial-lead-fuses-te5-1.snapshot.4/Fuse 508 v1.step | yes | 1 1 1 | 0 0 0 | 2.54 0 0 |  |
| H1 | MountingHole:MountingHole_3.2mm_M3 | 24, 24, 0 | - | - | - | - | - | mounting hole, no model |
| H2 | MountingHole:MountingHole_3.2mm_M3 | 166, 24, 0 | - | - | - | - | - | mounting hole, no model |
| H3 | MountingHole:MountingHole_3.2mm_M3 | 24, 116, 0 | - | - | - | - | - | mounting hole, no model |
| H4 | MountingHole:MountingHole_3.2mm_M3 | 166, 116, 0 | - | - | - | - | - | mounting hole, no model |
| H5 | MountingHole:MountingHole_2.7mm_M2.5 | 33.43, 24.71, 0 | ${KIPRJMOD}/3D/Standoff_M2.5/Standoff_M2.5_Hex5mm_L10.89mm_FF.step | yes | 1 1 1 | 0 0 30 | 0 0 0 |  |
| H6 | MountingHole:MountingHole_2.7mm_M2.5 | 33.43, 52.42, 0 | ${KIPRJMOD}/3D/Standoff_M2.5/Standoff_M2.5_Hex5mm_L10.89mm_FF.step | yes | 1 1 1 | 0 0 30 | 0 0 0 |  |
| H7 | MountingHole:MountingHole_2.7mm_M2.5 | 138.99, 24.68, 0 | ${KIPRJMOD}/3D/Standoff_M2.5/Standoff_M2.5_Hex5mm_L10.89mm_FF.step | yes | 1 1 1 | 0 0 30 | 0 0 0 |  |
| H8 | MountingHole:MountingHole_2.7mm_M2.5 | 138.99, 52.44, 0 | ${KIPRJMOD}/3D/Standoff_M2.5/Standoff_M2.5_Hex5mm_L10.89mm_FF.step | yes | 1 1 1 | 0 0 30 | 0 0 0 |  |
| J1 | Connector_PinSocket_2.54mm:PinSocket_1x16_P2.54mm_Vertical | 134.42, 23.46, -90 | ${KICAD10_3DMODEL_DIR}/Connector_PinSocket_2.54mm.3dshapes/PinSocket_1x16_P2.54mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 | 2nd entry = LilyGO T-A7670X-S3-Standard (18650 holder removed) seated on sockets |
| J1 | Connector_PinSocket_2.54mm:PinSocket_1x16_P2.54mm_Vertical | 134.42, 23.46, -90 | ${KIPRJMOD}/3D/T-A7670X-S3-Standard/T-A7670X-S3-Standard_no_18650_holder.step | yes | 1 1 1 | 0 0 0 | -240.815 -191.01 10.89 | 2nd entry = LilyGO T-A7670X-S3-Standard (18650 holder removed) seated on sockets |
| J10 | Connector_JST:JST_VH_B4P-VH_1x04_P3.96mm_Vertical | 165.5, 70, -90 | ${KIPRJMOD}/3D/jst-vh-serie-crimp-connectors-1.snapshot.1/stp/B4P-VH.stp | yes | 1 1 1 | 0 0 0 | 5.94 0 0 | JST B4P-VH vertical |
| J11 | Connector_JST:JST_VH_B2P-VH_1x02_P3.96mm_Vertical | 165.5, 100, -90 | ${KIPRJMOD}/3D/jst-vh-serie-crimp-connectors-1.snapshot.1/stp/B2P-VH.stp | yes | 1 1 1 | 0 0 0 | 1.98 0 0 | JST B2P-VH vertical |
| J2 | Connector_PinSocket_2.54mm:PinSocket_1x16_P2.54mm_Vertical | 134.42, 53.94, -90 | ${KICAD10_3DMODEL_DIR}/Connector_PinSocket_2.54mm.3dshapes/PinSocket_1x16_P2.54mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| J3 | Connector_JST:JST_XH_B9B-XH-A_1x09_P2.50mm_Vertical | 165, 55, 90 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B9B-XH-A_1x09_P2.50mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| J4 | Connector_JST:JST_XH_B5B-XH-A_1x05_P2.50mm_Vertical | 145, 25, 0 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B5B-XH-A_1x05_P2.50mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| J6 | Connector_JST:JST_XH_B6B-XH-A_1x06_P2.50mm_Vertical | 146.5, 52.5, 0 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B6B-XH-A_1x06_P2.50mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| J7 | Connector_JST:JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical | 24, 80, -90 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| J8 | Connector_JST:JST_XH_B4B-XH-A_1x04_P2.50mm_Vertical | 25.5, 60, -90 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B4B-XH-A_1x04_P2.50mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 | JST XH B4B-XH-A (changed from VH in Rev 1.2C) |
| J9 | Connector_JST:JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical | 24, 90, -90 | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| K1 | Fleet_Device:Relay_SPDT_Omron_G2R-1 | 127, 101, 180 | ${KIPRJMOD}/Fleet_Device.3dshapes/Relay_SPDT_Omron_G2R-1.wrl | yes | 1 1 1 | 0 0 0 | 0 0 0 | Project WRL placeholder for Omron G2R-1 (not a STEP; not in STEP export) |
| L3 | Fleet_Device:L_Sumida_CDRH127 | 52, 66, 0 | ${KIPRJMOD}/Fleet_Device.3dshapes/L_Sumida_CDRH127.wrl | yes | 1 1 1 | 0 0 0 | 0 0 0 | PLACEHOLDER: CDRH127 12.3x12.3 WRL placeholder (not a STEP; not in STEP export). Actual part is ~10x10 mm metal-composite, P/N unknown -> footprint + model PENDING datasheet |
| Q1 | Package_TO_SOT_SMD:SOT-23 | 112, 66, 90 | ${KICAD10_3DMODEL_DIR}/Package_TO_SOT_SMD.3dshapes/SOT-23.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| Q2 | Package_TO_SOT_SMD:SOT-23 | 121, 104.5, 0 | ${KICAD10_3DMODEL_DIR}/Package_TO_SOT_SMD.3dshapes/SOT-23.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R1 | Resistor_SMD:R_1206_3216Metric | 112, 61.5, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R13 | Resistor_SMD:R_1206_3216Metric | 121, 62, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R15 | Resistor_SMD:R_1206_3216Metric | 121, 69, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R16 | Resistor_SMD:R_1206_3216Metric | 121, 109, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R17 | Resistor_SMD:R_1206_3216Metric | 121, 112, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R18 | Resistor_SMD:R_1206_3216Metric | 98.5, 63, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R19 | Resistor_SMD:R_1206_3216Metric | 101.5, 63, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R2 | Resistor_SMD:R_1206_3216Metric | 112, 70, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R20 | Resistor_SMD:R_1206_3216Metric | 74.5, 74, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R21 | Resistor_SMD:R_1206_3216Metric | 67, 59.5, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R22 | Resistor_SMD:R_1206_3216Metric | 70, 59.5, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R23 | Resistor_SMD:R_1206_3216Metric | 73, 59.5, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R24 | Fleet_Device:R_2512_6332Metric_UniRoyal | 152.35, 64.35, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R25 | Fleet_Device:R_2512_6332Metric_UniRoyal | 148.15, 64.35, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R26 | Fleet_Device:R_2512_6332Metric_UniRoyal | 141.6, 80.65, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R27 | Fleet_Device:R_2512_6332Metric_UniRoyal | 137.4, 80.65, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R28 | Fleet_Device:R_2512_6332Metric_UniRoyal | 143.95, 64.35, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R29 | Fleet_Device:R_2512_6332Metric_UniRoyal | 139.75, 64.35, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R3 | Resistor_SMD:R_1206_3216Metric | 34, 70, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R30 | Fleet_Device:R_2512_6332Metric_UniRoyal | 133.2, 80.65, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R31 | Fleet_Device:R_2512_6332Metric_UniRoyal | 129, 80.65, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2512_6332Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R4 | Resistor_SMD:R_1206_3216Metric | 64, 59.5, -90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R5 | Resistor_SMD:R_1206_3216Metric | 73.5, 64.5, 90 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R6 | Resistor_SMD:R_1206_3216Metric | 74.5, 69, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R7 | Resistor_SMD:R_1206_3216Metric | 74.5, 71.5, 0 | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| U2 | Fleet_Device:BMS_1S_Strip_30x3.7mm | 62, 92, 0 | ${KIPRJMOD}/Fleet_Device.3dshapes/BMS_1S_Strip_30x3.7mm.wrl | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| U3 | Package_SO:SOIC-8_3.9x4.9mm_P1.27mm | 68, 66, 0 | ${KICAD10_3DMODEL_DIR}/Package_SO.3dshapes/SOIC-8_3.9x4.9mm_P1.27mm.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| U6 | Package_DIP:SMDIP-4_W9.53mm | 131.5, 63.5, 180 | ${KICAD10_3DMODEL_DIR}/Package_DIP.3dshapes/SMDIP-4_W9.53mm.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| U7 | Package_DIP:SMDIP-4_W9.53mm | 131.5, 70.5, 180 | ${KICAD10_3DMODEL_DIR}/Package_DIP.3dshapes/SMDIP-4_W9.53mm.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| U8 | Package_SO:SOIC-16W_7.5x10.3mm_P1.27mm | 90, 66, 0 | ${KICAD10_3DMODEL_DIR}/Package_SO.3dshapes/SOIC-16W_7.5x10.3mm_P1.27mm.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
