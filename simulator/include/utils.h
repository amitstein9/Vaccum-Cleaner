#pragma once
#include <ostream>
#include <string>
#include <iostream>
#include <cstring>
#include <filesystem>
#include <dlfcn.h>
#include <stdio.h>


using std::string, std::ostream,std::ofstream;
enum class RobotState { FINISHED, WORKING, DEAD};

std::ostream& operator<<(std::ostream& out, const RobotState& mode);

static const int WALL = -1;
static const int DOCKING_STATION = -2;
static const char WALL_CHAR = 'W';
static const char DOCKING_STATION_CHAR = 'D';

void writeToErrorFile(string errorFileName, string errMsg, bool firstErrorWritten);
