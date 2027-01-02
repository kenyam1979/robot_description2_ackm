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

The model uses the [Tamiya First Try RC Kit (TT-02, item 57986)](https://www.tamiya.com/japan/products/57986/index.html)
as its reference: shaft-driven 4WD, an 8.27:1 gear ratio, and 67 mm tires.
The estimates use a 7.2 V battery and a
[Mabuchi RS-540SH](https://www.mabuchi-motor.co.jp/motorize/branch/motor/) as a
reference for the kit's 540-type motor. Mabuchi lists 14,400 rpm at a
recommended load of 19.6 mN·m and 15,800 rpm with no load.

The Gazebo model drives all four wheels, uses a tire radius of 33.5 mm,
and limits wheel rotation to 200 rad/s. The reference motor data and gear
ratio give about 182 rad/s at the recommended load, equivalent to 22 km/h
without tire slip. The theoretical wheel torque at that load is about
0.041 N·m per wheel with equal torque distribution and no drivetrain losses.
This estimate is documented for calibration. The simulation keeps its
existing joint effort limits and does not model a motor torque curve or
front and rear differentials. Nav2's speed settings are separate.

The Gazebo drive deadband converts commands with an absolute forward speed
below 0.10 m/s to a zero twist. Commands at or above the threshold pass
through to Ackermann steering. The threshold is an assumed starting value
and can be changed with the `deadband_linear_velocity` argument in
`tt02.urdf.xacro`. The filter applies to Gazebo's `/cmd_vel` input, including
commands from Nav2 and teleoperation.

### Steering geometry

The stock TT-02 wheelbase is 257 mm. The Gazebo model uses a 260 mm
wheelbase and a 156 mm kingpin spacing. The Ackermann plugin's
`steering_limit` is 0.50 rad, and the front steering joints are limited to
±0.55 rad. These are simulation settings. The kit's maximum steering angle
has not been verified.

[Gazebo Sim 8's Ackermann plugin](https://raw.githubusercontent.com/gazebosim/gz-sim/gz-sim8/src/systems/ackermann_steering/AckermannSteering.cc)
computes the minimum commanded turning radius as
`wheel_base / sin(steering_limit)`, or about 0.54 m with these settings.
At a commanded forward speed of 0.26 m/s, wheel odometry gave radius
estimates of about 0.61 m in a left turn and 0.55 m in a right turn.
The ground-truth trajectory and turning performance at 5 km/h have not
been verified. Nav2's linear and angular velocity limits are configured
separately.
