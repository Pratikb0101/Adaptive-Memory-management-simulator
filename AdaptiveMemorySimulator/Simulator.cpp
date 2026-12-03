// ============================================================
// Simulator.cpp
// Implementation of the interactive Adaptive Memory Management Simulator.
// Handles user input, menu loop, demonstration, and comparisons.
// ============================================================

#include "Simulator.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

// -------------------------------------------------------
// Constructor
// -------------------------------------------------------
Simulator::Simulator() : totalMemory(0), initialized(false) {}

// -------------------------------------------------------
// readInt: Safely reads an integer from stdin.
// Clears error state on invalid input and retries.
// -------------------------------------------------------
int Simulator::readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        // Invalid input — clear and retry
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  [!] Invalid input. Please enter an integer.\n";
    }
}

// -------------------------------------------------------
// printSeparator
// -------------------------------------------------------
void Simulator::printSeparator() const {
    cout << "------------------------------------------------------------\n";
}

// -------------------------------------------------------
// requireInit: Print error if memory hasn't been initialized.
// -------------------------------------------------------
bool Simulator::requireInit() {
    if (!initialized) {
        cout << "\n  [!] Memory not initialized. Please select option 0 "
                "or use Reset to initialize.\n";
        return false;
    }
    return true;
}

// ============================================================
//  MAIN MENU
// ============================================================

void Simulator::printMainMenu() const {
    cout << "\n============================================================\n";
    cout << "          ADAPTIVE MEMORY MANAGEMENT SIMULATOR\n";
    cout << "============================================================\n";
    cout << "  1.  Create Process\n";
    cout << "  2.  Allocate Memory (choose strategy)\n";
    cout << "  3.  Deallocate Process\n";
    cout << "  4.  Display Memory Map\n";
    cout << "  5.  First Fit Allocation\n";
    cout << "  6.  Best Fit Allocation\n";
    cout << "  7.  Worst Fit Allocation\n";
    cout << "  8.  Adaptive Allocation\n";
    cout << "  9.  Memory Statistics\n";
    cout << "  10. Process Information\n";
    cout << "  11. Allocation History\n";
    cout << "  12. Algorithm Comparison\n";
    cout << "  13. Run Built-in Demonstration\n";
    cout << "  14. Reset Memory\n";
    cout << "  0.  Exit\n";
    cout << "------------------------------------------------------------\n";
    cout << "  Enter your choice: ";
}

// -------------------------------------------------------
// run: Main application loop
// -------------------------------------------------------
void Simulator::run() {
    cout << "\n============================================================\n";
    cout << "          ADAPTIVE MEMORY MANAGEMENT SIMULATOR\n";
    cout << "      (Data Structures / OS Course Project — C++)\n";
    cout << "============================================================\n";

    // Ask for total memory on startup
    while (true) {
        totalMemory = readInt("  Enter total memory size (KB): ");
        if (totalMemory > 0) break;
        cout << "  [!] Memory size must be positive.\n";
    }

    memMgr.initializeMemory(totalMemory);
    initialized = true;
    cout << "  Memory initialized: " << totalMemory << " KB as one FREE block.\n";

    int choice;
    do {
        printMainMenu();
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case  1: menuCreateProcess();    break;
            case  2: menuAllocate();         break;
            case  3: menuDeallocate();       break;
            case  4: menuDisplayMap();       break;
            case  5: menuFirstFit();         break;
            case  6: menuBestFit();          break;
            case  7: menuWorstFit();         break;
            case  8: menuAdaptive();         break;
            case  9: menuStatistics();       break;
            case 10: menuProcessInfo();      break;
            case 11: menuHistory();          break;
            case 12: menuCompare();          break;
            case 13: menuDemonstration();    break;
            case 14: menuReset();            break;
            case  0: cout << "\n  Exiting simulator. Goodbye!\n\n"; break;
            default:
                cout << "\n  [!] Invalid choice. Please choose 0-14.\n";
        }
    } while (choice != 0);
}

// ============================================================
//  MENU HANDLERS
// ============================================================

// -------------------------------------------------------
// 1. Create Process (without allocating yet)
// -------------------------------------------------------
void Simulator::menuCreateProcess() {
    if (!requireInit()) return;

    int pid = readInt("  Enter Process ID (number): ");
    if (pid <= 0) {
        cout << "  [!] Process ID must be a positive integer.\n";
        return;
    }
    if (procMgr.pidExists(pid)) {
        cout << "  [!] Process P" << pid << " already exists.\n";
        return;
    }

    int mem = readInt("  Enter memory required (KB): ");
    if (mem <= 0) {
        cout << "  [!] Memory must be a positive value.\n";
        return;
    }
    if (mem > totalMemory) {
        cout << "  [!] Requested memory exceeds total memory ("
             << totalMemory << " KB).\n";
        return;
    }

    procMgr.addProcess(pid, mem);
    cout << "  Process P" << pid << " created ("
         << mem << " KB required). Status: WAITING.\n";
}

// -------------------------------------------------------
// Helper: perform allocation with a given strategy
// -------------------------------------------------------
void Simulator::performAllocation(int pid, int size, Strategy strat) {
    string usedStrategy;
    bool ok = memMgr.allocate(pid, size, strat, usedStrategy);

    if (ok) {
        procMgr.updateStatus(pid, ProcessStatus::ALLOCATED);
        procMgr.addHistory(pid, size, usedStrategy, true);

        cout << "\n  Memory allocated successfully.\n";
        cout << "  Process   : P" << pid << "\n";
        cout << "  Requested : " << size << " KB\n";
        cout << "  Allocated : " << size << " KB\n";
        cout << "  Strategy  : " << usedStrategy << "\n";
    } else {
        // Allocation failed — report why
        MemStats s = memMgr.getStats();
        procMgr.addHistory(pid, size, usedStrategy.empty() ? "N/A" : usedStrategy, false);

        cout << "\n  [!] Allocation Failed!\n";
        cout << "  Requested Memory   : " << size          << " KB\n";
        cout << "  Total Free Memory  : " << s.freeMemory  << " KB\n";
        cout << "  Largest Free Block : " << s.largestFreeBlock << " KB\n";
        if (s.freeMemory >= size && s.largestFreeBlock < size) {
            cout << "  Reason: External fragmentation — "
                    "sufficient total free memory but no contiguous block large enough.\n";
        } else {
            cout << "  Reason: Insufficient free memory.\n";
        }
    }
}

// -------------------------------------------------------
// 2. Allocate Memory (user chooses strategy)
// -------------------------------------------------------
void Simulator::menuAllocate() {
    if (!requireInit()) return;

    int pid = readInt("  Enter Process ID: ");
    if (pid <= 0) { cout << "  [!] Invalid PID.\n"; return; }

    // Check if PID exists; if not, create it on the fly
    if (!procMgr.pidExists(pid)) {
        int mem = readInt("  Process not found. Enter memory required (KB): ");
        if (mem <= 0) { cout << "  [!] Invalid memory value.\n"; return; }
        procMgr.addProcess(pid, mem);
    }

    Process* p = procMgr.findProcess(pid);
    if (p->status == ProcessStatus::ALLOCATED) {
        cout << "  [!] Process P" << pid << " is already allocated.\n";
        return;
    }
    if (p->status == ProcessStatus::TERMINATED) {
        cout << "  [!] Process P" << pid << " has been terminated.\n";
        return;
    }

    int size = p->memoryRequired;
    cout << "  Memory required: " << size << " KB\n";
    cout << "  Choose strategy:\n";
    cout << "    1. First Fit\n";
    cout << "    2. Best Fit\n";
    cout << "    3. Worst Fit\n";
    cout << "    4. Adaptive\n";
    int sc = readInt("  Enter choice: ");

    Strategy strat;
    switch (sc) {
        case 1: strat = Strategy::FIRST_FIT; break;
        case 2: strat = Strategy::BEST_FIT;  break;
        case 3: strat = Strategy::WORST_FIT; break;
        case 4: strat = Strategy::ADAPTIVE;  break;
        default:
            cout << "  [!] Invalid choice. Using First Fit.\n";
            strat = Strategy::FIRST_FIT;
    }

    performAllocation(pid, size, strat);
}

// -------------------------------------------------------
// 3. Deallocate Process
// -------------------------------------------------------
void Simulator::menuDeallocate() {
    if (!requireInit()) return;

    int pid = readInt("  Enter Process ID to deallocate: ");
    if (pid <= 0) { cout << "  [!] Invalid PID.\n"; return; }

    Process* p = procMgr.findProcess(pid);
    if (!p) {
        cout << "  [!] Process P" << pid << " does not exist.\n";
        return;
    }
    if (p->status == ProcessStatus::TERMINATED) {
        cout << "  [!] Process P" << pid << " is already terminated.\n";
        return;
    }
    if (p->status == ProcessStatus::WAITING) {
        cout << "  [!] Process P" << pid << " was never allocated — nothing to free.\n";
        procMgr.updateStatus(pid, ProcessStatus::TERMINATED);
        return;
    }

    bool ok = memMgr.deallocate(pid);
    if (ok) {
        procMgr.updateStatus(pid, ProcessStatus::TERMINATED);
        cout << "  Process P" << pid << " deallocated. "
                "Memory freed and adjacent free blocks merged.\n";
    } else {
        cout << "  [!] Could not find memory block for P" << pid << ".\n";
    }
}

// -------------------------------------------------------
// 4. Display Memory Map
// -------------------------------------------------------
void Simulator::menuDisplayMap() {
    if (!requireInit()) return;
    memMgr.displayMemoryMap();
    memMgr.displayVisualBar();
}

// -------------------------------------------------------
// 5-8. Strategy-specific quick allocation
// -------------------------------------------------------
void Simulator::menuFirstFit() {
    if (!requireInit()) return;
    int pid  = readInt("  Enter Process ID: ");
    int size = readInt("  Enter memory required (KB): ");
    if (pid <= 0 || size <= 0) { cout << "  [!] Invalid input.\n"; return; }
    if (!procMgr.pidExists(pid)) procMgr.addProcess(pid, size);
    performAllocation(pid, size, Strategy::FIRST_FIT);
}

void Simulator::menuBestFit() {
    if (!requireInit()) return;
    int pid  = readInt("  Enter Process ID: ");
    int size = readInt("  Enter memory required (KB): ");
    if (pid <= 0 || size <= 0) { cout << "  [!] Invalid input.\n"; return; }
    if (!procMgr.pidExists(pid)) procMgr.addProcess(pid, size);
    performAllocation(pid, size, Strategy::BEST_FIT);
}

void Simulator::menuWorstFit() {
    if (!requireInit()) return;
    int pid  = readInt("  Enter Process ID: ");
    int size = readInt("  Enter memory required (KB): ");
    if (pid <= 0 || size <= 0) { cout << "  [!] Invalid input.\n"; return; }
    if (!procMgr.pidExists(pid)) procMgr.addProcess(pid, size);
    performAllocation(pid, size, Strategy::WORST_FIT);
}

void Simulator::menuAdaptive() {
    if (!requireInit()) return;
    int pid  = readInt("  Enter Process ID: ");
    int size = readInt("  Enter memory required (KB): ");
    if (pid <= 0 || size <= 0) { cout << "  [!] Invalid input.\n"; return; }
    if (!procMgr.pidExists(pid)) procMgr.addProcess(pid, size);
    performAllocation(pid, size, Strategy::ADAPTIVE);
}

// -------------------------------------------------------
// 9. Memory Statistics
// -------------------------------------------------------
void Simulator::menuStatistics() {
    if (!requireInit()) return;
    memMgr.displayStatistics();
}

// -------------------------------------------------------
// 10. Process Information
// -------------------------------------------------------
void Simulator::menuProcessInfo() {
    procMgr.displayProcessTable();
}

// -------------------------------------------------------
// 11. Allocation History
// -------------------------------------------------------
void Simulator::menuHistory() {
    procMgr.displayHistory();
}

// ============================================================
//  ALGORITHM COMPARISON  (option 12)
// ============================================================

// -------------------------------------------------------
// simulateStrategy: Run a fresh simulation using only one
// strategy, returning how many allocations succeeded and
// the average fragmentation across all steps.
// -------------------------------------------------------
Simulator::CompareResult Simulator::simulateStrategy(
    Strategy strat, const int* pids, const int* sizes, int count) const
{
    // Use a temporary memory manager (same size, fresh state)
    MemoryManager tmp;
    tmp.initializeMemory(totalMemory);

    int    successes = 0;
    double totalFrag = 0.0;

    for (int i = 0; i < count; i++) {
        string used;
        bool ok = tmp.allocate(pids[i], sizes[i], strat, used);
        if (ok) successes++;
        totalFrag += tmp.getStats().fragmentation;
    }

    CompareResult r;
    r.successCount      = successes;
    r.avgFragmentation  = (count > 0) ? totalFrag / count : 0.0;
    return r;
}

void Simulator::menuCompare() {
    if (!requireInit()) return;

    cout << "\n  This comparison simulates the same 8-request workload\n"
            "  on a fresh " << totalMemory << " KB memory using each strategy.\n\n";

    // Define a representative workload
    const int N = 8;
    int pids[N]  = {1, 2, 3, 4, 5, 6, 7, 8};
    int sizes[N] = {
        totalMemory / 10,
        totalMemory / 5,
        totalMemory / 8,
        totalMemory / 6,
        totalMemory / 4,
        totalMemory / 12,
        totalMemory / 7,
        totalMemory / 9
    };
    // Ensure sizes are at least 1 KB
    for (int i = 0; i < N; i++) if (sizes[i] < 1) sizes[i] = 1;

    CompareResult ff = simulateStrategy(Strategy::FIRST_FIT, pids, sizes, N);
    CompareResult bf = simulateStrategy(Strategy::BEST_FIT,  pids, sizes, N);
    CompareResult wf = simulateStrategy(Strategy::WORST_FIT, pids, sizes, N);
    CompareResult ad = simulateStrategy(Strategy::ADAPTIVE,  pids, sizes, N);

    cout << "\n============================================================\n";
    cout << "              ALGORITHM COMPARISON\n";
    cout << "============================================================\n";
    cout << left << setw(16) << "Strategy"
         << setw(26) << "Successful Allocations"
         << "Avg Fragmentation\n";
    cout << "------------------------------------------------------------\n";
    cout << fixed << setprecision(2);
    cout << left << setw(16) << "First Fit"
         << setw(26) << (to_string(ff.successCount) + "/" + to_string(N))
         << ff.avgFragmentation << "%\n";
    cout << left << setw(16) << "Best Fit"
         << setw(26) << (to_string(bf.successCount) + "/" + to_string(N))
         << bf.avgFragmentation << "%\n";
    cout << left << setw(16) << "Worst Fit"
         << setw(26) << (to_string(wf.successCount) + "/" + to_string(N))
         << wf.avgFragmentation << "%\n";
    cout << left << setw(16) << "Adaptive"
         << setw(26) << (to_string(ad.successCount) + "/" + to_string(N))
         << ad.avgFragmentation << "%\n";
    cout << "============================================================\n";
    cout << "  Note: Fragmentation = 1 - (LargestFreeBlock / TotalFreeMemory)\n";
}

// ============================================================
//  BUILT-IN DEMONSTRATION  (option 13)
// ============================================================
void Simulator::menuDemonstration() {
    cout << "\n============================================================\n";
    cout << "           BUILT-IN DEMONSTRATION SCENARIO\n";
    cout << "============================================================\n";
    cout << "  This demo uses a fresh 1000 KB memory, independent of\n";
    cout << "  the current simulation state.\n\n";

    // Create a dedicated memory manager for the demo
    MemoryManager demo;
    demo.initializeMemory(1000);

    auto step = [](const string& msg) {
        cout << "\n>>> " << msg << "\n";
    };

    auto alloc = [&](int pid, int size, Strategy strat, const string& stratName) {
        string used;
        bool ok = demo.allocate(pid, size, strat, used);
        cout << "  Allocating P" << pid << " (" << size << " KB) using "
             << stratName << " ... "
             << (ok ? "SUCCESS" : "FAILED") << "\n";
    };

    auto dealloc = [&](int pid) {
        bool ok = demo.deallocate(pid);
        cout << "  Deallocating P" << pid << " ... "
             << (ok ? "freed + merged" : "FAILED") << "\n";
    };

    // ── Step 1: Initial state
    step("Initial Memory State (1000 KB, all FREE)");
    demo.displayMemoryMap();
    demo.displayVisualBar();

    // ── Step 2: Allocate three processes
    step("Allocating processes: P1=200 KB, P2=300 KB, P3=100 KB");
    alloc(1, 200, Strategy::FIRST_FIT, "First Fit");
    alloc(2, 300, Strategy::FIRST_FIT, "First Fit");
    alloc(3, 100, Strategy::FIRST_FIT, "First Fit");
    demo.displayMemoryMap();
    demo.displayVisualBar();

    // ── Step 3: Terminate P1 (creates a hole)
    step("P1 terminates — deallocation + merge");
    dealloc(1);
    demo.displayMemoryMap();
    demo.displayVisualBar();

    // ── Step 4: P4 requests 150 KB
    step("P4 requests 150 KB (Best Fit)");
    alloc(4, 150, Strategy::BEST_FIT, "Best Fit");
    demo.displayMemoryMap();
    demo.displayVisualBar();

    // ── Step 5: Terminate P2 (creates another hole)
    step("P2 terminates — deallocation + merge");
    dealloc(2);
    demo.displayMemoryMap();
    demo.displayVisualBar();

    // ── Step 6: P5 requests 250 KB
    step("P5 requests 250 KB (Worst Fit)");
    alloc(5, 250, Strategy::WORST_FIT, "Worst Fit");
    demo.displayMemoryMap();
    demo.displayVisualBar();

    // ── Step 7: Show fragmentation
    step("Fragmentation Analysis");
    demo.displayStatistics();

    // ── Step 8: Adaptive Allocation
    step("Adaptive Allocation — P6 requests 100 KB");
    string used;
    bool ok = demo.allocate(6, 100, Strategy::ADAPTIVE, used);
    cout << "  Adaptive selected: " << used << "\n";
    cout << "  Allocation " << (ok ? "SUCCESS" : "FAILED") << "\n";
    demo.displayMemoryMap();
    demo.displayVisualBar();

    cout << "\n============================================================\n";
    cout << "  Demonstration Complete.\n";
    cout << "  Concepts Shown:\n";
    cout << "    [+] Allocation -> Splitting\n";
    cout << "    [+] Deallocation -> Free blocks\n";
    cout << "    [+] Merging of adjacent free blocks\n";
    cout << "    [+] Fragmentation growth\n";
    cout << "    [+] Adaptive strategy selection\n";
    cout << "============================================================\n";
}

// -------------------------------------------------------
// 14. Reset Memory
// -------------------------------------------------------
void Simulator::menuReset() {
    while (true) {
        totalMemory = readInt("  Enter new total memory size (KB): ");
        if (totalMemory > 0) break;
        cout << "  [!] Memory size must be positive.\n";
    }
    memMgr.reset(totalMemory);
    procMgr.reset();
    initialized = true;
    cout << "  Memory reset to " << totalMemory << " KB. All processes and history cleared.\n";
}
