#include "rclcpp/executors.hpp"

#include "pub_sub/subscriber.h"

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<SubscriberNode>("subscriber", "chatter");
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}
