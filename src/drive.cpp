#include "drive.hpp"
#include <cmath>

volatile bool drive::isPaused{false};
volatile bool drive::isClawOpen{false};
volatile bool drive::isDoorToggled{true};

void drive::doorToggle()
{
    isDoorToggled = !isDoorToggled;
    if (isDoorToggled)
    {
        doorLeft.setPosition(-50, vex::deg);
        doorRight.setPosition(50, vex::deg);
    }
    else
    {
        doorLeft.setPosition(50, vex::deg);
        doorRight.setPosition(-50, vex::deg);
    }
}

void drive::doorLoop()
{
    while (true)
    {
        if (!isPaused)
        {
            if (Controller.ButtonA.pressing())
            {
                doorToggle();
                vex::task::sleep(250);
            }
        }
        vex::wait(5, vex::msec);
    }
}

void drive::raiseArm()
{
    armMotor.spin(vex::forward, 12.0, vex::volt);
}

void drive::lowerArm()
{
    armMotor.spin(vex::reverse, 12.0, vex::volt);
}

void drive::stopArm()
{
    armMotor.stop();
}

void drive::armLoop()
{
    while (true)
    {
        if (!isPaused)
        {
            if (Controller.ButtonL1.pressing())
            {
                raiseArm();
            }
            else if (Controller.ButtonL2.pressing())
            {
                lowerArm();
            }
            else
            {
                armMotor.stop();
            }
        }
        vex::wait(5, vex::msec);
    }
}

void drive::clawCloseLoop()
{
    while (true)
    {
        if (!isClawOpen)
        {
            clawLeft.setPosition(0, vex::deg);
            clawRight.setPosition(0, vex::deg);
            vex::wait(10, vex::msec);
            clawLeft.setPosition(50, vex::deg);
            clawRight.setPosition(-50, vex::deg);
            // 10 * 100 = 1000, so 1 second of wait. check every 10 s
            for (size_t i{}; i < 100; ++i)
            {
                vex::wait(10, vex::msec);
                if (isClawOpen)
                    break;
            }
        }
        else
        {
            clawLeft.setPosition(-50, vex::deg);
            clawRight.setPosition(50, vex::deg);
        }
        vex::wait(5, vex::msec);
    }
}

std::array<double, 2> drive::determineDrivingSpeeds(std::string mode)
{
    double left, right;
    if (mode.compare("arcade1") == 0)
    {
        double initSpeed = Controller.Axis3.position();
        double turnSpeed = Controller.Axis1.position();
        left = initSpeed + turnSpeed;
        right = initSpeed - turnSpeed;

        double maximum{std::max(std::abs(left), std::abs(right))};

        // scale down if additions add beyond 100 percent
        if (maximum > 100.0)
        {
            left = (left / maximum);
            right = (right / maximum);
        }
        else
        {
            left /= 100.0;
            right /= 100.0;
        }
    }
    else if (mode.compare("tank") == 0)
    {
        left = Controller.Axis3.position();
        right = Controller.Axis2.position();
    }
    else
    {
        return std::array<double, 2>{0, 0};
    }

    std::array<double, 2> items = {left, right};

    return items;
}

void drive::drivetrain()
{
    while (true)
    {
        if (!isPaused)
        {
            auto speeds = determineDrivingSpeeds(driveMode);
            leftDrive.spin(vex::forward, (DRIVE_BIAS[0] * (speeds[0])), vex::volt);
            rightDrive.spin(vex::forward, (DRIVE_BIAS[1] * (speeds[1])), vex::volt);
        }
        vex::wait(5, vex::msec);
    }
}

void drive::clawLoop()
{
    while (true)
    {
        if (!isPaused)
        {
            if (Controller.ButtonR2.pressing())
            {
                isClawOpen = false;
            }
            else if (Controller.ButtonR1.pressing())
            {
                isClawOpen = true;
            }
        }
        vex::wait(5, vex::msec);
    }
}

void drive::closeClaw()
{
    isClawOpen = false;
}

void drive::openClaw()
{
    isClawOpen = true;
}

void drive::driveLoop()
{
    Brain.Screen.setCursor(1, 1);
    Brain.Screen.print("Starting...");
    doorToggle(); // set it to auto do it
    static vex::thread driving(drivetrain);
    static vex::thread clawThread(clawLoop);
    static vex::thread armThread(armLoop);
    static vex::thread closeClawLoop(clawCloseLoop);
    static vex::thread doorThread(doorLoop);
}

void drive::beginManualDrive(double speed)
{
    if (!(speed > 100 || speed < -100))
    {
        pauseDrive();
        leftDrive.spin(vex::forward, DRIVE_BIAS[0] * (speed / 100), vex::volt);
        rightDrive.spin(vex::forward, DRIVE_BIAS[1] * (speed / 100), vex::volt);
    }
}

void drive::stopManualDrive(bool keepPaused)
{
    if (isPaused)
    {
        leftDrive.stop();
        rightDrive.stop();
        if (!keepPaused) // if we choose not to keep it paused then let driver control run
            unpauseDrive();
    }
}

void drive::turn(vex::turnType dir, double speed, double time, vex::timeUnits unit)
{
    if (speed < -100 || speed > 100)
        return;
    bool previouslyPaused{isPaused};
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
    vex::wait(time, unit);

    if (!previouslyPaused)
    {
        unpauseDrive();
    }
}

void drive::pauseDrive()
{
    isPaused = true;
}

void drive::unpauseDrive()
{
    isPaused = false;
}
