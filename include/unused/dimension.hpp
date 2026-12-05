#pragma once
#include <cmath>
#include <map>

/**
 * @brief A `struct` holding a point (x, y).
 */
struct Point
{
    double x, y;
};

/**
 * @brief A `struct` holding a point in 3d space (x, y, z).
 */
struct Point3D
{
    double x, y, z;
};

/**
 * @brief A `struct` holding a vector in 3d.
 */
struct Pose2D
{
    double x, y, headingRad;
    bool valid;
};

// std::map<int, std::pair<double, double>> tagFieldPos{
//     {0, {}}};

double distance2D(Point p1, Point p2)
{
    return std::hypot(p2.x - p1.x, p2.y - p1.y);
}
