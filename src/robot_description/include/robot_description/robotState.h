#include <memory>
#include <cmath>

#include <rclcpp/node.hpp> 
#include <sensor_msgs/msg/joint_state.hpp>
#include <tf2_ros/transform_broadcaster.h>

const double DEGREE = M_PI / 180.0;

class StatePublisher : public rclcpp::Node
{
public:
    StatePublisher();

    void publishState();

private:
    rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr jointPublisher_;
    std::shared_ptr<tf2_ros::TransformBroadcaster> tfBroadcaster_;
    rclcpp::TimerBase::SharedPtr timer_;

    double tilt_ = 0.;
    double tinc_ = DEGREE;
    double swivel_ = 0.;
    double angle_ = 0.;
    double height_ = 0.;
    double hinc_ = 0.005;
};
