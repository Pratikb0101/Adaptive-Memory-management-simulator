// ============================================================
// MemoryManager.h
// Core class that manages the singly linked list of MemoryBlocks.
//
// Linked list layout:
//   head -> [Block] -> [Block] -> [Block] -> nullptr
//
// Every contiguous region of memory is exactly one node.
// Allocation = find a suitable free node, split it.
// Deallocation = mark node free, merge neighbors.
// ============================================================

#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#include "MemoryBlock.h"
#include <string>

// Allocation strategy identifiers
enum class Strategy {
    FIRST_FIT,
    BEST_FIT,
    WORST_FIT,
    ADAPTIVE
};

// Snapshot of memory statistics
struct MemStats {
    int   totalMemory;
    int   usedMemory;
    int   freeMemory;
    int   usedBlocks;
    int   freeBlocks;
    int   largestFreeBlock;
    int   smallestFreeBlock;   // -1 if no free blocks
    double utilization;         // percentage
    double fragmentation;       // percentage (0..100)
};

// -------------------------------------------------------
// MemoryManager: owns and manages the MemoryBlock linked list.
// -------------------------------------------------------
class MemoryManager {
public:
    MemoryManager();
    ~MemoryManager();   // Frees all linked-list nodes

    // Initialize / Reset
    void initializeMemory(int totalSize);
    void reset(int totalSize);

    // Allocation (return true on success)
    bool allocate(int pid, int size, Strategy strat, std::string& usedStrategy);

    // Deallocation (return true on success)
    bool deallocate(int pid);

    // Query helpers
    MemStats getStats() const;
    bool     isInitialized() const { return head != nullptr; }
    int      getTotalMemory() const { return totalMemory; }

    // Display
    void displayMemoryMap()  const;
    void displayStatistics() const;
    void displayVisualBar()  const;

    // Adaptive: compute fragmentation and decide strategy
    Strategy decideAdaptiveStrategy() const;
    void     displayAdaptiveDecision() const;

private:
    MemoryBlock* head;        // Head of the memory linked list
    int          totalMemory; // Total memory size in KB

    // Core linked-list operations
    //
    // splitBlock: Given a free block, carve out `size` KB for `pid`.
    //   Creates a new node for the remainder and updates next pointers.
    //   Time: O(1)
    void splitBlock(MemoryBlock* block, int pid, int size);

    // mergeAdjacentFree: Walk the list and merge consecutive free blocks.
    //   Time: O(n)
    void mergeAdjacentFree();

    // Allocation strategies (each returns the chosen block or nullptr)
    MemoryBlock* firstFitFind (int size) const; // O(n)
    MemoryBlock* bestFitFind  (int size) const; // O(n)
    MemoryBlock* worstFitFind (int size) const; // O(n)

    // Clean up all linked-list nodes
    void freeList();

    // Strategy name helper
    static std::string strategyName(Strategy s);
};

#endif // MEMORY_MANAGER_H
