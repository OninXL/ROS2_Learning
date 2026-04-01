#include "iostream"
#include "thread"
#include "chrono"
#include "functional"
#include "cpp-httplib/httplib.h"

class Download
{
public:
    void download(const std::string &host, const std::string &path,
                  const std::function<void(const std::string &, const std::string &)> &callback_word_count)
    {
        std::cout << "Thread ID: " << std::this_thread::get_id() << std::endl;
        httplib::Client cli(host);     // 创建一个 HTTP 客户端对象
        auto res = cli.Get(path);      // 发送 GET 请求，获取指定路径的内容
        if (res && res->status == 200) // 如果请求成功，调用回调函数处理结果
        {
            callback_word_count(path, res->body); // 这里是真正调用回调函数的地方，传入下载的内容和路径
        }
    }

    void start_download(const std::string &host, const std::string &path,
                        const std::function<void(const std::string &, const std::string &)> &callback_word_count)
    {
        // 使用 std::bind 将成员函数和参数绑定起来，创建一个可调用对象
        auto download_func = std::bind(&Download::download, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3);
        std::thread thread(download_func, host, path, callback_word_count); // 创建一个线程来执行下载任务
        thread.detach();                                                    // 分离线程，让它在后台运行
    }
};

int main()
{
    auto d = Download();
    // 定义一个 lambda 表达式作为回调函数，用于处理下载结果
    auto word_count = [](const std::string &path, const std::string &result) -> void
    {
        std::cout << "Path: " << path << ", Word Count: " << result.length() << std::endl;
    };

    // 启动多个下载任务，分别下载不同的文本文件，并使用相同的回调函数处理结果
    d.start_download("http://0.0.0.0:8000", "/novel1.txt", word_count); // 此时传入的word_count是一个可调用对象
    d.start_download("http://0.0.0.0:8000", "/novel2.txt", word_count);
    d.start_download("http://0.0.0.0:8000", "/novel3.txt", word_count);

    std::this_thread::sleep_for(std::chrono::seconds(5)); // 等待下载完成
    return 0;
}