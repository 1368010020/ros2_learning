#include <chrono>
#include <memory>
#include <random>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "example_interfaces/srv/set_bool.hpp"

using namespace std::chrono_literals;

class RobotArmNode : public rclcpp::Node
{
public:
  RobotArmNode(const rclcpp::NodeOptions & options)
  : Node("robot_arm_node", options), count_(0), stopped_(false)
  {
    this->declare_parameter<std::string>("arm_name", "arm1");
    this->get_parameter("arm_name", arm_name_);

    status_pub_ = this->create_publisher<std_msgs::msg::String>("/arm_status", 10);
    warning_pub_ = this->create_publisher<std_msgs::msg::String>("/warning", 10);
    stop_service_ = this->create_service<example_interfaces::srv::SetBool>(
      arm_name_ + "/emergency_stop",
      std::bind(&RobotArmNode::handle_stop_request, this, std::placeholders::_1, std::placeholders::_2));

    timer_ = this->create_wall_timer(1s, std::bind(&RobotArmNode::publish_status, this));
    RCLCPP_INFO(this->get_logger(), "RobotArmNode %s started", arm_name_.c_str());
  }

private:
  void publish_status()
  {
    std_msgs::msg::String msg;
    if (stopped_) {
      msg.data = arm_name_ + ": EMERGENCY STOPPED";
    } else {
      int position = (count_ * 5) % 100;
      msg.data = arm_name_ + ": position=" + std::to_string(position) + ", load=" + std::to_string(10 + (count_ % 5));
      if (position > 80 || position < 10) {
        publish_warning("low_margin");
      }
    }

    status_pub_->publish(msg);
    count_++;
  }

  void publish_warning(const std::string & condition)
  {
    std_msgs::msg::String warning;
    warning.data = arm_name_ + ": warning=" + condition + ", count=" + std::to_string(count_);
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

  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr status_pub_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr warning_pub_;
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
