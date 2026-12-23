#include <chrono>
#include <cmath>
#include <fstream>

#include <rclcpp/qos.hpp>
#include <geometry_msgs/msg/quaternion.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <tf2_ros/transform_broadcaster.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>

#include "robot_description/robotState.h"

using namespace std::chrono_literals;


StatePublisher::StatePublisher() : rclcpp::Node("state_publisher")
{
    this->jointPublisher_ = this->create_publisher<sensor_msgs::msg::JointState>("joint_states", 10);
    this->urdfPublisher_ = this->create_publisher<std_msgs::msg::String>("robot_description", rclcpp::QoS(1).reliable().transient_local());
    this->tfBroadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);

    std::ifstream urdfFile("src/robot_description/urdf/r2d2.urdf");

    if (!urdfFile.is_open())
    {
        RCLCPP_ERROR(this->get_logger(), "Failed to open URDF file");
    }
    else
    {
        this->urdf_ = std::string((std::istreambuf_iterator<char>(urdfFile)), std::istreambuf_iterator<char>());
    }
    urdfFile.close();

    timer_ = this->create_wall_timer(17ms ,std::bind(&StatePublisher::publishState, this));
}

void StatePublisher::publishState()
{
    geometry_msgs::msg::TransformStamped geoTfTsMsg;
    sensor_msgs::msg::JointState jointStateMsg;

    auto ts = this->get_clock()->now();

    jointStateMsg.header.stamp = ts;
    jointStateMsg.name = {"tilt", "swivel", "periscope"};
    jointStateMsg.position = {tilt_, swivel_, height_};

    geoTfTsMsg.header.stamp = ts;
    geoTfTsMsg.header.frame_id = "odom";                 // odom is the base coordinate system of tf2
    geoTfTsMsg.child_frame_id = "axis";                  // axis is the coordinate system of the robot

    geoTfTsMsg.transform.translation.x = cos(this->angle_) * 2;
    geoTfTsMsg.transform.translation.y = sin(this->angle_) * 2;
    geoTfTsMsg.transform.translation.z = 0.7;

    tf2::Quaternion q;
    q.setRPY(0, 0, this->angle_ + M_PI/2);
    geoTfTsMsg.transform.rotation.x = q.x();
    geoTfTsMsg.transform.rotation.y = q.y();
    geoTfTsMsg.transform.rotation.z = q.z();
    geoTfTsMsg.transform.rotation.w = q.w();

    this->tilt_ += this->tinc_;
    if (this->tilt_ < -0.5 || this->tilt_ > 0.0)
    {
        this->tinc_ *= -1;
    }

    this->height_ += this->hinc_;
    if (this->height_ < 0.0 || this->height_ > 0.2)
    {
        this->hinc_ *= -1;
    }

    this->angle_ += DEGREE;
    this->swivel_ += DEGREE;

    this->jointPublisher_->publish(jointStateMsg);
    this->tfBroadcaster_->sendTransform(geoTfTsMsg);
}

void StatePublisher::publishUrdf()
{
    std_msgs::msg::String urdfMsg;
    urdfMsg.data = this->urdf_;
    this->urdfPublisher_->publish(urdfMsg);
}
