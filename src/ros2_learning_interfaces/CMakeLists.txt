cmake_minimum_required(VERSION 3.16)
project(ros2_learning_interfaces)

find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(std_msgs REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/ArmStatus.msg"
  "msg/ArmWarning.msg"
  DEPENDENCIES std_msgs
)

ament_package()
