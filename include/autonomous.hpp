#pragma once
#include "drive.hpp"

namespace autonomous
{
    bool isInAutonomous{false};

    /**
     * @brief Starts autonomous driving, dependant on corner.
     * @param dir The direction to go. `0` goes left, `1` goes right.
     */
    void AutonomousMode(int_fast8_t dir);

    /**
     * @brief The backend of Autonomous
     */
    void AutonomousBackend(int_fast8_t dir);
}
