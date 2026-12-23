#include <memory>

#include <rclcpp/rclcpp.hpp>

#include "robot_description/robotState.h"

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<StatePublisher>();
    node->publishUrdf();
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}
