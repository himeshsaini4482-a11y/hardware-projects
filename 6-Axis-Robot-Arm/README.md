# 6-Axis Desktop Industrial Robot Arm

A CNC-machined 6-DOF articulated benchtop robot arm assembly in FreeCAD (`458.5 mm` horizontal reach, `500 g` rated payload, `4.78 kg` BOM mass / `4.42 kg` CAD solid mass).

![6-Axis Robot Arm Isometric View](RobotArm_iso.png)

## Key Specifications & Validation Results

| Parameter / Check | Value | Target / Limit | Source / Status |
| :--- | :--- | :--- | :--- |
| Articulated horizontal reach (J1 to gripper tip) | `458.5 mm` | `430–470 mm` | Calculated (`R1`, `C90`) |
| Rated payload at gripper tip | `500 g` (`0.5 kg`) | — | Design assumption (`A1`) |
| Total assembly mass | `4.78 kg` (`4778 g` BOM) / `4.42 kg` (`4417.24 g` CAD) | `<= 8.0 kg` | `R7` / FreeCAD `C92` |
| Valid solids & assembly interference | `49/49` valid, `0 mm³` overlap | `0` invalid, `0 mm³` | FreeCAD `check_design` (`C92`) |
| Joint & fastener interfaces | `19/19` pass (`I1`–`I19`) | All pass | FreeCAD `check_design` (`C92`) |
| J2 shoulder articulation sweep (`-45°` to `+45°`) | `0` collisions (`24` positions) | `0` collisions | FreeCAD `assembly drive` (`C88`/`C96`) |
| J2 shoulder actuator capacity (`P24`) | `12 N·m` (`SF_torque = 1.94` vs `6.20 N·m` req.) | `>= 10.0 N·m` | Calculated (`R5`, `C94`) |
| Parallel gripper clamp force (`P11`–`P15`) | `30 N` (`SF = 2.45` at 2g, TPU 85A `μ >= 0.4`) | `>= 25 N` | Calculated (`R6`, `C91`) |
| `LowerArm` (`P5`) static FEA (`max_payload`) | `1.07 MPa` (`SF = 257.62`), `0.00411 mm` tip defl. | `SF >= 2.0`, `<= 0.5 mm` | CalculiX FEA (`R8`, `R9`, `C62`) |
| `LowerArm` (`P5`) Goodman fatigue (10,000 cycles, `R=-1`) | `SF = 200.4` | `>= 1.5` | CalculiX FEA (`R12`, `C62`) |
| `LowerArm` (`P5`) modal FEA (`P6, P7, P20, P25` mass) | `489.01 Hz` first mode (`580.85`, `1592.68 Hz`) | `>= 30 Hz` | CalculiX FEA (`R10`, `C69`/`C71`) |
| `ElbowHarmonicHousing` (`P6`) steady thermal FEA | `60.0 °C` peak (`35 °C` ambient) | `<= 70 °C` | CalculiX FEA (`R11`, `C63`) |
| Additional converged static FEA (`P1, P2, P3, P4`) | `SF = 73` (`P1`), `58.12` (`P2`), `254.92` (`P3`), `75.12` (`P4`) | `SF >= 2.0` | CalculiX FEA (`C95`, `C97`–`C99`) |

![6-Axis Robot Arm Front View](RobotArm_front.png)

## Hardware & Bill of Materials

### Machined / Made Parts (`15` bodies)
| ID | Part | Qty | Material | Process / Notes |
| :--- | :--- | :---: | :--- | :--- |
| `P1` | `Baseplate` | 1 | 6061-T6 aluminum | CNC milling (`150 × 150 × 16 mm`, `4× M6` on `120 × 120 mm`, `3.5 mm` chamfer) |
| `P2` | `J1BearingCollar` | 1 | 6061-T6 aluminum | CNC turning & milling (stepped `6810-2RS` outer-race clamp) |
| `P3` | `WaistTurret` | 1 | 6061-T6 aluminum | CNC milling (`J1` spindle + `J2` dual clevis, `44 mm` gap, Type III hard anodize + PTFE bores) |
| `P4` | `ShoulderMotorHousing` | 1 | 6061-T6 aluminum | CNC turning & milling (`J2` NEMA 23 strain-wave cartridge housing) |
| `P5` | `LowerArm` | 1 | 6061-T6 aluminum | CNC milling (`180 mm` J2–J3 link, `12 mm` pocketed ribs/cable channels, `J3` fork) |
| `P6` | `ElbowHarmonicHousing` | 1 | 6061-T6 aluminum | CNC turning & milling (`J3` trunnion hub + harmonic cartridge cavity) |
| `P7` | `Forearm` | 1 | 6061-T6 aluminum | CNC milling (`160 mm` J3–J5 tapered loft + `J4` bore) |
| `P8` | `WristYokeJ4` | 1 | 6061-T6 aluminum | CNC milling (`J4` rotary spigot + `J5` pitch clevis) |
| `P9` | `WristPitchJ5` | 1 | 6061-T6 aluminum | CNC milling (`J5` pitch trunnion + `J6` housing) |
| `P10` | `ToolFlangeJ6` | 1 | 6061-T6 aluminum | CNC turning & milling (`ISO 9409-1-31.5-4-M5`, `Ø20` pilot boss) |
| `P11` | `GripperBody` | 1 | 6061-T6 aluminum | CNC milling (`30 N` parallel jaw body + guide slots, Type III hard anodize + PTFE) |
| `P12` | `GripperFingerL` | 1 | 6061-T6 aluminum | CNC milling (left parallel jaw finger with `1.0 mm` pad recess) |
| `P13` | `GripperFingerR` | 1 | 6061-T6 aluminum | CNC milling (right parallel jaw finger with `1.0 mm` pad recess) |
| `P14` | `GripPadL` | 1 | TPU 85A elastomer | Urethane casting / CNC trim (bonded left grip pad, `μ >= 0.4`) |
| `P15` | `GripPadR` | 1 | TPU 85A elastomer | Urethane casting / CNC trim (bonded right grip pad, `μ >= 0.4`) |

### Bought Actuators, Bearings & Fasteners (`10` line items, `34` instances)
| ID | Designation | Qty | Interface / Location |
| :--- | :--- | :---: | :--- |
| `P16` | ISO 4762 `M6×20`, class 10.9, black oxide | 4 | Benchtop mounting through `P1` (`BaseMountScrew_1..4`) |
| `P17` | ISO 4762 `M4×12`, class 8.8, black oxide | 6 | `P2` collar to `P1` baseplate (`I1`, `CollarScrew_1..6`) |
| `P18` | `6810-2RS` deep-groove ball bearing (`50×65×7 mm`), 52100 steel | 1 | `J1` waist rotary bearing (`I2`, `I3`, `J1Bearing`) |
| `P19` | ISO 4762 `M4×12`, class 8.8, black oxide | 4 | `P4` shoulder housing to `P3` (`I4`, `ShoulderCapScrew_1..4`) |
| `P20` | Precision shaft `Ø20 g6 × 72 mm`, 4140 Q&T steel (ISO 2338) | 1 | `J2` shoulder pivot shaft (`I5`, `I6`, `ShoulderPivotShaft`) |
| `P21` | ISO 4762 `M3×10`, class 8.8, black oxide | 8 | `P7` forearm to `P6` elbow flange (`I10`, `ElbowFlangeScrew_1..8`) |
| `P22` | ISO 4762 `M5×16`, class 10.9, black oxide | 4 | `P11` gripper to `P10` ISO tool flange (`I14`, `ToolFlangeScrew_1..4`) |
| `P23` | ISO 4762 `M3×8`, class 8.8, black oxide | 4 | `P12`/`P13` fingers to `P11` (`I16`, `I17`, `GripperFingerScrew_1..4`) |
| `P24` | NEMA 23 BLDC + 50:1 strain-wave cartridge (`54×34 mm`, `>= 12 N·m`) | 1 | `J2` shoulder drive inside `P4` (`I7`, `J2ActuatorCartridge`) |
| `P25` | `CSF-17-50-2XH` strain-wave gearset + pancake BLDC (`44×44 mm`, `>= 8 N·m`) | 1 | `J3` elbow drive inside `P6` (`I9`, `J3HarmonicCartridge`) |

## FreeCAD Assembly Structure & Repository Layout

```text
6-Axis Robot Arm/
├── README.md           # Project overview, specs, BOM, and reproduction guide
├── RobotArm.FCStd      # Master FreeCAD 1.1.4 parametric assembly (49 parts + Params + J2SweepAssembly)
├── RobotArm.step       # Exported STEP AP214/AP203 solid assembly (all 49 parts)
├── RobotArm.stl        # Exported STL mesh of the 49-part assembly
├── RobotArm_iso.png    # Isometric assembly render
├── RobotArm_front.png  # Front elevation assembly render
├── STATUS.md           # Full engineering ledger, check log, and open validation items
├── FORGE.md            # Project engineering notes & FEA gotchas
├── .gitignore          # Ignores FreeCAD backup files (*.FCBak, *.FCStd1, *.FCStd[0-9])
└── sim_forge_twin/     # Verified URDF & Gazebo Jetty (SDF 1.11) digital twin, PID controllers, meshes, and demo media
```

Inside `RobotArm.FCStd`:
- **`Params` (`Spreadsheet::Sheet`)**: Single source of truth for link lengths (`L_lower = 180 mm`, `L_fore = 160 mm`, `L_wrist = 52 mm`, `grip_len = 66.5 mm`), joint coordinates (`j2_z = 112 mm`, `j3_x = -46.59 mm`, `j3_z = 285.87 mm`, `j5_x = 113.41 mm`), nominal pose (`theta2_deg = 15°`), and base/collar bolt circles.
- **Part Bodies (`19` `PartDesign::Body` objects) & Fasteners (`30` `Part::Feature` objects)**: Positioned parametrically in world coordinates across `J1`–`J6` with zero interference (`C92`).
- **`J2SweepAssembly` (`Assembly::AssemblyObject`)**: Links `WaistTurret001` (grounded) and `LowerArm001` on `Revolute` joint `J2` (`-45°` to `+45°`) used to verify collision-free shoulder articulation (`C88`/`C96`).

### Opening & Reproducing
1. Open `RobotArm.FCStd` in **FreeCAD 1.1+** (or inspect `RobotArm.step` in any CAD tool).
2. Edit key dimensions in the `Params` spreadsheet and recompute (`Ctrl+R`) to update dependent link coordinates and features.
3. Keep `J2SweepAssembly` excluded when exporting `RobotArm.step` or `RobotArm.stl` so `WaistTurret001` and `LowerArm001` links are not duplicated alongside the base bodies.

## URDF & Gazebo Jetty Digital Twin (`sim_forge_twin/`)

A verified simulation twin generated directly from `RobotArm.FCStd` (49 physical parts, excluding `J2SweepAssembly` links) lives in [sim_forge_twin/](sim_forge_twin/README.md):

- **Models & World:** Full 9-link [URDF](sim_forge_twin/urdf/robot_arm.urdf), Gazebo Jetty **SDF 1.11** [model](sim_forge_twin/sdf/robot_arm.sdf), and DART physics [world](sim_forge_twin/sdf/robot_arm_world.sdf) with exact CAD inertials and per-link visual/convex-hull collision STL meshes (`meshes/visual/`, `meshes/collision/`).
- **PID Controllers:** All 8 joints (`joint_1`–`joint_6`, `gripper_left_joint`, `gripper_right_joint`) are driven by `gz-sim-joint-position-controller-system` plugins on `/robot_arm/<joint>/cmd_pos`, alongside a `ros2_control` stub in [config/controllers.yaml](sim_forge_twin/config/controllers.yaml).
- **Demo Media & Captures:** Joint sweep demo in [gazebo_arm_demo.gif](sim_forge_twin/gazebo_arm_demo.gif) and [gazebo_arm_demo.mp4](sim_forge_twin/gazebo_arm_demo.mp4), plus PID-held and passive drop verification screenshots (`gazebo_iso_held.png`, `gazebo_side_held.png`, `gazebo_iso.png`, `gazebo_side.png`).

![Gazebo Jetty Joint Sweep Demo](sim_forge_twin/gazebo_arm_demo.gif)

## Open Validation & Limitations (`STATUS.md`)

> [!NOTE]
> See [STATUS.md](STATUS.md) for the complete validation ledger. Although `R1`–`R13` pass on the current model, this design is **not production-released** until the remaining items below are resolved and reviewed by a qualified engineer.

- **Unconverged sharp-corner FEA runs**: `L4` (`LowerArm` 52g impact, `C67`, `0.214 mm` deflection) and `L10` (`ElbowHarmonicHousing` static load, `C100`, `2.04 MPa` / `SF 135.31` at `Face9`) did not pass mesh-convergence checks at un-filleted internal step corners.
- **Thermal clamping artifact (`C63`/`C64`)**: `ElbowHarmonicHousing` steady-state thermal FEA met the `60.0 °C` temperature limit (`R11`), but reported `139.62 MPa` (`SF 1.98`) thermal stress because both opposing trunnions were fixed simultaneously, blocking free axial expansion across the `1.0 mm` clevis clearance.
- **Unplanned per-part exposure cases & test freeze**: `test_team` (`353` map cells) was skipped, and per-part `load` (`P7`–`P15`), `vibration`/coupled modal, `heat` (`P3`–`P5`, `P7`–`P9`), `impact` (`P1`, `P3`, `P6`–`P15`), and `cycles` (`P3`, `P6`–`P13`) cases remain open in `STATUS.md`.
- **Open high risks & required physical tests**: `A6` (current-limiting wording update) awaits confirmation, and high risks `K7` (10k-cycle wear/galling) and `K8` (52g collision/overload/pinch) require physical bench tests `UT1` (10,000 reversing cycles with `500 g` payload) and `UT2` (`0.7 m/s` rigid-stop impact with driver current limit active) before production.
