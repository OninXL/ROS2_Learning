#include "rclcpp/rclcpp.hpp"

class PersonNode : public rclcpp::Node
{
private:
    std::string name_;
    int age_;

public:
    PersonNode(const std::string &node_name, const std::string &name, const int &age) : Node(node_name)
    {
        this->name_ = name;
        this->age_ = age;
    }

    void eat(const std::string &food_name)
    {
        RCLCPP_INFO(this->get_logger(), "I'm %s, %d years old and I'm eating %s.",
                    this->name_.c_str(), this->age_, food_name.c_str());
    }
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);                                                    // 初始化 ROS 2
    auto person_node = std::make_shared<PersonNode>("person_node", "Alice", 30); // 创建一个名为 "person_node" 的节点
    RCLCPP_INFO(person_node->get_logger(), "Hello, I'm a PersonNode!");          // 输出日志信息
    person_node->eat("apple");                                                   // 调用 eat 方法
    rclcpp::spin(person_node);                                                   // 进入循环，等待回调函数被触发
    rclcpp::shutdown();                                                          // 关闭 ROS 2
    return 0;
}
