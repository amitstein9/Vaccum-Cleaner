#include "../include/my_simulator.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

bool MySimulator::readHouseFile(const string &houseFilePath)
{
    std::ifstream file(houseFilePath);
    if (!file.is_open())
    {
        outHouseErrors = "Failed to open house file: " + houseFilePath + "\n";
        return false;
    }

    string line;
    vector<string> lines; // try to optemaize...
    while (getline(file, line))
        lines.push_back(line);
    file.close();


    if (lines.size() < 6)
    {
        outHouseErrors = "Invalid file: not enough lines for house and configuration values\n";
        return false;
    }

    string houseName = lines[0];
    house.setName(houseName);
    // check there "=" sign in lines 2-5
    for (size_t i = 1; i <= 4; i++)
    {
        size_t pos = lines[i].find('=');
        if (pos == string::npos)
        {
            outHouseErrors = "Invalid format in line " + std::to_string(i) + "\n";
            return false; // return error
        }

        pos += 1;

        if (isspace(lines[i][pos]))
            pos += 1;

        lines[i] = lines[i].substr(pos);
    }
    size_t maxSteps, maxBattery, houseRows, houseCols;

    // Checking if file has numbers after '=' sign else invalid file
    try
    {
        maxSteps = stoi(lines[1]);
        maxBattery = stoi(lines[2]);
        houseRows = stoi(lines[3]);
        houseCols = stoi(lines[4]);
    }
    catch (const std::exception &e)
    {
        outHouseErrors = "Invalid file: number fields should contain only numbers.\n";
        return false;
    }

    vector<std::vector<int>> houseMat;
    string houseLine;

    houseMat.resize(houseRows, std::vector<int>(houseCols));
    bool foundDocking = false;
    pair<int, int> dockingStation;

    // set houseMat
    for (size_t i = 0; i < houseRows; i++)
    {
        for (size_t j = 0; j < houseCols; j++)
        {
            if (lines.size() > 5 + i && lines[5 + i].size() > j)
            {   
                int intVal = strCellToiInt(lines[5 + i][j]);
                if (intVal == -3 )
                {
                    outHouseErrors = "Invalid file: " + std::string(1, lines[5 + i][j]) + " is invalid character, there should only be digits 'D' or 'W' characters in the house.\n";
                    return false;
                }
                houseMat[i][j] = intVal;
                if (lines[5 + i][j] == DOCKING_STATION_CHAR)
                {
                    if (foundDocking)
                    {
                        outHouseErrors = "Invalid file: There should be only one docking station.\n";
                        return false;
                    }

                    dockingStation = {i, j};
                    foundDocking = true;
                }
            }
            else{
                houseMat[i][j] = 0;
            }
        }
    }

    file.close();

    if (!foundDocking)
    {   
        outHouseErrors = "Invalid file: there should be a docking station\n";
        return false;
    }

    if (debug)
    {
        for (size_t row = 0; row < houseRows; row++)
        {
            for (size_t col = 0; col < houseCols; col++)
                cout << ((houseMat[row][col] >= 0) ? std::to_string(houseMat[row][col]) : (houseMat[row][col] == WALL ? string(1, WALL_CHAR) : string(1, DOCKING_STATION_CHAR))) << " ";
            cout << endl;
        }
    }

    robot.init(maxSteps, maxBattery, dockingStation);
    house.init(houseMat, dockingStation);
    // sensors are getting the pointer to house and robot so when setting the algorithem with these pointers, changes in robot class will affect the sensors
    dirtSensor = AdvDirtSensor(house, robot);
    wallSensor = AdvWallsSensor(house, robot);
    batteryMeter = AdvBatteryMeter(robot);
    return true;
}

int MySimulator::strCellToiInt(char cell)
{
    switch (cell)
    {
    case WALL_CHAR:
        return WALL;
    case DOCKING_STATION_CHAR:
        return DOCKING_STATION;
    case ' ':
        return 0; // Treat spaces as empty
    case '\r':
        return 0;
    default:
        if (isdigit(cell))
        {
            return cell - '0';
        }
        return -3; // Treat any other characters as invalid
    }
}


void MySimulator::setAlgorithm(AbstractAlgorithm& algorithm) {
    algo = &algorithm;
    algo->setMaxSteps(robot.getMaxSteps());
    algo->setWallsSensor(wallSensor);
    algo->setDirtSensor(dirtSensor);
    algo->setBatteryMeter(batteryMeter);
}


bool MySimulator::run() {
    Step step = Step::Stay;
    Step lastStep = step;
    bool movedToWall = false;
    bool timedOut = false;
    bool crashed = false;
    //while robot has steps to use and not dead - make a step
    while((robot.getStepCounter() < robot.getMaxSteps()) && !(robot.getBattery()==0 && robot.getPos()!=house.getDocking()) && lastStep!=Step::Finish && !(movedToWall || timedOut || crashed)){
        try
        {
            step = algo->nextStep();
        }
        catch(const std::exception& e)
        {
            crashed = true;
            outAlgoErrors =  algoName + " runing Error: nextStep() has crashed - " + e.what();
            step=lastStep;
            break;
        }
        
        // Check if the simulation has exceeded its allowed runtime
        auto currentTime = std::chrono::steady_clock::now();
        auto runTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - startTime).count();
        if (static_cast<size_t>(runTime) > timeout)
        {
            timedOut = true;
            outAlgoErrors =  algoName + "-" + getHouseName() + " runing Error: timed out.";
            step=lastStep;
            break;
        }
        
        robot.addStep(step);

        if(step!=Step::Finish){
            if(step==Step::Stay){
                if(robot.getPos()==house.getDocking()){
                    robot.chargeBattery();
                }
                else{
                    house.clean(robot.getPos());
                    robot.decBattery();
                }
            }
            else{
                robot.move(static_cast<Direction>(step));
                robot.decBattery();
                if(house.isWall(robot.getPos())){
                    outAlgoErrors = algoName + "-" + getHouseName() + " runing Error: robot moved to a wall.";
                    step=lastStep;
                    break;
                }
            }
        
            robot.incStepCounter();
        }

        lastStep = step;
        //if(getHouseName()=="house_28"&&getAlgoName()=="AlgoDeterministic_209325380_207195280")//if(debug)
        //    cout <<"After Step "<< robot.getStepCounter()<<"/"<< robot.getMaxSteps()<< ": " << step << ", Loc="<< robot.getPos() << ", Battery=" << robot.getBattery()<<"/"<<robot.getMaxBattery() << ", Dirt=" << house.getDirtLeft() << endl;

    }


    // After running - decide finalState
    if(robot.getPos()!=house.getDocking() && robot.getBattery()==0)
        finalState = RobotState::DEAD;
    else if(step==Step::Finish){ //won't get in here if timedOut
        finalState = RobotState::FINISHED;
    }
    else if(movedToWall || crashed || timedOut){
        finalState = RobotState::WORKING;
        if(timeout && !(movedToWall || crashed))
            return true;
        return false;
    }
    else{
		try
        {
            step = algo->nextStep();
        }
        catch(const std::exception& e)
        {
            outAlgoErrors =  algoName + "-" + getHouseName() + " runing Error: additional nextStep() has crashed." + e.what();
            return false;
        }
		if(step==Step::Finish)
			finalState = RobotState::FINISHED;
		else
			finalState = RobotState::WORKING;
	}
    return true;
}



string MySimulator::getOutputResults(bool success) {
    std::ostringstream output;
    output <<"NumSteps = " << robot.getStepCounter() << endl;
    output <<"DirtLeft = " << house.getDirtLeft() << endl;
    output <<"Status = " << finalState << endl;
    output <<"InDock = " << ((robot.getPos()==house.getDocking()) ? "TRUE":"FALSE") << endl;
    output <<"Score = " << getScore(success)<<endl;
    output << "Steps: ";
    for (auto step : robot.getAllSteps()) 
        output << step;
    output << endl;
    return output.str();
}

bool MySimulator::OutputResults(bool success)
{   
    string filename = house.getName() + "-" + algoName + ".txt";
    string outputFilePath = "../outputs/" + filename;
    std::ofstream outputFile(outputFilePath);
    if (!outputFile.is_open())
    {
        std::cout << "Failed to open-create output file: " << outputFilePath << std::endl;
        return false;
    }

    outputFile<< getOutputResults(success);

    outputFile.close();

    return true;
}


size_t MySimulator::getScore(bool success) const{
    size_t score;
    if(!success)
        score = robot.getMaxSteps()*2 + house.getInitialDirt()*300 + 2000;
    
    else if (finalState == RobotState::DEAD) 
        score =robot.getMaxSteps() + house.getDirtLeft() * 300 + 2000;
    else if ((finalState == RobotState::FINISHED) && !(robot.getPos()==house.getDocking()))
        score = robot.getMaxSteps() + house.getDirtLeft() * 300 + 3000;
    else
        score = robot.getStepCounter() + house.getDirtLeft() * 300 + ((robot.getPos()==house.getDocking()) ? 0 : 1000);

    return score;
}
