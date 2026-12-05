# TF 树作业（tf_homework）

三个节点，分开跑。

## 编译

    cd ~/tf_ws
    colcon build --packages-select tf_homework
    source install/setup.bash

## 第 1 题 静态广播

    ros2 run tf_homework static_tf_broadcaster

另开一个终端验证：

    ros2 run tf2_ros tf2_echo base_link laser

应该看到 translation 0.35 0.00 0.18，rotation 约 0.00 0.09 0.00 1.00。

## 第 2 题 动态广播

三个终端：

    ros2 run turtlesim turtlesim_node
    ros2 run turtlesim turtle_teleop_key
    ros2 run tf_homework dynamic_tf_broadcaster

键盘控制小乌龟，再看：

    ros2 run tf2_ros tf2_echo world turtle1

translation 跟着乌龟位置变，rotation 跟着朝向变。

RViz 里看：Fixed Frame 设成 world，加 TF 显示，turtle1 的坐标系跟着动。

## 第 3 题 监听器

先起 static_tf_broadcaster，再：

    ros2 run tf_homework tf_listener

每秒打印一次 base_link -> laser 的平移和旋转。

source 和 target 的关系：lookupTransform(target, source)，代码里写的是
lookupTransform("base_link", "laser")，所以 source 是 laser、target 是 base_link。
