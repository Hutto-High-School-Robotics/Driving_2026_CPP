#pragma once
#include "vex.h"

// get the global config
extern vex::brain Brain;
extern vex::controller Controller;
extern vex::motor55 leftDrive;
extern vex::motor55 rightDrive;
extern vex::motor55 armMotor;
extern vex::aivision aiVision;
extern vex::servo clawLeft;
extern vex::servo clawRight;
extern vex::servo doorRight;
extern vex::servo doorLeft;

extern std::string driveMode;
