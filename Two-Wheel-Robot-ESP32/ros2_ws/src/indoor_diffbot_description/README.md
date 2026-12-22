# Provisional indoor differential-drive robot simulation

This is a **primitive-only provisional model**, not exported from FreeCAD and not a fabrication or assembly design. No CAD assembly was available. The ROS 2 package builds; its URDF parses. It includes a 300 g payload, 43 mm wheels, a 160 mm track, a simplified fixed low-friction caster, and estimated masses and inertias. It omits chassis features, guards, fasteners, wiring, motor and battery dynamics, wheel-traction qualification and physical protection. The current drive layout fails the preliminary loaded ramp force screen.

Run `ros2 launch indoor_diffbot_description sim.launch.py` in a sourced workspace. Publish geometry_msgs/msg/Twist to `/cmd_vel`; `/odom`, `/joint_states`, `/tf`, and `/clock` are bridged. The Gazebo DiffDrive plugin applies ideal velocity commands and does not represent the real N20 motor torque/current limits. Commands remain active until replaced; send a zero Twist to stop. This package is for simulation only, not real robot control.

## Initial Gazebo observations (1 ms steps, primitive model)

- 0.3 m/s command, 7.3 s from rest: x = 2.0998 m, y rounded to 0 m; over the next 1.0 s x advanced 0.3000 m. Straight-line simulation met the provisional lateral criterion.
- Initial 19 mm-wide wheel collision cylinders produced approximately 1.135 rad/s for a 1 rad/s command, failing the ±5% criterion. To test a contact-solver artifact, the visual wheels remain 19 mm wide and the joint centers remain 160 mm apart, but the collision cylinders were narrowed to 2 mm at the centerlines. The revised model changed yaw from 1.0065 to 2.0191 rad over 1.0 s, i.e. 1.0126 rad/s. Over 6.283 s the wrapped yaw was 0.0731 rad, with x and y both rounded to 0 m. This passes the stated yaw-rate and center-drift checks for this simplified model only; the narrowed collision proxies are not a validated tire/contact model and cannot be used to establish obstacle clearance, traction or physical performance.
- ROS 2 `/cmd_vel` bridge was exercised: after 1 s simulated from rest at 0.3 m/s, x = 0.2098 m including acceleration; zero Twist then sent.

The payload deck was shifted 20 mm rearward in the provisional URDF after an earlier version pitched by 0.128 rad during stopping. This is not an approved change to the mechanical design. Regenerate the URDF from the actual FreeCAD assembly, use measured masses and inertias, validate the caster and 2 mm wheel collision proxy against real tire contact and motor models, and rerun all checks. Gazebo output does not establish physical ramp capability.
