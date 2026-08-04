#ifndef ROS2_LEARNING_CPP__ARM_MOTION_HPP_
#define ROS2_LEARNING_CPP__ARM_MOTION_HPP_

#include <algorithm>
#include <cstdint>

namespace ros2_learning_cpp
{

// Plain, ROS-free arm motion math so it can be unit tested without spinning
// up any node infrastructure. Used by RobotArmNode's move_arm action.

// Advances `current` by at most `step_size` toward `target`, never
// overshooting it. `step_size` must be positive.
inline int32_t step_toward(int32_t current, int32_t target, int32_t step_size)
{
  return current + std::clamp(target - current, -step_size, step_size);
}

inline bool has_reached_target(int32_t current, int32_t target)
{
  return current == target;
}

}  // namespace ros2_learning_cpp

#endif  // ROS2_LEARNING_CPP__ARM_MOTION_HPP_
