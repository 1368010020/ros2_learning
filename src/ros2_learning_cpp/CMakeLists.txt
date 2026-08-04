cmake_minimum_required(VERSION 3.16)
project(ros2_learning_cpp)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(lifecycle_msgs REQUIRED)
find_package(diagnostic_updater REQUIRED)
find_package(diagnostic_msgs REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(std_msgs REQUIRED)
find_package(example_interfaces REQUIRED)
find_package(ros2_learning_interfaces REQUIRED)

add_executable(publisher_member_function src/publisher_member_function.cpp)
ament_target_dependencies(publisher_member_function rclcpp std_msgs)

add_executable(subscriber_member_function src/subscriber_member_function.cpp)
ament_target_dependencies(subscriber_member_function rclcpp std_msgs)

add_executable(service_server src/service_server.cpp)
ament_target_dependencies(service_server rclcpp example_interfaces)

add_executable(service_client src/service_client.cpp)
ament_target_dependencies(service_client rclcpp example_interfaces)

# Built as shared libraries (rather than plain executables) so they can be
# loaded as pluginlib components into a shared process -- see
# robot_arm_composed_launch.py. rclcpp_components_register_node() also
# generates the standalone `robot_arm_node` / `robot_arm_monitor`
# executables used everywhere else in this project, so `ros2 run` usage is
# unchanged either way.
add_library(robot_arm_node_component SHARED src/robot_arm_node.cpp)
target_include_directories(robot_arm_node_component PRIVATE include)
ament_target_dependencies(robot_arm_node_component
  rclcpp
  rclcpp_action
  rclcpp_lifecycle
  lifecycle_msgs
  diagnostic_updater
  diagnostic_msgs
  rclcpp_components
  example_interfaces
  ros2_learning_interfaces
)
rclcpp_components_register_node(robot_arm_node_component
  PLUGIN "ros2_learning_cpp::RobotArmNode"
  EXECUTABLE robot_arm_node
)

add_library(robot_arm_monitor_component SHARED src/robot_arm_monitor.cpp)
target_include_directories(robot_arm_monitor_component PRIVATE include)
ament_target_dependencies(robot_arm_monitor_component
  rclcpp
  diagnostic_msgs
  rclcpp_components
  ros2_learning_interfaces
)
rclcpp_components_register_node(robot_arm_monitor_component
  PLUGIN "ros2_learning_cpp::RobotArmMonitor"
  EXECUTABLE robot_arm_monitor
)

add_executable(robot_arm_client src/robot_arm_client.cpp)
ament_target_dependencies(robot_arm_client rclcpp rclcpp_action ros2_learning_interfaces)

install(TARGETS
  publisher_member_function
  subscriber_member_function
  service_server
  service_client
  robot_arm_client
  DESTINATION lib/${PROJECT_NAME}
)

install(TARGETS
  robot_arm_node_component
  robot_arm_monitor_component
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
)

install(DIRECTORY include/
  DESTINATION include
)

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  find_package(launch_testing_ament_cmake REQUIRED)

  ament_add_gtest(test_arm_motion test/test_arm_motion.cpp)
  target_include_directories(test_arm_motion PRIVATE include)

  add_launch_test(test/test_move_arm_launch.py)
endif()

ament_package()
