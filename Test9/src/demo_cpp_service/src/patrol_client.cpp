#include "rclcpp/rclcpp.hpp"
#include "chapt4_interfaces/srv/patrol.hpp"
#include <chrono>
#include <ctime>

using Patrol = chapt4_interfaces::srv::Patrol;
using namespace std::chrono_literals; // 允许使用ms、s等时间单位

class PatrolClient : public rclcpp::Node
{
private:
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Client<Patrol>::SharedPtr patrol_client_;

public:
    PatrolClient(const std::string &node_name) : Node(node_name)
    {
        srand(time(NULL)); // 设置随机数种子
        patrol_client_ = this->create_client<Patrol>("patrol"); // 创建客户端,与服务端的服务名一致
        timer_ = this->create_wall_timer(2s, [&]()->void{
            // 检测服务端是否可用
            while(!patrol_client_->wait_for_service(1s))
            {
                if(!rclcpp::ok()) // 一般在程序被中断时，rclcpp::ok()会返回false
                {
                    RCLCPP_ERROR(this->get_logger(), "RCLCPP interrupted while waiting for the service. Exiting.");
                    return;
                }
                RCLCPP_INFO(this->get_logger(), "Service not available, waiting again...");
            }

            // 构造请求
            auto request = std::make_shared<Patrol::Request>();
            request->target_x = rand() % 15; // 生成0.00到15.00之间的随机数
            request->target_y = rand() % 15; // 生成0.00到15.00之间的随机数
            RCLCPP_INFO(this->get_logger(), "Sending patrol request: target_x=%.2f, target_y=%.2f", request->target_x, request->target_y);
        
            // 发送请求并等待响应
            // 异步发送请求，将返回一个std::future对象，一开始是未完成状态，等待服务端处理完请求后会变为完成状态，可以通过get()方法获取响应结果
            this->patrol_client_->async_send_request(request, [&](rclcpp::Client<Patrol>::SharedFuture result_future)->void{
                auto result = result_future.get();
                if(result->result == Patrol::Response::SUCCESS)
                {
                    RCLCPP_INFO(this->get_logger(), "Patrol request succeeded.");
                }
                else
                {
                    RCLCPP_WARN(this->get_logger(), "Patrol request failed.");
                }
            });
        });
    }
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<PatrolClient>("patrol_client");
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}