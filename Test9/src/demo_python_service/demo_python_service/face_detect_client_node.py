import rclpy
from rclpy.node import Node
from chapt4_interfaces.srv import FaceDetector # type: ignore
import cv2
from ament_index_python.packages import get_package_share_directory # 获取包绝对路径
from cv_bridge import CvBridge
from rcl_interfaces.srv import SetParameters
from rcl_interfaces.msg import Parameter, ParameterValue, ParameterType

class FaceDetectClientNode(Node):
    def __init__(self):
        super().__init__('face_detect_client_node')
        self.bridge = CvBridge()
        self.default_image_path = get_package_share_directory('demo_python_service') + '/resource/test_image.jpg'
        self.get_logger().info(f"FaceDetectClientNode has been started. Ready to call service 'face_detect'.")
        self.client_ = self.create_client(FaceDetector, 'face_detect')
        self.image = cv2.imread(self.default_image_path)

    # 调用参数服务更新参数值
    def call_set_parameters(self, parameters):
        # 创建一个新的客户端来调用参数服务
        set_parameters_client = self.create_client(SetParameters, '/face_detect_node/set_parameters')
        while not set_parameters_client.wait_for_service(timeout_sec=1.0):
            self.get_logger().info('Parameter service not available, waiting again...')

        # 构造请求
        request = SetParameters.Request()
        request.parameters = parameters

        # 发送请求并等待响应
        future = set_parameters_client.call_async(request) # 使用参数服务客户端发送请求
        rclpy.spin_until_future_complete(self, future) # 等待服务端响应，并让节点继续处理其他事件，直到future完成
        response = future.result() # 获取响应结果
        return response
    
    # 根据用户输入更新参数值
    def update_detect_model(self, model="hog"):
        # 这么复杂的创建是因为有Parameter/ParameterValue/ParameterType三层结构
        # 创建参数对象
        param = Parameter()
        param.name = 'model'
        param_value = ParameterValue()
        param_value.string_value = model
        param_value.type = ParameterType.PARAMETER_STRING

        # 赋值
        param.value = param_value

        # 更新参数值
        response = self.call_set_parameters([param])
        for result in response.results:
            self.get_logger().info(f"Parameter update result: successful={result.successful}, reason='{result.reason}'")

    def send_request(self):
        # 判断服务是否可用
        while not self.client_.wait_for_service(timeout_sec=1.0):
            self.get_logger().info('Service not available, waiting again...')
        
        # 构造请求
        request = FaceDetector.Request()
        request.image = self.bridge.cv2_to_imgmsg(self.image)

        # 发送请求并等待响应
        future = self.client_.call_async(request) # future并不包含响应结果，而是一个占位符，真正的响应结果会在响应完成时被设置到future对象中
        # while future.done() is False:
        #     time.sleep(1.0) # 休眠等待响应完成，但这样会阻塞节点，无法处理其他事件，导致永远无法完成响应
        
        # 定义一个回调函数，在响应完成时被调用，就不会阻塞节点了
        def response_callback(future):
            response = future.result() # 获取响应结果
            self.get_logger().info(f"Received response: used_time={response.use_time:.4f}s, detected_person_number={response.number}")
            # self.show_response(response) # 暂时不显示结果了，因为会阻塞节点

        future.add_done_callback(response_callback)

        # 这种方式会阻塞节点，只能调用一次，之后就无法处理其他事件了
        # rclpy.spin_until_future_complete(self, future) # 等待服务端响应，并让节点继续处理其他事件，直到future完成
        # response = future.result() # 获取响应结果
        # self.get_logger().info(f"Received response: used_time={response.use_time:.4f}s, detected_person_number={response.number}")
        # self.show_response(response)

    def show_response(self, response):
        for i in range(response.number):
            top = response.top[i]
            right = response.right[i]
            bottom = response.bottom[i]
            left = response.left[i]
            cv2.rectangle(self.image, (left, top), (right, bottom), (255, 0, 0), 4)

        cv2.imshow('Face Detection Result', self.image)
        cv2.waitKey(0) # 也是一个阻塞函数，会影响spin，所以只能在收到响应后调用一次


def main():
    rclpy.init()
    node = FaceDetectClientNode()
    node.update_detect_model("hog") 
    node.send_request()
    node.update_detect_model("cnn") 
    node.send_request()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()