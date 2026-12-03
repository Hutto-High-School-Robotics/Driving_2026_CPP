#pragma once

/// @brief A collection of quality-of-life tools used for programming.
namespace func_tools
{
    /**
     * @brief Determines if two or more doubles are close to one another.
     *
     * Compares two double values.
     * If a and b are close to one another (the difference being less than the precision), then it returns true.
     * Can be used for "rough equality" issues, where you want something that is about equal but you are ok with some wiggle room.
     * @param a Value 1 to compare.
     * @param b Value 2 to compare.
     * @return A boolean determining whether the doubles are close within precision.
     */
    constexpr bool isClose(double a, double b, double precision)
    {
        return ((a - b) < precision) || ((a - b) > 0 - precision);
    }
}
