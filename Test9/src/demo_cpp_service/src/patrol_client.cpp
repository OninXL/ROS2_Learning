#include "rclcpp/rclcpp.hpp"
#include "chapt4_interfaces/srv/patrol.hpp"
#include <chrono>
#include <ctime>
#include "rcl_interfaces/msg/parameter.hpp"
#include "rcl_interfaces/msg/parameter_value.hpp"
#include "rcl_interfaces/msg/parameter_type.hpp"
#include "rcl_interfaces/srv/set_parameters.hpp"

using SetParameters = rcl_interfaces::srv::SetParameters;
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
        timer_ = this->create_wall_timer(
            5s, [&]()->void
            {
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
                this->patrol_client_->async_send_request(
                    request, [&](rclcpp::Client<Patrol>::SharedFuture result_future)->void
                    {
                        auto result = result_future.get();
                        if(result->result == Patrol::Response::SUCCESS)
                        {
                            RCLCPP_INFO(this->get_logger(), "Patrol request succeeded.");
                        }
                        else
                        {
                            RCLCPP_WARN(this->get_logger(), "Patrol request failed.");
                        }
                    }
                );
            }
        );
    }

    // 创建客户端发送请求并返回结果
    SetParameters::Response::SharedPtr call_set_parameter(rcl_interfaces::msg::Parameter &parameter)
    {
        auto param_client = this->create_client<SetParameters>("/turtle_control_node/set_parameters"); // 创建客户端,与服务端的服务名一致
        // 检测服务端是否可用
        while(!param_client->wait_for_service(1s))
        {
            if(!rclcpp::ok()) // 一般在程序被中断时，rclcpp::ok()会返回false
            {
                RCLCPP_ERROR(this->get_logger(), "RCLCPP interrupted while waiting for the service. Exiting.");
                return nullptr;
            }
            RCLCPP_INFO(this->get_logger(), "Service not available, waiting again...");
        }

        // 构造请求
        auto request = std::make_shared<SetParameters::Request>();
        request->parameters.push_back(parameter); // 将参数添加到请求中
        
        // 发送请求并等待响应
        auto future = param_client->async_send_request(request);
        rclcpp::spin_until_future_complete(this->get_node_base_interface(), future); // 阻塞等待服务端处理完请求，直到future变为完成状态
        auto response = future.get();
        return response;
    }

    // 更新参数
    void update_service_param_k(double k)
    {
        // 构造参数对象
        auto param = rcl_interfaces::msg::Parameter();
        param.name = "k"; // 参数名

        // 创建参数值
        auto param_value = rcl_interfaces::msg::ParameterValue();
        param_value.type = rcl_interfaces::msg::ParameterType::PARAMETER_DOUBLE;
        param_value.double_value = k; // 设置参数值
        param.value = param_value; // 将参数值赋给参数对象

        // 请求更新并参数处理
        auto response = this->call_set_parameter(param);
        if(response == NULL)
        {
            RCLCPP_ERROR(this->get_logger(), "Failed to call set_parameter service."); 
            return;
        }
        for(auto result : response->results)
        {
            if(result.successful)
            {
                RCLCPP_INFO(this->get_logger(), "Parameter 'k' updated successfully to %.2f.", k);
            }
            else
            {
                RCLCPP_ERROR(this->get_logger(), "Failed to update parameter 'k'. Reason: %s", result.reason.c_str());
            }
        }
    }
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<PatrolClient>("patrol_client");
    node->update_service_param_k(4.0); // 更新服务端参数k的值为4.0
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}