#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/srv/add_two_ints.hpp"

using namespace std::chrono_literals;

class AddTwoIntsClient : public rclcpp::Node
{
public:
  AddTwoIntsClient()
  : Node("add_two_ints_client"), count_(0)
  {
    client_ = this->create_client<example_interfaces::srv::AddTwoInts>("add_two_ints");
    timer_ = this->create_wall_timer(
      2s, std::bind(&AddTwoIntsClient::send_request, this));
  }

private:
  void send_request()
  {
    if (!client_->wait_for_service(1s)) {
      RCLCPP_WARN(this->get_logger(), "Waiting for service add_two_ints...");
      return;
    }

    auto request = std::make_shared<example_interfaces::srv::AddTwoInts::Request>();
    request->a = count_;
    request->b = count_ + 1;

    auto future_result = client_->async_send_request(request,
      std::bind(&AddTwoIntsClient::handle_response, this, std::placeholders::_1));

    (void)future_result;
  }

  void handle_response(
    rclcpp::Client<example_interfaces::srv::AddTwoInts>::SharedFuture future)
  {
    if (!future.valid()) {
      RCLCPP_ERROR(this->get_logger(), "Service call failed");
      return;
    }
    auto response = future.get();
    RCLCPP_INFO(
      this->get_logger(),
      "Request %zu: %ld + %ld = %ld",
      count_, count_, count_ + 1, response->sum);
    count_++;
  }

  rclcpp::Client<example_interfaces::srv::AddTwoInts>::SharedPtr client_;
  rclcpp::TimerBase::SharedPtr timer_;
  size_t count_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<AddTwoIntsClient>());
  rclcpp::shutdown();
  return 0;
}
