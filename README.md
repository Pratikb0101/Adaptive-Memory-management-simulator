# Adaptive Memory Management Simulator (Web & C++)

A comprehensive Memory Management Simulator demonstrating dynamic memory allocation using a **Singly Linked List** structure, matching OS and Data Structures curriculum concepts.

---

## 🚀 Quick Start in VS Code

### 1. Web Interface (HTML / CSS / JavaScript)
- **Way 1 (Direct in Browser):**
  - Simply double-click [`index.html`](file:///Users/arjun/.gemini/antigravity/scratch/fods_project/index.html) to open it in Chrome, Safari, Edge, or Firefox.
- **Way 2 (VS Code Live Server):**
  - Right-click [`index.html`](file:///Users/arjun/.gemini/antigravity/scratch/fods_project/index.html) in VS Code &rarr; Select **"Open with Live Server"**.

### 2. C++ Terminal Simulator
Open terminal in the [`AdaptiveMemorySimulator`](file:///Users/arjun/.gemini/antigravity/scratch/fods_project/AdaptiveMemorySimulator) directory and run:

```bash
cd AdaptiveMemorySimulator
g++ -std=c++17 *.cpp -o memory_simulator
./memory_simulator
```

---

## 🧠 Core Concepts & Features

### 1. Singly Linked List Structure
Every memory region is modeled as a `MemoryBlock` node in a linked list:
- `startAddress`: Starting byte/KB in physical memory.
- `size`: Size of the block.
- `isFree`: `true` for free hole, `false` for active process.
- `processId`: Assigned PID (e.g., `P1`, `P2`, `null`).
- `next`: Pointer to the adjacent memory block node.

### 2. Allocation Strategies
- **First Fit:** Scans from `head` and allocates the first free block that is large enough.
- **Best Fit:** Scans all free blocks and selects the smallest block that fits, minimizing leftover slack.
- **Worst Fit:** Scans all free blocks and selects the largest block, leaving large usable fragments.
- **Adaptive Strategy:** Dynamically chooses between First Fit and Best Fit based on live memory statistics:
  - If **Memory Utilization > 90%** &rarr; Selects **Best Fit** (space is critically scarce).
  - If **External Fragmentation < 20%** &rarr; Selects **First Fit** (memory is contiguous; speed wins).
  - If **External Fragmentation &ge; 20%** &rarr; Selects **Best Fit** (reduces tiny fragmented holes).

### 3. Dynamic Block Splitting & Merging
- **Splitting:** When an allocated request is smaller than a chosen free block, the block is carved into two nodes: an allocated node and a new remainder free node inserted into the list.
- **Merging (Compaction of adjacent holes):** When a process is deallocated, adjacent free nodes are automatically coalesced into a single larger free node.

### 4. Metrics
- **Memory Utilization:** `(Used Memory / Total Memory) × 100%`
- **External Fragmentation:** `[1 − (Largest Free Block / Total Free Memory)] × 100%`

---

## 📂 File Directory

```
fods_project/
├── index.html                  # Interactive HTML Web Simulator
├── style.css                   # Modern CSS Stylesheet
├── script.js                   # Linked List & Memory Engine
├── AdaptiveMemorySimulator/    # C++ Project Source Files
│   ├── main.cpp
│   ├── MemoryBlock.h
│   ├── MemoryManager.h
│   ├── MemoryManager.cpp
│   ├── Process.h
│   ├── ProcessManager.h
│   ├── ProcessManager.cpp
│   ├── Simulator.h
│   └── Simulator.cpp
└── README.md
```
