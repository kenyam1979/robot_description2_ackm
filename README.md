
# robot_discription

This includes robot's URDF, config and launch files.

## Folder

```
.
│
├── config
│   ├── ekf.yaml                            # EKF config for localization
│   ├── mapper_params_online_async.yaml     # SLAM config
│   └── ros_gz_bridge.yaml                  # Bridge config for Gazebo Ingition (Fortress)
│
├── launch
│   ├── display.launch.py                   # Rviz2 launch
│   ├── online_async.launch.py              # SLAM launch
│   ├── robot.launch.py                     # Robot TF publish
│   ├── test_ign.launch.py                  # TT02 in Gazebo Sim with the Bookstore world
│   └── test.launch.py                      # Gazebo Classic launch
│
├── rviz
│   └── nav2_default_view.rviz              # RViz2 config for navigation
│
├── src
│   └── description
│       ├── robot_description.urdf          # Robot definition for Gazebo Classic
│       ├── tt02.urdf.xacro                  # TT02 simulation model
│       └── tt02.xacro                       # TT02 body and joints
│
├── world
│   └── map.sdf                             # Map for Gazebo Classic
│
├── CMakeLists.txt
├── package.xml
└── README.md
```

## Run

Source the workspace and launch the simulation:

```bash
source /workspace/install/setup.bash
ros2 launch robot_description2_ackm test_ign.launch.py
```

This starts Gazebo Sim with the AWS RoboMaker Bookstore world, spawns the TT02,
and opens RViz.
