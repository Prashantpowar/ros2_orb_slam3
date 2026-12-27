from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os

def generate_launch_description():
    pkg_name = 'ros2_orb_slam3'
    pkg_share = get_package_share_directory(pkg_name)

    config_file = os.path.join(
        pkg_share,
        'config',
        'gz_bridge.yaml'
    )

    bridge_node = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        name='ros_gz_bridge',
        output='screen',
        parameters=[
            {'config_file' : config_file}
        ]
    )

    return LaunchDescription([
        bridge_node
    ])