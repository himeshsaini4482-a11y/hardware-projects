# Autonomous Industrial Inspection Rover (Gazebo Jetty)

A four-wheel skid-steer rover patrols a 30 × 20 m warehouse. It visits five inspection stations, stops facing each asset, captures a camera frame, and returns to its parking pad. Obstacles are only known once the LiDAR has seen them, so the rover replans around a pallet barrier and a moving shuttle cart as it goes.

It is pure Gazebo with no ROS. The autonomy is a custom gz-sim system plugin that runs inside the simulation server, so there is no external control loop.

**Simulation only.** Nothing here has been built as hardware.

## What's here

| Path | Contents |
| --- | --- |
| [`warehouse.sdf`](./warehouse.sdf) | The world: walls, 8 storage racks, pallet barrier, clutter, electrical panel, shuttle cart, the rover and its 5 stations, plus GUI camera panels |
| [`models/inspection_rover/`](./models/inspection_rover) | Rover: 0.60 × 0.40 m chassis, DiffDrive, 360° 2D LiDAR (720 samples, 12 m, 10 Hz), 640 × 480 RGB camera, IMU (100 Hz), status beacon |
| [`models/storage_rack/`](./models/storage_rack) | Pallet rack, 5.0 × 1.0 × 2.4 m, loaded with cartons and pallets |
| [`rover_ws/src/inspection_patrol/`](./rover_ws/src/inspection_patrol) | Plugin source (C++17, CMake, no ROS dependencies) |
| [`run_patrol.bat`](./run_patrol.bat) | Sets the model and plugin paths and starts the world |
| [`inspection_output/`](./inspection_output) | Results of a saved run: mission log, trajectory CSV, five camera frames |

## How the autonomy works

`InspectionPatrol.dll` holds two systems:

- **`inspection::InspectionPatrol`**, attached to the rover:
  - Reads the LiDAR, camera, IMU and DiffDrive odometry over Gazebo Transport.
  - Builds a log-odds occupancy grid from the LiDAR (32 × 22 m at 0.1 m resolution).
  - Plans with A* on an inflated cost map and replans at 2 Hz. When the route ahead is blocked, it takes an alternative route.
  - Follows the path with pure pursuit, behind a LiDAR safety layer, and runs a recovery routine when stuck.
  - Moves through the states Startup → Navigate → Align → Inspect → … → Dock → Done.
  - Publishes `gz.msgs.Twist` to DiffDrive and status on `/rover/status`, and colours the status beacon through the world's `visual_config` service.
- **`inspection::ShuttleMover`**, attached to the shuttle cart: moves it back and forth along waypoints at 0.5 m/s.

The stations, speeds, map size and inspection time are set as plugin parameters in `warehouse.sdf`.

## Build and run (Windows)

Needs Gazebo Jetty (gz-sim 10), CMake, a C++17 compiler (MSVC) and colcon, with the Gazebo environment active in the terminal.

```bat
cd rover_ws
colcon build
cd ..
run_patrol.bat
```

`run_patrol.bat` adds `models\` to `GZ_SIM_RESOURCE_PATH` and `rover_ws\install\lib` to `GZ_SIM_SYSTEM_PLUGIN_PATH`, then runs `gz sim -r warehouse.sdf`. The patrol starts 3 s after the world does. The results are written to `inspection_output\`: `mission_log.txt`, `trajectory.csv` (pose, odometry, state, commands and LiDAR clearance about every 0.5 s) and one PPM frame per station.

## Results of the saved run

From [`inspection_output/mission_log.txt`](./inspection_output/mission_log.txt):

| Metric | Value |
| --- | --- |
| Stations inspected | 5 / 5 |
| Reroutes (route blocked by LiDAR) | 2 |
| Stuck recoveries | 0 |
| Distance driven | 119.8 m |
| Mission time | 163.6 s |
| Final parking error | 0.118 m, 3.2° |
| Station arrival error | 0.23 to 0.25 m |

| Station | Frame |
| --- | --- |
| S1 rack N2, front | ![S1](./inspection_output/inspection_S1_rack_N2_front.png) |
| S2 rack N4, rear | ![S2](./inspection_output/inspection_S2_rack_N4_rear.png) |
| S3 rack S3, front | ![S3](./inspection_output/inspection_S3_rack_S3_front.png) |
| S4 rack S1, rear | ![S4](./inspection_output/inspection_S4_rack_S1_rear.png) |
| S5 electrical panel | ![S5](./inspection_output/inspection_S5_electrical_panel.png) |

The plugin saves frames as PPM. The ones here were converted to PNG so GitHub can display them.

## Gotcha: skid-steer turning in Gazebo Jetty

With the same friction in every direction, the skid-steer rover barely turned on the spot: it reached 0.025 of a commanded 0.2 rad/s. The fix was anisotropic wheel friction: `<fdir1>0 0 1</fdir1>` along the axle in the collision frame, `mu` 0.15 sideways and `mu2` 1.0 for rolling.
