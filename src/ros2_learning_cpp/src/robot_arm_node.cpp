#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_lifecycle/lifecycle_node.hpp"
#include "rclcpp_lifecycle/lifecycle_publisher.hpp"
#include "lifecycle_msgs/msg/state.hpp"
#include "ros2_learning_interfaces/msg/arm_status.hpp"
#include "ros2_learning_interfaces/msg/arm_warning.hpp"
#include "example_interfaces/srv/set_bool.hpp"

using namespace std::chrono_literals;
using ros2_learning_interfaces::msg::ArmStatus;
using ros2_learning_interfaces::msg::ArmWarning;
using CallbackReturn = rclcpp_lifecycle::node_interfaces::LifecycleNodeInterface::CallbackReturn;

// Managed as a lifecycle node: parameters are read once in on_configure(),
// publishers only emit data between on_activate() and on_deactivate(), and
// the emergency-stop service rejects requests while the node isn't active.
class RobotArmNode : public rclcpp_lifecycle::LifecycleNode
{
public:
  explicit RobotArmNode(const rclcpp::NodeOptions & options)
  : rclcpp_lifecycle::LifecycleNode("robot_arm_node", options), count_(0), stopped_(false)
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
    warning_pub_ = this->create_publisher<ArmWarning>("/warning", 10);
    stop_service_ = this->create_service<example_interfaces::srv::SetBool>(
      arm_name_ + "/emergency_stop",
      std::bind(
        &RobotArmNode::handle_stop_request, this,
        std::placeholders::_1, std::placeholders::_2));

    RCLCPP_INFO(get_logger(), "RobotArmNode %s configured", arm_name_.c_str());
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_activate(const rclcpp_lifecycle::State &) override
  {
    status_pub_->on_activate();
    warning_pub_->on_activate();
    timer_ = this->create_wall_timer(period_, std::bind(&RobotArmNode::publish_status, this));
    RCLCPP_INFO(get_logger(), "RobotArmNode %s activated", arm_name_.c_str());
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_deactivate(const rclcpp_lifecycle::State &) override
  {
    timer_.reset();
    status_pub_->on_deactivate();
    warning_pub_->on_deactivate();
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
  void reset_resources()
  {
    timer_.reset();
    status_pub_.reset();
    warning_pub_.reset();
    stop_service_.reset();
  }

  void publish_status()
  {
    ArmStatus msg;
    msg.arm_name = arm_name_;
    msg.stopped = stopped_;

    if (!stopped_) {
      msg.position = static_cast<int32_t>((count_ * 5) % 100);
      msg.load = static_cast<int32_t>(10 + (count_ % 5));
      if (msg.position > 80 || msg.position < 10) {
        publish_warning("low_margin");
      }
    }

    status_pub_->publish(msg);
    count_++;
  }

  void publish_warning(const std::string & condition)
  {
    ArmWarning warning;
    warning.arm_name = arm_name_;
    warning.warning_type = condition;
    warning.count = static_cast<int32_t>(count_);
    warning_pub_->publish(warning);
  }

  void handle_stop_request(
    const std::shared_ptr<example_interfaces::srv::SetBool::Request> request,
    std::shared_ptr<example_interfaces::srv::SetBool::Response> response)
  {
    if (this->get_current_state().id() != lifecycle_msgs::msg::State::PRIMARY_STATE_ACTIVE) {
      response->success = false;
      response->message = "Node is not active";
      return;
    }

    stopped_ = request->data;
    response->success = true;
    response->message = stopped_ ? "Arm stopped" : "Arm released";
    if (stopped_) {
      publish_warning("emergency_stop");
    }
  }

  rclcpp_lifecycle::LifecyclePublisher<ArmStatus>::SharedPtr status_pub_;
  rclcpp_lifecycle::LifecyclePublisher<ArmWarning>::SharedPtr warning_pub_;
  rclcpp::Service<example_interfaces::srv::SetBool>::SharedPtr stop_service_;
  rclcpp::TimerBase::SharedPtr timer_;
  std::chrono::milliseconds period_{1000};
  std::string arm_name_;
  size_t count_;
  bool stopped_;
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
