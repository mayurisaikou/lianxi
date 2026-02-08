cmake_minimum_required(VERSION 3.8)
project(yolo11_onnx_infer)

find_package(OpenCV REQUIRED)

include_directories(
${OpenCV_INCLUDE_DIRS}
$ENV{ONNXRUNTIME_DIR}/include
)

link_directories(
$ENV{ONNXRUNTIME_DIR}/lib
)

add_executable(yolo11_infer onnx_infer.cpp)

target_link_libraries(yolo11_infer
${OpenCV_LIBS}
onnxruntime
)
