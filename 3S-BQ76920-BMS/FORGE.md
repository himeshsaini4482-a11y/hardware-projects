# FORGE.md

<!-- What Forge remembers about this project, loaded into every chat here. Edit it freely: keep one fact per bullet, under these headings. -->

## Goal

## Requirements and constraints

## Parts

## Decisions
- AMASS XT30/XT60 KiCad footprints: pad 1 = "−" (bevelled end), pad 2 = "+". BMS board J1/J3/J4 wired that way. Frozen electrical tests can't run in ngspice (no BQ76920/STM32/CSD18540/SMBJ models); the user chose to hand them to the bench.
- BMS rev A: release stage, formally unreleased by the user's choice. Open: K3 (bench U5), K5 (fuse A11 datasheet), R15 (TVS margin unverified at the 240–420 A short-circuit current; bench step 7 needs Q1 VDS peak <33 V). Frozen bench tests = the bring-up plan in MANUFACTURING.md.

## Rules

## Gotchas
- KiCad 9.0.3 in Forge: board sync fails → build footprints via kicad_python from a kicad-cli netlist; rule_area op fails; FindFootprintByReference/stackup give SwigPyObject (use GetFootprints or edit file text); DFM summary shows 1 oz even with a 2 oz stackup.
- KiCad ngspice can't .include a lib from a path with spaces: IC stand-in models live at C:/Users/kunal/forge_sim/bmsmodels.lib. Board sync is broken: add parts via kicad_python (Duplicate a 0603, SetPath('/'+symbol uuid), pad SetNet), then place and route.

## Plan
