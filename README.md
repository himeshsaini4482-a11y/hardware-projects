# Hardware Projects

A collection of my hardware, CAD, and 3D-printing projects.

## Projects

| Project | Description | Files |
| --- | --- | --- |
| [3D-Printed-Hovercraft](./3D-Printed-Hovercraft) | 300 × 250 mm 3D-printable RC hovercraft (FreeCAD, STEP, STL, renders, BOM) | [CAD](./3D-Printed-Hovercraft/Hovercraft_300x250.FCStd), [Print Package](./3D-Printed-Hovercraft/3D_Print_Submission/README.txt) |
| [3S-BQ76920-BMS](./3S-BQ76920-BMS) | 3S Li-ion battery management system PCB (KiCad 9): TI BQ76920 AFE + STM32G030, OV/UV/OCD/SCD protection, back-to-back low-side MOSFETs, shunt sensing, NTC, balancing, XT60/XT30 connectors, 80 × 55 mm 2-layer. Rev A, not yet bench-tested | [KiCad Project](./3S-BQ76920-BMS/BMS_3S_BQ76920/BMS_3S_BQ76920.kicad_pro), [Manufacturing Package](./3S-BQ76920-BMS/BMS_3S_BQ76920/outputs/BMS_3S_BQ76920-manufacturing/MANUFACTURING.md), [Status](./3S-BQ76920-BMS/STATUS.md) |

### Notes on 3S-BQ76920-BMS

- **Rev A is unreleased.** The design passes ERC, DRC and JLCPCB DFM, and the paper checks R1–R12, R14, R15 and R17 pass (see [STATUS.md](./3S-BQ76920-BMS/STATUS.md)). The protection trip points (R13) and ESD (R16) still need bench testing; the bring-up plan is in `MANUFACTURING.md`.
- **Simulation:** the schematic's SPICE settings `.include` the behavioural stand-in models from an absolute local path. To simulate, point that include at [`BMS_3S_BQ76920/sim/bms_models.lib`](./3S-BQ76920-BMS/BMS_3S_BQ76920/sim/bms_models.lib), using a path with no spaces. These are stand-ins, not vendor models.
