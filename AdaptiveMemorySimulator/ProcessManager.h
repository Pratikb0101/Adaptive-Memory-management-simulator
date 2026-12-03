// ============================================================
// ProcessManager.h
// Manages all Process objects and the allocation history log.
// ============================================================

#ifndef PROCESS_MANAGER_H
#define PROCESS_MANAGER_H

#include "Process.h"
#include <string>

// -------------------------------------------------------
// AllocationRecord: one entry in the allocation history log.
// We keep history in a simple singly linked list as well.
// -------------------------------------------------------
struct AllocationRecord {
    int         pid;
    int         requestedSize;
    std::string strategy;
    bool        success;
    AllocationRecord* next;

    AllocationRecord(int p, int sz, const std::string& strat, bool ok)
        : pid(p), requestedSize(sz), strategy(strat), success(ok), next(nullptr) {}
};

// -------------------------------------------------------
// ProcessNode: node for the process linked list
// -------------------------------------------------------
struct ProcessNode {
    Process      proc;
    ProcessNode* next;

    explicit ProcessNode(const Process& p) : proc(p), next(nullptr) {}
};

// -------------------------------------------------------
// ProcessManager: manages processes and allocation history.
// -------------------------------------------------------
class ProcessManager {
public:
    ProcessManager();
    ~ProcessManager();

    // Process operations
    bool    addProcess(int pid, int memReq);   // Returns false if PID already exists
    Process* findProcess(int pid);              // nullptr if not found
    bool    updateStatus(int pid, ProcessStatus s);
    bool    pidExists(int pid) const;
    void    displayProcessTable() const;
    void    reset();

    // History operations
    void    addHistory(int pid, int size, const std::string& strategy, bool success);
    void    displayHistory() const;

private:
    ProcessNode*      head;        // Head of process linked list
    AllocationRecord* histHead;    // Head of history linked list

    void clearProcesses();
    void clearHistory();
};

#endif // PROCESS_MANAGER_H
