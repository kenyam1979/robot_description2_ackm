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
    └── description
        ├── tt02.urdf.xacro             # TT02 simulation model and Gazebo plugins
        └── tt02.xacro                  # TT02 body, joints, and LiDAR
```

## Run

Source the workspace and launch the simulation:

```bash
source /workspace/install/setup.bash
ros2 launch robot_description2_ackm test_ign.launch.py
```

This starts Gazebo Sim with the AWS RoboMaker Bookstore world, spawns the TT02,
and opens RViz.
