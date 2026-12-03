// ============================================================
// Simulator.h
// Main interactive simulator controller.
// ============================================================

#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "MemoryManager.h"
#include "ProcessManager.h"
#include <string>

class Simulator {
public:
    Simulator();
    ~Simulator() = default;

    // Entry point — runs the main menu loop
    void run();

private:
    MemoryManager  memMgr;
    ProcessManager procMgr;
    int            totalMemory;
    bool           initialized;

    // Menu actions
    void menuCreateProcess();
    void menuAllocate();
    void menuDeallocate();
    void menuDisplayMap();
    void menuFirstFit();
    void menuBestFit();
    void menuWorstFit();
    void menuAdaptive();
    void menuStatistics();
    void menuProcessInfo();
    void menuReset();
    void menuHistory();
    void menuCompare();
    void menuDemonstration();

    // Helper: perform an allocation with a given strategy
    void performAllocation(int pid, int size, Strategy strat);

    // Input helpers
    int  readInt(const std::string& prompt);
    bool requireInit();              // prints error if not initialized

    // Display
    void printMainMenu() const;
    void printSeparator() const;

    // Comparison simulation
    struct CompareResult {
        int    successCount;
        double avgFragmentation;
    };
    CompareResult simulateStrategy(Strategy strat,
                                   const int* pids,
                                   const int* sizes,
                                   int count) const;
};

#endif // SIMULATOR_H
