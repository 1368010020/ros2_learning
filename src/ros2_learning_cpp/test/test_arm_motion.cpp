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
