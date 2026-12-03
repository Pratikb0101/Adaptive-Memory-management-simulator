// ============================================================
// MemoryManager.cpp
// Core linked-list memory management implementation.
//
// Linked list operations demonstrated:
//   - Node creation (splitBlock)
//   - Node deletion/merge (mergeAdjacentFree)
//   - Linear search (firstFit, bestFit, worstFit)
//   - Pointer updates (next pointers maintained throughout)
// ============================================================

#include "MemoryManager.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <climits>
#include <cmath>

using namespace std;

// -------------------------------------------------------
// Constructor / Destructor
// -------------------------------------------------------
MemoryManager::MemoryManager() : head(nullptr), totalMemory(0) {}

MemoryManager::~MemoryManager() {
    freeList();
}

// -------------------------------------------------------
// freeList: walks the linked list and deletes every node.
// Essential for avoiding memory leaks.
// Time: O(n)
// -------------------------------------------------------
void MemoryManager::freeList() {
    MemoryBlock* cur = head;
    while (cur) {
        MemoryBlock* tmp = cur;
        cur = cur->next;   // advance before deleting
        delete tmp;
    }
    head = nullptr;
}

// -------------------------------------------------------
// initializeMemory: Create the initial single FREE block
// that spans the entire memory space.
//
// Before: (empty)
// After:  HEAD -> [Start=0 | Size=total | FREE] -> nullptr
// -------------------------------------------------------
void MemoryManager::initializeMemory(int totalSize) {
    freeList();
    totalMemory = totalSize;
    head = new MemoryBlock(0, totalSize);   // one big free block
}

// -------------------------------------------------------
// reset: deallocate list and reinitialize
// -------------------------------------------------------
void MemoryManager::reset(int totalSize) {
    initializeMemory(totalSize);
}

// ============================================================
//  PRIVATE LINKED-LIST HELPERS
// ============================================================

// -------------------------------------------------------
// splitBlock: Carve a portion from a free block for a process.
//
// BEFORE:
//   ... -> [FREE  size=S] -> next_block
//
// AFTER (size requested = R, R < S):
//   ... -> [USED pid size=R] -> [FREE size=S-R] -> next_block
//
// AFTER (size requested = R, R == S):
//   ... -> [USED pid size=S] -> next_block   (no new node needed)
//
// Pointer update:
//   newNode->next = block->next
//   block->next   = newNode
// -------------------------------------------------------
void MemoryManager::splitBlock(MemoryBlock* block, int pid, int size) {
    int remaining = block->size - size;

    if (remaining > 0) {
        // Create a new FREE node for the leftover memory
        MemoryBlock* newNode = new MemoryBlock(
            block->startAddress + size,   // start address of remainder
            remaining                     // size of remainder
        );
        // Link: newNode takes block's old next
        newNode->next = block->next;
        // block's next now points to newNode
        block->next   = newNode;
    }

    // Mark the current block as USED
    block->isFree    = false;
    block->processId = pid;
    block->size      = size;
}

// -------------------------------------------------------
// mergeAdjacentFree: Scan the entire linked list and merge
// any two consecutive FREE blocks into one.
//
// BEFORE:
//   [USED] -> [FREE 100] -> [FREE 200] -> [USED]
//
// AFTER:
//   [USED] -> [FREE 300] -> [USED]
//
// This is done by:
//   1. Keeping a pointer `cur` to the first free block
//   2. Checking if cur->next is also free
//   3. Merging: cur->size += cur->next->size
//              tmp = cur->next
//              cur->next = cur->next->next
//              delete tmp
//
// Time: O(n)
// -------------------------------------------------------
void MemoryManager::mergeAdjacentFree() {
    MemoryBlock* cur = head;
    while (cur && cur->next) {
        if (cur->isFree && cur->next->isFree) {
            // Merge cur and cur->next into cur
            MemoryBlock* toDelete = cur->next;
            cur->size += toDelete->size;   // expand current block
            cur->next  = toDelete->next;   // bypass the merged node
            delete toDelete;               // free the old node
            // Do NOT advance cur — check again in case next is also free
        } else {
            cur = cur->next;
        }
    }
}

// ============================================================
//  ALLOCATION STRATEGY FINDERS
// ============================================================

// -------------------------------------------------------
// firstFitFind: Return the FIRST free block >= size.
// Traversal: left to right, stop at first match.
// Time: O(n) worst case
// -------------------------------------------------------
MemoryBlock* MemoryManager::firstFitFind(int size) const {
    MemoryBlock* cur = head;
    while (cur) {
        if (cur->isFree && cur->size >= size)
            return cur;
        cur = cur->next;
    }
    return nullptr;
}

// -------------------------------------------------------
// bestFitFind: Return the SMALLEST free block >= size.
// Traversal: full scan, track minimum slack.
// Time: O(n)
// -------------------------------------------------------
MemoryBlock* MemoryManager::bestFitFind(int size) const {
    MemoryBlock* best = nullptr;
    MemoryBlock* cur  = head;
    while (cur) {
        if (cur->isFree && cur->size >= size) {
            if (!best || cur->size < best->size)
                best = cur;
        }
        cur = cur->next;
    }
    return best;
}

// -------------------------------------------------------
// worstFitFind: Return the LARGEST free block >= size.
// Traversal: full scan, track maximum size.
// Time: O(n)
// -------------------------------------------------------
MemoryBlock* MemoryManager::worstFitFind(int size) const {
    MemoryBlock* worst = nullptr;
    MemoryBlock* cur   = head;
    while (cur) {
        if (cur->isFree && cur->size >= size) {
            if (!worst || cur->size > worst->size)
                worst = cur;
        }
        cur = cur->next;
    }
    return worst;
}

// ============================================================
//  PUBLIC ALLOCATION / DEALLOCATION
// ============================================================

// -------------------------------------------------------
// allocate: Choose strategy, find block, split, record.
// Returns true on success; usedStrategy is set to the name
// of the strategy that was actually applied.
// -------------------------------------------------------
bool MemoryManager::allocate(int pid, int size, Strategy strat,
                              string& usedStrategy) {
    if (!head) return false;

    // For ADAPTIVE, decide the strategy now
    if (strat == Strategy::ADAPTIVE) {
        strat = decideAdaptiveStrategy();
        displayAdaptiveDecision();
    }

    MemoryBlock* chosen = nullptr;
    usedStrategy = strategyName(strat);

    switch (strat) {
        case Strategy::FIRST_FIT:
            chosen = firstFitFind(size);
            break;
        case Strategy::BEST_FIT:
            chosen = bestFitFind(size);
            break;
        case Strategy::WORST_FIT:
            chosen = worstFitFind(size);
            break;
        default:
            chosen = firstFitFind(size);
            break;
    }

    if (!chosen) return false;

    // Split the chosen block and assign to process
    splitBlock(chosen, pid, size);
    return true;
}

// -------------------------------------------------------
// deallocate: Find the block owned by pid, mark it FREE,
// then merge adjacent free blocks.
// Time: O(n)
// -------------------------------------------------------
bool MemoryManager::deallocate(int pid) {
    MemoryBlock* cur = head;
    bool found = false;

    while (cur) {
        if (!cur->isFree && cur->processId == pid) {
            cur->isFree    = true;
            cur->processId = -1;
            found = true;
            break;
        }
        cur = cur->next;
    }

    if (found) {
        // After freeing, check neighbors and merge if possible
        mergeAdjacentFree();
    }
    return found;
}

// ============================================================
//  STATISTICS
// ============================================================

// -------------------------------------------------------
// getStats: Walk the list once and collect all metrics.
// Time: O(n)
// -------------------------------------------------------
MemStats MemoryManager::getStats() const {
    MemStats s{};
    s.totalMemory      = totalMemory;
    s.smallestFreeBlock = -1;

    MemoryBlock* cur = head;
    while (cur) {
        if (cur->isFree) {
            s.freeMemory  += cur->size;
            s.freeBlocks  += 1;
            if (cur->size > s.largestFreeBlock)
                s.largestFreeBlock = cur->size;
            if (s.smallestFreeBlock == -1 || cur->size < s.smallestFreeBlock)
                s.smallestFreeBlock = cur->size;
        } else {
            s.usedMemory += cur->size;
            s.usedBlocks += 1;
        }
        cur = cur->next;
    }

    s.utilization = (totalMemory > 0)
        ? (static_cast<double>(s.usedMemory) / totalMemory) * 100.0
        : 0.0;

    // Fragmentation = 1 - (LargestFreeBlock / TotalFreeMemory)
    // Represents how scattered the free memory is.
    if (s.freeMemory > 0) {
        s.fragmentation =
            (1.0 - static_cast<double>(s.largestFreeBlock) / s.freeMemory) * 100.0;
    } else {
        s.fragmentation = 0.0;
    }

    return s;
}

// ============================================================
//  ADAPTIVE STRATEGY SELECTION
// ============================================================

// -------------------------------------------------------
// decideAdaptiveStrategy:
//
//  Fragmentation < 20%  -> FIRST FIT
//  (fast, low overhead when memory is relatively contiguous)
//
//  Fragmentation 20-40% -> BEST FIT
//  (minimize wasted space inside each allocation)
//
//  Fragmentation > 40%  -> BEST FIT
//  (squeeze into best slot to avoid worsening fragmentation;
//   worst fit would only scatter memory further)
//
//  Additionally, if memory utilization > 90%:
//    force BEST FIT regardless of fragmentation.
// -------------------------------------------------------
Strategy MemoryManager::decideAdaptiveStrategy() const {
    MemStats s = getStats();

    if (s.utilization > 90.0)
        return Strategy::BEST_FIT;

    if (s.fragmentation < 20.0)
        return Strategy::FIRST_FIT;
    else if (s.fragmentation <= 40.0)
        return Strategy::BEST_FIT;
    else
        return Strategy::BEST_FIT;
}

// -------------------------------------------------------
// displayAdaptiveDecision: Print full analysis before
// performing an adaptive allocation.
// -------------------------------------------------------
void MemoryManager::displayAdaptiveDecision() const {
    MemStats s = getStats();
    decideAdaptiveStrategy(); // result used only in the if-chain below

    cout << "\n------------------------------------------------------------\n";
    cout << "              Current Memory Statistics\n";
    cout << "------------------------------------------------------------\n";
    cout << left << setw(22) << "Total Memory"
         << ": " << s.totalMemory << " KB\n";
    cout << left << setw(22) << "Used Memory"
         << ": " << s.usedMemory  << " KB\n";
    cout << left << setw(22) << "Free Memory"
         << ": " << s.freeMemory  << " KB\n";
    cout << left << setw(22) << "Largest Free Block"
         << ": " << s.largestFreeBlock << " KB\n";
    cout << left << setw(22) << "Free Blocks"
         << ": " << s.freeBlocks << "\n";
    cout << fixed << setprecision(2);
    cout << left << setw(22) << "Fragmentation"
         << ": " << s.fragmentation << "%\n";
    cout << left << setw(22) << "Memory Utilization"
         << ": " << s.utilization << "%\n";
    cout << "\n  Adaptive Decision:\n";

    if (s.utilization > 90.0) {
        cout << "  Memory utilization is critically high (>"
             << fixed << setprecision(1) << s.utilization << "%).\n";
        cout << "  Selected Strategy: BEST FIT\n";
    } else if (s.fragmentation < 20.0) {
        cout << "  Low fragmentation (" << fixed << setprecision(2)
             << s.fragmentation << "% < 20%).\n";
        cout << "  Memory is relatively contiguous.\n";
        cout << "  Selected Strategy: FIRST FIT\n";
    } else if (s.fragmentation <= 40.0) {
        cout << "  Moderate fragmentation ("
             << fixed << setprecision(2) << s.fragmentation
             << "% in 20-40% range).\n";
        cout << "  Minimising wasted space is important.\n";
        cout << "  Selected Strategy: BEST FIT\n";
    } else {
        cout << "  High fragmentation detected ("
             << fixed << setprecision(2) << s.fragmentation << "% > 40%).\n";
        cout << "  Careful fitting required to avoid worsening fragmentation.\n";
        cout << "  Selected Strategy: BEST FIT\n";
    }
    cout << "------------------------------------------------------------\n";
}

// ============================================================
//  DISPLAY
// ============================================================

// -------------------------------------------------------
// displayMemoryMap: Tabular view of the linked list.
// Time: O(n)
// -------------------------------------------------------
void MemoryManager::displayMemoryMap() const {
    cout << "\n============================================================\n";
    cout << "                    MEMORY MAP\n";
    cout << "============================================================\n";
    cout << left
         << setw(14) << "Address"
         << setw(14) << "Size (KB)"
         << setw(12) << "Status"
         << setw(10) << "Process" << "\n";
    cout << "------------------------------------------------------------\n";

    MemoryBlock* cur = head;
    if (!cur) {
        cout << "  (memory not initialized)\n";
    }
    while (cur) {
        string proc = cur->isFree ? "-" : ("P" + to_string(cur->processId));
        string stat = cur->isFree ? "FREE" : "USED";
        cout << left
             << setw(14) << cur->startAddress
             << setw(14) << cur->size
             << setw(12) << stat
             << setw(10) << proc << "\n";
        cur = cur->next;
    }

    MemStats s = getStats();
    cout << "------------------------------------------------------------\n";
    cout << "Total Memory : " << s.totalMemory << " KB\n";
    cout << "Used Memory  : " << s.usedMemory  << " KB\n";
    cout << "Free Memory  : " << s.freeMemory  << " KB\n";
    cout << "============================================================\n";
}

// -------------------------------------------------------
// displayVisualBar: ASCII block-level memory bar.
// Each block gets a proportional number of cells.
// -------------------------------------------------------
void MemoryManager::displayVisualBar() const {
    if (!head || totalMemory == 0) return;

    const int BAR_WIDTH = 60;   // total number of characters in the bar

    cout << "\n  Visual Memory Bar:\n  |";

    MemoryBlock* cur = head;
    while (cur) {
        // Calculate how many bar cells this block occupies
        int cells = static_cast<int>(
            round(static_cast<double>(cur->size) / totalMemory * BAR_WIDTH));
        if (cells < 1) cells = 1;

        string label;
        if (cur->isFree) {
            label = "FREE";
        } else {
            label = "P" + to_string(cur->processId);
        }

        // Center the label inside `cells` characters
        int padding  = cells - static_cast<int>(label.size());
        int leftPad  = padding / 2;
        int rightPad = padding - leftPad;

        if (padding < 0) {
            // label is wider than the cell — truncate
            label = label.substr(0, cells);
            leftPad = rightPad = 0;
        }

        cout << string(leftPad, ' ') << label << string(rightPad, ' ') << "|";
        cur = cur->next;
    }
    cout << "\n";
}

// -------------------------------------------------------
// displayStatistics: Full stats panel.
// -------------------------------------------------------
void MemoryManager::displayStatistics() const {
    MemStats s = getStats();

    cout << "\n============================================================\n";
    cout << "                  MEMORY STATISTICS\n";
    cout << "============================================================\n";
    cout << left << setw(24) << "Total Memory"
         << ": " << s.totalMemory << " KB\n";
    cout << left << setw(24) << "Used Memory"
         << ": " << s.usedMemory  << " KB\n";
    cout << left << setw(24) << "Free Memory"
         << ": " << s.freeMemory  << " KB\n\n";

    cout << left << setw(24) << "Used Blocks"
         << ": " << s.usedBlocks  << "\n";
    cout << left << setw(24) << "Free Blocks"
         << ": " << s.freeBlocks  << "\n\n";

    cout << left << setw(24) << "Largest Free Block"
         << ": " << s.largestFreeBlock  << " KB\n";
    cout << left << setw(24) << "Smallest Free Block"
         << ": " << (s.smallestFreeBlock == -1 ? 0 : s.smallestFreeBlock) << " KB\n\n";

    cout << fixed << setprecision(2);
    cout << left << setw(24) << "Memory Utilization"
         << ": " << s.utilization   << "%\n";
    cout << left << setw(24) << "Fragmentation"
         << ": " << s.fragmentation << "%\n";
    cout << "============================================================\n";
}

// -------------------------------------------------------
// strategyName: Convert enum to display string.
// -------------------------------------------------------
string MemoryManager::strategyName(Strategy s) {
    switch (s) {
        case Strategy::FIRST_FIT: return "FIRST FIT";
        case Strategy::BEST_FIT:  return "BEST FIT";
        case Strategy::WORST_FIT: return "WORST FIT";
        case Strategy::ADAPTIVE:  return "ADAPTIVE";
    }
    return "UNKNOWN";
}
