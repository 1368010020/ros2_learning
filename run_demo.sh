#!/bin/bash
set -e

if [ ! -f install/setup.bash ]; then
  echo "Please build the workspace first with ./build.sh" >&2
  exit 1
fi

source install/setup.bash

type="$1"
case "$type" in
  pubsub)
    ros2 launch ros2_learning_bringup learning_launch.py
    ;;
  service)
    ros2 launch ros2_learning_bringup service_launch.py
    ;;
  robot_arm)
    ros2 launch ros2_learning_bringup robot_arm_launch.py
    ;;
  robot_arm_monitor)
    ros2 launch ros2_learning_bringup robot_arm_monitor_launch.py
    ;;
  gazebo_arm)
    ros2 launch ros2_learning_bringup gazebo_arm_launch.py
    ;;
  robot_arm_composed)
    ros2 launch ros2_learning_bringup robot_arm_composed_launch.py
    ;;
  *)
    echo "Usage: $0 {pubsub|service|robot_arm|robot_arm_monitor|gazebo_arm|robot_arm_composed}"
    echo "  pubsub              - start the publisher and subscriber demo"
    echo "  service             - start the AddTwoInts service demo"
    echo "  robot_arm           - start the simulated robot arm status demo"
    echo "  robot_arm_monitor   - start the robot arm demo with the monitor node"
    echo "  gazebo_arm          - simulate the arm's physics in headless Gazebo"
    echo "  robot_arm_composed  - run robot_arm_node + monitor as components in one process"
    exit 1
    ;;
 esac
