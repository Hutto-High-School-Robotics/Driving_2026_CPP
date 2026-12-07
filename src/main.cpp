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
    vex::wait(2000, vex::msec);

    if (Controller.ButtonLeft.pressing())
    {
        autonomous::AutonomousMode(0);
    }
    else
    {
        autonomous::AutonomousMode(1);
    }
}

int main()
{
    drive::driveLoop();
}
