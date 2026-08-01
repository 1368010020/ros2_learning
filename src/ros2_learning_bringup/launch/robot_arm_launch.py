import os

from ament_index_python.packages import get_package_share_directory

from launch import LaunchDescription
from launch.actions import EmitEvent, RegisterEventHandler
from launch.event_handlers import OnProcessStart
from launch.events import matches_action
from launch_ros.actions import LifecycleNode
from launch_ros.event_handlers import OnStateTransition
from launch_ros.events.lifecycle import ChangeState

from lifecycle_msgs.msg import Transition


def configure_on_start(node):
    return RegisterEventHandler(
        OnProcessStart(
            target_action=node,
            on_start=[
                EmitEvent(event=ChangeState(
                    lifecycle_node_matcher=matches_action(node),
                    transition_id=Transition.TRANSITION_CONFIGURE,
                )),
            ],
        )
    )


def activate_on_configured(node):
    return RegisterEventHandler(
        OnStateTransition(
            target_lifecycle_node=node,
            goal_state='inactive',
            entities=[
                EmitEvent(event=ChangeState(
                    lifecycle_node_matcher=matches_action(node),
                    transition_id=Transition.TRANSITION_ACTIVATE,
                )),
            ],
        )
    )


def generate_launch_description():
    params_file = os.path.join(
        get_package_share_directory('ros2_learning_bringup'),
        'config',
        'robot_arm_params.yaml',
    )

    arm1 = LifecycleNode(
        package='ros2_learning_cpp',
        executable='robot_arm_node',
        name='robot_arm_1',
        namespace='',
        parameters=[params_file],
    )
    arm2 = LifecycleNode(
        package='ros2_learning_cpp',
        executable='robot_arm_node',
        name='robot_arm_2',
        namespace='',
        parameters=[params_file],
    )

    return LaunchDescription([
        arm1,
        arm2,
        # Demo convenience: drive each node straight from unconfigured ->
        # inactive -> active on startup, the way a bringup/lifecycle manager
        # normally would.
        configure_on_start(arm1),
        configure_on_start(arm2),
        activate_on_configured(arm1),
        activate_on_configured(arm2),
    ])
