#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>
#include "/home/mayuri/projects/as_training-2025/weight/onnx_infer.cpp"  // 引用 YOLO11Detector

class YoloNode : public rclcpp::Node
{
public:
    YoloNode()
    : Node("yolo_node"),
      detector_("/home/mayuri/projects/as_training-2025/weight/best.onnx")  // 加载模型路径
    {
        // 创建订阅者，订阅 /image_raw 话题
        subscription_ = this->create_subscription<sensor_msgs::msg::Image>(
            "/image_raw", 10, std::bind(&YoloNode::imageCallback, this, std::placeholders::_1));

        RCLCPP_INFO(this->get_logger(), "YOLO Node Started");
    }

private:
    void imageCallback(const sensor_msgs::msg::Image::SharedPtr msg)
    {
        cv::Mat frame;
        try
        {
            // 将 ROS 图像消息转换为 OpenCV 图像
            frame = cv_bridge::toCvCopy(msg, "bgr8")->image;
        }
        catch (...)
        {
            RCLCPP_ERROR(this->get_logger(), "cv_bridge conversion failed");
            return;
        }

        // 使用 YOLO11Detector 进行检测
        auto detections = detector_.detect(frame);

        // 绘制检测框
        drawDetections(frame, detections);

        // 显示图像
        cv::imshow("YOLO Detection", frame);
        cv::waitKey(1);
    }

    // 绘制检测框的函数
    void drawDetections(cv::Mat &image, const std::vector<Detection> &detections)
    {
        for (const auto &det : detections)
        {
            // 绘制矩形框
            cv::rectangle(image, det.box, cv::Scalar(0, 255, 0), 2);  // 绿色框
            // 显示置信度
            cv::putText(image, std::to_string(static_cast<int>(det.confidence * 100)) + "%", 
                        det.box.tl(), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 255, 0), 1);
        }
    }

    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr subscription_;
    YOLO11Detector detector_;  // YOLO11Detector 类实例
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<YoloNode>());
    rclcpp::shutdown();
    return 0;
}
