// ============================================================
// Process.h
// Represents a process that requests memory from the system.
// ============================================================

#ifndef PROCESS_H
#define PROCESS_H

#include <string>

// Possible lifecycle states of a process
enum class ProcessStatus {
    WAITING,
    ALLOCATED,
    TERMINATED
};

// -------------------------------------------------------
// Process: holds metadata about a user-created process.
// -------------------------------------------------------
class Process {
public:
    int           pid;            // Unique process identifier
    int           memoryRequired; // KB of memory requested
    ProcessStatus status;         // Current status

    Process(int id, int memReq)
        : pid(id), memoryRequired(memReq), status(ProcessStatus::WAITING) {}

    // Returns a human-readable status string
    std::string statusString() const {
        switch (status) {
            case ProcessStatus::WAITING:    return "WAITING";
            case ProcessStatus::ALLOCATED:  return "ALLOCATED";
            case ProcessStatus::TERMINATED: return "TERMINATED";
        }
        return "UNKNOWN";
    }
};

#endif // PROCESS_H
