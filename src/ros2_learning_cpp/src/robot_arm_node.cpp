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

#include "ros2_learning_cpp/robot_arm_node.hpp"

#include <cstdlib>
#include <thread>
#include <utility>

#include "lifecycle_msgs/msg/state.hpp"
#include "ros2_learning_cpp/arm_motion.hpp"

using ros2_learning_cpp::has_reached_target;
using ros2_learning_cpp::step_toward;

namespace
{
constexpr int32_t kStepSize = 5;
}

namespace ros2_learning_cpp
{

RobotArmNode::RobotArmNode(const rclcpp::NodeOptions & options)
: rclcpp_lifecycle::LifecycleNode("robot_arm_node", options),
  position_(0), load_(10), stopped_(false)
{
  this->declare_parameter<std::string>("arm_name", "arm1");
  this->declare_parameter<double>("publish_rate_hz", 1.0);
}

RobotArmNode::CallbackReturn RobotArmNode::on_configure(const rclcpp_lifecycle::State &)
{
  this->get_parameter("arm_name", arm_name_);
  double publish_rate_hz;
  this->get_parameter("publish_rate_hz", publish_rate_hz);
  period_ = std::chrono::duration_cast<std::chrono::milliseconds>(
    std::chrono::duration<double>(1.0 / publish_rate_hz));

  status_pub_ = this->create_publisher<ArmStatus>("/arm_status", 10);

  diagnostic_updater_ = std::make_shared<diagnostic_updater::Updater>(this, 1.0);
  diagnostic_updater_->setHardwareID(arm_name_);
  diagnostic_updater_->add("arm_status", this, &RobotArmNode::produce_diagnostics);

  stop_service_ = this->create_service<example_interfaces::srv::SetBool>(
    arm_name_ + "/emergency_stop",
    std::bind(
      &RobotArmNode::handle_stop_request, this,
      std::placeholders::_1, std::placeholders::_2));

  action_server_ = rclcpp_action::create_server<MoveArm>(
    this,
    arm_name_ + "/move_arm",
    std::bind(&RobotArmNode::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
    std::bind(&RobotArmNode::handle_cancel, this, std::placeholders::_1),
    std::bind(&RobotArmNode::handle_accepted, this, std::placeholders::_1));

  RCLCPP_INFO(get_logger(), "RobotArmNode %s configured", arm_name_.c_str());
  return CallbackReturn::SUCCESS;
}

RobotArmNode::CallbackReturn RobotArmNode::on_activate(const rclcpp_lifecycle::State &)
{
  status_pub_->on_activate();
  timer_ = this->create_wall_timer(period_, std::bind(&RobotArmNode::publish_status, this));
  RCLCPP_INFO(get_logger(), "RobotArmNode %s activated", arm_name_.c_str());
  return CallbackReturn::SUCCESS;
}

RobotArmNode::CallbackReturn RobotArmNode::on_deactivate(const rclcpp_lifecycle::State &)
{
  timer_.reset();
  status_pub_->on_deactivate();
  RCLCPP_INFO(get_logger(), "RobotArmNode %s deactivated", arm_name_.c_str());
  return CallbackReturn::SUCCESS;
}

RobotArmNode::CallbackReturn RobotArmNode::on_cleanup(const rclcpp_lifecycle::State &)
{
  reset_resources();
  return CallbackReturn::SUCCESS;
}

RobotArmNode::CallbackReturn RobotArmNode::on_shutdown(const rclcpp_lifecycle::State &)
{
  reset_resources();
  return CallbackReturn::SUCCESS;
}

bool RobotArmNode::is_active() const
{
  return this->get_current_state().id() == lifecycle_msgs::msg::State::PRIMARY_STATE_ACTIVE;
}

void RobotArmNode::reset_resources()
{
  timer_.reset();
  status_pub_.reset();
  diagnostic_updater_.reset();
  stop_service_.reset();
  action_server_.reset();
}

void RobotArmNode::publish_status()
{
  ArmStatus msg;
  int32_t position;
  int32_t load;
  bool stopped;
  {
    std::lock_guard<std::mutex> lock(state_mutex_);
    position = position_;
    load = load_;
    stopped = stopped_;
  }

  msg.arm_name = arm_name_;
  msg.position = position;
  msg.load = load;
  msg.stopped = stopped;
  status_pub_->publish(msg);
}

// Diagnostic task callback, invoked periodically by diagnostic_updater_ on
// its own timer (independent of the lifecycle active/inactive state -- a
// deactivated node should still be able to report its health).
void RobotArmNode::produce_diagnostics(diagnostic_updater::DiagnosticStatusWrapper & stat)
{
  int32_t position;
  bool stopped;
  {
    std::lock_guard<std::mutex> lock(state_mutex_);
    position = position_;
    stopped = stopped_;
  }

  stat.add("position", position);
  stat.add("lifecycle_state", this->get_current_state().label());

  if (stopped) {
    stat.summary(diagnostic_msgs::msg::DiagnosticStatus::ERROR, "Emergency stop engaged");
  } else if (position > 80 || position < 10) {
    stat.summary(diagnostic_msgs::msg::DiagnosticStatus::WARN, "Position near limit");
  } else {
    stat.summary(diagnostic_msgs::msg::DiagnosticStatus::OK, "Arm operating normally");
  }
}

void RobotArmNode::handle_stop_request(
  const std::shared_ptr<example_interfaces::srv::SetBool::Request> request,
  std::shared_ptr<example_interfaces::srv::SetBool::Response> response)
{
  if (!is_active()) {
    response->success = false;
    response->message = "Node is not active";
    return;
  }

  {
    std::lock_guard<std::mutex> lock(state_mutex_);
    stopped_ = request->data;
  }
  response->success = true;
  response->message = stopped_ ? "Arm stopped" : "Arm released";
}

rclcpp_action::GoalResponse RobotArmNode::handle_goal(
  const rclcpp_action::GoalUUID &,
  std::shared_ptr<const MoveArm::Goal> goal)
{
  if (!is_active()) {
    RCLCPP_WARN(get_logger(), "Rejecting move_arm goal: node is not active");
    return rclcpp_action::GoalResponse::REJECT;
  }
  if (goal->target_position < 0 || goal->target_position > 100) {
    RCLCPP_WARN(get_logger(), "Rejecting move_arm goal: target_position out of range [0, 100]");
    return rclcpp_action::GoalResponse::REJECT;
  }
  if (goal_active_.load()) {
    RCLCPP_WARN(get_logger(), "Rejecting move_arm goal: a move is already in progress");
    return rclcpp_action::GoalResponse::REJECT;
  }
  return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
}

rclcpp_action::CancelResponse RobotArmNode::handle_cancel(
  const std::shared_ptr<GoalHandleMoveArm>)
{
  RCLCPP_INFO(get_logger(), "Cancel request received for %s move_arm goal", arm_name_.c_str());
  return rclcpp_action::CancelResponse::ACCEPT;
}

void RobotArmNode::handle_accepted(const std::shared_ptr<GoalHandleMoveArm> goal_handle)
{
  goal_active_ = true;
  std::thread{std::bind(&RobotArmNode::execute_move, this, goal_handle)}.detach();
}

void RobotArmNode::execute_move(const std::shared_ptr<GoalHandleMoveArm> goal_handle)
{
  const int32_t target = goal_handle->get_goal()->target_position;
  auto feedback = std::make_shared<MoveArm::Feedback>();
  auto result = std::make_shared<MoveArm::Result>();
  rclcpp::Rate loop_rate(5.0);

  while (rclcpp::ok()) {
    int32_t current_position;
    bool aborted = false;
    bool canceled = false;
    bool reached = false;

    {
      std::lock_guard<std::mutex> lock(state_mutex_);
      if (stopped_ || !is_active()) {
        result->success = false;
        result->message =
          stopped_ ? "Aborted: emergency stop engaged" : "Aborted: node deactivated";
        result->final_position = position_;
        aborted = true;
      } else if (goal_handle->is_canceling()) {
        result->success = false;
        result->message = "Canceled by client";
        result->final_position = position_;
        canceled = true;
      } else if (has_reached_target(position_, target)) {
        reached = true;
      } else {
        position_ = step_toward(position_, target, kStepSize);
        load_ = 10 + std::abs(position_) / 20;
      }
      current_position = position_;
    }

    if (aborted) {
      goal_handle->abort(result);
      goal_active_ = false;
      return;
    }
    if (canceled) {
      goal_handle->canceled(result);
      goal_active_ = false;
      return;
    }
    if (reached) {
      break;
    }

    feedback->current_position = current_position;
    goal_handle->publish_feedback(feedback);
    loop_rate.sleep();
  }

  result->success = true;
  result->message = "Reached target position";
  result->final_position = target;
  goal_handle->succeed(result);
  goal_active_ = false;
}

}  // namespace ros2_learning_cpp

#include "rclcpp_components/register_node_macro.hpp"  // NOLINT
RCLCPP_COMPONENTS_REGISTER_NODE(ros2_learning_cpp::RobotArmNode)
