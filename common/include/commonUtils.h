
#pragma once
#include <ostream>
#include "../include/enums.h"
#include <utility>
std::ostream& operator<<(std::ostream& out, const Step& step);
std::ostream& operator<<(std::ostream& out, const Direction& dir);
std::ostream& operator<<(std::ostream& out, const std::pair<int,int>& dir);
static const int MAX_BATTERY_STEPS = 20;
static const double BATTERY_EPSILON = 0.1*(1.0/MAX_BATTERY_STEPS);