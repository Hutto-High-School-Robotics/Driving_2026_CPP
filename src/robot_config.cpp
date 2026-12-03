#include "robot_config.hpp"

vex::controller Controller = vex::controller();
vex::brain Brain = vex::brain();
vex::aivision AiVision = vex::aivision(vex::PORT19, vex::aivision::ALL_TAGS);
vex::motor55 leftDrive = vex::motor55(vex::PORT10, true);
vex::motor55 rightDrive = vex::motor55(vex::PORT9, false);
