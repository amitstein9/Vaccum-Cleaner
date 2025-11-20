#include "../include/AlgoRandom_209325380_207195280.h"
#include "common/include/AlgorithmRegistrar.h"


REGISTER_ALGORITHM(AlgoRandom_209325380_207195280);

using std::queue, std::min, std::max;


vector<pair<int,int>>AlgoRandom_209325380_207195280::getValidNeighbors(pair<int, int> coordinate){
    vector<pair<int,int>> validNeighbors;
    for (int i =0; i < 4; i++){
        Direction dir = static_cast<Direction>(i);
        pair<int, int> neighborPos = getPos(coordinate, dir);
        if (isExist(known,neighborPos))
            validNeighbors.push_back(neighborPos);
    }
    return validNeighbors;
}


void AlgoRandom_209325380_207195280::bfs(pair<int,int> &src){
    unordered_map<pair<int,int>, int, PairHash> distances;
    unordered_map<pair<int,int>, pair<int,int>, PairHash> phi;
    unordered_map<pair<int,int>, string, PairHash> color;
    std::queue<pair<int, int>> bfsQueue;

    //init src distance to 0 else inf
    for (const auto& tilePair : known) {
        distances[tilePair.first] = std::numeric_limits<int>::max();
        color[tilePair.first] = "white";
    }
    
    
    distances[src] = 0;
    if(src==dockingStation)
        known[src]->setDistFromDock(0);
    else
        known[src]->setDistFromTarget(0);

    color[src] = "grey";
    bfsQueue.push(src);

    while(!bfsQueue.empty()){
        pair<int, int> current = bfsQueue.front();
        bfsQueue.pop();
        
        int currentDist = distances[current];
        auto currentTile = known.at(current);
        std::vector<shared_ptr<Tile>> unvisitedNeighbors;
        std::vector<shared_ptr<Tile>> visitedWithDirtNeighbors;
        std::vector<shared_ptr<Tile>> visitedWithoutDirtNeighbors;
        unvisitedNeighbors.reserve(4);
        visitedWithDirtNeighbors.reserve(4);
        visitedWithoutDirtNeighbors.reserve(4);

        vector<pair<int,int>> validNeighbors = getValidNeighbors(currentTile->getCoordinate());
        std::shuffle(validNeighbors.begin(), validNeighbors.end(), std::default_random_engine{});
        //sort the neigbors to 3 groups to create priority in queue
        for (const auto& neighbor : validNeighbors) {
            shared_ptr<Tile> neighborTile = known.at(neighbor);
            if (neighborTile != nullptr) {
                if (!neighborTile->isVisited()) 
                    unvisitedNeighbors.push_back(neighborTile);
                else if (neighborTile->getDirt() > 0) 
                    visitedWithDirtNeighbors.push_back(neighborTile);
                else
                    visitedWithoutDirtNeighbors.push_back(neighborTile);
            }
        }

         // Combine all neighbors in the specified order
        std::vector<shared_ptr<Tile>> orderedNeighbors;
        orderedNeighbors.reserve(4);
        orderedNeighbors.insert(orderedNeighbors.end(), unvisitedNeighbors.begin(), unvisitedNeighbors.end());
        orderedNeighbors.insert(orderedNeighbors.end(), visitedWithDirtNeighbors.begin(), visitedWithDirtNeighbors.end());
        orderedNeighbors.insert(orderedNeighbors.end(), visitedWithoutDirtNeighbors.begin(), visitedWithoutDirtNeighbors.end());
        
        // Explore neighbors in the specified order
        //cout << "orderedNeighbors for " << current.first << "," << current.second << ": " << endl; 
        for (const auto& neighbor : orderedNeighbors) {
            
            pair<int, int> neighborCoord = neighbor->getCoordinate();
            //cout << "curent neighbor: (" << neighborCoord.first << "," << neighborCoord.second << ")" << endl;
            if (color[neighborCoord] == "white") { //if(d[neighborCoord]=infinity)
                distances[neighborCoord] = currentDist + 1;
                phi[neighborCoord] = current; // initial all nodes so that amount of toVisit in the path from them is infinity and from when getting out of q
                color[neighborCoord] = "grey";
                bfsQueue.push(neighborCoord);

                if(src==dockingStation){ // if user asked for bfsDocking
                    neighbor->setDistFromDock(currentDist + 1);
                    neighbor->setParentDock(current);
                }
                else{
                    neighbor->setDistFromTarget(currentDist + 1);
                    neighbor->setParentTarget(current);
                }

                
            }
            color[current] = "black";
        }
    }
	

}




// call with src = curLoc - it get you the closest relevant tile to visit next
pair<int,int> AlgoRandom_209325380_207195280::getNearestTarget(pair<int,int> src, double batteryLeft, int stepsleft){
    int shortestDistance = std::numeric_limits<int>::max();
    shared_ptr<Tile> nearestTile;
    std::vector<shared_ptr<Tile>> potentialTargets;
    int maxDirt = -1;
    std::default_random_engine generator;
    std::uniform_int_distribution<int> distribution(0, 9);

    for (const auto& entry : known) { // we want to pick a target that is unVisited or not clean yet
        shared_ptr<Tile> entryTile = entry.second;
        int distanceToDst = (src==dockingStation) ? entryTile->getDistFromDock() : entryTile->getDistFromTarget();
        if((entryTile->getCoordinate() != src && ( !entryTile->isVisited() || (entry.second->isVisited() && entryTile->getDirt()>0)) && (distanceToDst + entryTile->getDistFromDock() < std::min(static_cast<int>(batteryLeft), static_cast<int>(stepsleft))) && (distanceToDst <= shortestDistance))){
            int dirtLevel;
            // If the tile is unvisited, assign it a random dirt level
            if (!entryTile->isVisited())
            {
                dirtLevel = distribution(generator);
            }
            else
                dirtLevel = entryTile->getDirt();

            // If the distance is less than the shortest distance found so far
            if (distanceToDst < shortestDistance)
            {
                shortestDistance = distanceToDst;
                potentialTargets.clear();
                potentialTargets.push_back(entryTile);

                maxDirt = dirtLevel; // Reset max dirt for new closest tiles
            }
            // If the distance is equal to the shortest distance found so far
            else if (distanceToDst == shortestDistance)
            {
                if (dirtLevel > maxDirt)
                {
                    potentialTargets.clear();
                    potentialTargets.push_back(entryTile);
                    maxDirt = dirtLevel;
                }
                else if (dirtLevel == maxDirt)
                {
                    potentialTargets.push_back(entryTile);
                }
            }
        }
    }

    // If no potential targets found, return docking station
    if (potentialTargets.empty())
    {
        return dockingStation;
    }

    // Randomly select one of the potential targets
    std::uniform_int_distribution<int> targetDistribution(0, potentialTargets.size() - 1);
    shared_ptr<Tile> selectedTile = potentialTargets[targetDistribution(generator)];

    return selectedTile->getCoordinate();
}


// distances are updated from destination, either dest=docking or some target
list<Direction> AlgoRandom_209325380_207195280::constructShorthestPath(pair<int, int> src, pair<int, int> dest){
    list<Direction> path;
    pair<int, int> at = src;
    pair<int, int> prev = src;
    Direction d;

    while (at != dest) {
        at = dest==dockingStation ?  known[at]->getParentDock() : known[at]->getParentTarget();
        d = convertToDirection(prev, at);//direction from prev to current (at)
        path.push_back(d);
        prev = at;   
    }
    return path;
}
Direction AlgoRandom_209325380_207195280::convertToDirection(const pair<int,int> src,const pair<int,int> target) const {
    if (target.first < src.first)
        return Direction::North;
    else if (target.first > src.first)
        return Direction::South;
    else if (target.second > src.second)
        return Direction::East;
    else
        return Direction::West;
}

Direction AlgoRandom_209325380_207195280::randomDir()
{
    vector<pair<int, int>> validNeighbors = getValidNeighbors(curLoc);

    vector<pair<int, int>> toVisitNeighbors;
    pair<int, int> chosenNeighbor;

    for (const auto &neighbor : validNeighbors)
    {
        if (isExist(toVisit, neighbor))
            toVisitNeighbors.push_back(neighbor);
    }

    if (!toVisitNeighbors.empty())
    {
        std::uniform_int_distribution<> dis(0, toVisitNeighbors.size() - 1);
        int randomIndex = dis(gen);
        chosenNeighbor = toVisitNeighbors[randomIndex];
    }
    // all our neighbors are visited
    else
    {
        std::uniform_int_distribution<> dis(0, validNeighbors.size() - 1);
        int randomIndex = dis(gen);
        chosenNeighbor = validNeighbors[randomIndex];
    }
    defaultDir = convertToDirection(curLoc, chosenNeighbor);
    return defaultDir;
}

Step AlgoRandom_209325380_207195280::nextStep(){
	size_t batteryLeft = batteryMeter->getBatteryState(); //battery data
    size_t stepsLeft = maxSteps-stepCounter;
    array<bool, 4> walls = getWalls(); //walls data

    if(stepCounter==0){
        maxBattery = batteryLeft; //now we know the max battery
    }
    
    
    shared_ptr<Tile> currTile = known[curLoc]; //its not always going to be in visited
    if(!currTile->isVisited()){
        currTile->setDirt(dirtSensor->dirtLevel()); //update in algo database
        currTile->setInitDirt(dirtSensor->dirtLevel());
        if(!(currTile->getCoordinate()==dockingStation))
            totalDirt += currTile->getDirt();
        foundNewTiles = updateNeighbors(walls);
        currTile->setVisited();
        toVisit.erase(curLoc);
        bfs(dockingStation); //if we are on toVisit tile then in any case hasFinnishedAllJobs is false - the current tile that we just on it.

    }

    // check if need to end
    if(mode==RobotMode::Finished || (stepCounter>=maxSteps) || (hasFinnishedAllJobs() && curLoc==dockingStation)){
        mode = RobotMode::Finished;
        actualMode = RobotMode::Finished;
        return Step::Finish;
    }
    
    
    Step nextStep;
    // mode==RobotMode::Charging only when we realy need to charge
    if(mode==RobotMode::Charging){ //this happens only after mode BackToDock, when shortestPath is empty
        if (batteryLeft<maxBattery){//  ) 
            pair<int,int> target = getNearestTarget(dockingStation, batteryLeft, stepsLeft);
            if(stepsLeft<=batteryLeft){

                // then there is no point in charging. go clean some dirt or finish. next turn we'll anyway get less of min(stepsLeft, batteryLeft)
                if(target!=dockingStation){
                    mode=RobotMode::Exploring;
                    exploringStepsCount=0;
                }
                else{ 
                    //then in any case, next turn we'll have less steps so if with this amount of steps we coulden't find a job to to, we can finish now
                    mode = RobotMode::Finished;
                    actualMode = RobotMode::Finished;
                    return Step::Finish;
                }

            }
            else{           
                stepCounter++;
                chargeCounter++;
                actualMode = RobotMode::Charging;
                foundNewTiles=false;
                return Step::Stay; 
            }                         

        }
        else{
            mode=RobotMode::Exploring; // that what we'll try, we'll if its possible
            chargeCounter =0;
            //requieredBattery=20;

        }

    }
    
    //prepare before checking to go to next target or docking:
    // now we will not charge, we could be in any place in house and if on docking then for sure there is somthing to do and we dont have to charge so we pass this condition. 
    if(hasToCharge()){
        mode=RobotMode::BackToDock; //if we where in ToNextTarget mode, then battery is calculated before, so we have enough battery to go to docking
        shortestPath = constructShorthestPath(curLoc, dockingStation);
    }
    else if (mode==RobotMode::Exploring && (dirtSensor->dirtLevel() == 0 || (curLoc==dockingStation) )){ 
        //check if we gonna stuck in exploring and if we do, then change to next target (not docking ) so we perform that step in this function
		int i=0;
		Direction nextDir = defaultDir;
		pair<int,int> nextPos = getPos(curLoc, nextDir);
		if(static_cast<int>(exploringStepsCount) == 3 && stepCounter<(maxSteps/10)){ //because then we make integral areas that we need at start at most.
			exploringStepsCount=0;
            Direction nextDirRight = static_cast<Direction>((static_cast<int>(defaultDir)+1)%4);
			pair<int,int> nextPosRight = getPos(curLoc, nextDirRight);
			Direction nextDirLeft = static_cast<Direction>((static_cast<int>(defaultDir)+3)%4);
			pair<int,int> nextPosLeft = getPos(curLoc, nextDirLeft);
			if(isExist(known, nextPosRight) && isExist(known, nextPosLeft) && (known[nextPosRight]->getDistFromDock()>known[nextPosLeft]->getDistFromDock()))
				defaultDir = nextDirLeft;
			else
				defaultDir = randomDir();
		}
        else{
            defaultDir = randomDir();
        }
        nextDir=defaultDir;
        nextPos = getPos(curLoc, nextDir);
        pair<int,int> chosedPos;
        bool chosedDir=false;
        for(i=0;i<4;i++){
            nextDir= static_cast<Direction>((static_cast<int>(defaultDir)+i)%4); //  updating default direction
            nextPos = getPos(curLoc, nextDir);//nextDir);
            // now check if this direction is going to set us on trouble (roo far from docking in next turn or its not a known position)
            if(isExist(known, nextPos)
                && ( (stepCounter>(maxSteps*0.7)&&known[nextPos]->isVisited()&&known[nextPos]->getDirt()>0&&(!chosedDir || !known[chosedPos]->isVisited() || known[nextPos]->getDirt()>known[chosedPos]->getDirt()) ) ||  ((!chosedDir)&&!known[nextPos]->isVisited())) 
                && !(std::min(static_cast<int>(batteryMeter->getBatteryState()-1), static_cast<int>(stepsLeft-1)) - 1 < known[nextPos]->getDistFromDock())){  //if known (not a wall) and also in toVisit, exploring will in that diraction 
                if(i!=0)
                    exploringStepsCount=0;
                defaultDir = nextDir;
                chosedPos=nextPos;
                chosedDir=true;
            }
        }
        // now if robot isn't going to stuck now or next turn - perform the step
        if(!chosedDir){ //then we will stuck and no dirt in current location, then has to change to ToNextTarget mode if there is some tile that we could get there and suffice docking on time:
            if (mode!=RobotMode::ToNextTarget){ //not to dock because then we wont be in current consdition
                if(curLoc!=dockingStation)
                    bfs(curLoc);    
                nextTarget=getNearestTarget(curLoc, static_cast<size_t>(batteryLeft), stepsLeft); //its an error if we're getting docking position because then it means there is no target - we need to go back and finish, but in that case we decide that before and won't be in Exploring mode at first.
                // getting docking back means, from cutLoc there is no relevant tiles to reach so go back to dock and try from there
                if(nextTarget==dockingStation){
                    if(curLoc!=dockingStation){ //it has to be that way
                        mode=RobotMode::BackToDock;
                        //bfs(dockingStation); //not neccesery
                        shortestPath = constructShorthestPath(curLoc, dockingStation); //no need to run bfs fron docking, it happens every time we visit a toVisit cell.
                    }
                    else{
                        mode = RobotMode::Finished;
                        actualMode = RobotMode::Finished;
                        return Step::Finish;
                    }
                }
                else{ //then we have enough battery to go to reach next target and in worst case, go after that straight to docking 
                    mode=RobotMode::ToNextTarget; 
                    bfs(nextTarget);//has to call it because construct thinks bfs was runnig from the dst it gets
                    shortestPath = constructShorthestPath(curLoc, nextTarget); //cant be empty because if so, i checked before and wont get in here
                }
                foundNewTiles=false; //so we won't calculate again the above calculations in the next conditions

            } 
        }
    }

    if(mode==RobotMode::BackToDock || mode == RobotMode::ToNextTarget){

        if(foundNewTiles){
            if (mode==RobotMode::ToNextTarget){
                if(curLoc!=dockingStation)
                    bfs(curLoc);
                pair<int,int> optionalTarget = getNearestTarget(curLoc, static_cast<size_t>(batteryLeft), stepsLeft); // we can get here a better target but ine that is to far from 
                //if(optionalTarget==dockingStation){
                //    //cant happen
                //}
                bfs(optionalTarget);
                if(known[optionalTarget]->getDistFromTarget() + known[optionalTarget]->getDistFromDock()<=(std::min(static_cast<int>(batteryLeft), static_cast<int>(maxSteps-stepCounter)))) //then ww'll stay with latter target
                    nextTarget = optionalTarget; //then it's ok to update the target
                // anyway, we found new tiles this turn because of getting into to toVisit tile (found its neighbors...)
                //has to call it because construct relate to bfs from the dst it gets
                shortestPath = constructShorthestPath(curLoc, nextTarget);
            }
            else{ // update shortestPath to docking to use the bfs that was performing if new tiles were discovered
                shortestPath = constructShorthestPath(curLoc, dockingStation);
            }
        }
        Direction nextDir=shortestPath.front();
        shortestPath.pop_front();
        actualMode = mode;

        if(shortestPath.empty()){
            if (mode==RobotMode::BackToDock){
                mode=RobotMode::Charging;
            }
            else{
				
				mode=RobotMode::Exploring;
                exploringStepsCount = 0;
            }
                
        }

        move(nextDir); 
        stepCounter++; //before the condition so 
        foundNewTiles=false;

        return static_cast<Step>(nextDir);
    }

    actualMode = mode;
	
    if (dirtSensor->dirtLevel() > 0){
        currTile->setDirt(currTile->getDirt()-1);
        totalDirt--;
        stepCounter++;
        foundNewTiles=false;
        return Step::Stay; // cleaning 
    }
	exploringStepsCount+=1;
    move(defaultDir);
    nextStep = static_cast<Step>(defaultDir);
    stepCounter++;
    foundNewTiles=false;
    return nextStep;

}

bool AlgoRandom_209325380_207195280::hasToCharge(){
    if (curLoc == dockingStation)
        return false; // distance 0 from docking we can reach with 0 steps - we're fine
    shared_ptr<Tile> currTile = known[curLoc];
    if(std::min(static_cast<int>(batteryMeter->getBatteryState()), static_cast<int>(maxSteps-stepCounter)) - 1 < currTile->getDistFromDock()){ //the first time it happens - alert
        return true;
    }
    return false;
}

bool AlgoRandom_209325380_207195280::updateNeighbors(const array<bool, 4> &walls){
    bool foundNewTiles = false;
    shared_ptr<Tile> currTile = known[curLoc];
    for (int i = 0; i < 4; i++) {
        if(!walls[i]){
            Direction dir = static_cast<Direction>(i);
            pair<int, int> neighborPos = getPos(curLoc, dir);
            if (!isExist(known,neighborPos)){
                shared_ptr<Tile> newTile = make_shared<Tile>(Tile(neighborPos));
                known[neighborPos] = newTile; 
                toVisit[neighborPos] = newTile;
                foundNewTiles = true;
            }
        }
    }
    return foundNewTiles;
}

pair<int,int> AlgoRandom_209325380_207195280::getPos(const pair<int,int>& loc, Direction d) const{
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


void AlgoRandom_209325380_207195280::move(Direction direction){
    pair<int,int> nextPos = getPos(curLoc, direction);
    curLoc=nextPos;
}

bool AlgoRandom_209325380_207195280::hasFinnishedAllJobs()
{
    int maxBttery_= std::min(static_cast<int>(maxBattery), static_cast<int>(maxSteps-stepCounter));//static_cast<int>(maxBattery);
    for (const auto& entry : toVisit)
        if (static_cast<int>(entry.second->getDistFromDock())*2 < maxBttery_)
            return false; //then there is a toVisit tile we can reach and clean!
    for (const auto& entry : known)
        if(((entry.second->isVisited() && entry.second->getDirt()>0 && (static_cast<int>(entry.second->getDistFromDock()*2) < maxBttery_))))
            return false; //then there is still some tile we can clean (not just arrive) so we can't finish yet
    return true;
}

array<bool, 4> AlgoRandom_209325380_207195280::getWalls() const {
    std::array<bool, 4> walls;
    for(int i=0; i<4;i++)
        walls[i]=wallsSensor->isWall(static_cast<Direction>(i));
    return walls;
}



std::ostream& operator<<(std::ostream& out, const RobotMode& mode) {
    switch (mode) {
        case RobotMode::Exploring:
            out << "Exploring";
            break;
        case RobotMode::BackToDock:
            out << "Back to docking";
            break;
        case RobotMode::ToNextTarget:
            out << "To next target";
            break;
        case RobotMode::Charging:
            out << "Charging";
            break;
        case RobotMode::Finished:
            out << "Finished";
            break;
    }
    return out;
}