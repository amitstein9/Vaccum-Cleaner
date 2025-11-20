#pragma once
#include <string>
#include <vector>
#include "../../common/include/AlgorithmRegistrar.h"
#include "../include/my_simulator.h"
#include "include/utils.h"
#include <iostream>
#include <cstring>
#include <filesystem>
#include <dlfcn.h>
#include <stdio.h>
#include <memory>
#include <fstream>


using std::unique_ptr;
using std::string;
namespace fs = std::filesystem;


struct housefileStruct
{
    std::string houseName;
    std::string housePath;
};


struct algoStruct
{
    std::string algoName;
    void* handle;
    bool valid; // create worked
    bool firstErrorWritten = false;
    size_t succSims=0;
};



class ArgsValidator{
    int argc;
    char** argv;
    string houseFolderPath;
    string algosFolderPath;
    int numThreads;
    bool summaryOnly;
    bool areArgsValid;
    bool visual;
    size_t numValidAlgos;

    public:
    ArgsValidator(int argc, char* argv[]);

    bool AreArgsValid() const { return areArgsValid; }
    bool loadHouses(string housesFolderPath, std::vector<housefileStruct> &validHouseFiles);
    bool loadAlgos(string algosFolderPath, std::vector<algoStruct>& algosMeta);
    size_t getNumValidAlgos() {return numValidAlgos;}
    string getHousesFolderPath() const {return houseFolderPath;}
    string getAlgosFolderPath() const {return algosFolderPath;}
    int getNumThreads() const {return numThreads;}
    bool getSummaryOnly() const {return summaryOnly;}
    bool getVisual() const {return visual;}

};

