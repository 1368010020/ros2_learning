#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "ros2_learning_interfaces/msg/arm_status.hpp"
#include "ros2_learning_interfaces/msg/arm_warning.hpp"

using ros2_learning_interfaces::msg::ArmStatus;
using ros2_learning_interfaces::msg::ArmWarning;

class RobotArmMonitor : public rclcpp::Node
{
public:
  RobotArmMonitor()
  : Node("robot_arm_monitor")
  {
    status_subscription_ = this->create_subscription<ArmStatus>(
      "/arm_status",
      10,
      std::bind(&RobotArmMonitor::status_callback, this, std::placeholders::_1));

    warning_subscription_ = this->create_subscription<ArmWarning>(
      "/warning",
      10,
      std::bind(&RobotArmMonitor::warning_callback, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(), "RobotArmMonitor started");
  }

private:
  void status_callback(const ArmStatus::SharedPtr msg)
  {
    if (msg->stopped) {
      RCLCPP_INFO(this->get_logger(), "ARM STATUS: %s: EMERGENCY STOPPED", msg->arm_name.c_str());
    } else {
      RCLCPP_INFO(
        this->get_logger(), "ARM STATUS: %s: position=%d, load=%d",
        msg->arm_name.c_str(), msg->position, msg->load);
    }
  }

  void warning_callback(const ArmWarning::SharedPtr msg)
  {
    RCLCPP_WARN(
      this->get_logger(), "ARM WARNING: %s: warning=%s, count=%d",
      msg->arm_name.c_str(), msg->warning_type.c_str(), msg->count);
  }

  rclcpp::Subscription<ArmStatus>::SharedPtr status_subscription_;
  rclcpp::Subscription<ArmWarning>::SharedPtr warning_subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<RobotArmMonitor>());
  rclcpp::shutdown();
  return 0;
}
