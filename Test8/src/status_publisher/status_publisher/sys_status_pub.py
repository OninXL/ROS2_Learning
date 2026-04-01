import rclpy
from status_interfaces.msg import SystemStatus
from rclpy.node import Node
import psutil
import platform

class SysStatusPublisher(Node):
    def __init__(self, node_name):
        super().__init__(node_name)
        self.status_publisher_ = self.create_publisher(SystemStatus, 'sys_status', 10)
        self.timer_ = self.create_timer(1.0, self.timer_callback)

    def timer_callback(self):
        # 获取系统状态信息
        cpu_percent = psutil.cpu_percent()
        memory_info = psutil.virtual_memory()
        net_io_counters = psutil.net_io_counters()
        
        # 创建并发布 SystemStatus 消息
        msg = SystemStatus()
        msg.stamp = self.get_clock().now().to_msg()
        msg.host_name = platform.node()
        msg.cpu_percent = cpu_percent
        msg.memory_percent = memory_info.percent
        msg.memory_total = memory_info.total/1024/1024  # 转换为 MB
        msg.memory_available = memory_info.available/1024/1024  # 转换为 MB
        msg.net_sent = net_io_counters.bytes_sent/1024/1024  # 转换为 MB
        msg.net_recv = net_io_counters.bytes_recv/1024/1024  # 转换为 MB

        self.get_logger().info(f'Publishing: {str(msg)}')
        self.status_publisher_.publish(msg)

def main():
    rclpy.init()
    Node = SysStatusPublisher('sys_status_publisher')
    rclpy.spin(Node)
    rclpy.shutdown()
    