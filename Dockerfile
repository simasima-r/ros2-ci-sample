# File: Dockerfile
#
# Stage "build": resolve dependencies, build the workspace and run the tests.
# Stage "runtime": a smaller image that contains only the built packages.

FROM ros:humble AS build

SHELL ["/bin/bash", "-o", "pipefail", "-c"]
WORKDIR /ws

COPY src/ src/

RUN apt-get update \
    && rosdep update --rosdistro "${ROS_DISTRO}" \
    && rosdep install --from-paths src --ignore-src -r -y \
    && rm -rf /var/lib/apt/lists/*

RUN source "/opt/ros/${ROS_DISTRO}/setup.bash" \
    && colcon build --base-paths src --cmake-args -DCMAKE_BUILD_TYPE=Release

RUN source "/opt/ros/${ROS_DISTRO}/setup.bash" \
    && colcon test --base-paths src --event-handlers console_cohesion+ \
    && colcon test-result --verbose


FROM ros:humble-ros-core AS runtime

WORKDIR /ws

COPY --from=build /ws/install /ws/install
COPY docker/entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh

ENTRYPOINT ["/entrypoint.sh"]
CMD ["bash"]
