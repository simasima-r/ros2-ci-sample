// File: src/sample_cpp/include/sample_cpp/sensor_model.hpp
#ifndef SAMPLE_CPP__SENSOR_MODEL_HPP_
#define SAMPLE_CPP__SENSOR_MODEL_HPP_

#include <cmath>
#include <cstdint>
#include <stdexcept>

namespace sample_cpp {

// Generates a sine wave as a stand-in for a real sensor.
// The logic is kept free of ROS so that it can be unit tested on its own.
class SensorModel {
 public:
  SensorModel(double amplitude, std::uint64_t period_steps)
      : amplitude_(amplitude), period_steps_(period_steps) {
    if (period_steps_ == 0) {
      throw std::invalid_argument("period_steps must be 1 or greater");
    }
  }

  double sample(std::uint64_t step) const {
    const double two_pi = 2.0 * std::acos(-1.0);
    const double position =
        static_cast<double>(step % period_steps_) / static_cast<double>(period_steps_);
    return amplitude_ * std::sin(two_pi * position);
  }

 private:
  double amplitude_;
  std::uint64_t period_steps_;
};

}  // namespace sample_cpp

#endif  // SAMPLE_CPP__SENSOR_MODEL_HPP_
