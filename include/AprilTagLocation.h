#pragma once
#include "robot_config.h"

struct Point
{
    double x, y;
};

struct Pose
{
    double x, y, z, yaw;
};

namespace aprilTagsPosition
{
    const std::array<std::array<uint16_t, 3>, 19> positions{};
}
