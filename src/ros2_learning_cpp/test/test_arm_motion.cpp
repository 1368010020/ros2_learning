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

#include "gtest/gtest.h"
#include "ros2_learning_cpp/arm_motion.hpp"

using ros2_learning_cpp::has_reached_target;
using ros2_learning_cpp::step_toward;

TEST(StepToward, MovesTowardHigherTarget)
{
  EXPECT_EQ(step_toward(0, 100, 5), 5);
}

TEST(StepToward, MovesTowardLowerTarget)
{
  EXPECT_EQ(step_toward(50, 0, 5), 45);
}

TEST(StepToward, DoesNotOvershootWhenCloserThanStepSize)
{
  EXPECT_EQ(step_toward(98, 100, 5), 100);
  EXPECT_EQ(step_toward(3, 0, 5), 0);
}

TEST(StepToward, StaysPutWhenAlreadyAtTarget)
{
  EXPECT_EQ(step_toward(42, 42, 5), 42);
}

TEST(StepToward, ExactStepBoundaryLandsPrecisely)
{
  EXPECT_EQ(step_toward(0, 5, 5), 5);
}

TEST(HasReachedTarget, TrueOnlyWhenEqual)
{
  EXPECT_TRUE(has_reached_target(50, 50));
  EXPECT_FALSE(has_reached_target(49, 50));
  EXPECT_FALSE(has_reached_target(51, 50));
}
