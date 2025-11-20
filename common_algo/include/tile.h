#pragma once
#include <limits>
#include "../common/include/enums.h"
#include <utility>
#include <array>
#include <memory>
using std::pair, std::array, std::shared_ptr, std::make_shared;

// An accessible tile
class Tile {
	pair<int, int> coordinate; // <row, col>
	int dirt;
	int initDirt;
	bool visited; //only if visited, then dirt parameter matters
	pair<int, int> parentDock;
	pair<int, int> parentTarget;
	int distFromDock;
	int distFromTarget;
	
public:
	//Tile() = default;
	Tile(const pair<int, int>& coordinate) : coordinate(coordinate), dirt(-100), initDirt(0),visited(false){}
	bool isVisited(){return visited;}; //only if visited the dirt parameter matters
	void setVisited(){visited=true;}
	void decDirt(){dirt--;}
	void setDirt(int newDirt){dirt=newDirt;}
	int getDirt(){return dirt;}
	void setInitDirt(int newDirt){initDirt=newDirt;}
	int getInitDirt(){return initDirt;}
	
	pair<int,int> getCoordinate(){return coordinate;}
	pair<int,int> getPos(const pair<int,int>& loc, Direction d) const;

	//adds a niighbor to the given position in the given direction
    //void setNeighbor(const pair<int, int> &neighborPos, Direction direction);
	
	//for finding shortest paths and battery checks
	// When going to Dock
	pair<int, int> getParentDock() const {return parentDock;}
	void setParentDock(const pair<int, int>& newParent){parentDock=newParent;}
	int getDistFromDock(){return distFromDock;}
	void setDistFromDock(int newDist){distFromDock=newDist;}
	
	// When going to target
	pair<int, int> getParentTarget() const {return parentTarget;}
	void setParentTarget(const pair<int, int>& newParent){parentTarget=newParent;}
	int getDistFromTarget(){return distFromTarget;}
	void setDistFromTarget(int newDist){distFromTarget=newDist;}

};
