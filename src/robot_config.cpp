#include "robot_config.hpp"

vex::brain Brain = vex::brain();
vex::controller Controller = vex::controller();
vex::triport expander = vex::triport(vex::PORT10);
vex::motor55 leftDriveMotor = vex::motor55(vex::PORT20, true);
vex::motor55 rightDriveMotor = vex::motor55(vex::PORT1, false);
vex::motor55 armMotor = vex::motor55(vex::PORT9, false);
vex::servo leftClawServo(Brain.ThreeWirePort.A);
vex::servo rightClawServo(expander.A);

// Drive mode
std::string driveMode{"tank"};
