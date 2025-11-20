#include "include/adv_wall_sensor.h"
#include <iostream>
bool AdvWallsSensor::isWall(Direction d) const
{
    pair<int,int> requestedPos=robot->getPos(robot->getPos(),d);
    return house->isWall(requestedPos);
}

