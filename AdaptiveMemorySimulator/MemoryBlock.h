// ============================================================
// MemoryBlock.h
// Represents a single node in the memory linked list.
// Each MemoryBlock corresponds to a contiguous region of memory.
// ============================================================

#ifndef MEMORY_BLOCK_H
#define MEMORY_BLOCK_H

#include <string>

// -------------------------------------------------------
// MemoryBlock: A node in the singly linked list that
// represents the memory layout.
//
// Linked List Structure:
//
//  HEAD -> [Block0] -> [Block1] -> [Block2] -> nullptr
//
// Each block covers addresses [startAddress, startAddress+size).
// -------------------------------------------------------
class MemoryBlock {
public:
    int  startAddress;   // Starting byte address of this block
    int  size;           // Size of this block in KB
    bool isFree;         // true = FREE, false = USED by a process
    int  processId;      // PID that owns this block (-1 if free)
    MemoryBlock* next;   // Pointer to next block in the linked list

    // Constructor for a free block
    MemoryBlock(int start, int sz)
        : startAddress(start), size(sz),
          isFree(true), processId(-1), next(nullptr) {}

    // Constructor for an allocated block
    MemoryBlock(int start, int sz, int pid)
        : startAddress(start), size(sz),
          isFree(false), processId(pid), next(nullptr) {}
};

#endif // MEMORY_BLOCK_H
