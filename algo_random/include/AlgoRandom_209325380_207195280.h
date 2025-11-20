#include "common_algo/include/AlgorithmRegistration.h"
#include "common/include/AbstractAlgorithm.h"
#include "common/include/commonUtils.h"
#include "common_algo/include/tile.h"
#include <unordered_map>
#include <ostream>
#include <list>
#include <iostream>
#include <queue>
#include <limits>
#include <vector>
#include <random>


using std::unordered_map, std::make_shared, std::hash, std::array, std::list,std::vector, std::cout, std::endl, std::string;

enum class RobotMode {Exploring, ToNextTarget, BackToDock, Charging, Finished};
std::ostream& operator<<(std::ostream& out, const RobotMode& mode);


struct PairHash
{
    template <class T1, class T2>
    std::size_t operator() (const std::pair<T1, T2> &v) const
    {
        return std::hash<T1>()(v.first) ^ hash<T2>()(v.second) << 1;
    }
};

class AlgoRandom_209325380_207195280 : public AbstractAlgorithm {
    const WallsSensor *wallsSensor;
    const DirtSensor *dirtSensor;
    const BatteryMeter *batteryMeter;
    RobotMode mode; //the mode that robot might play next step
	double maxSteps;
	double maxBattery;
    double chargeCounter;
    size_t stepCounter;
    int totalDirt;
	size_t exploringStepsCount;
    RobotMode actualMode; // The mode that was actually played in last step
    bool foundNewTiles;

    std::random_device rd;
    std::mt19937 gen{rd()};

    // for algo implementation
	pair<int,int> curLoc; // starts at <0,0>
	pair<int,int> dockingStation;

    Direction defaultDir = Direction::North;
    pair<int,int> nextTarget; //only when aiming to nex target
    list<Direction> shortestPath; // somtimes to docking and sometimes to target
	unordered_map<pair<int,int>, shared_ptr<Tile>, PairHash> toVisit; // initial - add docking here
	unordered_map<pair<int,int>, shared_ptr<Tile>, PairHash> known;

    const static constexpr double stepsToFullCharge = 20;
    array<bool, 4> getWalls() const;
    vector<pair<int, int>> getValidNeighbors(pair<int, int> coordinate);

    bool updateNeighbors(const array<bool, 4> &walls);

	void move(Direction Direction);
    pair<int,int> getPos(const pair<int,int>& loc, Direction d) const;


    bool hasFinnishedAllJobs();
    bool hasToCharge();

    void bfs(pair<int, int> &src); //just for calculating distances
    pair<int, int> getNearestTarget(pair<int, int> src, double batteryLeft, int stepsleft);
    list<Direction> constructShorthestPath(pair<int, int> src, pair<int, int> dest);
    Direction convertToDirection(const pair<int,int> src,const pair<int,int> target) const;
    Direction randomDir();

   bool isExist(const unordered_map<pair<int, int>, shared_ptr<Tile>, PairHash>& map, const pair<int, int>& pos) const {return map.find(pos)!=map.end();}

public:
    AlgoRandom_209325380_207195280() : maxSteps(0), maxBattery(0),chargeCounter(0),stepCounter(0), totalDirt(0), exploringStepsCount(0), foundNewTiles(false) {
        curLoc = {0, 0}; // Starts at <0,0>
        dockingStation = curLoc;
        toVisit[curLoc]= make_shared<Tile>(Tile(curLoc));
        known[curLoc]=toVisit[curLoc];
        mode = RobotMode::Exploring; // for nevigating between contitions in each iteration
        
    }

    void setMaxSteps(std::size_t maxSteps) override {this->maxSteps = maxSteps;}
    void setWallsSensor(const WallsSensor& wallsSensor) override {this->wallsSensor = &wallsSensor;}
    void setDirtSensor(const DirtSensor& dirtSensor) override {this->dirtSensor = &dirtSensor; } //both robot and simulator can use
    void setBatteryMeter(const BatteryMeter& batteryMeter) override {this->batteryMeter = &batteryMeter;}
    
    Step nextStep() override;

    RobotMode getActualMode(){return actualMode;} //for simulatoe to know the iiner mode for debugging

};



