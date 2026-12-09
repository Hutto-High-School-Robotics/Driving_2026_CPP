#include "autonomous.hpp"

bool autonomous::isInAutonomous{false};

void autonomous::AutonomousBackend(int_fast8_t dir)
{
    double speed{25};
    vex::turnType direct{vex::left};
    if (dir == 0)
    {
        direct = vex::left;
    }
    else if (dir == 1)
    {
        direct = vex::right;
    }

    // begin driving
    vex::wait(500, vex::msec); // wait to set controller down
    drive::beginManualDrive(speed);
    vex::wait(2000, vex::msec);
    drive::stopManualDrive(true);
    drive::turn(direct, speed, 1250, vex::msec);
    drive::beginManualDrive(speed);
    vex::wait(2000, vex::msec);
    drive::stopManualDrive(true);
    drive::lowerArm();
    vex::wait(2000, vex::msec);
    drive::stopArm();
}

void autonomous::AutonomousMode(int_fast8_t dir)
{
    drive::pauseDrive();
    vex::thread autoMode;
    switch (dir)
    {
    case 0:
        autoMode = vex::thread{
            []()
            {
                AutonomousBackend(0);
            }};
        break;
    case 1:
        autoMode = vex::thread{
            []()
            {
                AutonomousBackend(1);
            }};
        break;

    default:
        break;
    }

    isInAutonomous = true;

    while (true)
    {
        vex::wait(100, vex::msec);
        if (autonomous::isInAutonomous)
        {
            if (Controller.ButtonB.pressing())
            {
                autoMode.interrupt();
                isInAutonomous = false;
                drive::unpauseDrive();
                break;
            }
        }
        else
        {
            break;
        }
    }

    drive::unpauseDrive();
}
