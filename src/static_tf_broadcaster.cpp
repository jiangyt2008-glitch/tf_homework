// 第 1 题：静态广播
// 雷达装在底盘中心前 0.35 m、高 0.18 m、向下倾斜 10° 的位置
// 发一条 base_link -> laser 的边（父坐标系 base_link，子坐标系 laser）

#include <memory>

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_ros/static_transform_broadcaster.h>

class StaticTfBroadcaster : public rclcpp::Node
{
public:
  StaticTfBroadcaster() : Node("static_tf_broadcaster")
  {
    broadcaster_ = std::make_shared<tf2_ros::StaticTransformBroadcaster>(this);
    publishTransform();

    RCLCPP_INFO(get_logger(), "静态 TF 已发送：base_link -> laser");
  }

private:
  void publishTransform()
  {
    geometry_msgs::msg::TransformStamped t;

    t.header.stamp = this->get_clock()->now();
    t.header.frame_id = "base_link";   // 父坐标系
    t.child_frame_id = "laser";        // 子坐标系

    // 平移：前 0.35 m，左右 0，高 0.18 m
    t.transform.translation.x = 0.35;
    t.transform.translation.y = 0.0;
    t.transform.translation.z = 0.18;

    // 旋转：绕 y 轴俯 10°，转成弧度 0.1745
    tf2::Quaternion q;
    q.setRPY(0.0, 0.1745, 0.0);
    t.transform.rotation.x = q.x();
    t.transform.rotation.y = q.y();
    t.transform.rotation.z = q.z();
    t.transform.rotation.w = q.w();

    broadcaster_->sendTransform(t);
  }

  std::shared_ptr<tf2_ros::StaticTransformBroadcaster> broadcaster_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StaticTfBroadcaster>());
  rclcpp::shutdown();
  return 0;
}
