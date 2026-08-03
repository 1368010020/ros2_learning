cmake_minimum_required(VERSION 3.16)
project(ros2_learning_interfaces)

find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(std_msgs REQUIRED)
find_package(action_msgs REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/ArmStatus.msg"
  "msg/ArmWarning.msg"
  "action/MoveArm.action"
  DEPENDENCIES std_msgs action_msgs
)

ament_package()
