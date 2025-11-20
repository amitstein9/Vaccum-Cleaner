#include "include/house.h"
#include <iostream>
#include "include/utils.h"
using std::cout, std::endl;

void House::init(vector<vector<int>>& mat, pair<int,int> docking){
houseMat = mat;
numRows = houseMat.size();
if (numRows > 0)
    numCols = houseMat[0].size();
dockingPos = docking;
totalDirt = calcTotalDirt();
maxDirt=totalDirt;
initialDirt = totalDirt;

}

int House::calcTotalDirt()
{
    int sumDirt = 0;
    for (size_t i = 0; i < houseMat.size(); i++)
        for (size_t j = 0; j < houseMat[i].size(); j++)
            if (houseMat[i][j] > 0) // prevents a Wall or docking
                sumDirt += houseMat[i][j];
    return sumDirt;
}

void House::clean(const pair<int,int> loc){
    if((houseMat[loc.first][loc.second] < 0) || (houseMat[loc.first][loc.second] == 0))
        return;
    houseMat[loc.first][loc.second]-=1;
    totalDirt-=1;
}


bool House::isWall(pair<int, int> loc) const
{
    if (loc.first < 0 || loc.second < 0 || static_cast<size_t>(loc.first) >= numRows || static_cast<size_t>(loc.second) >= numCols 
    || (houseMat[static_cast<size_t>(loc.first)][static_cast<size_t>(loc.second)] == WALL))
        return true;
    return false;

}
