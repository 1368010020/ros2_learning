// Copyright 2026 ROS2 Learner
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef ROS2_LEARNING_CPP__ROBOT_ARM_MONITOR_HPP_
#define ROS2_LEARNING_CPP__ROBOT_ARM_MONITOR_HPP_

#include "rclcpp/rclcpp.hpp"
#include "diagnostic_msgs/msg/diagnostic_array.hpp"
#include "ros2_learning_interfaces/msg/arm_status.hpp"

namespace ros2_learning_cpp
{

// Split into its own header for the same reason as RobotArmNode: it needs
// to be built into a shared library so it can be loaded as a pluginlib
// component alongside robot_arm_node in the same process -- see
// robot_arm_composed_launch.py.
class RobotArmMonitor : public rclcpp::Node
{
public:
  using ArmStatus = ros2_learning_interfaces::msg::ArmStatus;
  using DiagnosticArray = diagnostic_msgs::msg::DiagnosticArray;

  explicit RobotArmMonitor(const rclcpp::NodeOptions & options);

private:
  void status_callback(const ArmStatus::SharedPtr msg);
  void diagnostics_callback(const DiagnosticArray::SharedPtr msg);

  rclcpp::Subscription<ArmStatus>::SharedPtr status_subscription_;
  rclcpp::Subscription<DiagnosticArray>::SharedPtr diagnostics_subscription_;
};

}  // namespace ros2_learning_cpp

#endif  // ROS2_LEARNING_CPP__ROBOT_ARM_MONITOR_HPP_
