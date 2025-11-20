#pragma once
#include <vector>
#include <utility>
#include "../include/house.h"
#include "../include/robot.h"
#include "../../common/include/DirtSensor.h"

using std::string, std::pair, std::vector;
class AdvDirtSensor : public DirtSensor{
	const House *house;
    const Robot *robot;
public:
	AdvDirtSensor(){}
	AdvDirtSensor(const House &house,  const Robot &robot) : house(&house), robot(&robot) {}
    int dirtLevel() const override {return house->getDirtLevel(robot->getPos());}
};
