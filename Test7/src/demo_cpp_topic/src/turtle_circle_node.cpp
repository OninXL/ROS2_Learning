#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <chrono>

using namespace std::chrono_literals; // 允许使用ms、s等时间单位

class TurtleCircleNode : public rclcpp::Node
{
private:
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_; // 发布者对象智能指针
    rclcpp::TimerBase::SharedPtr timer_;                                // 定时器对象智能指针

public:
    explicit TurtleCircleNode(const std::string &node_name) : Node(node_name) // 不允许隐式转换
    {
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("turtle1/cmd_vel", 10); // 创建发布者，发布到/turtle1/cmd_vel话题，队列大小为10
        timer_ = this->create_wall_timer(1000ms, std::bind(&TurtleCircleNode::timer_callback, this)); // 创建定时器，每1000ms调用一次timer_callback函数
    }

    // 定时器回调函数，发布Twist消息控制乌龟运动
    void timer_callback()
    {
        auto message = geometry_msgs::msg::Twist(); // 创建Twist消息对象
        message.linear.x = 1.0; // 设置线速度为1.0
        message.angular.z = 1.0; // 设置角速度为1.0
        publisher_->publish(message); // 发布消息
    }
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv); 
    auto node = std::make_shared<TurtleCircleNode>("turtle_circle_node");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}