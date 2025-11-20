#include "../include/args_validator.h"
#include "../include/thread_utils.h"

void getSummary(vector<housefileStruct> validHouseFiles, vector<algoStruct> algosMeta, std::vector<vector<size_t>> &scores)
{
    std::ofstream summaryFile("../summary.csv");
    if (!summaryFile.is_open())
    {
        std::cout << "Failed to open summary file" << endl;
        return;
    }

    std::stringstream streamRow;
    string row;

    // Calculate the maximum width of the house names
    size_t maxHouseNameLen = 0;
    for (const auto &housefile : validHouseFiles)
    {
        maxHouseNameLen = std::max(maxHouseNameLen, housefile.houseName.size());
    }

    // Calculate the maximum width for algorithm names
    size_t maxAlgoNameLen = 0;
    for (const auto &algo : algosMeta)
    {   
        if(algo.valid)
            maxAlgoNameLen = std::max(maxAlgoNameLen, algo.algoName.size());
    }

    // The width for "Algo \ House" should be the same as the maximum algorithm name length
    size_t algoNameWidth = maxAlgoNameLen;

    // Header row with house names
    streamRow << std::left << std::setw(algoNameWidth) << "Algo \\ House";
    for (const auto &housefile : validHouseFiles)
    {
        streamRow << "," << std::left << std::setw(maxHouseNameLen) << housefile.houseName;
    }

    row = streamRow.str();
    summaryFile << row << std::endl;

    // Rows for each algorithm with corresponding scores
    for (size_t i = 0; i < algosMeta.size(); i++)
    {
        if(!algosMeta[i].valid)
            continue;
        streamRow.str(std::string());
        streamRow.clear();
        streamRow << std::left << std::setw(algoNameWidth) << algosMeta[i].algoName;
        size_t sum = 0;
        for (size_t j = 0; j < validHouseFiles.size(); j++)
        {
            sum+=scores[i][j];
            streamRow << "," << std::left << std::setw(maxHouseNameLen) << std::to_string(scores[i][j]);  
        }
        //cout<<"score[" << algosMeta[i].algoName<<"] = "<<sum<<endl;
        row = streamRow.str();
        summaryFile << row << std::endl;
    }

    summaryFile.close();
}

int main(int argc, char **argv)
{
    ArgsValidator validator = ArgsValidator(argc, argv);
    if (!validator.AreArgsValid())
        return EXIT_FAILURE;
    string housesFolderPath = validator.getHousesFolderPath(); // validator.getHouseFilePath();
    string algosFolderPath = validator.getAlgosFolderPath();
    bool summary_only = validator.getSummaryOnly();
    bool toVisual = validator.getVisual();
    int threadNum = validator.getNumThreads();
    vector<housefileStruct> validHouseFiles;
    if (!validator.loadHouses(housesFolderPath, validHouseFiles))
        return EXIT_FAILURE;
    if(validHouseFiles.empty()){
        cout<< "No valid houses were found." <<endl;
        return EXIT_SUCCESS;
    }
    
    vector<void *> handles;
    vector<algoStruct> algosMeta;
    if (!validator.loadAlgos(algosFolderPath, algosMeta))
        return EXIT_FAILURE;
    if(algosMeta.empty()){
        cout<< "No valid algorithms were found." <<endl;
        return EXIT_SUCCESS;
    }
    vector<vector<size_t>> scores(AlgorithmRegistrar::getAlgorithmRegistrar().count(), vector<size_t>(validHouseFiles.size())); //rows - alos num, cols - valid houses num

    std::queue<std::shared_ptr<SimMetaData>> waitingSim;
    std::set<std::shared_ptr<SimMetaData>> runningSim;

    bool first= true;
    for (size_t i = 0; i < AlgorithmRegistrar::getAlgorithmRegistrar().count(); i++)
    {
        // bool first = true;
        if(!algosMeta[i].valid)
            continue;
        for (size_t j = 0; j < validHouseFiles.size(); j++)
        {
            auto simD = std::make_shared<SimMetaData>();
            simD->housePath = validHouseFiles[j].housePath;
            simD->algoIndx = i;
            simD->houseIndx = j;
            waitingSim.push(simD); // add task to queue
            simD->toVisual = first && toVisual;
            first=false;
            simD->summary_only=summary_only;
        }
    }
    
    // creates working threads
    threadNum = std::min(static_cast<int>(threadNum),static_cast<int>(validator.getNumValidAlgos()*validHouseFiles.size()));
    std::vector<unique_ptr<std::thread>> threads(threadNum);
    //cout<<"threadNum="<<threadNum<<endl;
    for (int i = 0; i < threadNum; i++)
    {
        threads[i] = std::make_unique<std::thread>(worker, i, std::ref(scores), std::ref(waitingSim), std::ref(runningSim), std::ref(algosMeta));
    }

    // create monitor thread
    std::thread monitor_thread = std::thread(monitor, std::ref(scores), std::ref(waitingSim), std::ref(runningSim), std::ref(threads), std::ref(algosMeta));

    monitor_thread.detach();
    for (int i = 0; i < threadNum; i++){
        threads[i]->detach();
    }

    // exiting loop only after all jobs are done
    while (1)
    {
        // checks every second
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if (waitingSim.empty() && runningSim.empty())
            break;
    }

    getSummary(validHouseFiles, algosMeta, scores);

    //cout << "finished all jobs!" << endl;

    AlgorithmRegistrar::getAlgorithmRegistrar().clear();
    for (algoStruct meta : algosMeta)
    {   
        // checking only algorithmes didnt stuck - that has no abandoned threads running them
        // it prevents a case where a thread is replaced due to time out, but is still running
        // only if all houses finished on a single algorithm, this algorithm hadle will close at the end.
        if(meta.valid && meta.succSims==validHouseFiles.size()){
            dlclose(meta.handle);
        }
    }

    return EXIT_SUCCESS;
}
