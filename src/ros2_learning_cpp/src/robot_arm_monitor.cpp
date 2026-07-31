#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class RobotArmMonitor : public rclcpp::Node
{
public:
  RobotArmMonitor()
  : Node("robot_arm_monitor")
  {
    status_subscription_ = this->create_subscription<std_msgs::msg::String>(
      "/arm_status",
      10,
      std::bind(&RobotArmMonitor::status_callback, this, std::placeholders::_1));

    warning_subscription_ = this->create_subscription<std_msgs::msg::String>(
      "/warning",
      10,
      std::bind(&RobotArmMonitor::warning_callback, this, std::placeholders::_1));

    RCLCPP_INFO(this->get_logger(), "RobotArmMonitor started");
  }

private:
  void status_callback(const std_msgs::msg::String::SharedPtr msg)
  {
    RCLCPP_INFO(this->get_logger(), "ARM STATUS: %s", msg->data.c_str());
  }

  void warning_callback(const std_msgs::msg::String::SharedPtr msg)
  {
    RCLCPP_WARN(this->get_logger(), "ARM WARNING: %s", msg->data.c_str());
  }

  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr status_subscription_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr warning_subscription_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<RobotArmMonitor>());
  rclcpp::shutdown();
  return 0;
}
