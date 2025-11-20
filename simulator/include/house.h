#pragma once
#include "../include/robot.h"
#include <vector>
#include <utility>
#include <string>

using std::vector, std::string;


class House
{
    std::vector<std::vector<int>> houseMat;
    std::pair<int,int> dockingPos;
    string houseName;
    size_t totalDirt;
    size_t maxDirt;
    size_t numRows;
    size_t numCols;
    size_t initialDirt;

public:
    House() {};
    void init(vector<vector<int>>& mat, pair<int,int> docking);
    int calcTotalDirt();
    int getDirtLeft() const {return totalDirt;}
    void clean(const pair<int,int> loc);
    int getDirtLevel(const pair<int,int> loc) const {return houseMat[loc.first][loc.second];}
    bool isWall(pair<int,int> loc) const;
    pair<int,int> getDocking() const{return dockingPos;}
    size_t getRows() const {return numRows;}
    size_t getCols() const {return numCols;}
    int getCell(int row, int col) const {return houseMat[row][col];}
    size_t getCleanAmount() const {return (maxDirt-totalDirt);}
    size_t getMaxTotalDirt() const {return maxDirt;}
    string getName() const {return houseName;}
    void setName(string name) {houseName = name;}
    size_t getInitialDirt() const{return initialDirt;}
};

