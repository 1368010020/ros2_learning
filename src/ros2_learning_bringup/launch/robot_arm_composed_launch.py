from launch import LaunchDescription
from launch_ros.actions import ComposableNodeContainer
from launch_ros.descriptions import ComposableNode


def generate_launch_description():
    # Same robot_arm_node + robot_arm_monitor pairing as
    # robot_arm_monitor_launch.py, but loaded as pluginlib components into a
    # single component_container process instead of two separate
    # `ros2 run` processes. With use_intra_process_comms enabled, messages
    # between them (ArmStatus, DiagnosticArray) are passed in-process as a
    # shared_ptr rather than serialized and sent through DDS.
    #
    # Composable nodes aren't driven by the OnProcessStart launch-event
    # pattern used elsewhere in this project (that pattern targets a whole
    # process starting, and a component never starts its own process) --
    # drive the lifecycle by hand after the container comes up:
    #   ros2 lifecycle set /robot_arm_1 configure
    #   ros2 lifecycle set /robot_arm_1 activate
    container = ComposableNodeContainer(
        name='robot_arm_container',
        namespace='',
        package='rclcpp_components',
        executable='component_container',
        composable_node_descriptions=[
            ComposableNode(
                package='ros2_learning_cpp',
                plugin='ros2_learning_cpp::RobotArmNode',
                name='robot_arm_1',
                parameters=[{'arm_name': 'arm1', 'publish_rate_hz': 1.0}],
                extra_arguments=[{'use_intra_process_comms': True}],
            ),
            ComposableNode(
                package='ros2_learning_cpp',
                plugin='ros2_learning_cpp::RobotArmMonitor',
                name='robot_arm_monitor',
                extra_arguments=[{'use_intra_process_comms': True}],
            ),
        ],
        output='screen',
    )

    return LaunchDescription([container])
