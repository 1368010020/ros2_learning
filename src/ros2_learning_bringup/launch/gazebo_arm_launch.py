import os

from ament_index_python.packages import get_package_share_directory

from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node

import xacro

ROBOT_NAME = 'ros2_learning_arm'
WORLD_NAME = 'empty'


def generate_launch_description():
    pkg_ros_gz_sim = get_package_share_directory('ros_gz_sim')
    pkg_description = get_package_share_directory('ros2_learning_description')

    xacro_file = os.path.join(pkg_description, 'urdf', 'robot_arm.urdf.xacro')
    robot_description = {
        'robot_description': xacro.process_file(xacro_file).toxml(),
    }

    robot_state_publisher = Node(
        package='robot_state_publisher',
        executable='robot_state_publisher',
        name='robot_state_publisher',
        output='both',
        parameters=[robot_description],
    )

    # Headless: server only (-s), no GUI/rendering — Codespaces has no display.
    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(pkg_ros_gz_sim, 'launch', 'gz_sim.launch.py')
        ),
        launch_arguments={'gz_args': f'-r -s {WORLD_NAME}.sdf'}.items(),
    )

    spawn = Node(
        package='ros_gz_sim',
        executable='create',
        parameters=[{'name': ROBOT_NAME, 'topic': 'robot_description'}],
        output='screen',
    )

    bridge = Node(
        package='ros_gz_bridge',
        executable='parameter_bridge',
        arguments=[
            '/clock@rosgraph_msgs/msg/Clock[gz.msgs.Clock',
            f'/world/{WORLD_NAME}/model/{ROBOT_NAME}/joint_state'
            '@sensor_msgs/msg/JointState[gz.msgs.Model',
            '/shoulder_joint/cmd_pos@std_msgs/msg/Float64]gz.msgs.Double',
            '/elbow_joint/cmd_pos@std_msgs/msg/Float64]gz.msgs.Double',
        ],
        remappings=[
            (f'/world/{WORLD_NAME}/model/{ROBOT_NAME}/joint_state', '/joint_states'),
        ],
        output='screen',
    )

    return LaunchDescription([
        gazebo,
        spawn,
        bridge,
        robot_state_publisher,
    ])
