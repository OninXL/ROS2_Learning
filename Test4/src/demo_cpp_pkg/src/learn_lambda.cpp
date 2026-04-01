#include "iostream"
#include "algorithm"

int main()
{
    // lambda不是函数，而是一个匿名函数 <对象>，可以直接调用
    // 默认捕获是const
    // [=]   全部值捕获
    // [&]   全部引用捕获
    auto add = [](int a, int b) { return a + b; }; // 定义一个 lambda 表达式，接受两个整数参数并返回它们的和
    int result = add(3, 5); // 调用 lambda 表达式，传入参数 3 和 5，并将结果存储在 result 变量中
    auto print_result = [result]() { std::cout << "The result is: " << result << std::endl; }; // 定义另一个 lambda 表达式，接受一个整数参数并打印结果
    print_result(); // 调用 print_result lambda 表达式，传入 result 变量并打印结果
    return 0;
}