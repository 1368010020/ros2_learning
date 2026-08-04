// Copyright 2026 ROS2 Learner
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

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
