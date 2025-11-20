#include "include/utils.h"
#include <sstream>
#include <fstream>
#include <cerrno>
std::ostream &operator<<(std::ostream &out, const RobotState &mode)
{
    switch (mode) {
        case RobotState::DEAD:
            out << "DEAD";
            break;
        case RobotState::FINISHED:
            out << "FINISHED";
            break;
        case RobotState::WORKING:
            out << "WORKING";
    }
    return out;
}

void writeToErrorFile(string errorFileName, string errMsg, bool firstErrorWritten){
    std::ofstream errorFile;
    string errorFilePath = "./" + errorFileName + std::string(".error");
    if(firstErrorWritten)
        errorFile.open(errorFilePath, std::ios_base::app);
    else
        errorFile.open(errorFilePath);
    if(!errorFile)
        std::cout << "Failed to open error file " << errorFilePath << std::endl;
    else{
        errorFile << errMsg << std::endl;
        errorFile.close();
    }
}






