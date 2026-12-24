# FLEET DEVICE — Prototype Validation Checklist

**Applies to:** Main Board Rev 1.2D / sensing Rev B.1 + Keypad Sub-PCB Rev 1.4  
**Status at document baseline:** Not yet fabricated or physically validated.

Use one copy of this checklist for the actual prototype build. For each test, record date, board serial/revision, equipment, setup, measured result, pass/fail and evidence location. Do not mark a test complete from a schematic review or simulation alone.

## A. Before fabrication

- [ ] Confirm Main Board schematic, PCB and project files are the intended Rev 1.2D candidate.
- [ ] Confirm Keypad schematic, PCB and project files are the intended Rev 1.4 candidate.
- [ ] Re-run Main Board ERC and DRC, including schematic parity and unconnected-pad checks.
- [ ] Re-run Keypad ERC and DRC, including schematic parity and unconnected-pad checks.
- [ ] Review every warning/exclusion; retain the documented Main Board U3 pin 2 / #FLG202 ERC exclusion only if still applicable.
- [ ] Confirm no new unconnected pads, parity errors, unintended rule suppressions or unreviewed DRC exclusions.
- [ ] Generate and inspect final Gerbers, drill files, board outline, solder mask, silkscreen and copper layers for both boards.
- [ ] Confirm the actual PCB manufacturer's 2 oz outer-copper capability, minimum track/space, annular ring, via and board-thickness capability. JLCPCB is only the currently documented comparison assumption.
- [ ] Confirm board thickness and copper weight with the fabricator; the Main Board design target is 2-layer, 1.6 mm FR-4, 2 oz outer copper.
- [ ] Confirm the purchased L3 manufacturer's part number, datasheet, land pattern and terminal dimensions against the HCI-1040 footprint.
- [ ] Confirm actual battery holder, relay, connectors, standoffs, switches and other mechanically critical parts against their footprints/models.
- [ ] Confirm the Main Board and Keypad connector/harness BOM and contact part numbers.
- [ ] Check that manufacturing files are generated from the same reviewed PCB revision; archive the exact fabrication package and checksums.

## B. Main Board — unpowered inspection and assembly

- [ ] Inspect both PCB sides for fabrication defects, solder bridges, damaged pads and incorrect component orientation.
- [ ] Verify continuity and absence of shorts on VBAT_RAW, VBAT_PROT, BAT_NEG and GND before installing the cell.
- [ ] Verify J9 pin 1 connects to the LilyGO former BT1 positive pad and J9 pin 2 connects to the former BT1 negative / U7 BATN pad.
- [ ] Verify BAT_NEG is isolated from carrier GND; do not bypass the LilyGO low-side SGM41101 protector.
- [ ] Verify the onboard LilyGO battery holder is removed or left empty and LilyGO header J1-16 BAT remains DNC, as specified.
- [ ] Verify J8 is in series with cell positive and acts as the master battery switch.
- [ ] Verify LilyGO SW3 is set ON for battery-powered carrier operation.
- [ ] Verify J10/J11 connector orientation and pin mapping against the schematic and harness.
- [ ] Verify the external emergency bypass switch is wired to J11 and remains electrically parallel to K1 COM–NO.
- [ ] Inspect soldering and polarity of all power-path capacitors, diodes, fuses and the 18650 holder before inserting a cell.

## C. Main Board — battery, charger and protection

- [ ] With no cell installed, verify no unexpected continuity between BAT_NEG and GND.
- [ ] Verify J9 cable polarity with a meter before connecting the LilyGO module.
- [ ] Fit a known-good protected test setup/current-limited supply as appropriate; do not begin with an unattended cell test.
- [ ] Activate LilyGO protector ship mode using the module's documented USB-C (ESP-USB) procedure after fitting the cell.
- [ ] Verify USB-C charging uses 5 V input; do not apply USB-PD 9 V/12 V to the module's USB-C input.
- [ ] Verify charging behaviour and current are consistent with the LilyGO CN3165 module specification.
- [ ] Measure J8 turn-on inrush and confirm the LilyGO protector does not trip when C1/C3 charge.
- [ ] Measure total current during LTE transmit bursts, boost start-up and buzzer operation; confirm the combined load remains within the protector's actual datasheet limits.
- [ ] Repeat ship-mode activation procedure after cell replacement, if required by the module documentation.

## D. Main Board — boost converter and relay

- [ ] Use a current-limited bench supply at the battery input for first power-up.
- [ ] Measure VBAT_PROT and quiescent current with J8 OFF and ON.
- [ ] Measure VBOOST_12V6 at TP206 across the intended battery range, including 3.0 V input.
- [ ] Acceptance window at TP206: 11.99–13.2 V (design target approximately 12.61 V).
- [ ] Measure start-up peak and steady input current; compare with the analysis, remembering the approximately 1.45 A peak is a model result, not a measurement.
- [ ] Confirm K1 Omron G2R-1-12VDC pulls in consistently at the lowest intended battery voltage.
- [ ] Confirm K1 remains energised during the longest intended ON period without unintended release.
- [ ] Measure L3, U3, D8 and C6 temperature during steady operation and repeated relay cycling; investigate abnormal heating.
- [ ] Record output ripple and start-up waveform at TP206 with an appropriate oscilloscope probe setup.
- [ ] Do not accept L3 from nominal inductance/package alone if its datasheet or measured thermal/current behaviour is inconsistent with the converter requirements.

## E. Main Board — ignition, starter request and output path

- [ ] Test OFF, ON and START key-switch states on a bench harness before connecting to machinery.
- [ ] Confirm START can interrupt IGNITION sensing while STARTER sensing becomes active, as described in the sensing notes.
- [ ] Verify IGNITION and STARTER/BYPASS logic polarity at TP202 and TP203.
- [ ] Sweep the input down to the stated 9 V minimum cranking condition and record switching thresholds and stability.
- [ ] Verify intended 12 V and 24 V input operation; record actual maximum continuous input used in testing.
- [ ] Confirm the sensing input resistor strings do not show abnormal temperature rise during sustained input.
- [ ] Verify optocoupler outputs and ESP32 input levels remain within 3.3 V logic limits.
- [ ] Measure the OEM starter-relay coil's steady and inrush current from the actual machine or its documented relay.
- [ ] Verify OEM relay coil suppression and turn-off transient; compare with K1's DC inductive rating and the bypass switch rating.
- [ ] Confirm the board only switches the OEM starter-relay coil and never carries starter-solenoid/motor current.
- [ ] Verify emergency bypass operation independently of firmware and confirm safe return to normal K1 control.
- [ ] Do not connect to an operating machine until bench behaviour, harness polarity and safety interlock behaviour have been reviewed.

## F. Keypad Sub-PCB and harness

- [ ] Inspect four MX switches, DSA keycaps, direct-solder wire pads and rear cable-tie slots.
- [ ] Verify the five-wire harness is 1:1 from keypad pads to the XHP-5 cable-end housing and Main Board J4.
- [ ] Verify pin order: 1 UP / BTN_1_UP, 2 DOWN / BTN_2_DOWN, 3 OK / BTN_3_OK, 4 BACK / BTN_4_BACK, 5 GND.
- [ ] Confirm wire gauge, crimp contacts and XHP-5 housing are compatible; documented candidate is AWG26 stranded wire and JST SXH-001T-P0.6 or SXH-002T-P0.6 contacts.
- [ ] Confirm cable length and exit direction against the actual enclosure; the length remains pending.
- [ ] Solder wires and inspect each joint for wetting, shorts, exposed strands and adequate mechanical support.
- [ ] Fit the cable tie through KP_TIE1/KP_TIE2, leave a service loop and verify the bundle cannot pull directly on the solder pads.
- [ ] Test each key electrically at the Main Board J4 input and confirm active-low behaviour.
- [ ] Verify key operation with keycaps fitted, including travel, return and simultaneous/non-simultaneous presses as required by firmware.

## G. Mechanical assembly and enclosure

- [ ] Fit the Main Board with the actual LilyGO module, battery holder, relay, connectors and M2.5 standoffs.
- [ ] Verify the actual J3/J6 cable housings can be inserted and removed with the other connector fitted.
- [ ] Verify clearance to enclosure walls, cable bend radius, screw heads, standoffs and service access.
- [ ] Fit the Keypad PCB using four M2.5 screws on the 43.0 × 43.0 mm hole pattern.
- [ ] Confirm the actual enclosure opening, wall thickness, corner radii, boss diameter and panel thickness against the keypad geometry.
- [ ] Confirm the seal type, width, compression and continuous contact around the case-wall landing.
- [ ] Verify keycap clearance to the case opening and full key travel without rubbing or binding.
- [ ] Verify the switch mounting features and PCB holes do not create an unintended leakage path.
- [ ] Confirm keypad cable exit, strain relief and service loop do not interfere with the seal or enclosure.
- [ ] Perform enclosure closure and reopening checks; inspect for pinched wires and seal displacement.
- [ ] Do not claim an IP rating until the complete enclosure and assembled product have been tested to the relevant method.

## H. Integrated functional test

- [ ] Verify stable boot and normal operation from the onboard protected 18650 battery.
- [ ] Verify USB-C operation/charging and battery operation do not create unintended backfeed or power-path behaviour.
- [ ] Verify keypad UP/DOWN/OK/BACK functions in the actual firmware.
- [ ] Verify ignition state recognition and starter-request recognition against the intended key-switch sequence.
- [ ] Verify K1 actuation is controlled by the safety logic and emergency bypass behaves as designed.
- [ ] Test repeated power cycles, long ON periods, LTE activity and buzzer activity while monitoring supply stability.
- [ ] Record reset causes, brownouts, unexpected relay releases and any intermittent connector behaviour.

## I. Prototype acceptance record

| Field | Record |
|---|---|
| Main Board revision / serial | Pending |
| Keypad revision / serial | Pending |
| Fabricator / order / date | Pending |
| Assembly date / operator | Pending |
| Firmware build / commit | Pending |
| Instruments and calibration status | Pending |
| Enclosure revision | Pending |
| Test report / evidence location | Pending |
| Open defects / deviations | Pending |
| Acceptance decision / reviewer / date | Pending |

**Acceptance rule:** the PRC is accepted only after the fabricated Main Board + Keypad set completes the applicable tests, all safety-critical defects are closed, and remaining deviations are explicitly approved. ERC/DRC cleanliness alone is not prototype acceptance.
