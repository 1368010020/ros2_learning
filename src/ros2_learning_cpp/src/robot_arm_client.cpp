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

#include <chrono>
#include <cstdlib>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "ros2_learning_interfaces/action/move_arm.hpp"

using MoveArm = ros2_learning_interfaces::action::MoveArm;
using GoalHandleMoveArm = rclcpp_action::ClientGoalHandle<MoveArm>;

// Minimal action client: sends one MoveArm goal, prints feedback as it
// arrives, then reports the final result and exits.
class RobotArmClient : public rclcpp::Node
{
public:
  RobotArmClient(const std::string & arm_name, int32_t target_position)
  : Node("robot_arm_client"), arm_name_(arm_name), target_position_(target_position)
  {
    client_ = rclcpp_action::create_client<MoveArm>(this, arm_name_ + "/move_arm");
  }

  void send_goal()
  {
    if (!client_->wait_for_action_server(std::chrono::seconds(5))) {
      RCLCPP_ERROR(get_logger(), "Action server for %s not available", arm_name_.c_str());
      rclcpp::shutdown();
      return;
    }

    MoveArm::Goal goal_msg;
    goal_msg.target_position = target_position_;
    RCLCPP_INFO(
      get_logger(), "Sending goal: move %s to position %d", arm_name_.c_str(), target_position_);

    auto options = rclcpp_action::Client<MoveArm>::SendGoalOptions();
    options.feedback_callback =
      [this](
      GoalHandleMoveArm::SharedPtr,
      const std::shared_ptr<const MoveArm::Feedback> feedback) {
        RCLCPP_INFO(get_logger(), "Feedback: current_position=%d", feedback->current_position);
      };
    options.result_callback =
      [this](const GoalHandleMoveArm::WrappedResult & result) {
        switch (result.code) {
          case rclcpp_action::ResultCode::SUCCEEDED:
            RCLCPP_INFO(
              get_logger(), "Goal succeeded: %s (final_position=%d)",
              result.result->message.c_str(), result.result->final_position);
            break;
          case rclcpp_action::ResultCode::ABORTED:
            RCLCPP_ERROR(get_logger(), "Goal aborted: %s", result.result->message.c_str());
            break;
          case rclcpp_action::ResultCode::CANCELED:
            RCLCPP_WARN(get_logger(), "Goal canceled: %s", result.result->message.c_str());
            break;
          default:
            RCLCPP_ERROR(get_logger(), "Unknown result code");
            break;
        }
        rclcpp::shutdown();
      };

    client_->async_send_goal(goal_msg, options);
  }

private:
  rclcpp_action::Client<MoveArm>::SharedPtr client_;
  std::string arm_name_;
  int32_t target_position_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);

  std::string arm_name = "arm1";
  int32_t target_position = 50;
  if (argc > 1) {
    arm_name = argv[1];
  }
  if (argc > 2) {
    target_position = std::atoi(argv[2]);
  }

  auto node = std::make_shared<RobotArmClient>(arm_name, target_position);
  node->send_goal();
  rclcpp::spin(node);
  return 0;
}
