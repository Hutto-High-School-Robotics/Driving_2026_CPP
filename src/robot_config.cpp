#include "robot_config.hpp"

vex::brain Brain = vex::brain();
vex::controller Controller = vex::controller();
vex::motor55 leftDrive = vex::motor55(vex::PORT20, true);
vex::motor55 rightDrive = vex::motor55(vex::PORT1, false);
vex::motor55 armMotor = vex::motor55(vex::PORT9, false);
vex::servo clawLeft(Brain.ThreeWirePort.A);
vex::servo clawRight(Brain.ThreeWirePort.B);
vex::servo doorRight(Brain.ThreeWirePort.C);
vex::servo doorLeft(Brain.ThreeWirePort.D);

// Drive mode
std::string driveMode{"tank"};
