#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "diagnostic_msgs/msg/diagnostic_array.hpp"
#include "diagnostic_msgs/msg/diagnostic_status.hpp"
#include "ros2_learning_interfaces/msg/arm_status.hpp"

using ros2_learning_interfaces::msg::ArmStatus;
using diagnostic_msgs::msg::DiagnosticArray;
using diagnostic_msgs::msg::DiagnosticStatus;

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

    diagnostics_subscription_ = this->create_subscription<DiagnosticArray>(
      "/diagnostics",
      10,
      std::bind(&RobotArmMonitor::diagnostics_callback, this, std::placeholders::_1));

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

  void diagnostics_callback(const DiagnosticArray::SharedPtr msg)
  {
    for (const auto & status : msg->status) {
      switch (status.level) {
        case DiagnosticStatus::ERROR:
          RCLCPP_ERROR(
            this->get_logger(), "DIAGNOSTICS: %s: %s",
            status.name.c_str(), status.message.c_str());
          break;
        case DiagnosticStatus::WARN:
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

  rclcpp::Subscription<ArmStatus>::SharedPtr status_subscription_;
  rclcpp::Subscription<DiagnosticArray>::SharedPtr diagnostics_subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<RobotArmMonitor>());
  rclcpp::shutdown();
  return 0;
}
