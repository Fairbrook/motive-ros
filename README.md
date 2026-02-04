# Motive Ros

This is a simple ros2 node that creates a udp server expecting to receive 10 32 bit floats in raw (without any kind of packaging or serialization).

This is a complement of [Motive UDP](http://github.com/fairbrook/motive-udp) which sends the position and attitude information from and optitrack system

### Requirements

- ROS2 Humble

### How to install

```bash
mkdir -p ws/src
cd ws
git clone http://github.com/fairbrook/motive-ros src/motive-ros
colcon build
```

### How to use

```bash
source ./install/local_setup.bash
ros2 run motive_ros udp_bridge
```

### Topics
|Name|Type|Decription|
|--|-|-|
|/drone/pose |geometry_msgs/PoseStamped| The current position and attitude|
