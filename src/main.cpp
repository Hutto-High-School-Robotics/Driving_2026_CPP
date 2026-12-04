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

int main()
{
    Brain.Screen.printAt(10, 50, "Hello V5");

    drive::driveLoop();
}
