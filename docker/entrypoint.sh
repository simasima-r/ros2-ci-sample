#!/bin/bash
# File: docker/entrypoint.sh
# Loads the ROS 2 environment and the built workspace, then runs the given command.
set -e

source "/opt/ros/${ROS_DISTRO}/setup.bash"
source "/ws/install/setup.bash"

exec "$@"
