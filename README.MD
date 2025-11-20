Multi-Threaded Robot Simulator
================================

*Advanced Topics in Programming – Course Project*

IDs: 209325380, 207195280  
Usernames: shahafh, amitstein  

This project implements the requirements of **Assignments 1–3** of the robot-vacuum simulator:

- A simulator that runs robot algorithms on 2D house maps.
- Dynamic loading and self-registration of algorithms from shared libraries.
- A multi-threaded execution engine that runs many `(algorithm, house)` simulations in parallel, with timeouts and monitoring.

Each algorithm controls a robot that moves through a house, cleans dirt, manages its battery and docking, and is evaluated according to the scoring rules defined in the assignments.

-------------------------------------------------------------------------------
High-Level Overview
-------------------------------------------------------------------------------

At a high level, the project is composed of three layers that correspond to the three assignments:

1. **Assignment 1 – Simulator and Algorithm Interface**

   - Defines the **house format** (grid of walls, docking station, dirt, etc.).
   - Implements a **single-robot simulator** that:
     - Loads a house file.
     - Maintains the robot position, remaining dirt, and battery level.
     - Calls an algorithm implementing the `AbstractAlgorithm` interface to decide the next move.
   - The simulator is responsible for:
     - Validating moves (no walking through walls, staying inside bounds).
     - Updating dirt and battery.
     - Terminating when the run reaches a legal end condition (all dirt cleaned or battery depleted / timeout).

2. **Assignment 2 – Multiple Algorithms, Dynamic Loading and Scoring**

   - Adds support for **multiple algorithms** compiled as `.so` shared libraries.
   - Uses the **AlgorithmRegistrar** mechanism to self-register algorithms when their `.so` is loaded.
   - For every valid `(algorithm, house)` pair, the simulator:
     - Runs a full simulation.
     - Computes a **score** based on the official formula (dirt cleaned, remaining dirt, steps, etc.).
   - Writes **summary files** with the score and metadata for each run as required.

3. **Assignment 3 – Multi-Threaded Execution**

   - Parallelizes the execution of many simulations using:
     - A **job queue** of all `(algorithm, house)` combinations.
     - A pool of **worker threads** that pull jobs from the queue and run simulations.
     - A **monitor thread** that periodically checks for timeouts and replaces stuck simulations.
   - The simulator is invoked with a configurable `-num_threads` parameter that controls how many worker threads are created.

-------------------------------------------------------------------------------
Building the Project
-------------------------------------------------------------------------------

From the **main project directory**, you can build all three components in two commands:

```bash
chmod +x build_all.sh
./build_all.sh
```

To build a single project separately, go into that project’s directory (for example, `simulator`) and run:

```bash
chmod +x build.sh
./build.sh
```

-------------------------------------------------------------------------------
Running the Simulator
-------------------------------------------------------------------------------

The main executable is in the `simulator` directory. A typical run looks like:

```bash
cd ./simulator
./myrobot -house_path=../houses -algo_path=../algos_so -summary_only -num_threads=5
```

Notes:

- All command-line arguments can appear in **any order**.
- If `-num_threads=0`, the simulator runs with **1 thread**.
- If `-num_threads` is **not provided**, the simulator runs with **10 threads** by default.
- `-house_path` points to a directory containing valid house files.
- `-algo_path` points to a directory containing compiled algorithm `.so` files.
- `-summary_only` produces only the summary files without per-step logs (as required in the assignment).

Every valid combination of algorithm and house generates one simulation run, and the simulator writes the required summary / score outputs.

-------------------------------------------------------------------------------
Threading Design (Assignment 3)
-------------------------------------------------------------------------------

### Job Queue

We create a **queue of jobs**, where each job corresponds to one valid combination of:

- **Algorithm** (loaded from a `.so` file).
- **House** (loaded from a house file).

Each job holds a `SimMetaData` structure with all information the simulator needs for that run (pointers to the algorithm, house index, output entries, etc.).

### Worker Threads

We create `num_threads` **worker threads**. Each worker:

1. Pulls the next job from the shared job queue (if any).
2. Creates a simulator instance configured with the job’s algorithm and house.
3. Runs the simulation until:
   - It finishes normally (legal termination), or
   - It is timed out by the monitor thread (see below).
4. When the job is finished (and not timed out), the thread:
   - Updates the relevant metadata (e.g., successful simulations counter).
   - Pulls another job from the queue and repeats.

Worker threads continue until the job queue is empty.

### Monitor Thread

In addition to the worker threads, we create **one monitor thread** that:

- Wakes up periodically (every ~50 ms).
- Checks which simulations are currently running and whether any of them exceeded the allowed timeout.
- For each **timed-out** simulation:
  - Marks its job as finished in the shared metadata (`runningSim`).
  - Spawns a **new worker thread** to take its place, so that the total number of active workers stays constant as long as there are jobs.

If a timed-out (“abandoned”) thread eventually finishes its `sim.run()` in the background, it simply terminates; we make sure:

- We do **not** close its algorithm too early.
- We do **not** update `algosMeta[simD->algoIndx].succSims` from these abandoned runs.
- Before closing an algorithm, we check that `succSims` equals the number of valid houses, as required.

This design ensures that:

- Timeouts are enforced.
- We do not leak resources.
- A misbehaving simulation does not block the entire run.

-------------------------------------------------------------------------------
Algorithms
-------------------------------------------------------------------------------

We implemented two algorithms that conform to the `AbstractAlgorithm` interface:

1. **AlgoDeterministic**

   - Uses no randomness at all.
   - Follows a deterministic strategy to:
     - Explore the house.
     - Visit dirty tiles.
     - Manage return to the docking station based on battery and distance.
   - Given the same house and parameters, it will always produce the same path and outcome.

2. **AlgoRandom**

   - Based on `AlgoDeterministic`, but introduces randomness in several decisions:
     - When there are multiple “toVisit” or dirty neighbors to explore, it chooses the next direction randomly.
     - When no dirty or “toVisit” nodes are nearby, it randomly chooses the next target node to head toward.
     - In BFS-based path computation, it shuffles the neighbor order, which can result in **different shortest paths** across runs.
   - This gives more diverse behavior while still respecting the rules of the simulator.

-------------------------------------------------------------------------------
Project Structure
-------------------------------------------------------------------------------

A typical layout of the project is:

- `simulator/`  
  The main simulator executable (`myrobot`) and code that:
  - Parses command-line arguments.
  - Loads house files.
  - Loads algorithms from `.so` using the registrar.
  - Initializes the job queue, worker threads, and monitor thread.
  - Collects and writes summary results.

- `algos_so/`  
  Contains compiled algorithm shared libraries (`.so`) that are dynamically loaded at runtime.

- `houses/`  
  Contains house description files in the format defined in Assignment 1.

- `common/`  
  Common code shared by the simulator and algorithms, including:
  - House representation and utilities.
  - `AbstractAlgorithm` interface.
  - Algorithm registration infrastructure (`AlgorithmRegistrar`).

- `build_all.sh`, `build.sh`  
  Convenience scripts for building the different parts of the project.

-------------------------------------------------------------------------------
Notes and Assumptions
-------------------------------------------------------------------------------

- We assume the house files and algorithm `.so` files are valid and follow the specifications of the assignments.
- Timeouts and score calculations are implemented according to the official assignment description.
- The number of threads can be tuned via `-num_threads` to trade off runtime vs. system load.
- The design is intended to be easily extensible:
  - New algorithms can be added by implementing `AbstractAlgorithm` and registering them via the registrar.
  - New houses can be added by dropping valid house files into the `houses` directory.
