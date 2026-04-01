#include "iostream"
#include "functional"

void save_with_free_fun(const std::string &file_name)
{
    std::cout << "Free fun saving file: " << file_name << std::endl;
}

class FileSaver
{
public:
    FileSaver() = default;
    ~FileSaver() = default;

    void save_with_member_fun(const std::string &file_name)
    {
        std::cout << "Member fun saving file: " << file_name << std::endl;
    }
};

int main()
{
    FileSaver file_saver; // 创建 FileSaver 类的实例

    // lambda函数
    auto save_with_lambda_fun = [](const std::string &file_name) {
        std::cout << "Lambda fun saving file: " << file_name << std::endl;
    };

    save_with_free_fun("free_fun.txt"); // 调用 free function
    file_saver.save_with_member_fun("member_fun.txt"); // 调用 member function
    save_with_lambda_fun("lambda_fun.txt"); // 调用 lambda function

    std::function<void(const std::string &)> save_free_fun = save_with_free_fun;
    std::function<void(const std::string &)> save_member_fun = std::bind(&FileSaver::save_with_member_fun, &file_saver, std::placeholders::_1);
    std::function<void(const std::string &)> save_lambda_fun = save_with_lambda_fun;

    // 统一调用方法
    save_free_fun("free_fun_func.txt"); // 调用 std::function 包装的 free function
    save_member_fun("member_fun_func.txt"); // 调用 std::function 包装的 member function
    save_lambda_fun("lambda_fun_func.txt"); // 调用 std::function 包装的 lambda function

    return 0;
}
