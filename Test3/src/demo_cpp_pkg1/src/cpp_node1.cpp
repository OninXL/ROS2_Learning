#include "rclcpp/rclcpp.hpp"

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv); // 初始化 ROS 2
    auto node = std::make_shared<rclcpp::Node>("cpp_node1"); // 创建一个名为 "cpp_node1" 的节点
    RCLCPP_INFO(node->get_logger(), "Hello, ROS 2 Node from C++ pkg1!"); // 输出日志信息
    rclcpp::spin(node); // 进入循环，等待回调函数被触发
    rclcpp::shutdown(); // 关闭 ROS 2
    return 0;
}