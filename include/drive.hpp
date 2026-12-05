#pragma once
#include "robot_config.hpp"
#include <cmath>

namespace drive
{
    /**
     * @brief The "bias" of the motor controllers. Or, compensation at 100%.
     */
    inline constexpr double driveBias[]{11.5, 12.0};

    /**
     * @brief Whether drivetrain is paused.
     */
    inline volatile bool isPaused{false};

    /**
     * @brief Whether the claw is open.
     */
    inline volatile bool isClawOpen{false};

    /**
     * @brief The raw claw loop thread for this drivetrain.
     * Internal function. Do not use unless you know what you are doing with threads.
     */
    inline void clawCloseLoop()
    {
        while (true)
        {
            if (isClawOpen)
            {
                clawLeft.setPosition(0, vex::deg);
                clawRight.setPosition(0, vex::deg);
                vex::task::sleep(10);
                clawLeft.setPosition(-50, vex::deg);
                clawRight.setPosition(50, vex::deg);
                // 10 * 100 = 1000, so 1 second of wait. check every 10 s
                for (size_t i{}; i < 100; ++i)
                {
                    vex::task::sleep(10);
                    if (!isClawOpen)
                        break;
                }
            }
            else
            {
                clawLeft.setPosition(50, vex::deg);
                clawRight.setPosition(-50, vex::deg);
            }
        }
    }

    /**
     * @brief Determines the motor speeds based on controller input.
     * @return A `std::array<double,2>` object (0: left, 1: right).
     */
    inline std::array<double, 2> determineDrivingSpeeds()
    {
        double initSpeed = Controller.Axis3.position();
        double turnSpeed = Controller.Axis2.position();
        double left = initSpeed + turnSpeed;
        double right = initSpeed - turnSpeed;

        double maximum{std::max(std::abs(left), std::abs(right))};

        // scale down if additions add beyond 100 percent
        if (maximum > 100.0)
        {
            left = (left / maximum) * 100.0;
            right = (right / maximum) * 100.0;
        }

        std::array<double, 2> items = {left, right};

        return items;
    }

    /**
     * @brief The raw drivetrain loop thread for the wheels.
     * Internal function. Do not use unless you know what you are doing with threads.
     */
    inline void drivetrain()
    {
        while (true)
        {
            if (!isPaused)
            {
                auto turning = determineDrivingSpeeds();
                leftDrive.spin(vex::forward, driveBias[0] * turning[0] / 100.0, vex::volt);
                rightDrive.spin(vex::forward, driveBias[1] * turning[1] / 100.0, vex::volt);
            }
            vex::task::sleep(5);
        }
    }

    /**
     * @brief The raw claw loop thread for this drivetrain.
     * Internal function. Do not use unless you know what you are doing with threads.
     */
    inline void clawLoop()
    {
        while (true)
        {
            if (!isPaused)
            {
                if (Controller.ButtonL1.pressing())
                {
                    isClawOpen = false;
                }
                else if (Controller.ButtonL2.pressing())
                {
                    isClawOpen = true;
                }
            }
            vex::task::sleep(5);
        }
    }

    /**
     * @brief Closes claw.
     */
    inline void closeClaw()
    {
        isClawOpen = true;
    }

    /**
     * @brief Opens claw.
     */
    inline void openClaw()
    {
        isClawOpen = false;
    }

    /**
     * @brief Starts the drive loop.
     */
    inline void driveLoop()
    {
        static vex::thread driving(drivetrain);
        static vex::thread clawThread(clawLoop);
    }

    /**
     * @brief Pauses driving, allowing autonomous to take control.
     */
    inline void pauseDrive()
    {
        isPaused = true;
    }

    /**
     * @brief Unpauses driving, returning control to the driver.
     */
    inline void unpauseDrive()
    {
        isPaused = false;
    }

    /**
     * @brief Begins manual driving. Pauses driving.
     *
     * @param speed A percentage, from -100 to 100.
     */
    inline void beginManualDrive(double speed)
    {
        if (!(speed > 100 || speed < -100))
        {
            pauseDrive();
            leftDrive.spin(vex::forward, driveBias[0] * (speed / 100), vex::volt);
            leftDrive.spin(vex::forward, driveBias[1] * (speed / 100), vex::volt);
        }
    }

    /**
     * @brief Stops manual driving. By default unpauses driving.
     * @param keepPaused Determines if driver control returns active.
     */
    inline void stopManualDrive(bool keepPaused = false)
    {
        if (isPaused)
        {
            leftDrive.stop();
            rightDrive.stop();
            if (!keepPaused) // if we choose not to keep it paused then let driver control run
                unpauseDrive();
        }
    }

    /**
     * @brief [BROKEN] Turns a specified amount of degrees.
     * ! DO NOT USE !
     * ! BROKEN FUNCTIONALITY !
     */
    inline void turn(double degrees, double speed = 50, vex::turnType dir = vex::right);

    /**
     * @brief Turns for a specified amount of time. Pauses driving, and resumes it when done, provided driving wasn't paused before.
     *
     * @param dir The turn direction.
     * @param time How much time to turn for.
     * @param speed How fast to turn (percentage from -100 to 100)
     * @param unit The time unit; what you mean by the time.
     */
    inline void turn(vex::turnType dir, double time, double speed, vex::timeUnits unit)
    {
        if (speed < -100 || speed > 100)
            return;
        bool temp{isPaused};
        pauseDrive();

        if (dir == vex::left)
        {
            leftDrive.spin(vex::reverse, 12.0 * (speed / 100), vex::volt);
            rightDrive.spin(vex::forward, 12.0 * (speed / 100), vex::volt);
        }
        else if (dir == vex::right)
        {
            leftDrive.spin(vex::forward, 12.0 * (speed / 100), vex::volt);
            rightDrive.spin(vex::reverse, 12.0 * (speed / 100), vex::volt);
        }
    }
};
