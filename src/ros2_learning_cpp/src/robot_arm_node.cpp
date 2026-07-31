#include <chrono>
#include <memory>
#include <random>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "ros2_learning_interfaces/msg/arm_status.hpp"
#include "ros2_learning_interfaces/msg/arm_warning.hpp"
#include "example_interfaces/srv/set_bool.hpp"

using namespace std::chrono_literals;
using ros2_learning_interfaces::msg::ArmStatus;
using ros2_learning_interfaces::msg::ArmWarning;

class RobotArmNode : public rclcpp::Node
{
public:
  RobotArmNode(const rclcpp::NodeOptions & options)
  : Node("robot_arm_node", options), count_(0), stopped_(false)
  {
    this->declare_parameter<std::string>("arm_name", "arm1");
    this->get_parameter("arm_name", arm_name_);

    status_pub_ = this->create_publisher<ArmStatus>("/arm_status", 10);
    warning_pub_ = this->create_publisher<ArmWarning>("/warning", 10);
    stop_service_ = this->create_service<example_interfaces::srv::SetBool>(
      arm_name_ + "/emergency_stop",
      std::bind(&RobotArmNode::handle_stop_request, this, std::placeholders::_1, std::placeholders::_2));

    timer_ = this->create_wall_timer(1s, std::bind(&RobotArmNode::publish_status, this));
    RCLCPP_INFO(this->get_logger(), "RobotArmNode %s started", arm_name_.c_str());
  }

private:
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
    stopped_ = request->data;
    response->success = true;
    response->message = stopped_ ? "Arm stopped" : "Arm released";
    if (stopped_) {
      publish_warning("emergency_stop");
    }
  }

  rclcpp::Publisher<ArmStatus>::SharedPtr status_pub_;
  rclcpp::Publisher<ArmWarning>::SharedPtr warning_pub_;
  rclcpp::Service<example_interfaces::srv::SetBool>::SharedPtr stop_service_;
  rclcpp::TimerBase::SharedPtr timer_;
  std::string arm_name_;
  size_t count_;
  bool stopped_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::NodeOptions options;
  auto node = std::make_shared<RobotArmNode>(options);
  rclcpp::spin(node);
  rclcpp::shutdown();
  return 0;
}
