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

#ifndef ROS2_LEARNING_CPP__ROBOT_ARM_NODE_HPP_
#define ROS2_LEARNING_CPP__ROBOT_ARM_NODE_HPP_

#include <atomic>
#include <chrono>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "rclcpp_lifecycle/lifecycle_publisher.hpp"
#include "diagnostic_updater/diagnostic_updater.hpp"
#include "ros2_learning_interfaces/msg/arm_status.hpp"
#include "ros2_learning_interfaces/action/move_arm.hpp"
#include "example_interfaces/srv/set_bool.hpp"

namespace ros2_learning_cpp
{

// Managed as a lifecycle node: parameters are read once in on_configure(),
// publishers only emit data between on_activate()/on_deactivate(), and both
// the emergency-stop service and the move_arm action reject/abort requests
// while the node isn't active. Movement only happens while a MoveArm goal is
// executing -- the arm otherwise sits still and reports its last position.
//
// Declared in its own header (rather than only living in the .cpp, as the
// other demo nodes do) so it can be built into a shared library and loaded
// as a pluginlib component -- see robot_arm_composed_launch.py.
class RobotArmNode : public rclcpp_lifecycle::LifecycleNode
{
public:
  using ArmStatus = ros2_learning_interfaces::msg::ArmStatus;
  using MoveArm = ros2_learning_interfaces::action::MoveArm;
  using GoalHandleMoveArm = rclcpp_action::ServerGoalHandle<MoveArm>;
  using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

  explicit RobotArmNode(const rclcpp::NodeOptions & options);

  CallbackReturn on_configure(const rclcpp_lifecycle::State &) override;
  CallbackReturn on_activate(const rclcpp_lifecycle::State &) override;
  CallbackReturn on_deactivate(const rclcpp_lifecycle::State &) override;
  CallbackReturn on_cleanup(const rclcpp_lifecycle::State &) override;
  CallbackReturn on_shutdown(const rclcpp_lifecycle::State &) override;

private:
  bool is_active() const;
  void reset_resources();
  void publish_status();
  void produce_diagnostics(diagnostic_updater::DiagnosticStatusWrapper & stat);

  void handle_stop_request(
    const std::shared_ptr<example_interfaces::srv::SetBool::Request> request,
    std::shared_ptr<example_interfaces::srv::SetBool::Response> response);

  rclcpp_action::GoalResponse handle_goal(
    const rclcpp_action::GoalUUID &,
    std::shared_ptr<const MoveArm::Goal> goal);
  rclcpp_action::CancelResponse handle_cancel(const std::shared_ptr<GoalHandleMoveArm>);
  void handle_accepted(const std::shared_ptr<GoalHandleMoveArm> goal_handle);
  void execute_move(const std::shared_ptr<GoalHandleMoveArm> goal_handle);

  rclcpp_lifecycle::LifecyclePublisher<ArmStatus>::SharedPtr status_pub_;
  std::shared_ptr<diagnostic_updater::Updater> diagnostic_updater_;
  rclcpp::Service<example_interfaces::srv::SetBool>::SharedPtr stop_service_;
  rclcpp_action::Server<MoveArm>::SharedPtr action_server_;
  rclcpp::TimerBase::SharedPtr timer_;
  std::chrono::milliseconds period_{1000};
  std::string arm_name_;

  std::mutex state_mutex_;
  int32_t position_;
  int32_t load_;
  bool stopped_;

  std::atomic<bool> goal_active_{false};
};

}  // namespace ros2_learning_cpp

#endif  // ROS2_LEARNING_CPP__ROBOT_ARM_NODE_HPP_
