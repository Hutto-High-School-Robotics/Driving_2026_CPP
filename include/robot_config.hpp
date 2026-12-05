#pragma once
#include "vex.h"

// get the global config
extern inline vex::brain Brain{};
extern inline vex::controller Controller{};
extern inline vex::motor55 leftDrive{vex::PORT10, true};
extern inline vex::motor55 rightDrive{vex::PORT20, false};
extern inline vex::motor55 armMotor{vex::PORT9, false};
extern inline vex::aivision aiVision{vex::PORT10};
extern inline vex::servo clawLeft(Brain.ThreeWirePort.A);
extern inline vex::servo clawRight(Brain.ThreeWirePort.B);
