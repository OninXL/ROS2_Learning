import espeakng
import rclpy
from rclpy.node import Node
from example_interfaces.msg import String
from queue import Queue
import threading
import time

class NovelSubNode(Node):
    def __init__(self, node_name):
        super().__init__(node_name)
        self.get_logger().info(f'{node_name} has been started.')
        self.novle_queue = Queue() # 小说内容队列
        self.novel_subscriber = self.create_subscription(String, 'novel', self.novel_callback, 10) # 创建一个订阅者，订阅String类型的消息，主题名为'novel'
        self.speech_thread = threading.Thread(target=self.speak_novel) # 创建一个线程用于朗读小说内容
        self.speech_thread.start() # 启动朗读线程

    def novel_callback(self, msg):
        self.novle_queue.put(msg.data) # 将接收到的小说内容放入队列中

    def speak_novel(self):
        speaker = espeakng.Speaker() # 创建一个espeakng的Speaker对象
        speaker.voice = 'zh' # 设置语音为中文
        # 检测上下文环境，确保ROS2节点正常运行并且可以接收消息
        while rclpy.ok():
            if self.novle_queue.qsize() > 0:
                line = self.novle_queue.get() # 从队列中获取一行小说内容
                self.get_logger().info(f'Now speaking: {line}')
                speaker.say(line) # 使用espeakng朗读小说内容
                speaker.wait() # 等待朗读完成
            else:
                time.sleep(1) # 如果队列为空，等待一段时间后继续检查，避免CPU占用过高

def main():
    rclpy.init()
    node = NovelSubNode('novel_sub')
    rclpy.spin(node)
    rclpy.shutdown()