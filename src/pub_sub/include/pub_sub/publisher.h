#ifndef PUBLISHER_H
#define PUBLISHER_H

#include <chrono>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class PublisherNode : public rclcpp::Node
{
public:
    PublisherNode(const std::string &nodeName, const std::string& topic);
    void publishOnce(const std::string& message);
    void publishPeriodically(const std::string& message, const std::chrono::microseconds interval);

private:
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

#endif // PUBLISHER_H
