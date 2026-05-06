import rclpy
from rclpy.node import Node
from chapt4_interfaces.srv import FaceDetector # type: ignore
import cv2
import face_recognition # type: ignore
from ament_index_python.packages import get_package_share_directory # 获取包绝对路径
from cv_bridge import CvBridge
import time
from rcl_interfaces.msg import SetParametersResult

class FaceDetectNode(Node):
    def __init__(self):
        super().__init__('face_detect_node')
        self.service_ = self.create_service(FaceDetector, 'face_detect', self.detect_face_callback)        
        self.bridge = CvBridge()
        
        # 声明参数并获取参数值,通过ros2参数服务器设置参数值
        self.declare_parameter('number_of_times_to_upsample', 1)
        self.declare_parameter('model', 'hog')
        self.number_of_times_to_upsample = self.get_parameter('number_of_times_to_upsample').value
        self.model = self.get_parameter('model').value

        self.default_image_path = get_package_share_directory('demo_python_service') + '/resource/default.jpg'
        self.get_logger().info(f"FaceDetectNode has been started. Service 'face_detect' is ready to receive requests.")

        # 注册参数更新的回调函数，当参数被更新时会自动调用这个函数
        self.add_on_set_parameters_callback(self.parameters_callback)

        # 直接设置值，底层自动组装参数对象并调用参数服务更新参数值
        # self.set_parameters([rclpy.Parameter('model', rclpy.Parameter.Type.STRING, 'cnn')])

    # 处理参数更新的回调函数
    def parameters_callback(self, parameters):
        for param in parameters:
            self.get_logger().info(f"Parameter '{param.name}' has been updated to: {param.value}")
            if param.name == 'number_of_times_to_upsample':
                self.number_of_times_to_upsample = param.value
            if param.name == 'model':
                self.model = param.value

        # 必须返回SetParametersResult对象，表示参数更新成功与否
        return SetParametersResult(successful=True)

    def detect_face_callback(self, request, response):
        if request.image.data and request.image.encoding:
            cv_image = self.bridge.imgmsg_to_cv2(request.image)
        else:
            cv_image = cv2.imread(self.default_image_path)
            self.get_logger().info(f"Using default image from: {self.default_image_path}")
        
        # cv_image 已经是OpenCV格式的图像了，可以直接使用face_recognition进行人脸检测
        start_time = time.time()
        self.get_logger().info("Starting face detection...")

        # 检测
        face_locations = face_recognition.face_locations(cv_image,
        number_of_times_to_upsample=self.number_of_times_to_upsample, model=self.model)

        response.use_time = time.time() - start_time
        response.number = len(face_locations)

        for (top, right, bottom, left) in face_locations:
            response.top.append(top)
            response.right.append(right)
            response.bottom.append(bottom)
            response.left.append(left)

        return response # 必须要返回response对象

def main():
    rclpy.init()
    node = FaceDetectNode()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()

