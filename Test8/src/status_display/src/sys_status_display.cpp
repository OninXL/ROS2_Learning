#include <QApplication>
#include <QLabel>
#include <QString>
#include <rclcpp/rclcpp.hpp>
#include <status_interfaces/msg/system_status.hpp>

using SystemStatus = status_interfaces::msg::SystemStatus;

class SysStatusDisplay : public rclcpp::Node
{
private:
    rclcpp::Subscription<SystemStatus>::SharedPtr subscriber_;
    QLabel *label_;

public:
    SysStatusDisplay() : Node("sys_status_display")
    {
        label_ = new QLabel();
        // 订阅系统状态消息，并在回调函数中更新标签显示
        subscriber_ = this->create_subscription<SystemStatus>("sys_status", 10,
        [&](const SystemStatus::SharedPtr msg) -> void
        {
            label_->setText(get_qstr_from_msg(msg));
        });
        label_->setText(get_qstr_from_msg(std::make_shared<SystemStatus>())); // 显示初始状态
        label_->show();
    }

    QString get_qstr_from_msg(const SystemStatus::SharedPtr msg)
    {
        std::stringstream show_str;
        show_str << "========== 系统状态可视化显示工具 ==========\n"
                 << "系统时间: \t" << msg->stamp.sec << "\ts\n"
                 << "主机名称: \t" << msg->host_name << "\t\n"
                 << "CPU使用率: \t" << msg->cpu_percent << "\t%\n"
                 << "内存使用率: \t" << msg->memory_percent << "\t%\n"
                 << "内存总大小: \t" << msg->memory_total << "\tMB\n"
                 << "内存剩余大小: \t" << msg->memory_available << "\tMB\n"
                 << "网络发送量: \t" << msg->net_sent << "\tMB\n"
                 << "网络接收量: \t" << msg->net_recv << "\tMB\n"
                 << "========================================";
        return QString::fromStdString(show_str.str());
    }
};

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    QApplication app(argc, argv);
    auto node = std::make_shared<SysStatusDisplay>();
    std::thread spin_thread([&]() -> void { rclcpp::spin(node); }); // 在单独的线程中运行ROS2节点
    spin_thread.detach(); // 分离线程，使其在后台运行
    app.exec(); // 执行应用，阻塞代码
    return 0;
}
