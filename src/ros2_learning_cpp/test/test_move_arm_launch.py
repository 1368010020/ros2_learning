import unittest

import launch
from launch.actions import EmitEvent, RegisterEventHandler
from launch.event_handlers import OnProcessStart
from launch.events import matches_action
from launch_ros.actions import LifecycleNode
from launch_ros.event_handlers import OnStateTransition
from launch_ros.events.lifecycle import ChangeState
import launch_testing
import launch_testing.actions
import launch_testing.asserts

from lifecycle_msgs.msg import Transition

import rclpy
from rclpy.action import ActionClient

from ros2_learning_interfaces.action import MoveArm


def generate_test_description():
    robot_arm = LifecycleNode(
        package='ros2_learning_cpp',
        executable='robot_arm_node',
        name='robot_arm_1',
        namespace='',
        parameters=[{'arm_name': 'arm1', 'publish_rate_hz': 5.0}],
    )

    configure_on_start = RegisterEventHandler(
        OnProcessStart(
            target_action=robot_arm,
            on_start=[EmitEvent(event=ChangeState(
                lifecycle_node_matcher=matches_action(robot_arm),
                transition_id=Transition.TRANSITION_CONFIGURE,
            ))],
        )
    )
    activate_on_configured = RegisterEventHandler(
        OnStateTransition(
            target_lifecycle_node=robot_arm,
            goal_state='inactive',
            entities=[EmitEvent(event=ChangeState(
                lifecycle_node_matcher=matches_action(robot_arm),
                transition_id=Transition.TRANSITION_ACTIVATE,
            ))],
        )
    )

    return launch.LaunchDescription([
        robot_arm,
        configure_on_start,
        activate_on_configured,
        launch_testing.actions.ReadyToTest(),
    ])


class TestMoveArmAction(unittest.TestCase):
    """
    Integration test for the move_arm action.

    Launches a real robot_arm_node and drives it over the move_arm action,
    exercising the whole stack (lifecycle activation, action server,
    arm_motion stepping logic) end to end.
    """

    @classmethod
    def setUpClass(cls):
        rclpy.init()

    @classmethod
    def tearDownClass(cls):
        rclpy.shutdown()

    def setUp(self):
        self.node = rclpy.create_node('test_move_arm_client')
        self.action_client = ActionClient(self.node, MoveArm, '/arm1/move_arm')

    def tearDown(self):
        self.node.destroy_node()

    def test_move_arm_reaches_target(self):
        self.assertTrue(
            self.action_client.wait_for_server(timeout_sec=10.0),
            'move_arm action server did not become available')

        goal_msg = MoveArm.Goal()
        goal_msg.target_position = 30

        send_goal_future = self.action_client.send_goal_async(goal_msg)
        rclpy.spin_until_future_complete(self.node, send_goal_future, timeout_sec=10.0)
        goal_handle = send_goal_future.result()
        self.assertIsNotNone(goal_handle)
        self.assertTrue(goal_handle.accepted, 'Goal was rejected')

        result_future = goal_handle.get_result_async()
        rclpy.spin_until_future_complete(self.node, result_future, timeout_sec=15.0)
        result = result_future.result().result

        self.assertTrue(result.success, result.message)
        self.assertEqual(result.final_position, 30)

    def test_out_of_range_goal_is_rejected(self):
        self.assertTrue(
            self.action_client.wait_for_server(timeout_sec=10.0),
            'move_arm action server did not become available')

        goal_msg = MoveArm.Goal()
        goal_msg.target_position = 999

        send_goal_future = self.action_client.send_goal_async(goal_msg)
        rclpy.spin_until_future_complete(self.node, send_goal_future, timeout_sec=10.0)
        goal_handle = send_goal_future.result()

        self.assertIsNotNone(goal_handle)
        self.assertFalse(goal_handle.accepted, 'Out-of-range goal should have been rejected')


@launch_testing.post_shutdown_test()
class TestProcessExit(unittest.TestCase):
    def test_exit_code(self, proc_info):
        launch_testing.asserts.assertExitCodes(proc_info)
