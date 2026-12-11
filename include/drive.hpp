#pragma once
#include "robot_config.hpp"

namespace drive
{
    /**
     * @brief The "bias" of the motor controllers. Or, compensation at 100%.
     */
    inline constexpr double DRIVE_BIAS[]{11.8, 12.0};

    /**
     * @brief Whether drivetrain is paused.
     */
    extern volatile bool isPaused;

    /**
     * @brief does what you think it does.
     */
    void raiseArm();

    /**
     * @brief does what you think it does.
     */
    void lowerArm();

    /**
     * @brief does what you think it does.
     */
    void stopArm();

    /**
     * @brief Controls arm.
     */
    void armLoop();

    /**
     * @brief Whether the claw is open.
     */
    extern volatile bool isClawOpen;

    /**
     * @brief Whether the door openers are toggled.
     */
    extern volatile bool isDoorToggled;

    /**
     * @brief The raw claw loop thread for this drivetrain.
     * Internal function. Do not use unless you know what you are doing with threads.
     */
    void clawCloseLoop();

    /**
     * @brief Determines the motor speeds based on controller input.
     * @param mode The driving mode. Supports `arcade1` (left stuck fully drives), `arcade2` (split,, left stick up/down for forward/back, right stick left/right for turning), and `tank` (both sticks control each wheel independently).
     * @return A `std::array<double,2>` object (0: left, 1: right).
     */
    std::array<double, 2> determineDrivingSpeeds(std::string mode);

    /**
     * @brief The raw drivetrain loop thread for the wheels.
     * Internal function. Do not use unless you know what you are doing with threads.
     */
    void drivetrain();

    /**
     * @brief The raw claw loop thread for this drivetrain.
     * Internal function. Do not use unless you know what you are doing with threads.
     */
    void clawLoop();

    /**
     * @brief The raw door opener thread.
     * Internal function. Do not use unless you know what you are doing with threads.
     */
    void doorLoop();

    /**
     * @brief Closes claw.
     */
    void closeClaw();

    /**
     * @brief Opens claw.
     */
    void openClaw();

    /**
     * @brief Toggles door.
     */
    void doorToggle();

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
     * @brief Begins manual driving. Pauses driving.
     *
     * @param speed A percentage, from -100 to 100.
     */
    void beginManualDrive(double speed);

    /**
     * @brief Drives for a specified amount of inches.
     * @param speed The speed to go, from 0 to 100.
     * @param length How far to go.
     * @param unit The unit of usage.
     * @param dir The direction to go.
     */
    void driveFor(double speed, double length, vex::distanceUnits unit = vex::inches, vex::directionType dir = vex::forward);

    /**
     * @brief Stops manual driving. By default unpauses driving.
     * @param keepPaused Determines if driver control returns active.
     */
    void stopManualDrive(bool keepPaused = false);

    /**
     * @brief [BROKEN] Turns a specified amount of degrees.
     * ! DO NOT USE !
     * ! BROKEN FUNCTIONALITY !
     */
    // void turn(double degrees, double speed = 50, vex::turnType dir = vex::right);

    /**
     * @brief Turns for a specified amount of time. Pauses driving, and resumes it when done, provided driving wasn't paused before.
     *
     * @param dir The turn direction.
     * @param time How much time to turn for.
     * @param speed How fast to turn (percentage from -100 to 100)
     * @param unit The time unit; what you mean by the time.
     */
    void turn(vex::turnType dir, double speed, double time, vex::timeUnits unit);
};
