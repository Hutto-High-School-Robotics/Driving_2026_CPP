#pragma once
#include "robot_config.hpp"
#include "unused/dimension.hpp"
#include <unordered_map>

/**
 * @brief A `struct` holding two `std:array<int,4>` holding the corners of the tag.
 */
struct AiVisionTag
{
    bool exists;
    std::array<Point, 4> corners;
    double lHeight{distance2D(corners[0], corners[3])};
    double rHeight{distance2D(corners[1], corners[2])};
    double tWidth{distance2D(corners[0], corners[1])};
    double bWidth{distance2D(corners[2], corners[3])};
    double avgHeight{(lHeight + rHeight) / 2.0};
    double avgWidth{(tWidth + bWidth) / 2.0};
};

struct AiVisionTagLocation
{
    Point3D topLeft;
    Point3D bottomRight;
};

namespace navigation
{
    /**
     * @brief The focal length of the AI vision sensor.
     */
    inline constexpr double FOCAL_LENGTH{192};
    inline constexpr double TAG_SIZE{};
    inline constexpr double IMG_CENTER{160.0};
    inline constexpr double CAMERA_TILT{};

    /**
     * @brief Determines location based on images seen.
     * Assume focal length is 168.727272... (11136/65)
     */
    inline void calculateLocation()
    {

        // take snapshot
        aiVision.takeSnapshot(vex::aivision::ALL_TAGS, 8);

        std::array<AiVisionTag, 8> tags;

        // get the objects
        auto objects = aiVision.objects;

        // isolate the tags
        for (size_t i{}; i < aiVision.objectCount; ++i)
        {
            // if this object doesn't exist, we add a dummy entry and continue.
            if (!objects[i].exists)
            {
                tags[i] = AiVisionTag{false, {}};
                continue;
            }
            auto tagProp = objects[i].tag;
            std::array<Point, 4> points{};
            for (int j{}; j < 4; ++j)
            {
                Point e{tagProp.x[j], tagProp.y[j]};
                points[j] = e;
            }
            tags[i] = AiVisionTag{true, points};
        }

        // calculate avg distance between
    }
}
