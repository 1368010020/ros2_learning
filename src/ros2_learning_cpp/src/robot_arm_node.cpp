#include <atomic>
#include <chrono>
#include <cstdlib>
#include <memory>
#include <mutex>
#include <string>
#include <thread>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "rclcpp_lifecycle/lifecycle_publisher.hpp"
#include "lifecycle_msgs/msg/state.hpp"
#include "diagnostic_updater/diagnostic_updater.hpp"
#include "ros2_learning_interfaces/msg/arm_status.hpp"
#include "ros2_learning_interfaces/action/move_arm.hpp"
#include "example_interfaces/srv/set_bool.hpp"
#include "ros2_learning_cpp/arm_motion.hpp"

using namespace std::chrono_literals;
using ros2_learning_interfaces::msg::ArmStatus;
using MoveArm = ros2_learning_interfaces::action::MoveArm;
using GoalHandleMoveArm = rclcpp_action::ServerGoalHandle<MoveArm>;
using ros2_learning_cpp::has_reached_target;
using ros2_learning_cpp::step_toward;
using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

namespace
{
constexpr int32_t kStepSize = 5;
}

// Managed as a lifecycle node: parameters are read once in on_configure(),
// publishers only emit data between on_activate()/on_deactivate(), and both
// the emergency-stop service and the move_arm action reject/abort requests
// while the node isn't active. Movement only happens while a MoveArm goal is
// executing -- the arm otherwise sits still and reports its last position.
class RobotArmNode : public rclcpp_lifecycle::LifecycleNode
{
public:
  explicit RobotArmNode(const rclcpp::NodeOptions & options)
  : rclcpp_lifecycle::LifecycleNode("robot_arm_node", options),
    position_(0), load_(10), stopped_(false)
  {
    this->declare_parameter<std::string>("arm_name", "arm1");
    this->declare_parameter<double>("publish_rate_hz", 1.0);
  }

  CallbackReturn on_configure(const rclcpp_lifecycle::State &) override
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

  CallbackReturn on_activate(const rclcpp_lifecycle::State &) override
  {
    status_pub_->on_activate();
    timer_ = this->create_wall_timer(period_, std::bind(&RobotArmNode::publish_status, this));
    RCLCPP_INFO(get_logger(), "RobotArmNode %s activated", arm_name_.c_str());
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_deactivate(const rclcpp_lifecycle::State &) override
  {
    timer_.reset();
    status_pub_->on_deactivate();
    RCLCPP_INFO(get_logger(), "RobotArmNode %s deactivated", arm_name_.c_str());
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_cleanup(const rclcpp_lifecycle::State &) override
  {
    reset_resources();
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_shutdown(const rclcpp_lifecycle::State &) override
  {
    reset_resources();
    return CallbackReturn::SUCCESS;
  }

private:
  bool is_active() const
  {
    return this->get_current_state().id() == lifecycle_msgs::msg::State::PRIMARY_STATE_ACTIVE;
  }

  void reset_resources()
  {
    timer_.reset();
    status_pub_.reset();
    diagnostic_updater_.reset();
    stop_service_.reset();
    action_server_.reset();
  }

  void publish_status()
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
  void produce_diagnostics(diagnostic_updater::DiagnosticStatusWrapper & stat)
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

  void handle_stop_request(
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

  rclcpp_action::GoalResponse handle_goal(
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

  rclcpp_action::CancelResponse handle_cancel(const std::shared_ptr<GoalHandleMoveArm>)
  {
    RCLCPP_INFO(get_logger(), "Cancel request received for %s move_arm goal", arm_name_.c_str());
    return rclcpp_action::CancelResponse::ACCEPT;
  }

  void handle_accepted(const std::shared_ptr<GoalHandleMoveArm> goal_handle)
  {
    goal_active_ = true;
    std::thread{std::bind(&RobotArmNode::execute_move, this, goal_handle)}.detach();
  }

  void execute_move(const std::shared_ptr<GoalHandleMoveArm> goal_handle)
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

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::NodeOptions options;
  auto node = std::make_shared<RobotArmNode>(options);
  rclcpp::executors::SingleThreadedExecutor executor;
  executor.add_node(node->get_node_base_interface());
  executor.spin();
  rclcpp::shutdown();
  return 0;
}
