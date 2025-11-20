#pragma once
#include "../../common/include/AlgorithmRegistrar.h"
#include "../include/args_validator.h"
#include <filesystem>
#include <iostream>
#include <dlfcn.h>
#include <stdio.h>
#include <queue>
#include <set>
#include <mutex>
#include <thread>
#include <iomanip> // Include for std::setw


extern std::mutex runningMtx;
extern std::mutex waitingMtx;
extern std::mutex algoErrorFiles;
extern std::mutex houseErrorFiles;
extern size_t TIMEOUT_COEFFICIENT;

struct SimMetaData
{
    string housePath;

    bool housefileValid = false;
    int houseIndx;
    int algoIndx;
    MySimulator sim;
    int threadId;
    std::chrono::steady_clock::time_point startTime;
    std::chrono::steady_clock::time_point endTime;
    size_t timeout;
    size_t score;
    bool stop = false;
    bool isSimSet=false;
    bool isRunEnded = false;
    bool toVisual=false;
    bool summary_only=false;
};

void worker(int threadId,
            std::vector<std::vector<size_t>> &scores,
            std::queue<std::shared_ptr<SimMetaData>> &waitingSim,
            std::set<std::shared_ptr<SimMetaData>> &runningSim, std::vector<algoStruct>& algosMeta);

void monitor(std::vector<std::vector<size_t>> &scores,
             std::queue<std::shared_ptr<SimMetaData>> &waitingSim,
             std::set<std::shared_ptr<SimMetaData>> &runningSim,
             std::vector<std::unique_ptr<std::thread>> &threads, std::vector<algoStruct>& algosMeta);