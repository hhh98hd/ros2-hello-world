#ifndef SUBSCRIBER_H
#define SUBSCRIBER_H

#include "rclcpp/node.hpp"
#include "std_msgs/msg/string.hpp"

class SubscriberNode : public rclcpp::Node
{
public:
    SubscriberNode(const std::string &nodeName, const std::string& topic);

private:
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

#endif // SUBSCRIBER_H
