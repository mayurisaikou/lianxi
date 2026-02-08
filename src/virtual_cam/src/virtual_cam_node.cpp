#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>

class VirtualCamNode : public rclcpp::Node
{
public:
    VirtualCamNode()
    : Node("virtual_cam_node")
    {
        publisher_ = this->create_publisher<sensor_msgs::msg::Image>("/image_raw", 10);
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&VirtualCamNode::publish_image, this)
        );
    }

private:
    void publish_image()
    {
        // 创建一个黑色背景的图像
        cv::Mat frame = cv::Mat::zeros(480, 640, CV_8UC3);  

        // 在图像中绘制一个简单的锥桶
        cv::Point points[3] = {cv::Point(300, 400), cv::Point(340, 400), cv::Point(320, 350)};
        cv::fillConvexPoly(frame, points, 3, cv::Scalar(0, 165, 255));  // 使用橙色绘制锥桶

        // 在图像上添加文本
        cv::putText(frame, "Virtual Camera Feed", cv::Point(50, 240), cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 255, 0), 2);

        // 将 OpenCV 图像转换为 ROS 图像消息
        auto message = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", frame).toImageMsg();
        
        // 发布图像
        publisher_->publish(*message);
    }

    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<VirtualCamNode>());
    rclcpp::shutdown();
    return 0;
}
