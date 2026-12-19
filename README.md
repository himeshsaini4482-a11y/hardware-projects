# Hardware Projects

A collection of my hardware, CAD, and 3D-printing projects.

## Projects

| Project | Description | Files |
| --- | --- | --- |
| [3D-Printed-Hovercraft](./3D-Printed-Hovercraft) | 300 × 250 mm 3D-printable RC hovercraft (FreeCAD, STEP, STL, renders, BOM) | [CAD](./3D-Printed-Hovercraft/Hovercraft_300x250.FCStd), [Print Package](./3D-Printed-Hovercraft/3D_Print_Submission/README.txt) |
| [3S-BQ76920-BMS](./3S-BQ76920-BMS) | 3S Li-ion battery management system PCB (KiCad 9): TI BQ76920 AFE + STM32G030, OV/UV/OCD/SCD protection, back-to-back low-side MOSFETs, shunt sensing, NTC, balancing, XT60/XT30 connectors, 80 × 55 mm 2-layer. Rev A, not yet bench-tested | [KiCad Project](./3S-BQ76920-BMS/BMS_3S_BQ76920/BMS_3S_BQ76920.kicad_pro), [Manufacturing Package](./3S-BQ76920-BMS/BMS_3S_BQ76920/outputs/BMS_3S_BQ76920-manufacturing/MANUFACTURING.md), [Status](./3S-BQ76920-BMS/STATUS.md) |
| [SR-01-Sounding-Rocket](./SR-01-Sounding-Rocket) | Single-stage G-class educational sounding rocket (OpenRocket 24.12): BT-70 airframe, 90 g payload bay, Cesaroni 93G80-14A, airfoiled plywood fins, 760 mm parachute. About 650 m predicted apogee; stability, aerodynamics, environmental and Monte Carlo simulations. Simulation only, not built or flown | [OpenRocket Model](./SR-01-Sounding-Rocket/SR-01-Research-Sounding-Rocket/design/SR-01.ork), [Technical Report](./SR-01-Sounding-Rocket/SR-01-Research-Sounding-Rocket/SR-01-Technical-Report.pdf), [Project README](./SR-01-Sounding-Rocket/SR-01-Research-Sounding-Rocket/README.md) |
| [Gazebo-Inspection-Rover](./Gazebo-Inspection-Rover) | Autonomous industrial inspection rover simulated in Gazebo Jetty (gz-sim 10), no ROS: 4-wheel skid-steer rover with 2D LiDAR, RGB camera and IMU in a 30 × 20 m warehouse. A custom C++ gz-sim plugin builds a LiDAR occupancy grid, plans with A*, replans around a moving shuttle cart, inspects 5 stations and parks back at home. Simulation only | [Project README](./Gazebo-Inspection-Rover/README.md), [World](./Gazebo-Inspection-Rover/warehouse.sdf), [Plugin Source](./Gazebo-Inspection-Rover/rover_ws/src/inspection_patrol/src/InspectionPatrol.cc), [Mission Log](./Gazebo-Inspection-Rover/inspection_output/mission_log.txt) |
| [6-Axis-Robot-Arm](./6-Axis-Robot-Arm) | CNC-machined 6-DOF desktop industrial robot arm assembly in FreeCAD (6061-T6 aluminum, 458.5 mm horizontal reach, 500 g rated payload, 49 solids / 25 parts, STEP/STL exports, FEA & kinematic validation) plus a verified URDF + Gazebo Jetty (SDF 1.11) digital twin | [Project README](./6-Axis-Robot-Arm/README.md), [CAD](./6-Axis-Robot-Arm/RobotArm.FCStd), [STEP](./6-Axis-Robot-Arm/RobotArm.step), [STL](./6-Axis-Robot-Arm/RobotArm.stl), [Digital Twin](./6-Axis-Robot-Arm/sim_forge_twin/README.md), [Status](./6-Axis-Robot-Arm/STATUS.md) |

### Notes on 3S-BQ76920-BMS

- **Rev A is unreleased.** The design passes ERC, DRC and JLCPCB DFM, and the paper checks R1–R12, R14, R15 and R17 pass (see [STATUS.md](./3S-BQ76920-BMS/STATUS.md)). The protection trip points (R13) and ESD (R16) still need bench testing; the bring-up plan is in `MANUFACTURING.md`.
- **Simulation:** the schematic's SPICE settings `.include` the behavioural stand-in models from an absolute local path. To simulate, point that include at [`BMS_3S_BQ76920/sim/bms_models.lib`](./3S-BQ76920-BMS/BMS_3S_BQ76920/sim/bms_models.lib), using a path with no spaces. These are stand-ins, not vendor models.

### Notes on SR-01-Sounding-Rocket

- **Simulation only.** Every performance figure is an OpenRocket prediction; SR-01 has not been built, ground-tested or flown.
- **Launch wind limit 4 m/s.** At 8 m/s, 44 of 100 Monte Carlo flights left the rail below 1 caliber of stability.
- **Re-run the simulations after opening the model.** The `.ork` files store the simulation setups but not their results: in OpenRocket, select all simulations and press *Run simulations*. The original design is kept in `design/SR-01_baseline.ork`.

### Notes on Gazebo-Inspection-Rover

- **Simulation only.** Pure Gazebo Jetty with no ROS; the autonomy runs inside the gz-sim server as a system plugin.
- **Build the plugin before running.** The compiled DLL is not in the repo: run `colcon build` in `rover_ws/` (Windows, Gazebo Jetty environment active), then `run_patrol.bat`.
- **Saved results** in `inspection_output/` are from one run: 5/5 stations, 2 reroutes, parked 0.118 m from start after 119.8 m in 163.6 s. Camera frames are converted from the plugin's PPM output to PNG; a new run writes PPM.
