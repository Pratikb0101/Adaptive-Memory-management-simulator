# Adaptive Memory Management Simulator Using Linked List

> **Data Structures / Operating Systems Course Project — C++**

---

## Objective

This project simulates how an operating system manages physical memory at the block level. It demonstrates **dynamic memory allocation, deallocation, splitting, merging, fragmentation calculation, and adaptive strategy selection** — all driven by a custom **singly linked list** of `MemoryBlock` nodes.

No STL containers (vector, map, list, etc.) replace the core memory representation; every concept is implemented by direct pointer manipulation.

---

## Concepts Demonstrated

| Concept | Where |
|---|---|
| Singly Linked List | `MemoryBlock* next` chain in `MemoryManager` |
| Dynamic Memory Allocation | `new` / `delete` on each `MemoryBlock` node |
| Block Splitting | `splitBlock()` — inserts a new FREE node into the list |
| Block Merging | `mergeAdjacentFree()` — removes & merges consecutive FREE nodes |
| First Fit | `firstFitFind()` — stops at the first suitable block |
| Best Fit | `bestFitFind()` — scans all, picks smallest fitting block |
| Worst Fit | `worstFitFind()` — scans all, picks largest fitting block |
| Adaptive Allocation | `decideAdaptiveStrategy()` — selects algorithm based on live stats |
| External Fragmentation | Fragmentation metric = `1 − (Largest Free / Total Free)` |
| Memory Utilization | `(Used / Total) × 100` |
| OOP Design | Classes: `MemoryBlock`, `Process`, `ProcessManager`, `MemoryManager`, `Simulator` |

---

## How the Linked List Works

```
 HEAD
  │
  ▼
┌────────────────────────┐   next    ┌────────────────────────┐   next
│ start: 0               │ ─────────►│ start: 200             │ ─────────► nullptr
│ size : 200 KB          │           │ size : 300 KB          │
│ FREE/USED: USED (P1)   │           │ FREE/USED: FREE        │
└────────────────────────┘           └────────────────────────┘
```

- **Allocation (split):** Find a suitable FREE node. If it is larger than needed, create a new FREE node for the remainder and link it in.

```
Before:  [FREE 500] → next
After:   [USED P1 200] → [FREE 300] → next
```

- **Deallocation (mark + merge):** Mark the node FREE. Then walk the list and merge consecutive FREE nodes.

```
Before:  [USED P1] → [FREE 100] → [FREE 300] → [USED P2]
After:   [USED P1] → [FREE 400]               → [USED P2]
```

---

## Algorithms

### First Fit — O(n)
Traverse from `head`; return the **first** free block ≥ requested size.  
**Advantage:** Fast. **Disadvantage:** Can leave many small holes near the start.

### Best Fit — O(n)
Full scan; return the **smallest** free block ≥ requested size.  
**Advantage:** Minimises internal slack. **Disadvantage:** Produces tiny leftover fragments.

### Worst Fit — O(n)
Full scan; return the **largest** free block ≥ requested size.  
**Advantage:** Leaves larger usable remainders. **Disadvantage:** Fragments large blocks quickly.

### Adaptive Strategy

The simulator computes live memory statistics and automatically selects the best algorithm:

| Condition | Strategy Selected | Rationale |
|---|---|---|
| Utilisation > 90% | **Best Fit** | Memory is critically full; every byte counts |
| Fragmentation < 20% | **First Fit** | Memory is largely contiguous; speed wins |
| Fragmentation 20–40% | **Best Fit** | Moderate scatter; tightest fit reduces waste |
| Fragmentation > 40% | **Best Fit** | High scatter; avoid enlarging holes further |

**Fragmentation formula:**
```
Fragmentation = 1 − (Largest Free Block / Total Free Memory)   ×100%
```

---

## File Structure

```
AdaptiveMemorySimulator/
├── main.cpp            ← Entry point
├── MemoryBlock.h       ← Linked-list node definition
├── Process.h           ← Process class + status enum
├── ProcessManager.h/.cpp ← Process list + allocation history (also a linked list)
├── MemoryManager.h/.cpp  ← Core memory linked-list logic
├── Simulator.h/.cpp    ← Interactive menu controller
└── README.md           ← This file
```

---

## How to Compile

### Linux / macOS
```bash
g++ -std=c++17 *.cpp -o memory_simulator
./memory_simulator
```

### Windows (MinGW / MSYS2)
```bash
g++ -std=c++17 *.cpp -o memory_simulator.exe
memory_simulator.exe
```

### Windows (PowerShell, explicit files)
```powershell
g++ -std=c++17 main.cpp MemoryManager.cpp ProcessManager.cpp Simulator.cpp -o memory_simulator.exe
.\memory_simulator.exe
```

---

## Sample Interaction

```
============================================================
          ADAPTIVE MEMORY MANAGEMENT SIMULATOR
============================================================
  Enter total memory size (KB): 1000
  Memory initialized: 1000 KB as one FREE block.

  Enter your choice: 5
  Enter Process ID: 1
  Enter memory required (KB): 200

  Memory allocated successfully.
  Process   : P1
  Requested : 200 KB
  Allocated : 200 KB
  Strategy  : FIRST FIT
```

---

## Time Complexity

| Operation | Complexity | Notes |
|---|---|---|
| `firstFitFind` | O(n) | Stops at first match |
| `bestFitFind` | O(n) | Full scan |
| `worstFitFind` | O(n) | Full scan |
| `deallocate` | O(n) | Find block by PID |
| `mergeAdjacentFree` | O(n) | Single pass |
| `getStats` | O(n) | Single pass |
| `displayMemoryMap` | O(n) | Walk entire list |
| `splitBlock` | O(1) | Pointer manipulation only |

**Space Complexity:** O(n) where n = number of memory blocks in the linked list.

---

## Test Cases

| Test | Expected |
|---|---|
| Allocate until full | Subsequent allocations fail with correct error message |
| Deallocate non-existent PID | Error: process does not exist |
| Duplicate PID | Error: PID already exists |
| Zero/negative memory request | Error: invalid input |
| Merge after two adjacent deallocations | Single larger FREE block |
| Fragmentation when all free memory in one block | 0% fragmentation |
| Adaptive with high utilisation (>90%) | Selects BEST FIT |
| Reset | Clears all blocks, processes, and history |

---

## Built-in Demo (Menu Option 13)

Runs an isolated 1000 KB simulation showing:

1. Three allocations (splitting visible in map)
2. P1 deallocated → hole appears
3. P4 allocated with Best Fit → placed in hole
4. P2 deallocated → two adjacent free blocks merge
5. P5 allocated with Worst Fit
6. Fragmentation statistics shown
7. Adaptive allocation chooses Best Fit based on 30% fragmentation

---

## Key Implementation Notes

- Every `new MemoryBlock` in `splitBlock` is matched by `delete` in `freeList` or `mergeAdjacentFree`.
- The destructor of `MemoryManager` calls `freeList()` preventing memory leaks.
- `ProcessManager` uses its own linked list of `ProcessNode` items (also cleaned up in destructor).
- The history log is a separate singly linked list of `AllocationRecord` nodes.
- No global variables are used; all state is encapsulated in class members.
