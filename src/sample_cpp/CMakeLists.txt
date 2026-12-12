# File: src/sample_cpp/CMakeLists.txt
cmake_minimum_required(VERSION 3.8)
project(sample_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

add_executable(sensor_node src/sensor_node.cpp)
target_include_directories(sensor_node PRIVATE include)
target_compile_features(sensor_node PRIVATE cxx_std_17)
ament_target_dependencies(sensor_node rclcpp std_msgs)

install(TARGETS sensor_node
  DESTINATION lib/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  ament_add_gtest(test_sensor_model test/test_sensor_model.cpp)
  target_include_directories(test_sensor_model PRIVATE include)
  target_compile_features(test_sensor_model PRIVATE cxx_std_17)
endif()

ament_package()
