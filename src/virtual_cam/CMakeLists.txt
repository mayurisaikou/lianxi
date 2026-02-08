cmake_minimum_required(VERSION 3.8)
project(virtual_cam)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ===== 依赖 =====

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(OpenCV REQUIRED)

# ===== 可执行文件 =====

add_executable(yolo_node src/yolo_node.cpp)
# ===== ONNX Runtime =====
target_include_directories(yolo_node PRIVATE
  /home/mayuri/onnxruntime-linux-x64-1.17.3/include
)

target_link_directories(yolo_node PRIVATE
  /home/mayuri/onnxruntime-linux-x64-1.17.3/lib
)


ament_target_dependencies(
  yolo_node
  rclcpp
  sensor_msgs
  cv_bridge
)

target_link_libraries(yolo_node
  ${OpenCV_LIBS}
  onnxruntime
)


# ===== ONNX Runtime =====
include_directories(
  /home/mayuri/onnxruntime-linux-x64-1.17.3/include
)

link_directories(
  /home/mayuri/onnxruntime-linux-x64-1.17.3/lib
)

target_link_libraries(yolo_node
  onnxruntime
)

install(TARGETS
  yolo_node
  DESTINATION lib/${PROJECT_NAME}
)

add_executable(virtual_cam_node src/virtual_cam_node.cpp)

ament_target_dependencies(
  virtual_cam_node
  rclcpp
  sensor_msgs
  cv_bridge
  OpenCV
)

install(TARGETS
  virtual_cam_node
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
