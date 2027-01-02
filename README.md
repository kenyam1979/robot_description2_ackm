# robot_description2_ackm

This package provides the TT02 Ackermann robot model and launch files for
Gazebo Sim, RViz, and SLAM Toolbox.

## Folder

```text
.
├── .gitignore
├── CMakeLists.txt
├── README.md
├── config
│   ├── ekf.yaml                        # EKF configuration for odometry
│   ├── gz_server.config                # Gazebo Sim systems, including LiDAR support
│   ├── mapper_params_online_async.yaml # SLAM Toolbox configuration
│   └── ros_gz_bridge.yaml              # ROS 2 and Gazebo Sim topic bridge
├── launch
│   ├── display.launch.py               # Standalone RViz launch
│   ├── online_async.launch.py          # SLAM launch
│   └── test_ign.launch.py              # TT02 in Gazebo Sim with the Bookstore world
├── package.xml
├── rviz
│   └── nav2_default_view.rviz           # RViz display configuration
└── src
    ├── description
    │   ├── tt02.urdf.xacro             # TT02 simulation model and Gazebo plugins
    │   └── tt02.xacro                  # TT02 body, joints, and LiDAR
    └── drive_deadband.cpp              # Gazebo velocity command deadband
```

## Run

Source the workspace and launch the simulation:

```bash
source /workspace/install/setup.bash
ros2 launch robot_description2_ackm test_ign.launch.py
```

This starts Gazebo Sim with the AWS RoboMaker Bookstore world, spawns the TT02,
and opens RViz.

## Drivetrain assumptions

### Reference specifications

| Item | Reference value |
| --- | --- |
| Chassis | Tamiya First Try RC Kit (TT-02, item 57986) |
| Drivetrain and stock gear ratio | Shaft-driven 4WD, 8.27:1 |
| Tire diameter and wheelbase | 67 mm and 257 mm |
| Motor and supply used for estimates | Mabuchi RS-540SH as a proxy for the kit's 540-type motor, at 7.2 V |
| Motor at recommended load | 14,400 rpm at 19.6 mN·m |
| Motor at no load | 15,800 rpm |

Sources: [Tamiya kit specifications](https://www.tamiya.com/japan/products/57986/index.html) and [Mabuchi motor specifications](https://www.mabuchi-motor.co.jp/motorize/branch/motor/).

### Gazebo model settings

| Setting | Value |
| --- | --- |
| Driven wheels | All four |
| Tire radius | 33.5 mm |
| Wheel rotation limit | 200 rad/s |
| Wheelbase and kingpin spacing | 260 mm and 156 mm |
| Ackermann `steering_limit` | 0.275 rad |
| Front steering joint limits | ±0.30 rad |
| Linear command deadband | 0.10 m/s |

- Commands on Gazebo's `/cmd_vel` with `abs(linear.x) < 0.10 m/s` become a zero twist. Commands at or above the threshold pass through to Ackermann steering. This applies to Nav2 and teleoperation.
- The deadband is an initial assumption. Adjust it with the `deadband_linear_velocity` argument in `tt02.urdf.xacro`.
- The model uses joint effort limits. It does not simulate a motor torque curve or front and rear differentials. Nav2's linear and angular velocity limits are configured separately.

### Estimates and simulation checks

| Quantity | Result | Basis |
| --- | --- | --- |
| Wheel speed at recommended motor load | About 182 rad/s (22 km/h) | Stock gear ratio and tire size, with no slip |
| Wheel torque at recommended motor load | About 0.041 N·m per wheel | Equal torque split across four wheels, with no drivetrain losses |
| Minimum commanded turning radius | About 0.96 m | `wheel_base / sin(steering_limit)` with 0.26 m and 0.275 rad |
| Prior low-speed turning radius | About 0.61 m left, 0.55 m right | Wheel odometry estimate with the previous 0.50 rad limit; not representative of the updated limit |

- The torque estimate is a reference for calibration. The model's joint effort limits are configured separately.
- The 0.275 rad plugin limit is selected to match the reported approximately 0.96 m radius. The resulting trajectory still needs a repeatable Gazebo measurement.
- The stock kit's maximum steering angle, the ground-truth trajectory in Gazebo, and turning at 5 km/h remain unverified.

Radius calculation: [Gazebo Sim 8 AckermannSteering implementation](https://raw.githubusercontent.com/gazebosim/gz-sim/gz-sim8/src/systems/ackermann_steering/AckermannSteering.cc).
