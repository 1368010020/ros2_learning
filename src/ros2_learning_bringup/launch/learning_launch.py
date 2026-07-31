from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(
            package='ros2_learning_cpp',
            executable='publisher_member_function',
            name='learning_publisher'
        ),
        Node(
            package='ros2_learning_cpp',
            executable='subscriber_member_function',
            name='learning_subscriber'
        ),
    ])
