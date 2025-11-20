#include "../include/thread_utils.h"

std::mutex runningMtx;
std::mutex waitingMtx;
std::mutex algoErrorFiles;

size_t TIMEOUT_COEFFICIENT = 3;

bool operator<(const SimMetaData &lhs, const SimMetaData &rhs)
{
    return lhs.threadId < rhs.threadId;
}

void worker(int threadId,
            std::vector<std::vector<size_t>> &scores,
            std::queue<std::shared_ptr<SimMetaData>> &waitingSim,
            std::set<std::shared_ptr<SimMetaData>> &runningSim, std::vector<algoStruct>& algosMeta)
{
    while (!waitingSim.empty())
    {
        std::shared_ptr<SimMetaData> simD;
        {
            std::lock_guard<std::mutex> lockRunning(runningMtx);
            std::lock_guard<std::mutex> lockWaiting(waitingMtx);
            // no jobs left
            if (waitingSim.empty()){
                return;
            }
            simD = waitingSim.front();
            waitingSim.pop();
            runningSim.insert(simD);
        }


        simD->threadId = threadId;
        simD->sim.readHouseFile(simD->housePath); //house has to be valid now
        simD->timeout = TIMEOUT_COEFFICIENT * simD->sim.getMaxSteps();
        auto algo = AlgorithmRegistrar::getAlgorithmRegistrar().begin() + simD->algoIndx;
        auto algorithm = algo->create();
        simD->sim.setAlgorithm(*algorithm);
        simD->sim.setAlgorithmName(algo->name());
        simD->isSimSet=true;

            
        scores[simD->algoIndx][simD->houseIndx] = simD->sim.getScore(false);

        simD->startTime = std::chrono::steady_clock::now();
        simD->sim.setStartTime(simD->startTime);
        simD->sim.setTimeOut(simD->timeout);

        bool success = simD->sim.run(); // (only a crash is not a success (timeout is a success))

        simD->endTime = std::chrono::steady_clock::now();
        auto runTime = std::chrono::duration_cast<std::chrono::milliseconds>(simD->endTime - simD->startTime).count();
        simD->isRunEnded = true;
        bool timedOut = static_cast<size_t>(runTime) > simD->timeout;
        algosMeta[simD->algoIndx].succSims++;

        if (!success){
            {
                std::lock_guard<std::mutex> lockAlgoError(algoErrorFiles);
                writeToErrorFile(simD->sim.getAlgoName(), "worker: " + simD->sim.getAlgoErrors(),algosMeta[simD->algoIndx].firstErrorWritten);//, algosMeta[simD->algoIndx].firstErrorRun);
                algosMeta[simD->algoIndx].firstErrorWritten=true;
            }

            if (!simD->summary_only)
                simD->sim.OutputResults(false);
            
            {
                std::lock_guard<std::mutex> lockRunning(runningMtx);     
                runningSim.erase(simD);
            }
            continue;
        }
        if(timedOut)
            break; //timeout will be handled by monitor

        //if success and no time out we are here
        if (!simD->summary_only)
            simD->sim.OutputResults(success);

        scores[simD->algoIndx][simD->houseIndx] = simD->sim.getScore(success);
        
        {
            std::lock_guard<std::mutex> lockRunning(runningMtx);     
            runningSim.erase(simD);
        }
        
    }
}

void monitor(std::vector<std::vector<size_t>> &scores,
             std::queue<std::shared_ptr<SimMetaData>> &waitingSim,
             std::set<std::shared_ptr<SimMetaData>> &runningSim,
             std::vector<std::unique_ptr<std::thread>> &threads, std::vector<algoStruct>& algosMeta)
{
    while (!waitingSim.empty() || !runningSim.empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        std::set<std::shared_ptr<SimMetaData>> needToTerminate;

        {
            std::lock_guard<std::mutex> lockRunning(runningMtx);     
        
            for (auto &simD : runningSim)
            {
                if(!simD->isSimSet)
                    continue;
                auto currentTime = std::chrono::steady_clock::now();
                if(simD->isRunEnded)
                    currentTime = simD->endTime;
                auto runTime = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - simD->startTime).count();
                if (static_cast<size_t>(runTime) > simD->timeout)// Check if the simulation has exceeded its allowed runtime
                    needToTerminate.insert(simD);
            }
        }
        for (auto &simD : needToTerminate)
        {
            int id = simD->threadId;
            if(!simD->summary_only)
                simD->sim.OutputResults(false);
            
            {
                std::lock_guard<std::mutex> lockAlgoError(algoErrorFiles);
                writeToErrorFile(simD->sim.getAlgoName(), "monitor: " + simD->sim.getAlgoName() + "-" + simD->sim.getHouseName() + " - Running Error: Algorithm timed out.", algosMeta[simD->algoIndx].firstErrorWritten);
                algosMeta[simD->algoIndx].firstErrorWritten=true;
            }
            //cout << "time out for thread "<< simD->threadId << " : " << simD->sim.getHouseName()<<"-"<<simD->sim.getAlgoName() << endl;

            std::unique_ptr<std::thread> abandonThread(std::move(threads[id]));

            {
                std::lock_guard<std::mutex> lockRunning(runningMtx);     
                runningSim.erase(simD);
            }

            threads[id] = std::make_unique<std::thread>(
                worker, id, std::ref(scores),
                std::ref(waitingSim), std::ref(runningSim), std::ref(algosMeta));
            threads[id]->detach();
        }
    }
}