# 6-Axis Robot Arm — URDF & Gazebo Jetty (SDF 1.11) Digital Twin

Generated directly from [RobotArm.FCStd](../RobotArm.FCStd) (49 physical parts, excluding `J2SweepAssembly` links) using Forge's built-in FreeCAD and Gazebo Jetty tools. `RobotArm.FCStd` was not modified.

## Active PID-Held Verification & Joint Sweep Demo

All 8 joints (`joint_1`–`joint_6`, `gripper_left_joint`, `gripper_right_joint`) are equipped with `gz-sim-joint-position-controller-system` plugins in [sdf/robot_arm.sdf](sdf/robot_arm.sdf) listening on `/robot_arm/<joint>/cmd_pos` (`gz.msgs.Double`).

| Held Isometric (`gazebo_iso_held.png`) | Held Side (`gazebo_side_held.png`) |
| --- | --- |
| ![Held Iso](gazebo_iso_held.png) | ![Held Side](gazebo_side_held.png) |

![Gazebo Jetty Joint Sweep Demo](gazebo_arm_demo.gif)

- Video version: [gazebo_arm_demo.mp4](gazebo_arm_demo.mp4) (H.264 `yuv420p`, 56 frames @ 11 fps)

| Joint | Topic | Kp | Ki | Kd | Cmd Limit |
| --- | --- | ---: | ---: | ---: | --- |
| `joint_1` | `/robot_arm/joint_1/cmd_pos` | 120.0 | 0.5 | 12.0 | `[-15.0, 15.0]` N·m |
| `joint_2` | `/robot_arm/joint_2/cmd_pos` | 200.0 | 5.0 | 20.0 | `[-12.0, 12.0]` N·m |
| `joint_3` | `/robot_arm/joint_3/cmd_pos` | 150.0 | 5.0 | 15.0 | `[-8.0, 8.0]` N·m |
| `joint_4` | `/robot_arm/joint_4/cmd_pos` | 40.0 | 0.5 | 4.0 | `[-4.0, 4.0]` N·m |
| `joint_5` | `/robot_arm/joint_5/cmd_pos` | 40.0 | 0.5 | 4.0 | `[-4.0, 4.0]` N·m |
| `joint_6` | `/robot_arm/joint_6/cmd_pos` | 25.0 | 0.2 | 2.5 | `[-2.5, 2.5]` N·m |
| `gripper_left_joint` | `/robot_arm/gripper_left_joint/cmd_pos` | 200.0 | 2.0 | 20.0 | `[-30.0, 30.0]` N |
| `gripper_right_joint` | `/robot_arm/gripper_right_joint/cmd_pos` | 200.0 | 2.0 | 20.0 | `[-30.0, 30.0]` N |

## Passive Drop Verification (Baseline)

| Isometric View (`gazebo_iso.png`) | Side View (`gazebo_side.png`) |
| --- | --- |
| ![Gazebo Iso](gazebo_iso.png) | ![Gazebo Side](gazebo_side.png) |

> **Physics note:** In the passive DART physics check (`max_step_size=0.001 s`, `-9.81 m/s²` gravity, no position controller enabled), the base remained anchored at `(0, 0, 0)` while `j3_link` swung downward cleanly under gravity around `joint_3`, confirming correct kinematic frames, joint axes, and mass properties.

## Directory Layout

- `urdf/robot_arm.urdf` — Full 9-link URDF with 6 revolute joints (`joint_1`–`joint_6`), parallel gripper (`gripper_left_joint` + `gripper_right_joint` with `<mimic>`), exact CAD inertials, visual/convex collision STLs, and `<ros2_control>` (`mock_components/GenericSystem`) stub.
- `sdf/robot_arm.sdf` — Gazebo Jetty SDF 1.11 model with `gz-sim-joint-state-publisher-system` plugin.
- `sdf/robot_arm_world.sdf` — Gazebo Jetty world with DART (`1 ms`), gravity, directional sun, ground plane, `Physics`, `UserCommands`, `SceneBroadcaster`, and `Sensors` (`ogre2`).
- `config/controllers.yaml` — `ros2_control` controller manager stub (`joint_state_broadcaster`, `arm_trajectory_controller`, `gripper_controller`).
- `meshes/visual/*.stl` — Per-link visual meshes (metres, link-local frame).
- `meshes/collision/*_col.stl` — Per-link convex hull collision meshes (`scipy.spatial.ConvexHull`, metres).
- `robot_arm_meta.json` — Raw CAD mass, CoM, inertia tensor, and part mapping metadata.

## Link Inertials & Mesh Summary (Total Mass: 4.5011 kg)

| Link | Mass (kg) | CoM [x, y, z] (m) | Visual Tris | Collision Tris | Ixx, Iyy, Izz (kg·m²) |
| --- | ---: | --- | ---: | --- | --- |
| `base_link` | 1.3119 | `[0.0, 0.0, 0.011667]` | 9076 | 420 (convex_hull) | `2.15e-03`, `2.15e-03`, `4.12e-03` |
| `j1_link` | 1.1696 | `[-0.000482, -0.018469, 0.067533]` | 5832 | 438 (convex_hull) | `2.44e-03`, `1.62e-03`, `1.51e-03` |
| `j2_link` | 0.8413 | `[-0.016687, 0.0, 0.062637]` | 2380 | 228 (convex_hull) | `3.22e-03`, `3.24e-03`, `5.67e-04` |
| `j3_link` | 0.6571 | `[0.017555, 0.0, 0.0]` | 8876 | 404 (convex_hull) | `2.17e-04`, `5.71e-04`, `5.99e-04` |
| `j4_link` | 0.1622 | `[0.02167, -0.0, -0.0]` | 922 | 308 (convex_hull) | `3.52e-05`, `8.99e-05`, `9.99e-05` |
| `j5_link` | 0.1082 | `[0.01217, -0.0, 0.0]` | 734 | 316 (convex_hull) | `1.63e-05`, `3.01e-05`, `3.08e-05` |
| `j6_link` | 0.2171 | `[0.008178, -0.0, -0.0]` | 5160 | 296 (convex_hull) | `6.51e-05`, `6.40e-05`, `8.24e-05` |
| `gripper_left_link` | 0.0169 | `[0.014813, 0.017849, -0.0]` | 1672 | 176 (convex_hull) | `5.87e-07`, `2.07e-06`, `1.78e-06` |
| `gripper_right_link` | 0.0169 | `[0.014813, -0.017849, -0.0]` | 1672 | 176 (convex_hull) | `5.87e-07`, `2.07e-06`, `1.78e-06` |

## Joints

| Joint | Type | Parent → Child | Axis | Limits | Effort | Velocity |
| --- | --- | --- | --- | --- | ---: | ---: |
| `joint_1` | revolute | `base_link` → `j1_link` | `+Z` | `[-π, π]` rad | 15.0 N·m | 1.57 rad/s |
| `joint_2` | revolute | `j1_link` → `j2_link` | `+Y` | `[-0.785, 0.785]` rad | 12.0 N·m | 1.57 rad/s |
| `joint_3` | revolute | `j2_link` → `j3_link` | `+Y` | `[-2.356, 2.356]` rad | 8.0 N·m | 1.57 rad/s |
| `joint_4` | revolute | `j3_link` → `j4_link` | `+X` | `[-π, π]` rad | 4.0 N·m | 2.09 rad/s |
| `joint_5` | revolute | `j4_link` → `j5_link` | `+Y` | `[-2.094, 2.094]` rad | 4.0 N·m | 2.09 rad/s |
| `joint_6` | revolute | `j5_link` → `j6_link` | `+X` | `[-π, π]` rad | 2.5 N·m | 2.09 rad/s |
| `gripper_left_joint` | prismatic | `j6_link` → `gripper_left_link` | `+Y` | `[0.0, 0.010]` m | 30.0 N | 0.05 m/s |
| `gripper_right_joint` | prismatic (mimic) | `j6_link` → `gripper_right_link` | `-Y` | `[0.0, 0.010]` m | 30.0 N | 0.05 m/s |
