cmake_minimum_required(VERSION 3.8)
project(ros2_orb_slam3)

# PYTHONPATH to your python site-packages
set(ENV{PYTHONPATH} "/opt/ros/jazzy/lib/python3.12/site-packages/")

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR}/CMakeModules)

if(NOT CMAKE_CXX_STANDARD)
  set (CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(message_filters REQUIRED)
find_package(Sophus REQUIRED)
find_package(Pangolin REQUIRED)
find_package(ORB_SLAM3 REQUIRED)

find_package(OpenCV REQUIRED COMPONENTS
  core 
  imgproc
  imgcodecs
  highgui
  calib3d
  features2d
)

include_directories(
  include
  ${/home/prashant/development/orb_slam3_ros2_ws/src/ORB-SLAM3-STEREO-FIXED}/include
  ${/home/prashant/development/orb_slam3_ros2_ws/src/ORB-SLAM3-STEREO-FIXED}/include/CameraModels
)

link_directories(
  include
)

add_executable(mono
  src/monocular/mono.cpp
  src/monocular/monocular_slam_node.cpp
)
ament_target_dependencies(mono rclcpp sensor_msgs cv_bridge ORB_SLAM3 Pangolin)
target_link_libraries(mono ${OpenCV_LIBS})

install(
  DIRECTORY launch config vocabulary
  DESTINATION share/${PROJECT_NAME}
)

install(TARGETS mono
  DESTINATION lib/${PROJECT_NAME})

ament_package()

