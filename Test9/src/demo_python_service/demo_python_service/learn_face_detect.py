import face_recognition
import cv2
from ament_index_python.packages import get_package_share_directory # 获取包绝对路径

def main():
    # 获取图片的绝对路径
    default_image_path = get_package_share_directory('demo_python_service') + '/resource/default.jpg'

    print(f"Loading image from: {default_image_path}")

    # cv2加载图片
    image = cv2.imread(default_image_path)

    # 检测人脸位置
    face_locations = face_recognition.face_locations(image, number_of_times_to_upsample=1, model="hog")

    # 绘制边框
    for (top, right, bottom, left) in face_locations:
        cv2.rectangle(image, (left, top), (right, bottom), (255, 0, 0), 4)

    # 显示结果
    cv2.imshow('Face Detection', image)
    cv2.waitKey(0)
