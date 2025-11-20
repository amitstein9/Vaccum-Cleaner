#pragma once
#include "../include/robot.h"
#include "../../common/include/BatteryMeter.h"
#include "../../common/include/commonUtils.h"
#include <cmath>

class AdvBatteryMeter : public BatteryMeter {
	const Robot *robot;
public:
	AdvBatteryMeter(){}
    AdvBatteryMeter(const Robot &robot) : robot(&robot) {}
    std::size_t getBatteryState() const override;
};
