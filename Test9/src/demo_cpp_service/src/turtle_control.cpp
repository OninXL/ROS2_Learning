#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim/msg/pose.hpp"
#include <chrono>
#include "chapt4_interfaces/srv/patrol.hpp"
#include "rcl_interfaces/srv/set_parameters.hpp"

using Patrol = chapt4_interfaces::srv::Patrol;
using SetParametersResult = rcl_interfaces::msg::SetParametersResult;
using namespace std::chrono_literals; // 允许使用ms、s等时间单位

class TurtleControlNode : public rclcpp::Node
{
private:
    rclcpp::Service<Patrol>::SharedPtr service_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscriber_;
    OnSetParametersCallbackHandle::SharedPtr parameter_callback_handle_;
    double target_x_ = 1.0;  // 目标位置的x坐标
    double target_y_ = 1.0;  // 目标位置的y坐标
    double k_ = 1.0;         // 线速度的比例增益
    double max_speed_ = 3.0; // 最大线速度

public:
    explicit TurtleControlNode(const std::string &node_name) : Node(node_name)
    {
        // 声明并获取参数值
        this->declare_parameter("k", 1.0); // 声明参数k，默认值为1.0
        this->declare_parameter("max_speed", 3.0); // 声明参数max_speed，默认值为3.0
        this->get_parameter("k", k_); // 获取参数k的值
        this->get_parameter("max_speed", max_speed_); // 获取参数max_speed的值

        // 设置参数值，确保参数服务器上有正确的初始值
        // this->set_parameters({rclcpp::Parameter("k", k_), rclcpp::Parameter("max_speed", max_speed_)}); 

        // 设置参数回调函数，当参数更新时会调用该函数
        parameter_callback_handle_ = this->add_on_set_parameters_callback(
            [&](const std::vector<rclcpp::Parameter> &parameters) -> SetParametersResult
            {
                SetParametersResult result;
                result.successful = true;
                
                for (const auto &parameter : parameters)
                {
                    RCLCPP_INFO(this->get_logger(), "Received parameter update: %s = %s", parameter.get_name().c_str(), parameter.value_to_string().c_str());
                    if (parameter.get_name() == "k")
                    {
                        k_ = parameter.get_value<double>();
                    }
                    else if (parameter.get_name() == "max_speed")
                    {
                        max_speed_ = parameter.get_value<double>();
                    }
                }
                return result;
            }
        );
            

        // 创建服务，服务名为"patrol"，回调函数为lambda表达式，接收请求并设置目标位置
        service_ = this->create_service<Patrol>(
            "patrol", [&](const Patrol::Request::SharedPtr request, Patrol::Response::SharedPtr response) -> void
            {
                if ((request -> target_x > 0 && request -> target_x < 12.0f) &&
                    (request -> target_y > 0 && request -> target_y < 12.0f)) 
                {
                    this -> target_x_ = request -> target_x;
                    this -> target_y_ = request -> target_y;
                    response -> result = Patrol::Response::SUCCESS;
                } 
                else 
                {
                    response -> result = Patrol::Response::FAIL;
                }
            }
        );
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("turtle1/cmd_vel", 10);                                                                           // 创建发布者，发布到/turtle1/cmd_vel话题，队列大小为10
        subscriber_ = this->create_subscription<turtlesim::msg::Pose>("turtle1/pose", 10, std::bind(&TurtleControlNode::on_pose_received, this, std::placeholders::_1)); // 创建订阅者，订阅/turtle1/pose话题，队列大小为10，回调函数为pose_callback
    }

    // 订阅者回调函数，接收Pose消息共享指针并发布Twist消息控制乌龟运动
    void on_pose_received(const turtlesim::msg::Pose::SharedPtr pose)
    {
        auto msg = geometry_msgs::msg::Twist();

        // 获取当前位置
        double current_x = pose->x;
        double current_y = pose->y;
        RCLCPP_INFO(this->get_logger(), "Current position: (%f, %f)", current_x, current_y);

        // 计算目标位置与当前位置的距离
        auto distance = std::sqrt(std::pow(target_x_ - current_x, 2) + std::pow(target_y_ - current_y, 2));
        auto angle = std::atan2((target_y_ - current_y), (target_x_ - current_x)) - pose->theta;

        // 控制策略
        if (distance > 0.1)
        {
            if (fabs(angle) > 0.2)
            {
                msg.angular.z = abs(angle);
            }
            else
            {
                msg.linear.x = std::min(k_ * distance, max_speed_);
            }
        }
        publisher_->publish(msg);
    }
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TurtleControlNode>("turtle_control_node");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}