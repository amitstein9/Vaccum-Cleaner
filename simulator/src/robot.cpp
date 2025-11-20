#include "include/robot.h"

void Robot::init(const size_t maxSteps_, const double maxBattery_, pair<int,int> startPosition)
{   
    maxSteps = maxSteps_;
    maxBattery = maxBattery_;
    curBattery = maxBattery_;
    currPos=startPosition;
    
}

void Robot::chargeBattery()
{
    if (std::fabs(curBattery - std::round(curBattery)) < BATTERY_EPSILON)
        curBattery = std::round(curBattery);
    curBattery+=(maxBattery/stepsToFullCharge);
    if(curBattery>=maxBattery)
        curBattery=maxBattery;

}

void Robot::decBattery()
{
    curBattery-=1;
    if(curBattery<=0){
        curBattery=0;
    }
}

pair<int,int> Robot::getPos(const pair<int,int>& loc, Direction d) const{
    int row = loc.first;
	int col = loc.second;
	switch (d) {
        case Direction::North:
            row--;
            break;
        case Direction::East:
            col++;
            break;
        case Direction::South:
            row++;
            break;
        case Direction::West:
            col--;
            break;
    }
    return {row, col};
}