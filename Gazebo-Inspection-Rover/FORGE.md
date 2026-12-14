# FORGE.md

<!-- What Forge remembers about this project, loaded into every chat here. Edit it freely: keep one fact per bullet, under these headings. -->

## Goal

## Requirements and constraints

## Parts

## Decisions
- Pure Gazebo, no ROS: autonomy is a gz-sim system plugin (rover_ws/src/inspection_patrol → InspectionPatrol.dll, plus ShuttleMover), loaded by name from rover_ws/install/lib (run_patrol.bat sets GZ_SIM_SYSTEM_PLUGIN_PATH); run_patrol.bat runs it. Saved run (inspection_output/): 5/5 stations, 2 reroutes, 0 recoveries, parked 0.118 m from start.

## Rules

## Gotchas
- Skid-steer rover in Gazebo Jetty barely pivots with isotropic wheel friction (achieved 0.025 of 0.2 rad/s); fixed with wheel <fdir1>0 0 1</fdir1> (axle, collision frame), mu 0.15 lateral, mu2 1.0 rolling.

## Plan
