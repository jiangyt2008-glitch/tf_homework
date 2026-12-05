// 第 2 题：动态广播
// 订阅 /turtle1/pose，把小乌龟的位姿实时发布成 world -> turtle1 的动态边
// 小乌龟动，这条边就跟着变

#include <memory>
#include <functional>

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_ros/transform_broadcaster.h>
#include <turtlesim/msg/pose.hpp>

class DynamicTfBroadcaster : public rclcpp::Node
{
public:
  DynamicTfBroadcaster() : Node("dynamic_tf_broadcaster")
  {
    broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);

    pose_sub_ = this->create_subscription<turtlesim::msg::Pose>(
      "/turtle1/pose", 10,
      std::bind(&DynamicTfBroadcaster::onPose, this, std::placeholders::_1));

    RCLCPP_INFO(get_logger(), "动态 TF 已启动：world -> turtle1");
  }

private:
  void onPose(const turtlesim::msg::Pose::SharedPtr msg)
  {
    geometry_msgs::msg::TransformStamped t;

    // turtlesim 的 Pose 没有时间戳，用当前时间
    t.header.stamp = this->get_clock()->now();
    t.header.frame_id = "world";
    t.child_frame_id = "turtle1";

    // 位置：x, y，地面所以 z 为 0
    t.transform.translation.x = msg->x;
    t.transform.translation.y = msg->y;
    t.transform.translation.z = 0.0;

    // 朝向：theta 是绕 z 轴的偏航角
    tf2::Quaternion q;
    q.setRPY(0.0, 0.0, msg->theta);
    t.transform.rotation.x = q.x();
    t.transform.rotation.y = q.y();
    t.transform.rotation.z = q.z();
    t.transform.rotation.w = q.w();

    broadcaster_->sendTransform(t);
  }

  std::shared_ptr<tf2_ros::TransformBroadcaster> broadcaster_;
  rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr pose_sub_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DynamicTfBroadcaster>());
  rclcpp::shutdown();
  return 0;
}
