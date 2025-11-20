#pragma once
#include "../include/adv_battery_meter.h"
#include "../include/adv_wall_sensor.h"
#include "../include/adv_dirt_sensor.h"
#include "../include/house.h"
#include "../include/robot.h"
#include "../../common/include/AbstractAlgorithm.h"
#include "../../common/include/commonUtils.h"
#include "include/utils.h"
#include <vector>
#include <sstream> 
#include <list>
#include <chrono>

using std::string, std::pair, std::vector, std::list, std::cout, std::endl,  std::stoi, std::fill;
class MySimulator
{
    RobotState finalState;
    AdvBatteryMeter batteryMeter;
    AdvDirtSensor dirtSensor;
    AdvWallsSensor wallSensor;
    House house;
    Robot robot;

    AbstractAlgorithm* algo;
    string algoName;
    const static bool debug = false;
    string outHouseErrors;
    string outAlgoErrors;
    bool SimulatorEnded = false;
    std::chrono::steady_clock::time_point startTime;
    size_t timeout;

public:
    MySimulator() : finalState(RobotState::WORKING) {}
    bool readHouseFile(const string& houseFilePath);
    int strCellToiInt(char cell);
    void setAlgorithm(AbstractAlgorithm &algo);
    void setAlgorithmName(const string &_algoName) {algoName = _algoName;}
    string getAlgoName() const {return algoName;}
    bool run();
    string getOutputResults(bool isKilled);
    bool OutputResults(bool isKilled);
    size_t getScore(bool isKilled) const;
    string getHouseName() const {return house.getName();}
    size_t getMaxSteps() {return robot.getMaxSteps();}
    int getCurrDirt() {return house.calcTotalDirt();}
    string getHouseErrors() {return outHouseErrors;}
    string getAlgoErrors() {return outAlgoErrors;}
    void setStartTime(std::chrono::steady_clock::time_point _startTime){startTime=_startTime;}
    void setTimeOut(size_t _timeout){timeout = _timeout;}
};

