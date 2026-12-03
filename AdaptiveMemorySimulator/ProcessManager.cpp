// ============================================================
// ProcessManager.cpp
// Implementation of process list and allocation history.
// ============================================================

#include "ProcessManager.h"
#include <iostream>
#include <iomanip>

using namespace std;

// -------------------------------------------------------
// Constructor / Destructor
// -------------------------------------------------------
ProcessManager::ProcessManager() : head(nullptr), histHead(nullptr) {}

ProcessManager::~ProcessManager() {
    clearProcesses();
    clearHistory();
}

// -------------------------------------------------------
// Delete all process nodes (prevents memory leaks)
// -------------------------------------------------------
void ProcessManager::clearProcesses() {
    ProcessNode* cur = head;
    while (cur) {
        ProcessNode* tmp = cur;
        cur = cur->next;
        delete tmp;
    }
    head = nullptr;
}

// -------------------------------------------------------
// Delete all history nodes (prevents memory leaks)
// -------------------------------------------------------
void ProcessManager::clearHistory() {
    AllocationRecord* cur = histHead;
    while (cur) {
        AllocationRecord* tmp = cur;
        cur = cur->next;
        delete tmp;
    }
    histHead = nullptr;
}

// -------------------------------------------------------
// addProcess: Adds a new process at the tail of the list.
// Returns false if a process with the same PID already exists.
// -------------------------------------------------------
bool ProcessManager::addProcess(int pid, int memReq) {
    if (pidExists(pid)) return false;

    ProcessNode* node = new ProcessNode(Process(pid, memReq));

    // Append to end of list
    if (!head) {
        head = node;
    } else {
        ProcessNode* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }
    return true;
}

// -------------------------------------------------------
// findProcess: Linear search O(n)
// -------------------------------------------------------
Process* ProcessManager::findProcess(int pid) {
    ProcessNode* cur = head;
    while (cur) {
        if (cur->proc.pid == pid) return &cur->proc;
        cur = cur->next;
    }
    return nullptr;
}

// -------------------------------------------------------
// pidExists: check if PID is already in the list
// -------------------------------------------------------
bool ProcessManager::pidExists(int pid) const {
    ProcessNode* cur = head;
    while (cur) {
        if (cur->proc.pid == pid) return true;
        cur = cur->next;
    }
    return false;
}

// -------------------------------------------------------
// updateStatus: change a process's lifecycle status
// -------------------------------------------------------
bool ProcessManager::updateStatus(int pid, ProcessStatus s) {
    Process* p = findProcess(pid);
    if (!p) return false;
    p->status = s;
    return true;
}

// -------------------------------------------------------
// displayProcessTable: formatted table of all processes
// -------------------------------------------------------
void ProcessManager::displayProcessTable() const {
    cout << "\n============================================================\n";
    cout << "                    PROCESS TABLE\n";
    cout << "============================================================\n";
    cout << left << setw(10) << "PID"
         << setw(14) << "Memory (KB)"
         << setw(12) << "Status" << "\n";
    cout << "------------------------------------------------------------\n";

    ProcessNode* cur = head;
    if (!cur) {
        cout << "  (no processes)\n";
    }
    while (cur) {
        cout << left
             << setw(10) << ("P" + to_string(cur->proc.pid))
             << setw(14) << cur->proc.memoryRequired
             << setw(12) << cur->proc.statusString() << "\n";
        cur = cur->next;
    }
    cout << "============================================================\n";
}

// -------------------------------------------------------
// addHistory: appends a record to the history linked list
// -------------------------------------------------------
void ProcessManager::addHistory(int pid, int size,
                                 const string& strategy, bool success) {
    AllocationRecord* rec = new AllocationRecord(pid, size, strategy, success);
    if (!histHead) {
        histHead = rec;
    } else {
        AllocationRecord* cur = histHead;
        while (cur->next) cur = cur->next;
        cur->next = rec;
    }
}

// -------------------------------------------------------
// displayHistory: formatted allocation history table
// -------------------------------------------------------
void ProcessManager::displayHistory() const {
    cout << "\n============================================================\n";
    cout << "                  ALLOCATION HISTORY\n";
    cout << "============================================================\n";
    cout << left << setw(8)  << "PID"
         << setw(14) << "Request(KB)"
         << setw(16) << "Strategy"
         << setw(10) << "Result" << "\n";
    cout << "------------------------------------------------------------\n";

    AllocationRecord* cur = histHead;
    if (!cur) {
        cout << "  (no history)\n";
    }
    while (cur) {
        cout << left
             << setw(8)  << ("P" + to_string(cur->pid))
             << setw(14) << cur->requestedSize
             << setw(16) << cur->strategy
             << setw(10) << (cur->success ? "SUCCESS" : "FAILED") << "\n";
        cur = cur->next;
    }
    cout << "============================================================\n";
}

// -------------------------------------------------------
// reset: clear all processes and history
// -------------------------------------------------------
void ProcessManager::reset() {
    clearProcesses();
    clearHistory();
}
