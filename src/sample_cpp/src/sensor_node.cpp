// File: src/sample_cpp/src/sensor_node.cpp
#include <chrono>
#include <cstdint>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "sample_cpp/sensor_model.hpp"
#include "std_msgs/msg/float64.hpp"

// Publishes a simulated sensor value on "sensor/raw" at 10 Hz.
class SensorNode : public rclcpp::Node {
 public:
  SensorNode() : Node("sensor_node"), model_(1.0, 50) {
    publisher_ = create_publisher<std_msgs::msg::Float64>("sensor/raw", 10);
    timer_ = create_wall_timer(std::chrono::milliseconds(100), [this]() { publish_sample(); });
  }

 private:
  void publish_sample() {
    std_msgs::msg::Float64 message;
    message.data = model_.sample(step_);
    ++step_;
    publisher_->publish(message);
  }

  sample_cpp::SensorModel model_;
  std::uint64_t step_{0};
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<SensorNode>());
  rclcpp::shutdown();
  return 0;
}
