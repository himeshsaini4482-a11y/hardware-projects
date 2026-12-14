@echo off
REM Runs the Autonomous Industrial Inspection Rover in Gazebo Jetty.
REM Needs the Gazebo environment active, and the plugin built once:
REM   cd rover_ws  &&  colcon build
REM The rover starts its patrol 3 s after the world starts. Results go to inspection_output\.
cd /d "%~dp0"
if not exist "%~dp0rover_ws\install\lib\InspectionPatrol.dll" (
  echo InspectionPatrol.dll not found. Build it first:  cd rover_ws ^&^& colcon build
  exit /b 1
)
set GZ_SIM_RESOURCE_PATH=%~dp0models;%GZ_SIM_RESOURCE_PATH%
set GZ_SIM_SYSTEM_PLUGIN_PATH=%~dp0rover_ws\install\lib;%GZ_SIM_SYSTEM_PLUGIN_PATH%
gz sim -r warehouse.sdf
