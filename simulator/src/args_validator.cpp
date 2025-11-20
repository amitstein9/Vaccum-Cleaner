#include "../include/args_validator.h"

using std::cout, std::endl;

ArgsValidator::ArgsValidator(int argc, char *argv[])
{
    areArgsValid = true;
    houseFolderPath = "./";
    algosFolderPath = "./";
    numThreads = 10;
    summaryOnly = false;
    numValidAlgos=0;

    if (argc > 6)
    {
        cout << "too mush arguments" << endl;
        areArgsValid = false;
        return;
    }

    string numThreadsStr;
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        
        if (arg.find("-house_path=") == 0)
            houseFolderPath = arg.substr(std::string("-house_path=").length());
        
        else if (arg.find("-algo_path=") == 0) 
            algosFolderPath = arg.substr(std::string("-algo_path=").length());
        
        else if (arg.find("-num_threads=") == 0) 
            numThreadsStr = arg.substr(std::string("-num_threads=").length());
        
        else if (arg == "-summary_only")
            summaryOnly = true;

        
    }

    if(numThreadsStr.size() > 0){
        try{
            numThreads = std::stoi(numThreadsStr);
            if(numThreads<1)
                numThreads=1;
        }catch (const std::exception &e)
        {
            numThreads = 10; // if the input for numTread is not an integer define defult
        }
    }
    //std::cout << "House Path: " << houseFolderPath << std::endl;
    //std::cout << "Algorithm Path: " << algosFolderPath << std::endl;
    //std::cout << "Number of Threads: " << numThreads << std::endl;
    //std::cout << "Summary Only: " << (summaryOnly ? "Yes" : "No") << std::endl;
    
    
    
}




//load hosuse pathes
bool ArgsValidator::loadHouses(string housesFolderPath, vector<housefileStruct>& validHouseFiles)
{
    string suffix = ".house";
    try
    {
        if (!fs::is_directory(housesFolderPath))
            housesFolderPath="./";
        // Iterate over the directory and list all files
        for (const auto &entry : fs::directory_iterator(housesFolderPath))
        {
            if (fs::is_regular_file(entry.status()))
            {
                string filename = entry.path().filename().string();
                string path = entry.path().string();
                if (filename.size() >= suffix.size() && filename.compare(filename.size() - suffix.size(), suffix.size(), suffix) == 0)
                {   
                    MySimulator sim;
                    // opens a separate error file for bad house file
                    if (!sim.readHouseFile(path))
                    {
                        writeToErrorFile(sim.getHouseName(),"Simulator faild to read house file " + sim.getHouseName() + ", does not meet the requirements\n"+sim.getHouseErrors(),false);
                    }
                    else
                    {
                        housefileStruct newHouse;
                        newHouse.houseName=sim.getHouseName();
                        newHouse.housePath= path;
                        validHouseFiles.push_back(newHouse);
                    }
                    
                }
            }
        }

    }
    catch (const fs::filesystem_error &e)
    {
        std::cout << "Filesystem error: " << e.what() << std::endl;
        return false;
    }
    return true;
}

// load algos from folder to registrar using dlopen while handeling errors in files
bool ArgsValidator::loadAlgos(string algosFolderPath, vector<algoStruct>& algosMeta)
{
    string suffix = ".so";
    size_t counter = 0;
    numValidAlgos=0;
    try
    {
        if (!fs::is_directory(algosFolderPath))
            algosFolderPath="./";
        // Iterate over the directory and list all files
        for (const auto &entry : fs::directory_iterator(algosFolderPath))
        {
            if (fs::is_regular_file(entry.status()))
            {
                string filename = entry.path().filename().string();
                if (filename.size() >= suffix.size() && filename.compare(filename.size() - suffix.size(), suffix.size(), suffix) == 0)
                {
                    void *algoLib = dlopen(entry.path().c_str(), RTLD_LAZY | RTLD_DEEPBIND);
                    if (algoLib == nullptr)
                    {
                        writeToErrorFile(filename.substr(0,filename.size() - suffix.size()), "Error in filename:\'" + filename.substr(0,filename.size() - suffix.size()) + "\' - loading faild: " + string(dlerror()), false);
                        //write to file
                        continue;
                    }
                    counter++;
                    if (AlgorithmRegistrar::getAlgorithmRegistrar().count() != counter)
                    {
                        //If algo didn't register we can't know its name - using filname with .error suffix for the error file
                        writeToErrorFile(filename.substr(0,filename.size() - suffix.size()), "Error in filename \'" + filename.substr(0,filename.size() - suffix.size()) + "\' - registration failed", false);
                        //cout << "Error - " << filename << " - algo lib failed in registration" << std::endl;
                        counter--;
                        dlclose(algoLib);
                        continue;
                    }
                    auto algoPair = AlgorithmRegistrar::getAlgorithmRegistrar().begin() + counter-1;
                    algoStruct newAlgo;
                    newAlgo.algoName=algoPair->name();
                    newAlgo.handle=algoLib;
                    unique_ptr<AbstractAlgorithm> algo = algoPair->create(); //just to cheack validity
                    if (!algo) {
                        cout << "Error - " << filename <<" failed in create"<<std::endl;
                        writeToErrorFile(algoPair->name(), "Error in algo name: \'" + algoPair->name() + "\' - create failed", false);
                        dlclose(algoLib);
                        newAlgo.valid=false;
                    }
                    else{
                        newAlgo.valid=true;
                        numValidAlgos++;
                    }
                    algosMeta.push_back(newAlgo);
                }
            }
        }
    }
    catch (const fs::filesystem_error &e)
    {
        std::cout << "Filesystem error: " << e.what() << std::endl;
        return false;
    }
    return true;
}