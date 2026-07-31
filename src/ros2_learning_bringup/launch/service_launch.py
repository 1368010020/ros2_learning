from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(
            package='ros2_learning_cpp',
            executable='service_server',
            name='add_two_ints_server',
        ),
        Node(
            package='ros2_learning_cpp',
            executable='service_client',
            name='add_two_ints_client',
        ),
    ])
