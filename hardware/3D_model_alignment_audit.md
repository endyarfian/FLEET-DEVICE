# 3D model alignment audit - Fleet_Device_Carrier_SMD_2Layer

Board footprints: 72; model entries: 67; missing model files: 0; footprints without a model (excluding mounting holes): 0

Verification: each new model was exported by kicad-cli (STL) and its leads compared with the pad centres; cell rotations confirmed against KiCad's export (fit 0.02 mm). DRC after edit: 0 violations, 0 unconnected.

| Reference | Footprint | Selected 3D file | Exists? | Scale | Rotate (deg) | Offset (mm) | Notes / pitch delta |
|---|---|---|---|---|---|---|---|
| BT1 | Battery:BatteryHolder_Keystone_1042_1x18650 | ${KICAD10_3DMODEL_DIR}/Battery.3dshapes/BatteryHolder_Keystone_1042_1x18650.step | yes | 1 1 1 | 0 0 0 | 0 0 0 | Keystone 1042 (unchanged) + 18650 cell, + button toward pad 1 (+), axis Z=9.05 |
| BT1 | Battery:BatteryHolder_Keystone_1042_1x18650 | ${KIPRJMOD}/3D/18650-battery-li-ion-1.snapshot.2/18650 Li-Ion.step | yes | 1 1 1 | 0 0 90 | -36.425 0 9.05 | Keystone 1042 (unchanged) + 18650 cell, + button toward pad 1 (+), axis Z=9.05 |
| BT2 | Fleet_Device:BatteryHolder_CR2032_Generic_P20.0mm | ${KIPRJMOD}/3D/kls5-cr2032-01-battery-holder-1.snapshot.5/KLS5-CR2032-01 battery holder.stp | yes | 1 1 1 | 0 0 180 | -2.1 0 0 | KLS5 pin pitch 20.2 vs pads 20.0 (delta 0.20 mm, 0.10/side); body centred on pads; CR2032 + face up, Z 1.75-4.95 |
| BT2 | Fleet_Device:BatteryHolder_CR2032_Generic_P20.0mm | ${KIPRJMOD}/3D/cr-2032-coin-cell-battery-1.snapshot.1/CR-2032 v1.step | yes | 1 1 1 | 90 0 0 | -2.1 0 4.95 | KLS5 pin pitch 20.2 vs pads 20.0 (delta 0.20 mm, 0.10/side); body centred on pads; CR2032 + face up, Z 1.75-4.95 |
| BZ1 | Buzzer_Beeper:Buzzer_12x9.5RM7.6 | ${KICAD10_3DMODEL_DIR}/Buzzer_Beeper.3dshapes/Buzzer_12x9.5RM7.6.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C1 | Capacitor_SMD:CP_Elec_10x10.5 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/CP_Elec_10x10.5.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C2 | Capacitor_SMD:C_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C3 | Capacitor_SMD:CP_Elec_6.3x7.7 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/CP_Elec_6.3x7.7.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C4 | Capacitor_SMD:C_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C5 | Capacitor_SMD:C_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C6 | Capacitor_SMD:CP_Elec_8x10.5 | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/CP_Elec_8x10.5.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C7 | Capacitor_SMD:C_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C14 | Capacitor_SMD:C_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C15 | Capacitor_SMD:C_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C16 | Capacitor_SMD:C_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C_BTN1 | Capacitor_SMD:C_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C_BTN2 | Capacitor_SMD:C_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C_BTN3 | Capacitor_SMD:C_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| C_BTN4 | Capacitor_SMD:C_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Capacitor_SMD.3dshapes/C_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| D1 | Diode_SMD:D_SOD-123 | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SOD-123.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| D2 | Diode_SMD:D_SMA | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| D5 | Diode_SMD:D_SMA | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| D8 | Diode_SMD:D_SMA | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| D9 | Diode_SMD:D_SMA | ${KICAD10_3DMODEL_DIR}/Diode_SMD.3dshapes/D_SMA.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| F1 | Fuse:Fuse_Littelfuse_395Series | ${KIPRJMOD}/3D/litlefuse-radial-lead-fuses-te5-1.snapshot.4/Fuse 508 v1.step | yes | 1 1 1 | 0 0 0 | 2.54 0 0 | TE5 lead pitch 5.08 = pad pitch; leads on pads (<=0.01 mm); body standoff 0.5 mm |
| F2 | Fuse:Fuse_Littelfuse_395Series | ${KIPRJMOD}/3D/litlefuse-radial-lead-fuses-te5-1.snapshot.4/Fuse 508 v1.step | yes | 1 1 1 | 0 0 0 | 2.54 0 0 | TE5 lead pitch 5.08 = pad pitch; leads on pads (<=0.01 mm); body standoff 0.5 mm |
| H1 | MountingHole:MountingHole_3.2mm_M3 | (none - mounting hole) | - | - | - | - |  |
| H2 | MountingHole:MountingHole_3.2mm_M3 | (none - mounting hole) | - | - | - | - |  |
| H3 | MountingHole:MountingHole_3.2mm_M3 | (none - mounting hole) | - | - | - | - |  |
| H4 | MountingHole:MountingHole_3.2mm_M3 | (none - mounting hole) | - | - | - | - |  |
| H5 | MountingHole:MountingHole_2.7mm_M2.5 | (none - mounting hole) | - | - | - | - |  |
| H6 | MountingHole:MountingHole_2.7mm_M2.5 | (none - mounting hole) | - | - | - | - |  |
| H7 | MountingHole:MountingHole_2.7mm_M2.5 | (none - mounting hole) | - | - | - | - |  |
| H8 | MountingHole:MountingHole_2.7mm_M2.5 | (none - mounting hole) | - | - | - | - |  |
| J1 | Connector_PinSocket_2.54mm:PinSocket_1x16_P2.54mm_Vertical | ${KICAD10_3DMODEL_DIR}/Connector_PinSocket_2.54mm.3dshapes/PinSocket_1x16_P2.54mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 | PinSocket 8.5 mm (unchanged) + LilyGO module, PCB underside Z=10.89; 32 pins on J1/J2 (<=0.016 mm); module holes +2.53 mm X vs H5-H8; rear 18650 holder removed from model (product 2026-08-07-21-32-21-452); module underside >= 6.42 mm above carrier, no collision |
| J1 | Connector_PinSocket_2.54mm:PinSocket_1x16_P2.54mm_Vertical | ${KIPRJMOD}/3D/T-A7670X-S3-Standard/T-A7670X-S3-Standard_no_18650_holder.step | yes | 1 1 1 | 0 0 0 | -240.815 -191.01 10.89 | PinSocket 8.5 mm (unchanged) + LilyGO module, PCB underside Z=10.89; 32 pins on J1/J2 (<=0.016 mm); module holes +2.53 mm X vs H5-H8; rear 18650 holder removed from model (product 2026-08-07-21-32-21-452); module underside >= 6.42 mm above carrier, no collision |
| J2 | Connector_PinSocket_2.54mm:PinSocket_1x16_P2.54mm_Vertical | ${KICAD10_3DMODEL_DIR}/Connector_PinSocket_2.54mm.3dshapes/PinSocket_1x16_P2.54mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| J3 | Connector_JST:JST_XH_B9B-XH-A_1x09_P2.50mm_Vertical | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B9B-XH-A_1x09_P2.50mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| J4 | Connector_JST:JST_XH_B5B-XH-A_1x05_P2.50mm_Vertical | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B5B-XH-A_1x05_P2.50mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| J6 | Connector_JST:JST_XH_B6B-XH-A_1x06_P2.50mm_Vertical | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B6B-XH-A_1x06_P2.50mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| J7 | Connector_JST:JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| J8 | Connector_JST:JST_VH_B4P-VH_1x04_P3.96mm_Vertical | ${KIPRJMOD}/3D/jst-vh-serie-crimp-connectors-1.snapshot.1/stp/B4P-VH.stp | yes | 1 1 1 | 0 0 0 | 5.94 0 0 | B4P-VH vertical; 4 leads on pads (0.00 mm); base Z=0; replaces missing KiCad VH model |
| J9 | Connector_JST:JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical | ${KICAD10_3DMODEL_DIR}/Connector_JST.3dshapes/JST_XH_B2B-XH-A_1x02_P2.50mm_Vertical.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| J10 | Connector_JST:JST_VH_B4P-VH_1x04_P3.96mm_Vertical | ${KIPRJMOD}/3D/jst-vh-serie-crimp-connectors-1.snapshot.1/stp/B4P-VH.stp | yes | 1 1 1 | 0 0 0 | 5.94 0 0 | B4P-VH vertical; 4 leads on pads (0.00 mm); base Z=0; replaces missing KiCad VH model |
| J11 | Connector_JST:JST_VH_B2P-VH_1x02_P3.96mm_Vertical | ${KIPRJMOD}/3D/jst-vh-serie-crimp-connectors-1.snapshot.1/stp/B2P-VH.stp | yes | 1 1 1 | 0 0 0 | 1.98 0 0 | B2P-VH vertical; 2 leads on pads (0.00 mm); base Z=0; replaces missing KiCad VH model |
| K1 | Fleet_Device:Relay_SPDT_Omron_G2R-1 | ${KIPRJMOD}/Fleet_Device.3dshapes/Relay_SPDT_Omron_G2R-1.wrl | yes | 1 1 1 | 0 0 0 | 0 0 0 | project WRL placeholder - renders, NOT exported to STEP |
| L3 | Fleet_Device:L_Sumida_CDRH127 | ${KIPRJMOD}/Fleet_Device.3dshapes/L_Sumida_CDRH127.wrl | yes | 1 1 1 | 0 0 0 | 0 0 0 | project WRL placeholder - renders, NOT exported to STEP |
| Q1 | Package_TO_SOT_SMD:SOT-23 | ${KICAD10_3DMODEL_DIR}/Package_TO_SOT_SMD.3dshapes/SOT-23.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| Q2 | Package_TO_SOT_SMD:SOT-23 | ${KICAD10_3DMODEL_DIR}/Package_TO_SOT_SMD.3dshapes/SOT-23.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R1 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R2 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R3 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R4 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R5 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R6 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R7 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R13 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R15 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R16 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R17 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R18 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R19 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R20 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R21 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R22 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R23 | Resistor_SMD:R_1206_3216Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_1206_3216Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R24 | Resistor_SMD:R_2010_5025Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2010_5025Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R25 | Resistor_SMD:R_2010_5025Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2010_5025Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R26 | Resistor_SMD:R_2010_5025Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2010_5025Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| R27 | Resistor_SMD:R_2010_5025Metric | ${KICAD10_3DMODEL_DIR}/Resistor_SMD.3dshapes/R_2010_5025Metric.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| U2 | Fleet_Device:BMS_1S_Strip_30x3.7mm | ${KIPRJMOD}/Fleet_Device.3dshapes/BMS_1S_Strip_30x3.7mm.wrl | yes | 1 1 1 | 0 0 0 | 0 0 0 | project WRL placeholder - renders, NOT exported to STEP |
| U3 | Package_SO:SOIC-8_3.9x4.9mm_P1.27mm | ${KICAD10_3DMODEL_DIR}/Package_SO.3dshapes/SOIC-8_3.9x4.9mm_P1.27mm.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| U6 | Package_DIP:SMDIP-4_W9.53mm | ${KICAD10_3DMODEL_DIR}/Package_DIP.3dshapes/SMDIP-4_W9.53mm.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| U7 | Package_DIP:SMDIP-4_W9.53mm | ${KICAD10_3DMODEL_DIR}/Package_DIP.3dshapes/SMDIP-4_W9.53mm.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
| U8 | Package_SO:SOIC-16W_7.5x10.3mm_P1.27mm | ${KICAD10_3DMODEL_DIR}/Package_SO.3dshapes/SOIC-16W_7.5x10.3mm_P1.27mm.step | yes | 1 1 1 | 0 0 0 | 0 0 0 |  |
