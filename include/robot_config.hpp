#pragma once
#include "vex.h"

// get the global config
extern vex::brain Brain;
extern vex::controller Controller;
extern vex::triport expander;
extern vex::motor55 leftDriveMotor;
extern vex::motor55 rightDriveMotor;
extern vex::motor55 armMotor;
extern vex::aivision aiVision;
extern vex::servo leftClawServo;
extern vex::servo rightClawServo;
extern vex::servo rightDoorServo;
extern vex::servo leftDoorServo;

extern std::string driveMode;
