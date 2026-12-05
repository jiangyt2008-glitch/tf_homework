// 第 3 题：监听器
// 每 1 秒查询一次 base_link -> laser 的变换，打印平移和旋转
// 运行前先启动第 1 题的 static_tf_broadcaster
//
// 关于 source 和 target：
//   lookupTransform(target_frame, source_frame, time)
//   这里写 lookupTransform("base_link", "laser", ...)：
//   source = laser，表示从 laser 出发；
//   target = base_link，表示结果表达在 base_link 下。
//   跟命令 tf2_echo base_link laser 的参数顺序一致。

#include <chrono>
#include <memory>
#include <string>

#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>

using namespace std::chrono_literals;

class TfListener : public rclcpp::Node
{
public:
  TfListener() : Node("tf_listener")
  {
    buffer_ = std::make_unique<tf2_ros::Buffer>(this->get_clock());
    listener_ = std::make_shared<tf2_ros::TransformListener>(*buffer_);

    timer_ = this->create_wall_timer(1s,
      std::bind(&TfListener::lookupAndPrint, this));

    RCLCPP_INFO(get_logger(), "开始监听 base_link -> laser");
  }

private:
  void lookupAndPrint()
  {
    try
    {
      const geometry_msgs::msg::TransformStamped t =
        buffer_->lookupTransform("base_link", "laser", tf2::TimePointZero);

      RCLCPP_INFO(get_logger(),
        "translation: x=%.3f y=%.3f z=%.3f",
        t.transform.translation.x, t.transform.translation.y, t.transform.translation.z);

      RCLCPP_INFO(get_logger(),
        "rotation:    x=%.3f y=%.3f z=%.3f w=%.3f",
        t.transform.rotation.x, t.transform.rotation.y,
        t.transform.rotation.z, t.transform.rotation.w);
    }
    catch (const tf2::TransformException &ex)
    {
      RCLCPP_WARN(get_logger(), "查询失败: %s", ex.what());
    }
  }

  std::unique_ptr<tf2_ros::Buffer> buffer_;
  std::shared_ptr<tf2_ros::TransformListener> listener_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TfListener>());
  rclcpp::shutdown();
  return 0;
}
