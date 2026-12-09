/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       Zachary.Smith                                             */
/*    Created:      12/3/2026, 5:08:11 PM                                     */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/
#include "robot_config.hpp"
#include "drive.hpp"
#include "autonomous.hpp"

void startAuto()
{
    bool right{true};
    drive::pauseDrive();
    int timer{2000};
    while (timer > 0)
    {
        if (Controller.ButtonLeft.pressing())
        {
            right = false;
        }
        else if (Controller.ButtonRight.pressing())
        {
            right = true;
        }
        vex::wait(100, vex::msec);
        timer -= 100;
        if (Controller.ButtonB.pressing())
        {
            return;
        }
    }

    if (!right)
    {
        autonomous::AutonomousMode(0);
    }
    else if (right)
    {
        autonomous::AutonomousMode(1);
    }

    drive::unpauseDrive();
}

int main()
{
    Controller.ButtonDown.pressed(startAuto);
    drive::driveLoop();
}
