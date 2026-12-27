#include "monocular_slam_node.hpp"

#include<opencv2/core/core.hpp>

using std::placeholders::_1;

MonocularSlamNode::MonocularSlamNode(ORB_SLAM3::System* pSLAM)
:   Node("ORB_SLAM3_ROS2")
{
    m_SLAM = pSLAM;
    // std::cout << "slam changed" << std::endl;
    m_image_subscriber = this->create_subscription<ImageMsg>(
        "/camera",
        10,
        std::bind(&MonocularSlamNode::GrabImage, this, std::placeholders::_1));
    std::cout << "slam changed" << std::endl;
}

MonocularSlamNode::~MonocularSlamNode()
{
    // Stop all threads
    m_SLAM->Shutdown();

    // Save camera trajectory
    m_SLAM->SaveKeyFrameTrajectoryTUM("KeyFrameTrajectory.txt");
    m_SLAM->SaveTrajectoryTUM("CameraFrameTrajectory.txt");
}

// void MonocularSlamNode::GrabImage(const ImageMsg::SharedPtr msg)
// {
//     // Copy the ros image message to cv::Mat.
//     try
//     {
//         m_cvImPtr = cv_bridge::toCvCopy(msg);
//     }
//     catch (cv_bridge::Exception& e)
//     {
//         RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
//         return;
//     }

//     std::cout<<"one frame has been sent"<<std::endl;
//     m_SLAM->TrackMonocular(m_cvImPtr->image, Utility::StampToSec(msg->header.stamp));
// }


void MonocularSlamNode::GrabImage(const ImageMsg::SharedPtr msg)
{
    // Convert ROS image to OpenCV image
    try
    {
        m_cvImPtr = cv_bridge::toCvCopy(msg, sensor_msgs::image_encodings::MONO8);
    }
    catch (cv_bridge::Exception& e)
    {
        RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
        return;
    }

    // Resize image to 640x480
    cv::Mat resizedImage;

    cv::resize(
        m_cvImPtr->image,
        resizedImage,
        cv::Size(640, 480)
    );

    // std::cout << "Image size: " << resizedImage.cols << " x " << resizedImage.rows << std::endl;

    std::cout<<"one frame has been sent"<<std::endl;


    // Pass resized image to ORB-SLAM3
    m_SLAM->TrackMonocular(resizedImage,Utility::StampToSec(msg->header.stamp));
}
