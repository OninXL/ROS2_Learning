cmake_minimum_required(VERSION 3.8)
project(demo_cpp_topic)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(turtlesim REQUIRED)

add_executable(turtle_circle_node src/turtle_circle_node.cpp) # 添加可执行文件
add_executable(turtle_control_node src/turtle_control_node.cpp)

ament_target_dependencies(turtle_circle_node rclcpp geometry_msgs turtlesim) # 添加依赖
ament_target_dependencies(turtle_control_node rclcpp geometry_msgs turtlesim)

install(TARGETS
  turtle_circle_node
  turtle_control_node
  DESTINATION lib/${PROJECT_NAME}
) # 安装可执行文件

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
