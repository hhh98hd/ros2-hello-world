#include "pub_sub/subscriber.h"

SubscriberNode::SubscriberNode(const std::string &nodeName, const std::string& topic) : rclcpp::Node(nodeName)
{
    this->subscription_ = this->create_subscription<std_msgs::msg::String>(
        topic, 10,
        [this](std_msgs::msg::String::UniquePtr msg) {
            RCLCPP_INFO(this->get_logger(), "Received: '%s'", msg->data.c_str());
        }
    );
}
