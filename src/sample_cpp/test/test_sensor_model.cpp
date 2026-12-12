// File: src/sample_cpp/test/test_sensor_model.cpp
#include <stdexcept>

#include "gtest/gtest.h"
#include "sample_cpp/sensor_model.hpp"

TEST(SensorModel, StartsAtZero) {
  const sample_cpp::SensorModel model(2.0, 100);
  EXPECT_NEAR(model.sample(0), 0.0, 1e-9);
}

TEST(SensorModel, ReachesAmplitudeAtQuarterPeriod) {
  const sample_cpp::SensorModel model(2.0, 100);
  EXPECT_NEAR(model.sample(25), 2.0, 1e-9);
}

TEST(SensorModel, RepeatsEveryPeriod) {
  const sample_cpp::SensorModel model(1.5, 40);
  EXPECT_NEAR(model.sample(7), model.sample(47), 1e-9);
}

TEST(SensorModel, RejectsZeroPeriod) {
  EXPECT_THROW(sample_cpp::SensorModel(1.0, 0), std::invalid_argument);
}
