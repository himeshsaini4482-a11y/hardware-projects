# Status: 3S Li-ion BMS PCB in KiCad only: BQ76920 AFE with per-cell voltage monitoring, OV/UV, OCD/SCD protection, NTC temperature, back-to-back low-side N-MOSFET charge/discharge control, shunt current sensing, status LEDs, separate battery/charger/load connectors, labelled test points; full schematic, layout, ERC/DRC, 3D view, Gerber/drill/BOM/docs.

Wrapped up at the release stage: nothing more could be done before release with these open, so Forge wrapped up.

## What was asked

3S Li-ion BMS PCB in KiCad only: BQ76920 AFE with per-cell voltage monitoring, OV/UV, OCD/SCD protection, NTC temperature, back-to-back low-side N-MOSFET charge/discharge control, shunt current sensing, status LEDs, separate battery/charger/load connectors, labelled test points; full schematic, layout, ERC/DRC, 3D view, Gerber/drill/BOM/docs.

- R1 (must): Carry 10 A continuous discharge with each power MOSFET junction ≤100 °C at 45 °C ambient.: pass, 69.75 degC (as recorded by C66)
- R2 (must): Power path (2 FETs + shunt + copper) dissipates ≤1.5 W at 10 A.: pass, 1.49 W (as recorded by C66)
- R3 (must): Hardware OCD never trips at the 20 A, 1 s peak (worst-case low threshold ≥21 A).: pass, 21.03960396039604 A (as recorded by C66)
- R4 (must): Short-circuit protection trips at ≤60 A worst case (protects FETs and copper).: pass, 50.707070707070706 A (as recorded by C66)
- R5 (must): FET gate drive ≥5.5 V at the UV pack voltage of 8.4 V so the FETs stay fully enhanced.: pass, 6.286 V (as recorded by C66)
- R6 (must): BQ76920 REGOUT 3.3 V load (MCU, LEDs, pull-ups) ≤10 mA so REGOUT stays ≥3.15 V.: pass, 8.049999999999999 mA (as recorded by C67)
- R7 (must): Internal cell balancing current ≤50 mA (BQ76920 rating).: pass, 21.144278606965173 mA (as recorded by C67)
- R8 (must): High-current copper carries 20 A with ≤20 °C rise (IPC-2221, 2 oz): routed width / required width ≥1.: pass, 1.0559999999999998 (as recorded by C67)
- R9 (must): NTC TS1 voltage stays within the ADC range 0.3–3.0 V from -20 °C to 60 °C (low end at 60 °C).: pass, 0.6926401514343684 V (as recorded by C67)
- R10 (must): NTC TS1 voltage at -20 °C ≤3.0 V (ADC range top).: pass, 2.7447925542799148 V (as recorded by C67)
- R11 (must): KiCad ERC and DRC report zero errors on the final schematic and board.: pass (as recorded by C70)
- R12 (should): Board outline ≤80 × 55 mm, 2 layers, every connector and test point labelled on silkscreen.: pass (as recorded by C70)
- R13 (must): Bench, per cell: OV trips at 4.25 V ±50 mV (never above 4.30 V); UV at 2.80 V ±100 mV; OCD trips between 21 A and 30 A; SCD between 35 A and 60 A; each opens the FETs.: test
- R14 (must): Battery and load connectors rated ≥10 A continuous at 45 °C and 20 A for 1 s; charger connector ≥5 A; checked against datasheets: min rating / required ≥1.5.: pass, 2.4 (as recorded by C67)
- R15 (must): PACK+ to PACK− TVS clamp at peak SCD current stays below the FET Vds rating with ≥20 % margin (Vds_rating / V_clamp).: pass, 2.0491803278688527 (as recorded by C66)
- R16 (should): Charger and load terminals withstand ±8 kV contact ESD (IEC 61000-4-2) without damage or latch-up.: test
- R17 (must): Cell drain in SHIP mode (U1 shut down, REGOUT off so U2/LEDs unpowered) ≤50 µA, so a 4.5 Ah pack at UV loses only a few % per year.: pass, 7.399999999999999 uA (as recorded by C68)

## What exists

- P1 3S BMS board (not modelled yet)
- P2 Battery monitor AFE (U1) (bought: TI BQ7692003PWR)
- P3 Host MCU (U2) (bought: ST STM32G030F6P6)
- P4 Discharge MOSFET (Q1) (bought: TI CSD18540Q5B)
- P5 Charge MOSFET (Q2) (bought: TI CSD18540Q5B)
- P6 Current shunt (R1) (bought: Bourns CSS2H-2512K-2L00F)
- P7 PACK TVS (D1) (bought: Littelfuse SMBJ15A)
- P8 Battery power connector (J1) (bought: AMASS XT60PB-M)
- P9 Balance connector (J2) (bought: JST B4B-XH-A)
- P10 Load connector (J3) (bought: AMASS XT60PB-F)
- P11 Charger connector (J4) (bought: AMASS XT30PB-F)
- P12 Pack NTC connector (J5) (bought: JST B2B-PH-K-S)
- P13 Cell NTC probe (bought: Semitec 103AT-2 on lead)
- P14 Fuse holder (F1) (bought: Keystone 3568)
- P16 Board NTC (RT1) (bought: Murata NCP18XH103F03RB)
- P17 Tactile switches (SW1 boot, SW2 status) x2 (bought: E-Switch TL3342F160QG)
- P18 3S1P Li-ion cell stack (reference cell Molicel INR-21700-P45B) (bought: user supplied 3S pack)
- P19 Status LED green (D2, OK/SOC) (bought: Kingbright APT1608SGC)
- P20 Status LED yellow (D3, charging/balancing) (bought: Kingbright APT1608SYCK)
- P21 Status LED red (D4, fault) (bought: Kingbright APT1608EC)
- P22 LED series resistors 1.5 k (R20-R22) x3 (bought: Yageo RC0603FR-071K5L)
- P24 SWD header (J6) (bought: Würth 61300511121, 1x05 2.54 mm)
- P25 UART header (J7) (bought: Würth 61300311121, 1x03 2.54 mm)
- P15 Fuse 20 A MINI blade (fitted in F1 holder) (bought: Littelfuse 0297020.WXNV)
- KiCad project: BMS_3S_BQ76920/BMS_3S_BQ76920.kicad_pro

## What was checked

- C1 hand_calc: measured: Power path, FET, shunt and protection threshold sizing
- C2 hand_calc: measured: REGOUT budget, balancing, NTC range, copper and connector margins
- C3 hand_calc: measured: Ship-mode cell drain
- C54 kicad_check: pass: kicad_check drc no errors
- C55 kicad_simulate: measured: run_tests TE83: voltage at U1 TS1 over 1 corner; governing 2.9949 V at U1 TS1, as drawn
- C56 kicad_simulate: measured: run_tests TE103: voltage at U1 TS1 over 1 corner; governing 2.9949 V at U1 TS1, as drawn
- C57 kicad_simulate: measured: run_tests TE104: voltage at U1 TS1 over 1 corner; governing 2.9949 V at U1 TS1, as drawn
- C58 kicad_simulate: measured: run_tests TE105: voltage at U1 TS1 over 1 corner; governing 2.9949 V at U1 TS1, as drawn
- C59 kicad_simulate: measured: run_tests TE106: voltage at U1 TS1 over 1 corner; governing 2.9949 V at U1 TS1, as drawn
- C60 hand_calc: measured: Power path, FET, shunt and protection threshold sizing (rev A re-run)
- C61 hand_calc: measured: REGOUT budget, balancing, NTC range, copper and connector margins (rev A re-run)
- C62 hand_calc: measured: Ship-mode cell drain (rev A re-run; R26 has ~0 V across it, R23-R25 unpowered)
- C63 kicad_check: pass: kicad_check erc no errors, drc no errors
- C64 kicad_check: look: kicad_check review 0 warnings
- C65 kicad_check: look: kicad_check review 0 warnings
- C66 hand_calc: measured: Power path, FET, shunt and protection threshold sizing (rev A, review)
- C67 hand_calc: measured: REGOUT budget, balancing, NTC range, copper and connector margins (rev A, review)
- C68 hand_calc: measured: Ship-mode cell drain (rev A, review)
- C69 kicad_inspect: look: kicad_inspect board Q1,Q2
- C70 kicad_check: pass: kicad_check erc no errors, drc no errors

## What is open

### Gone on with, still open

- kicad_check erc on the current schematic (build; Forge went on past it: not run on the design as it ended: Forge named the call once and it wasn't made; not accepted by you yet)
- kicad_check drc on the current board (build; Forge went on past it: not run on the design as it ended: Forge named the call once and it wasn't made; not accepted by you yet)
- tests: the review of the tests: call test_team (validate; Forge went on past it: not run on the design as it ended: Forge named the call once and it wasn't made; not accepted by you yet)
- the user's confirmation, before the tests are planned, of what they rest on: A1, A2, A3, A4, A5, A6, A7, A8, A9, A10, A11, no load, no vibration, no impact, no cycles, no sustained, no fluid (ask_user with confirm: { action: "confirm", ids: ["A1","A2","A3","A4","A5","A6","A7","A8","A9","A10","A11",… (validate; Forge's form had no answer in time: it needs your decision; not accepted by you yet)
- R13 not verified yet (Bench, per cell: OV trips at 4.25 V ±50 mV (never above 4.3…): mark_requirement with status test and the test procedure (validate; Forge's form had no answer in time: it needs your decision; not accepted by you yet)
- R16 not verified yet (Charger and load terminals withstand ±8 kV contact ESD (IEC…): mark_requirement with status test and the test procedure (validate; Forge's form had no answer in time: it needs your decision; not accepted by you yet)
- R1's tests TE2 (not run yet), TE87 (not run yet), TE88 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE2/TE87/TE88 need FET junction temperatures on a powered board; no SPICE model for CSD18540Q5B. Bench soak (plan U1); C1 calc stands meanwhile.; not accepted by you yet)
- R2's tests TE1 (not run yet), TE89 (not run yet), TE90 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE1/TE89/TE90 path-loss tests need real FET RDS(on) and copper; no FET model. Bench: 4-wire drop at 10 A; C1 calc stands.; not accepted by you yet)
- R3's tests TE5 (not run yet), TE91 (not run yet), TE92 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE5/TE91/TE92 OCD thresholds are inside BQ76920 silicon, which has no SPICE model. Bench R13 procedure; C1 calc stands.; not accepted by you yet)
- R4's tests TE6 (not run yet), TE93 (not run yet), TE94 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE6/TE93/TE94 SCD trip current is inside BQ76920 silicon, which has no SPICE model. Bench R13 SCD test; C1 calc stands.; not accepted by you yet)
- R5's tests TE3 (not run yet), TE4 (not run yet), TE95 (not run yet), TE96 (not run yet), TE125 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE3/TE4/TE95/TE96/TE125 gate drive comes from BQ76920 CHG/DSG drivers, which have no model. Bench: measure TP13/TP14 at 8.4 V pack; C1 calc stands.; not accepted by you yet)
- R6's tests TE15 (not run yet), TE97 (not run yet), TE98 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE15/TE97/TE98 REGOUT load needs STM32 and BQ76920 models, which aren't available. Bench: TP8 voltage and current; C2 calc stands.; not accepted by you yet)
- R7's tests TE79 (not run yet), TE82 (not run yet), TE99 (not run yet), TE100 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE79/TE82/TE99/TE100 balancing current is an internal BQ76920 FET with no model. Bench: measure current through R3-R5 with balancing on; C2 calc stands.; not accepted by you yet)
- R8's tests TE27 (not run yet), TE101 (not run yet), TE102 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE27/TE101/TE102 copper temperature rise is a thermal test, not an operating point. Bench soak (U1); C2 IPC-2221 calc stands.; not accepted by you yet)
- R9's tests TE29 (not run yet), TE83 (not run yet), TE103 (not run yet), TE104 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE29/TE83/TE103/TE104 TS1 voltage over temperature needs the BQ76920 TS bias source model. Bench with fixed resistors in place of the NTC; C2 calc stands.; not accepted by you yet)
- R10's tests TE105 (not run yet), TE106 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE105/TE106 cold-end TS1 voltage, same reason as H10. Bench with a resistor equal to the NTC at -20 °C; C2 calc stands.; not accepted by you yet)
- R11's tests TE25 (not run yet), TE107 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE25/TE107 restate ERC/DRC, which are clean in C19; these tests aren't operating-point measurements ngspice can run.; not accepted by you yet)
- R12's tests TE26 (not run yet), TE108 (not run yet), TE128 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE26/TE108/TE128 board size, layers and labels are shown by C19 and the board files, not by ngspice; verify on the received boards.; not accepted by you yet)
- R14's tests TE110 (not run yet), TE111 (not run yet), TE129 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE110/TE111/TE129 connector temperature rise is a thermal bench test with a real XT60/XT30; C2 calc stands.; not accepted by you yet)
- R15's tests TE8 (not run yet), TE112 (not run yet), TE113 (not run yet), TE123 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE8/TE112/TE113/TE123 SCD turn-off clamp needs real FET, TVS and loop-inductance models, which aren't available. Bench SCD test with a scope on Q1 VDS; C1 calc stands.; not accepted by you yet)
- R17's tests TE12 (not run yet), TE115 (not run yet), TE116 (not run yet) haven't passed on the design as it is (validate; Forge's form had no answer in time: it needs your decision: TE12/TE115/TE116 ship-mode drain needs BQ76920 and STM32 models. Bench µA measurement (plan U4); C3 calc stands.; not accepted by you yet)
- R3 (R3): the review review still holds it: R3 is now named as a thin-margin pass (21.04 A against 21 A), and R13 measures the real OCD trip on 3 boards. Nothing covers the hot-board case the finding raised. Shunt TCR and AFE threshold drift at 45 °C ambient with a warm power path could push the tri… (review; open; not accepted by you yet)
- P15 Fuse 20 A MINI blade (fitted in F1 holder): datasheet, the URL of the datasheet you read its ratings from (validate; you said to go on with it open)
- K3 (high) open: A miswired or shifted balance lead (J2) puts pack voltage across one VCx input …; close it with mark_risk (review; you said to go on with it open: K3 (balance miswire destroys U1) can only be proven by bench test U5 (bring-up step 11); no simulation or ERC/DRC check can show it. It stays open until that test is run.)
- K5 (high) open: A FET that fails short leaves fuse F1 as the only fault protection; its interru…; close it with mark_risk (review; you said to go on with it open: K5 depends on A11, the fuse interrupting rating, whose datasheet couldn't be read. The user chose to leave it open; MANUFACTURING.md says not to rely on F1 until it is verified.)
- R15: the review review still holds it: The findings list R15 only as a stale hand calc whose inputs didn't change, which implies the 2.05 margin still stands. A10's own text says that margin holds only at IPP ≤ 24.6 A on recalled, unread SMBJ15A values, while the real turn-off current is 240–420 A.… (review; open; not accepted by you yet)

### Still holding the release stage

- R1's tests TE2 (not run yet), TE87 (not run yet), TE88 (not run yet) haven't passed on the design as it is (lead)
- R2's tests TE1 (not run yet), TE89 (not run yet), TE90 (not run yet) haven't passed on the design as it is (lead)
- R3's tests TE5 (not run yet), TE91 (not run yet), TE92 (not run yet) haven't passed on the design as it is (lead)
- R4's tests TE6 (not run yet), TE93 (not run yet), TE94 (not run yet) haven't passed on the design as it is (lead)
- R5's tests TE3 (not run yet), TE4 (not run yet), TE95 (not run yet), TE96 (not run yet), TE125 (not run yet), TE156 (not run yet), TE157 (not run yet) haven't passed on the design as it is (lead)
- R6's tests TE15 (not run yet), TE97 (not run yet), TE98 (not run yet) haven't passed on the design as it is (lead)
- R7's tests TE79 (not run yet), TE82 (not run yet), TE99 (not run yet), TE100 (not run yet) haven't passed on the design as it is (lead)
- R8's tests TE27 (not run yet), TE101 (not run yet), TE102 (not run yet) haven't passed on the design as it is (lead)
- R9's test TE29 (not run yet) hasn't passed on the design as it is (lead)
- R11's tests TE25 (not run yet), TE107 (not run yet) haven't passed on the design as it is (lead)
- R12's tests TE26 (not run yet), TE108 (not run yet), TE128 (not run yet) haven't passed on the design as it is (lead)
- R14's tests TE110 (not run yet), TE111 (not run yet), TE129 (not run yet), TE164 (not run yet) haven't passed on the design as it is (lead)
- R15's tests TE8 (not run yet), TE112 (not run yet), TE113 (not run yet), TE123 (not run yet) haven't passed on the design as it is (lead)
- R17's tests TE12 (not run yet), TE115 (not run yet), TE116 (not run yet) haven't passed on the design as it is (lead)
- K3 (high) open: A miswired or shifted balance lead (J2) puts pack voltage across one VCx input …; close it with mark_risk (lead)
- K5 (high) open: A FET that fails short leaves fuse F1 as the only fault protection; its interru…; close it with mark_risk (lead)
- P15 Fuse 20 A MINI blade (fitted in F1 holder): datasheet, the URL of the datasheet you read its ratings from (lead)
- an open item Forge went on past at review: R15: the review review still holds it: The findings list R15 only as a stale hand calc whose inputs didn't change, which implies the 2.05 margin still stands. A10's own text says that margin holds only at IPP ≤ 24.6 A on recalled, unread SMBJ15A values, while the real turn-off current is 240–420 A.… (lead)

### Let go without being closed

- kicad_check erc on the current schematic (build: told once, not run)
- kicad_check drc on the current board (build: told once, not run)
- tests: the review of the tests: call test_team (validate: its team's runs are used, so no call runs it now)

## What was assumed

Nothing unconfirmed.

## How to continue

The design is at the release stage. What still holds it is listed above; once that's closed, the design can be released. Write to Forge to carry on from here.
