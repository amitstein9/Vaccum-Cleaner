#pragma once
#include <utility>
#include "../include/utils.h"
#include "../../common/include/enums.h"
#include "../../common/include/commonUtils.h"
#include <list>
#include <iostream>
#include <cmath>

using std::pair, std::list;
class Robot
{
    pair<int,int> currPos;

    size_t stepCounter;

    size_t maxSteps;
    double maxBattery;
    double curBattery;

    list<Step> steps;
    
public:
    const static constexpr double stepsToFullCharge = 20;
    
    Robot() : currPos({0,0}), stepCounter(0), maxSteps(0), maxBattery(0), curBattery(0){}

    void init(const size_t maxSteps_, const double maxBattery_, pair<int,int> startPosition);

    void chargeBattery();

    void decBattery();
    double getBattery() const {return curBattery;}
    pair<int,int> getPos(const pair<int,int>& loc, Direction d) const; //gets a position from loc in the given direction
    pair<int,int> getPos() const {return currPos;} //get robots position
    void move(Direction direction) {currPos=getPos(currPos, direction);}

    list<Step> getAllSteps() {return steps;}
    void addStep(Step step) {steps.push_back(step);}
    size_t getMaxSteps() const {return maxSteps;}
    void incStepCounter() {stepCounter++;}
    size_t getStepCounter() const {return stepCounter;}
    double getMaxBattery() const  {return maxBattery;}
    void setMaxBattery(double maxBattery_) {maxBattery = maxBattery_ ;}
};
