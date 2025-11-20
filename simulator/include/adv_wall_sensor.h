#pragma once
#include "../../common/include/WallSensor.h"
#include <vector>
#include <utility>
#include "../include/house.h"
#include "../include/robot.h"

using std::string, std::pair, std::vector;
class AdvWallsSensor : public WallsSensor{
    const House *house;
    const Robot *robot;

public:
    AdvWallsSensor(){}
	AdvWallsSensor(const House &house,  const Robot &robot) : house(&house), robot(&robot) {}
    bool isWall(Direction d) const;

};
