from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(
            package='ros2_learning_cpp',
            executable='robot_arm_node',
            name='robot_arm_1',
            parameters=[{'arm_name': 'arm1'}]
        ),
        Node(
            package='ros2_learning_cpp',
            executable='robot_arm_node',
            name='robot_arm_2',
            parameters=[{'arm_name': 'arm2'}]
        ),
        Node(
            package='ros2_learning_cpp',
            executable='robot_arm_monitor',
            name='robot_arm_monitor'
        ),
    ])
