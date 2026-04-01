import rclpy
from rclpy.node import Node
import requests
from example_interfaces.msg import String
from queue import Queue

class NovelPubNode(Node):
    def __init__(self, node_name):
        super().__init__(node_name)
        self.get_logger().info(f'{node_name} has been started.')
        self.novel_queue = Queue() # 小说内容队列
        self.novel_publisher = self.create_publisher(String, 'novel', 10) # 创建一个发布者，发布String类型的消息，主题名为'novel'
        self.create_timer(5.0, self.timer_callback) # 每5秒调用一次timer_callback

    def timer_callback(self):
        if self.novel_queue.qsize() > 0:
            line = self.novel_queue.get() # 从队列中获取一行小说内容
            msg = String()
            msg.data = line
            self.novel_publisher.publish(msg) # 发布小说内容
            self.get_logger().info(f'{msg} has been published.')

    def download(self, url):
        response = requests.get(url) # 发送HTTP GET请求下载小说内容
        response.encoding = 'utf-8'
        text = response.text # 获取响应文本内容
        self.get_logger().info(f'Novel content downloaded from {url}, length: {len(text)} characters.')
        for line in text.splitlines():
            self.novel_queue.put(line) # 将小说内容逐行放入队列中

def main():
    rclpy.init()
    node = NovelPubNode('novel_pub')
    node.download('http://0.0.0:8000/novel1.txt')
    rclpy.spin(node)
    rclpy.shutdown()