from launch import LaunchDescription
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():

    pkg_name = 'ros2_orb_slam3'
    pkg_share = get_package_share_directory(pkg_name)

    vocabulary = os.path.join(
        pkg_share,
        'vocabulary',
        'ORBvoc.txt'
    )

    settings = os.path.join(
        pkg_share,
        'config',
        'monocular',
        'EuRoC.yaml'
    )

    orb_node = Node(
        package='ros2_orb_slam3',
        executable='mono',
        name='ros2_orb_slam3',
        output='screen',
        arguments=[
            vocabulary,
            settings
        ]
    )

    return LaunchDescription([
        orb_node
    ])