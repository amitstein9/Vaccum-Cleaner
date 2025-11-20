### IDs: 209325380, 207195280
### usernames: shahafh, amitstein
### Setup and Run:

Build commands:
    To build 3 projects in two lines - in main directory write:
    1. chmod +x build_all.sh 
    2. ./build_all.sh

    To build each project separatly - in each project directory write:
    1. chmod +x build.sh
    2. ./build.sh

to run the program:
    1. cd ./simulator
    2. exmple running command: ./myrobot -house_path=../houses -algo_path=../algos_so -summary_only -num_threads=5

-  all argumments can be writen in any order
- if -num_threads=0 it we will run it with 1 thread
- if -num_threads was not passed we will run the progre with 10 threads

### Threads Approach
we created a queue of jobs and inserted all combinations of valid algo and valid house (with SimMetaData struct) 

# working thread:
we create #(-num_thread) working threads that will take a job from a queue and create & run a simulation with the specific algo and house that it got from the queue.
if it finishes the run and doesn't get a timeout it will take a new job from the queue until the queue in empty.

# monitor thread:
we create one thread that monitors all the working thread. evrey 50 mls the monitor thread checks which threads who are currently run a simulation have timedout. for every thread that timedout the monitor will mark the thread job as finished (remove it from runningSim) and replaces the timedout thread with a new one. (if a thread finished while monitor is sleeping then it recored its own finish time which is shared with the monitor).

if the raplaced thread (abandon thread) finish sim.run it will die, if not and it continue to run in the backround we make sure that we dont dclose it's algorithm (it wont update algosMeta[simD->algoIndx].succSims counter which we check is equal to number of valid houses before we dclose an algo)

### Algorithms:
- AlgoDeteminisitc doen't use any randomness.
- AlgoRandom is based on AlgoDeteministic but also uses randomness when choses a direction to explore when there are "toVisit" or dirty nodes around it, when choosing next target node to arrive if there are no dirty or "toVisit" nodes around, and before it iterate on neighbor tile's in BFS (shuffles them so we can get diffrent shorthest paths).

