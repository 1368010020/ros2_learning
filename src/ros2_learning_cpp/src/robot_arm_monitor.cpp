#include "ros2_learning_cpp/robot_arm_monitor.hpp"

#include "diagnostic_msgs/msg/diagnostic_status.hpp"

namespace ros2_learning_cpp
{

RobotArmMonitor::RobotArmMonitor(const rclcpp::NodeOptions & options)
: Node("robot_arm_monitor", options)
{
  status_subscription_ = this->create_subscription<ArmStatus>(
    "/arm_status",
    10,
    std::bind(&RobotArmMonitor::status_callback, this, std::placeholders::_1));

  diagnostics_subscription_ = this->create_subscription<DiagnosticArray>(
    "/diagnostics",
    10,
    std::bind(&RobotArmMonitor::diagnostics_callback, this, std::placeholders::_1));

  RCLCPP_INFO(this->get_logger(), "RobotArmMonitor started");
}

void RobotArmMonitor::status_callback(const ArmStatus::SharedPtr msg)
{
  if (msg->stopped) {
    RCLCPP_INFO(this->get_logger(), "ARM STATUS: %s: EMERGENCY STOPPED", msg->arm_name.c_str());
  } else {
    RCLCPP_INFO(
      this->get_logger(), "ARM STATUS: %s: position=%d, load=%d",
      msg->arm_name.c_str(), msg->position, msg->load);
  }
}

void RobotArmMonitor::diagnostics_callback(const DiagnosticArray::SharedPtr msg)
{
  for (const auto & status : msg->status) {
    switch (status.level) {
      case diagnostic_msgs::msg::DiagnosticStatus::ERROR:
        RCLCPP_ERROR(
          this->get_logger(), "DIAGNOSTICS: %s: %s",
          status.name.c_str(), status.message.c_str());
        break;
      case diagnostic_msgs::msg::DiagnosticStatus::WARN:
        RCLCPP_WARN(
          this->get_logger(), "DIAGNOSTICS: %s: %s",
          status.name.c_str(), status.message.c_str());
        break;
      default:
        RCLCPP_INFO(
          this->get_logger(), "DIAGNOSTICS: %s: %s",
          status.name.c_str(), status.message.c_str());
        break;
    }
  }
}

}  // namespace ros2_learning_cpp

#include "rclcpp_components/register_node_macro.hpp"  // NOLINT
RCLCPP_COMPONENTS_REGISTER_NODE(ros2_learning_cpp::RobotArmMonitor)
