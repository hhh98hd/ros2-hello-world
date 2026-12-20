#include <chrono>

#include "rclcpp/node.hpp"
#include "rclcpp/executors.hpp"

#include "pub_sub/publisher.h"

using namespace std::chrono_literals;

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<PublisherNode>("publisher", "chatter");
    node->publishPeriodically("Hello, ROS 2!", 1s);
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}
