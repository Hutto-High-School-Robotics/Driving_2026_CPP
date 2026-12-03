#pragma once
#include "robot_config.hpp"

namespace drive
{
    /**
     * @brief The "bias" of the motor controllers. Or, compensation at 100%.
     */
    inline constexpr double driveBias[]{11.5, 12.0};

    namespace
    {
        inline volatile bool isPaused{false};
        inline void drivetrain()
        {
            while (true)
            {
                if (!isPaused)
                {
                    leftDrive.spin(vex::forward, driveBias[0] * (static_cast<double>(Controller.Axis3.position())) / 100.0, vex::volt);
                    rightDrive.spin(vex::forward, driveBias[1] * (static_cast<double>(Controller.Axis2.position())) / 100.0, vex::volt);
                }
                vex::task::sleep(5);
            }
        }
    }

    /**
     * @brief Starts the drive loop.
     */
    void driveLoop();

    /**
     * @brief Pauses driving, allowing autonomous to take control.
     */
    void pauseDrive();

    /**
     * @brief Unpauses driving, returning control to the driver.
     */
    void unpauseDrive();

    /**
     * Begins manual driving. By default pauses driving.
     */
    void beginManualDrive(double speed);

    /**
     * Stops manual driving. By default unpauses driving.
     */
    void stopManualDrive();

    /**
     * @brief [BROKEN] Turns a specified amount of degrees.
     * ! DO NOT USE !
     * ! BROKEN FUNCTIONALITY !
     */
    void turn(double degrees, double speed = 50, vex::turnType dir = vex::right);

    /**
     * @brief Turns for a specified amount of time.
     *
     * @param dir The turn direction.
     * @param time How much time to turn for.
     * @param unit The time unit; what you mean by the time.
     */
    void turn(vex::turnType dir, double time, vex::timeUnits unit);
};
