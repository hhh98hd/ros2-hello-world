#include "pub_sub/publisher.h"

PublisherNode::PublisherNode(const std::string &nodeName, const std::string& topic) : rclcpp::Node(nodeName)
{
    this->publisher_ = this->create_publisher<std_msgs::msg::String>(topic, 10);
}

void PublisherNode::publishOnce(const std::string& message)
{
    auto msg = std_msgs::msg::String();
    msg.data = message;
    this->publisher_->publish(msg);
}

void PublisherNode::publishPeriodically(const std::string& message, const std::chrono::microseconds interval)
{
    auto timerCallback = [this, message]() -> void {
        static int count = 0;
        this->publishOnce(message + " " + std::to_string(count++));
    };

    this->timer_ = this->create_wall_timer(interval, timerCallback);
}
