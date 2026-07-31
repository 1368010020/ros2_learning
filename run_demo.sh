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
    ros2 launch ros2_learning_cpp learning_launch.py
    ;;
  service)
    ros2 launch ros2_learning_cpp service_launch.py
    ;;
  robot_arm)
    ros2 launch ros2_learning_cpp robot_arm_launch.py
    ;;
  *)
    echo "Usage: $0 {pubsub|service|robot_arm}"
    echo "  pubsub    - start the publisher and subscriber demo"
    echo "  service   - start the AddTwoInts service demo"
    echo "  robot_arm - start the simulated robot arm status demo"
    exit 1
    ;;
 esac
