# BMS_3S_BQ76920: manufacturing package
Made by Forge on 2026-12-12. Everything needed to have this board made and assembled is in this folder.
**Checks:** ERC: clean · DRC: clean · DFM for JLCPCB: passes

## Files
| File | What it's for |
|---|---|
| `BMS_3S_BQ76920-gerbers.zip` | Upload this to the board house: Gerbers for every layer, the outline and the drill files. |
| `BMS_3S_BQ76920-bom.csv` | The parts list, to buy parts for hand assembly. |
| `BMS_3S_BQ76920-bom-jlcpcb.csv` | JLCPCB assembly BOM (Comment, Designator, Footprint, LCSC Part #). |
| `BMS_3S_BQ76920-cpl-jlcpcb.csv` | JLCPCB pick-and-place file (Designator, Mid X, Mid Y, Layer, Rotation). |
| `BMS_3S_BQ76920-assembly-top.pdf` | Where each part goes (top side), for hand assembly and inspection. |
| `BMS_3S_BQ76920-schematic.pdf` | The circuit, for reference and debugging. |
| `BMS_3S_BQ76920.step` | The assembled board in 3D, for an enclosure or a fit check. |
| `BMS_3S_BQ76920-NPTH-drl_map.pdf` | Drill map, for checking the holes. |
| `BMS_3S_BQ76920-PTH-drl_map.pdf` | Drill map, for checking the holes. |

## 1. Order the boards from JLCPCB
Go to https://jlcpcb.com/quote and upload `BMS_3S_BQ76920-gerbers.zip`. Pick these options:

| Option | Choose | Why |
|---|---|---|
| Base material | FR-4 | Standard rigid board. |
| Layers | 2 | From the design. |
| Dimensions | 80.1 x 55.1 mm | Read from the outline; the house fills this in from the Gerbers. |
| Quantity | 5 | The usual minimum; enough for a prototype and spares. |
| Thickness | 1.6 mm | From the board setup; 1.6 mm is the standard. |
| Surface finish | HASL lead-free | Cheapest, solders well, lead-free. |
| Outer copper weight | 1 oz | Standard; plenty for these currents unless noted below. |
| Solder mask | Green | Cheapest and quickest; any colour works. |
| Silkscreen | White | |
| Via covering | Tented | Vias covered by solder mask. |
| Min hole / min track | auto | The house detects them: 0.3 mm hole, 0.25 mm track. |
| Order number on the board | Your choice | Houses may print one; choose to remove it (it can cost extra) if it would show. |

Before paying, open the house's Gerber viewer and check the outline, both copper layers, the silkscreen and the holes look right.

## 2. Assembly
**59 parts** (34 BOM lines): 51 SMD, 8 through-hole.

**Option A, have it assembled:** use JLCPCB PCBA (enable 'PCB Assembly' on the same order). Upload the BOM and pick-and-place files above with the Gerbers. In the house's placement preview, check every part's position and rotation (rotation offsets between libraries are common) and the polarity of the parts listed below. Through-hole parts (F1, J1, J2, J3, J4, J5, J6, J7) are usually hand-soldered at extra cost, or solder them yourself.

**Option B, solder it yourself:** buy the parts below and follow the soldering order.

**Before ordering assembly or parts:**

- No LCSC part number on C7, C8, C9, C15, D1, D2, D3, D4, F1, J1, J2, J3, J4, J5, J6, J7, Q1, Q2, R1, R2, R3, R4, R5, R6, R7, R8, R9, R10, R11, R12, R13, R14, R15, R16, R17, R18, R19, R20, R21, R22, R23, R24, R25, R26, RT1, SW1, SW2, U1, U2: JLCPCB assembly matches parts by LCSC number (field LCSC, such as C25804).

## 3. Parts to buy
| Qty | Designators | Value | Footprint | Manufacturer | MPN | LCSC | Mount |
|---|---|---|---|---|---|---|---|
| 9 | C1, C2, C3, C4, C10, C11, C12, C13, C16 | 100nF 50V X7R | C_0603_1608Metric | Samsung Electro-Mechanics | CL10B104KB8NNNC | C1591 | SMD |
| 1 | C6 | 10uF 25V X5R | C_0805_2012Metric | Samsung Electro-Mechanics | CL21A106KAYNNNE | C15850 | SMD |
| 1 | C7 | 1uF 25V X7R | C_0603_1608Metric | Samsung Electro-Mechanics | CL10B105KA8NNNC | - | SMD |
| 1 | C8 | 1uF 16V X7R | C_0603_1608Metric | Samsung Electro-Mechanics | CL10B105KO8NNNC | - | SMD |
| 1 | C9 | 4.7uF 10V X5R | C_0603_1608Metric | Samsung Electro-Mechanics | CL10A475KP8NNNC | - | SMD |
| 1 | C15 | 4.7nF 50V | C_0603_1608Metric | Samsung Electro-Mechanics | CL10B472KB8NNNC | - | SMD |
| 1 | D1 | SMBJ15A | D_SMB | Littelfuse | SMBJ15A | - | SMD |
| 1 | D2 | GREEN OK | LED_0603_1608Metric | Kingbright | APT1608SGC | - | SMD |
| 1 | D3 | YELLOW CHG | LED_0603_1608Metric | Kingbright | APT1608SYCK | - | SMD |
| 1 | D4 | RED FAULT | LED_0603_1608Metric | Kingbright | APT1608EC | - | SMD |
| 1 | F1 | 20A MINI blade | Fuseholder_Blade_Mini_Keystone_3568 | Keystone Electronics | 3568 | - | THT |
| 1 | J1 | BATTERY XT60 | AMASS_XT60-M_1x02_P7.20mm_Vertical | AMASS | XT60PB-M | - | THT |
| 1 | J2 | BALANCE XH-4 | JST_XH_B4B-XH-A_1x04_P2.50mm_Vertical | JST | B4B-XH-A(LF)(SN) | - | THT |
| 1 | J3 | LOAD XT60 | AMASS_XT60-F_1x02_P7.20mm_Vertical | AMASS | XT60PB-F | - | THT |
| 1 | J4 | CHARGER XT30 | AMASS_XT30UPB-F_1x02_P5.0mm_Vertical | AMASS | XT30PB-F | - | THT |
| 1 | J5 | PACK NTC 103AT | JST_PH_B2B-PH-K_1x02_P2.00mm_Vertical | JST | B2B-PH-K-S(LF)(SN) | - | THT |
| 1 | J6 | SWD | PinHeader_1x05_P2.54mm_Vertical | Wurth Elektronik | 61300511121 | - | THT |
| 1 | J7 | UART | PinHeader_1x03_P2.54mm_Vertical | Wurth Elektronik | 61300311121 | - | THT |
| 1 | Q1 | CSD18540Q5B DSG | VSONP-8-1EP_5x6_P1.27mm | Texas Instruments | CSD18540Q5B | - | SMD |
| 1 | Q2 | CSD18540Q5B CHG | VSONP-8-1EP_5x6_P1.27mm | Texas Instruments | CSD18540Q5B | - | SMD |
| 1 | R1 | 2m 1% 5W | R_2512_6332Metric | Bourns | CSS2H-2512K-2L00F | - | SMD |
| 7 | R2, R3, R4, R5, R6, R14, R15 | 100 | R_0603_1608Metric | Yageo | RC0603FR-07100RL | - | SMD |
| 1 | R7 | 10 | R_0603_1608Metric | Yageo | RC0603FR-0710RL | - | SMD |
| 1 | R8 | 100k 1% | R_0603_1608Metric | Yageo | RC0603FR-07100KL | - | SMD |
| 6 | R9, R10, R12, R23, R24, R25 | 1k | R_0603_1608Metric | Yageo | RC0603FR-071KL | - | SMD |
| 3 | R11, R13, R16 | 1M | R_0603_1608Metric | Yageo | RC0603FR-071ML | - | SMD |
| 3 | R17, R18, R26 | 10k | R_0603_1608Metric | Yageo | RC0603FR-0710KL | - | SMD |
| 1 | R19 | 10k 1% | R_0603_1608Metric | Yageo | RC0603FR-0710KL | - | SMD |
| 3 | R20, R21, R22 | 1.5k | R_0603_1608Metric | Yageo | RC0603FR-071K5L | - | SMD |
| 1 | RT1 | NCP18XH103F03RB | R_0603_1608Metric | Murata | NCP18XH103F03RB | - | SMD |
| 1 | SW1 | BOOT | SW_SPST_TL3342 | E-Switch | TL3342F160QG | - | SMD |
| 1 | SW2 | STATUS | SW_SPST_TL3342 | E-Switch | TL3342F160QG | - | SMD |
| 1 | U1 | BQ7692003PWR | TSSOP-20_4.4x6.5mm_P0.65mm | Texas Instruments | BQ7692003PWR | - | SMD |
| 1 | U2 | STM32G030F6P6 | TSSOP-20_4.4x6.5mm_P0.65mm | STMicroelectronics | STM32G030F6P6 | - | SMD |

Buy a few spares of small passives. Parts that sit off the board, such as batteries, panel switches or motors on wires, aren't in this list; buy them separately.

## 4. Soldering order
1. Smallest and flattest SMD parts first (resistors, capacitors), then diodes and transistors, then ICs.
2. Through-hole parts next, lowest first; connectors and anything tall last.
3. After each part, check for solder bridges and that it sits flat.

**Parts that only work one way round:**

| Part | Value | How |
|---|---|---|
| D1 | SMBJ15A | Diode: the band on the part lines up with the bar on the silkscreen (cathode). |
| D2 | GREEN OK | LED: the cathode (K, usually the shorter leg or the marked side) goes to the pad marked K or with the bar. |
| D3 | YELLOW CHG | LED: the cathode (K, usually the shorter leg or the marked side) goes to the pad marked K or with the bar. |
| D4 | RED FAULT | LED: the cathode (K, usually the shorter leg or the marked side) goes to the pad marked K or with the bar. |
| J1 | BATTERY XT60 | Connector: match pin 1 (square pad) and the latch side to the silkscreen. |
| J2 | BALANCE XH-4 | Connector: match pin 1 (square pad) and the latch side to the silkscreen. |
| J3 | LOAD XT60 | Connector: match pin 1 (square pad) and the latch side to the silkscreen. |
| J4 | CHARGER XT30 | Connector: match pin 1 (square pad) and the latch side to the silkscreen. |
| J5 | PACK NTC 103AT | Connector: match pin 1 (square pad) and the latch side to the silkscreen. |
| J6 | SWD | Connector: match pin 1 (square pad) and the latch side to the silkscreen. |
| J7 | UART | Connector: match pin 1 (square pad) and the latch side to the silkscreen. |
| Q1 | CSD18540Q5B DSG | Transistor: match the part's outline to the silkscreen; the pins only fit one way round. |
| Q2 | CSD18540Q5B CHG | Transistor: match the part's outline to the silkscreen; the pins only fit one way round. |
| U1 | BQ7692003PWR | IC: pin 1 (dot or notch) to the pin-1 mark on the silkscreen. |
| U2 | STM32G030F6P6 | IC: pin 1 (dot or notch) to the pin-1 mark on the silkscreen. |

## 5. Bring-up and test
1. Look over the board under good light or a magnifier: bridges, missing or reversed parts, cold joints.
2. Unpowered, measure resistance from +3V3, BAT+, BAT-, BAT_F to GND with a multimeter: it must not read as a short (near 0 Ω).
3. First power-up from a current-limited bench supply (limit just above the expected current), or with a fuse; watch the current and feel for hot parts.
4. Measure each supply voltage, then test the function.

## Notes for this board

## Order settings that differ from JLCPCB defaults
- **Outer copper 2 oz** (the stackup is 0.07 mm copper). The 20 A paths are sized for 2 oz; a 1 oz board fails the trace-width calculation (R8).
- HASL lead-free, 1.6 mm FR-4, 2 layers.

## Rev A changes (this package)
- J2 pin 1 is now the cell-1 negative Kelvin sense (B− lead of the balance harness, to R2/VC0), with a 10 kΩ fallback (R26) to local BAT−. **The balance harness must have its B− wire.**
- R23 1 kΩ is in series with J6 pin 1 (VTref): a reversed SWD cable can no longer short REGOUT.
- R24/R25 1 kΩ are in series with UART TX/RX on J7: they limit a TX short and 5 V adapter injection.
- V1 and I1 in the schematic are simulation-only sources (not on the board, not in the BOM).

## Before ordering
- Check the A10 (SMBJ15A clamp) and A11 (Littelfuse 0297020.WXNV) ratings against current datasheets; A11 was taken from memory.
- Fit the fuse (0297020.WXNV) in the F1 holder only after bring-up step 2.

## Bring-up (current-limited supplies throughout)
1. Visual: Q1/Q2 orientation, D1 band to PACK+, XT pad 1 = − (bevel).
2. Fuse out. Feed 11.1 V from a supply at 50 mA limit to J1, with J2 wired from a resistor-divider cell simulator. REGOUT (TP +3V3) must read 3.25–3.35 V and the supply current must be <15 mA.
3. Flash U2 through J6. Read all 3 cell voltages over I²C; each must be within ±10 mV of a DMM reading at the cell simulator (J2.1 B− sense fitted).
4. Program protection (A6: OCD 50 mV/320 ms, SCD 89 mV/200 µs, OV 4.25 V/2 s, UV 2.80 V/4 s). Fit the fuse.
5. OV/UV: ramp each cell. OV must trip at 4.20–4.30 V, UV at 2.70–2.90 V.
6. OCD: electronic load ramped 0.5 A/s. The trip must be ≥21 A cold, and still ≥21 A after a 30 min 10 A soak at 45 °C (R3 margin is thin, 21.04 A worst case).
7. SCD: pulsed load from 40 A. It must trip at ≤60 A within 400 µs.
8. Thermal: 10 A continuous, 45 °C ambient, 1 h. Q1/Q2 case must be ≤90 °C (thermocouple or IR).
9. Hot-plug a 470 µF load at 12.6 V. SCD must not trip; check J1 contacts for pitting.
10. Ship mode: cell drain must be <50 µA.
11. Fault checks: balance lead miswire (J2 shifted one pin), reversed SWD cable, 5 V UART adapter on an unpowered board. Each must cause no damage.
12. ESD: ±8 kV contact on J3/J4 terminals (IEC 61000-4-2), then repeat step 3.
- Do not connect an earthed UART adapter while an earthed charger is on J4: J7 ground is BAT−, so the loop bypasses Q2 and the shunt.
- The full list of 160 frozen tests (most of them bench-only) is in the Forge design record; treat it as the DVT plan.

## Design facts
| | |
|---|---|
| Size | 80.1 x 55.1 mm |
| Copper layers | 2 |
| Thickness | 1.6 mm |
| Smallest track | 0.25 mm |
| Clearance rule | 0.2 mm |
| Smallest hole | 0.3 mm |
| Smallest annular ring | 0.15 mm |
| Holes / vias / slots | 213 / 189 / 0 |

**Design-for-manufacture check against JLCPCB standard limits** (https://jlcpcb.com/capabilities/pcb-capabilities):

| Check | Board | Limit | |
|---|---|---|---|
| Track width | 0.25 mm | 0.127 mm | OK |
| Clearance (design rule) | 0.2 mm | 0.127 mm | OK |
| Smallest drill | 0.3 mm | 0.3 mm | OK |
| Annular ring | 0.15 mm | 0.13 mm | OK |
| Copper to board edge (rule) | 0.4 mm | 0.3 mm | OK |
| Hole to hole (closest pair) | 0.511 mm | 0.5 mm | OK |

The limits are typical standard-service values; houses change them, so check the capabilities page for anything close to a limit.


## OPEN SAFETY ITEM: fuse F1 (decided: left open)
The ratings of the 20 A MINI blade fuse (Littelfuse 0297020.WXNV) are UNVERIFIED: the datasheet could not be read. **Before fitting the fuse**, confirm from the Littelfuse 297-series datasheet that its DC voltage rating is at least 32 V, and that its interrupting rating exceeds the pack's prospective short-circuit current. That current is estimated at 240–420 A, and higher with low-resistance cells; check the cell datasheet. Until that is done, don't rely on F1 as fire protection.
