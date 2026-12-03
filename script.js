// ============================================================
// Adaptive Memory Management Simulator — script.js
// Engineered for precision & clarity (Unslop craft)
// Singly Linked List · First Fit · Best Fit · Worst Fit · Adaptive
// ============================================================

// ------------------------------------------------------------
// 1. Core Data Structures (Matches C++ Simulator Architecture)
// ------------------------------------------------------------

class MemoryBlock {
  constructor(startAddress, size, isFree = true, processId = null) {
    this.startAddress = startAddress;
    this.size = size;
    this.isFree = isFree;
    this.processId = processId;
    this.next = null; // Pointer to next node in Singly Linked List
  }
}

class MemoryManager {
  constructor(totalMemory = 1024) {
    this.totalMemory = totalMemory;
    this.head = new MemoryBlock(0, totalMemory, true, null);
    this.allocationCount = 0;
    this.deallocationCount = 0;
  }

  reset(totalMemory = 1024) {
    this.totalMemory = totalMemory;
    this.head = new MemoryBlock(0, totalMemory, true, null);
    this.allocationCount = 0;
    this.deallocationCount = 0;
  }

  // Returns array of all blocks by walking the singly linked list
  getBlocks() {
    const blocks = [];
    let current = this.head;
    while (current !== null) {
      blocks.push(current);
      current = current.next;
    }
    return blocks;
  }

  // Active (allocated) processes
  getActiveProcesses() {
    return this.getBlocks().filter(b => !b.isFree);
  }

  getTotalFree() {
    let total = 0;
    let current = this.head;
    while (current !== null) {
      if (current.isFree) total += current.size;
      current = current.next;
    }
    return total;
  }

  getTotalUsed() {
    let total = 0;
    let current = this.head;
    while (current !== null) {
      if (!current.isFree) total += current.size;
      current = current.next;
    }
    return total;
  }

  getLargestFreeBlock() {
    let largest = 0;
    let current = this.head;
    while (current !== null) {
      if (current.isFree && current.size > largest) largest = current.size;
      current = current.next;
    }
    return largest;
  }

  getFreeBlockCount() {
    let count = 0;
    let current = this.head;
    while (current !== null) {
      if (current.isFree) count++;
      current = current.next;
    }
    return count;
  }

  getUsedBlockCount() {
    let count = 0;
    let current = this.head;
    while (current !== null) {
      if (!current.isFree) count++;
      current = current.next;
    }
    return count;
  }

  // External Fragmentation Formula: 1 - (Largest Free Block / Total Free Memory)
  getExternalFragmentation() {
    const totalFree = this.getTotalFree();
    if (totalFree === 0) return 0;
    const largestFree = this.getLargestFreeBlock();
    return Math.max(0, (1 - (largestFree / totalFree)) * 100);
  }

  getUtilization() {
    return (this.getTotalUsed() / this.totalMemory) * 100;
  }

  isProcessActive(processId) {
    let current = this.head;
    while (current !== null) {
      if (!current.isFree && current.processId.toLowerCase() === processId.toLowerCase()) {
        return true;
      }
      current = current.next;
    }
    return false;
  }

  // ----------------------------------------------------------
  // Allocation Algorithms
  // ----------------------------------------------------------

  // FIRST FIT: Traverses linked list and returns the first free block with size >= requested
  firstFit(size) {
    let current = this.head;
    while (current !== null) {
      if (current.isFree && current.size >= size) return current;
      current = current.next;
    }
    return null;
  }

  // BEST FIT: Scans all blocks, returns the smallest free block with size >= requested
  bestFit(size) {
    let best = null;
    let current = this.head;
    while (current !== null) {
      if (current.isFree && current.size >= size) {
        if (best === null || current.size < best.size) {
          best = current;
        }
      }
      current = current.next;
    }
    return best;
  }

  // WORST FIT: Scans all blocks, returns the largest free block with size >= requested
  worstFit(size) {
    let worst = null;
    let current = this.head;
    while (current !== null) {
      if (current.isFree && current.size >= size) {
        if (worst === null || current.size > worst.size) {
          worst = current;
        }
      }
      current = current.next;
    }
    return worst;
  }

  // ADAPTIVE STRATEGY DECISION: Selects optimal strategy dynamically based on memory stats
  decideAdaptiveStrategy() {
    const util = this.getUtilization();
    const frag = this.getExternalFragmentation();

    if (util > 90) {
      return {
        strategy: 'best-fit',
        displayName: 'Best Fit',
        reason: 'Memory critically tight (>90% utilized). Best Fit preserves scarce contiguous space.'
      };
    }
    if (frag < 20) {
      return {
        strategy: 'first-fit',
        displayName: 'First Fit',
        reason: 'Low fragmentation (<20%). First Fit provides highest traversal speed.'
      };
    }
    if (frag <= 40) {
      return {
        strategy: 'best-fit',
        displayName: 'Best Fit',
        reason: 'Moderate fragmentation (20–40%). Best Fit tightest match avoids creating small holes.'
      };
    }
    return {
      strategy: 'best-fit',
      displayName: 'Best Fit',
      reason: 'High scatter (>40% fragmentation). Best Fit preserves large free blocks for future tasks.'
    };
  }

  // Split a block: Allocates `size` KB, creates a new FREE block node for remainder
  splitBlock(block, size) {
    const remainderSize = block.size - size;
    const remainderStart = block.startAddress + size;

    const newBlock = new MemoryBlock(remainderStart, remainderSize, true, null);
    newBlock.next = block.next;
    block.next = newBlock;
    block.size = size;
  }

  // Merge consecutive free blocks across the entire linked list
  mergeAdjacentFreeBlocks() {
    let mergeCount = 0;
    let current = this.head;

    while (current !== null && current.next !== null) {
      if (current.isFree && current.next.isFree) {
        // Merge next block into current
        current.size += current.next.size;
        current.next = current.next.next;
        mergeCount++;
        // Re-check current against new next without advancing
      } else {
        current = current.next;
      }
    }
    return mergeCount;
  }

  // Allocate memory
  allocate(processId, size, strategyKey = 'adaptive') {
    // 1. Validation
    if (!processId || processId.trim() === '') {
      return { success: false, message: 'Process ID is required.' };
    }
    const cleanPid = processId.trim();
    if (!/^[a-zA-Z0-9_-]+$/.test(cleanPid)) {
      return { success: false, message: 'Process ID must be alphanumeric (e.g. P1, P2).' };
    }
    if (!Number.isInteger(size) || size <= 0) {
      return { success: false, message: 'Size must be a positive integer.' };
    }
    if (this.isProcessActive(cleanPid)) {
      return { success: false, message: `Process "${cleanPid}" is already active in memory.` };
    }
    if (size > this.getTotalFree()) {
      return {
        success: false,
        message: `Insufficient free space. Requested ${size} KB, only ${this.getTotalFree()} KB free.`
      };
    }

    // 2. Resolve strategy
    let effectiveStrategy = strategyKey;
    let adaptiveInfo = null;

    if (strategyKey === 'adaptive') {
      adaptiveInfo = this.decideAdaptiveStrategy();
      effectiveStrategy = adaptiveInfo.strategy;
    }

    // 3. Find suitable block
    let block = null;
    let strategyName = 'First Fit';

    if (effectiveStrategy === 'first-fit' || effectiveStrategy === 'firstFit') {
      block = this.firstFit(size);
      strategyName = 'First Fit';
    } else if (effectiveStrategy === 'best-fit' || effectiveStrategy === 'bestFit') {
      block = this.bestFit(size);
      strategyName = 'Best Fit';
    } else if (effectiveStrategy === 'worst-fit' || effectiveStrategy === 'worstFit') {
      block = this.worstFit(size);
      strategyName = 'Worst Fit';
    } else {
      block = this.firstFit(size);
    }

    // 4. Handle allocation failure due to fragmentation
    if (!block) {
      const largest = this.getLargestFreeBlock();
      return {
        success: false,
        message: `External fragmentation: total free is ${this.getTotalFree()} KB, but largest block is ${largest} KB.`
      };
    }

    // 5. Split block if oversized
    let splitOccurred = false;
    const originalBlockSize = block.size;
    if (block.size > size) {
      this.splitBlock(block, size);
      splitOccurred = true;
    }

    // 6. Mark block as allocated
    block.isFree = false;
    block.processId = cleanPid;
    this.allocationCount++;

    const splitMsg = splitOccurred
      ? ` (Block of ${originalBlockSize} KB split: ${size} KB allocated, ${originalBlockSize - size} KB remainder)`
      : ` (Exact fit: ${size} KB)`;

    return {
      success: true,
      block,
      splitOccurred,
      strategyUsed: strategyName + (adaptiveInfo ? ' [Adaptive]' : ''),
      adaptiveReason: adaptiveInfo ? adaptiveInfo.reason : null,
      message: `Allocated ${size} KB to "${cleanPid}" at address [${block.startAddress} KB] using ${strategyName}.${splitMsg}`
    };
  }

  // Deallocate memory by Process ID
  deallocate(processId) {
    if (!processId || processId.trim() === '') {
      return { success: false, message: 'Process ID is required.' };
    }
    const cleanPid = processId.trim().toLowerCase();

    let current = this.head;
    let targetBlock = null;

    while (current !== null) {
      if (!current.isFree && current.processId.toLowerCase() === cleanPid) {
        targetBlock = current;
        break;
      }
      current = current.next;
    }

    if (!targetBlock) {
      return { success: false, message: `Process "${processId}" not found in memory.` };
    }

    const freedPid = targetBlock.processId;
    const freedSize = targetBlock.size;
    const freedAddress = targetBlock.startAddress;

    // Mark as free
    targetBlock.isFree = true;
    targetBlock.processId = null;
    this.deallocationCount++;

    // Merge adjacent free holes
    const merges = this.mergeAdjacentFreeBlocks();
    const mergeMsg = merges > 0
      ? ` Merged ${merges} adjacent free hole(s).`
      : ' No adjacent holes to merge.';

    return {
      success: true,
      processId: freedPid,
      freedSize,
      merges,
      message: `Deallocated "${freedPid}" (${freedSize} KB freed at @${freedAddress} KB).${mergeMsg}`
    };
  }
}

// ------------------------------------------------------------
// 2. State & Muted Engineering Color Palette
// ------------------------------------------------------------

const memoryManager = new MemoryManager(1024);
const operationLog = [];

// Refined, high-contrast engineering colors
const PROCESS_COLORS = [
  '#2563eb', // Cobalt
  '#059669', // Emerald
  '#d97706', // Amber
  '#7c3aed', // Purple
  '#db2777', // Crimson Rose
  '#0891b2', // Teal
  '#ea580c', // Orange
  '#4f46e5', // Indigo
];

const processColorMap = {};
let colorIndex = 0;

function getProcessColor(processId) {
  if (!processId) return '#3f3f46';
  const key = processId.toUpperCase();
  if (!processColorMap[key]) {
    processColorMap[key] = PROCESS_COLORS[colorIndex % PROCESS_COLORS.length];
    colorIndex++;
  }
  return processColorMap[key];
}

// ------------------------------------------------------------
// 3. UI Rendering
// ------------------------------------------------------------

function updateStatsUI() {
  const total = memoryManager.totalMemory;
  const used = memoryManager.getTotalUsed();
  const free = memoryManager.getTotalFree();
  const usedPct = memoryManager.getUtilization();
  const freePct = 100 - usedPct;
  const frag = memoryManager.getExternalFragmentation();
  const largestFree = memoryManager.getLargestFreeBlock();
  const usedCount = memoryManager.getUsedBlockCount();
  const freeCount = memoryManager.getFreeBlockCount();

  // Total
  document.getElementById('stat-total').textContent = total;

  // Used
  document.getElementById('stat-used').textContent = used;
  document.getElementById('stat-used-pct').textContent = `${usedPct.toFixed(1)}%`;
  document.getElementById('meter-used').style.width = `${usedPct.toFixed(1)}%`;
  document.getElementById('stat-used-blocks').textContent = usedCount;

  // Free
  document.getElementById('stat-free').textContent = free;
  document.getElementById('meter-free').style.width = `${freePct.toFixed(1)}%`;
  document.getElementById('stat-free-blocks').textContent = freeCount;

  // Fragmentation
  document.getElementById('stat-frag').textContent = frag.toFixed(1);
  document.getElementById('stat-largest-free').textContent = `Largest block: ${largestFree} KB`;

  // Adaptive Strategy Recommendation
  const adaptive = memoryManager.decideAdaptiveStrategy();
  document.getElementById('adaptive-tag').textContent = adaptive.displayName;
  document.getElementById('adaptive-reason').textContent = adaptive.reason;
}

// Render Physical Memory Map
function renderMemoryBar() {
  const bar = document.getElementById('memory-bar');
  if (!bar) return;
  bar.innerHTML = '';

  const blocks = memoryManager.getBlocks();
  const total = memoryManager.totalMemory;

  blocks.forEach(block => {
    const widthPct = (block.size / total) * 100;
    const endAddress = block.startAddress + block.size - 1;

    const el = document.createElement('div');
    el.className = `mem-block ${block.isFree ? 'free' : 'allocated'}`;
    el.style.width = `${widthPct}%`;

    if (!block.isFree) {
      el.style.backgroundColor = getProcessColor(block.processId);
    }

    const titleText = block.isFree ? 'FREE' : block.processId;
    el.title = `${block.isFree ? 'Free Memory Hole' : 'Process ' + block.processId}\nAddress: [${block.startAddress} .. ${endAddress} KB]\nSize: ${block.size} KB\nStatus: ${block.isFree ? 'Free' : 'Allocated'}`;

    if (widthPct >= 3) {
      const titleSpan = document.createElement('span');
      titleSpan.className = 'mem-block-title';
      titleSpan.textContent = titleText;
      el.appendChild(titleSpan);
    }

    if (widthPct >= 7) {
      const subSpan = document.createElement('span');
      subSpan.className = 'mem-block-sub';
      subSpan.textContent = `${block.size} KB`;
      el.appendChild(subSpan);
    }

    // Direct click to release
    if (!block.isFree) {
      el.addEventListener('click', () => {
        if (confirm(`Release process "${block.processId}" (${block.size} KB)?`)) {
          triggerDeallocate(block.processId);
        }
      });
    }

    bar.appendChild(el);
  });
}

// Render Singly Linked List
function renderLinkedList() {
  const track = document.getElementById('linked-list-track');
  if (!track) return;
  track.innerHTML = '';

  const blocks = memoryManager.getBlocks();
  document.getElementById('ll-summary').textContent = `${blocks.length} node${blocks.length === 1 ? '' : 's'}`;

  // HEAD terminal
  const headEl = document.createElement('div');
  headEl.className = 'll-terminal';
  headEl.textContent = 'head';
  track.appendChild(headEl);
  track.appendChild(createConnectorEl());

  // Nodes
  blocks.forEach(block => {
    const endAddress = block.startAddress + block.size - 1;

    const node = document.createElement('div');
    node.className = `ll-node ${block.isFree ? 'free' : 'allocated'}`;

    if (!block.isFree) {
      node.style.borderTopColor = getProcessColor(block.processId);
    }

    // Header
    const header = document.createElement('div');
    header.className = 'll-node-head';

    const pid = document.createElement('span');
    pid.className = 'll-pid';
    pid.textContent = block.isFree ? 'Free Hole' : block.processId;
    if (!block.isFree) pid.style.color = getProcessColor(block.processId);

    const status = document.createElement('span');
    status.className = `ll-status-badge ${block.isFree ? 'free' : 'allocated'}`;
    status.textContent = block.isFree ? 'FREE' : 'USED';

    header.appendChild(pid);
    header.appendChild(status);
    node.appendChild(header);

    // Body
    const body = document.createElement('div');
    body.className = 'll-node-body';

    body.innerHTML = `
      <div class="ll-row">
        <span class="ll-label">Start addr</span>
        <span class="ll-val">${block.startAddress} KB</span>
      </div>
      <div class="ll-row">
        <span class="ll-label">Block size</span>
        <span class="ll-val">${block.size} KB</span>
      </div>
      <div class="ll-row">
        <span class="ll-label">End addr</span>
        <span class="ll-val">${endAddress} KB</span>
      </div>
    `;
    node.appendChild(body);

    // Pointer
    const ptr = document.createElement('div');
    ptr.className = 'll-node-ptr';
    const target = block.next ? `@${block.next.startAddress} KB` : 'nullptr';
    ptr.innerHTML = `<span>next &rarr;</span> <span>${target}</span>`;
    node.appendChild(ptr);

    track.appendChild(node);
    track.appendChild(createConnectorEl());
  });

  // NULL terminal
  const nullEl = document.createElement('div');
  nullEl.className = 'll-terminal';
  nullEl.textContent = 'nullptr';
  track.appendChild(nullEl);
}

function createConnectorEl() {
  const el = document.createElement('div');
  el.className = 'll-connector';
  el.innerHTML = `
    <svg viewBox="0 0 16 16" width="14" height="14" fill="none" stroke="currentColor" stroke-width="1.5">
      <path d="M3 8h10M9 4l4 4-4 4"/>
    </svg>
  `;
  return el;
}

// Render Active Processes Table
function renderActiveProcessesTable() {
  const tbody = document.getElementById('active-processes-tbody');
  if (!tbody) return;

  const active = memoryManager.getActiveProcesses();

  if (active.length === 0) {
    tbody.innerHTML = `<tr><td colspan="5" class="empty-state">No active processes allocated.</td></tr>`;
    return;
  }

  tbody.innerHTML = active.map(proc => {
    const color = getProcessColor(proc.processId);
    const end = proc.startAddress + proc.size - 1;
    return `
      <tr>
        <td>
          <span class="pid-chip" style="background: ${color}15; color: ${color}; border: 1px solid ${color}35;">
            ${proc.processId}
          </span>
        </td>
        <td><code>${proc.startAddress} KB</code></td>
        <td>${proc.size} KB</td>
        <td><code>${proc.startAddress}&ndash;${end} KB</code></td>
        <td class="text-right">
          <button type="button" class="btn btn-sm btn-danger-ghost" onclick="triggerDeallocate('${proc.processId}')">
            Release
          </button>
        </td>
      </tr>
    `;
  }).join('');
}

// Render History Log
function renderHistoryLog() {
  const tbody = document.getElementById('history-tbody');
  if (!tbody) return;

  if (operationLog.length === 0) {
    tbody.innerHTML = `<tr><td colspan="6" class="empty-state">No operations logged yet.</td></tr>`;
    return;
  }

  tbody.innerHTML = operationLog.slice().reverse().map(entry => {
    const actionBadge = entry.action === 'ALLOC'
      ? `<span class="badge-pill alloc">ALLOC</span>`
      : `<span class="badge-pill dealloc">DEALLOC</span>`;

    const resultBadge = entry.success
      ? `<span class="badge-pill ok">OK</span>`
      : `<span class="badge-pill fail">FAIL</span>`;

    return `
      <tr>
        <td><code>${entry.time}</code></td>
        <td>${actionBadge}</td>
        <td><strong>${entry.pid}</strong></td>
        <td>${entry.size ? entry.size + ' KB' : '—'}</td>
        <td>${resultBadge}</td>
        <td style="color: var(--text-secondary);">${entry.message}</td>
      </tr>
    `;
  }).join('');
}

function addLogEntry(action, pid, size, strategy, success, message) {
  const now = new Date();
  const timeStr = now.toTimeString().split(' ')[0];

  operationLog.push({
    time: timeStr,
    action,
    pid,
    size,
    strategy,
    success,
    message
  });

  renderHistoryLog();
}

function showToast(message, type = 'info') {
  const container = document.getElementById('toast-container');
  if (!container) return;

  const toast = document.createElement('div');
  toast.className = `toast ${type}`;
  toast.textContent = message;
  container.appendChild(toast);

  requestAnimationFrame(() => {
    toast.classList.add('show');
  });

  setTimeout(() => {
    toast.classList.remove('show');
    setTimeout(() => {
      if (toast.parentNode) toast.parentNode.removeChild(toast);
    }, 200);
  }, 3200);
}

function showAlert(elementId, message, type) {
  const el = document.getElementById(elementId);
  if (!el) return;
  el.className = `status-msg ${type}`;
  el.textContent = message;
  el.style.display = 'block';

  setTimeout(() => {
    el.style.display = 'none';
  }, 5000);
}

function refreshAllVisualizations() {
  updateStatsUI();
  renderMemoryBar();
  renderLinkedList();
  renderActiveProcessesTable();
}

// ------------------------------------------------------------
// 4. Action Handlers
// ------------------------------------------------------------

function handleAllocateSubmit() {
  const pidInput = document.getElementById('alloc-pid');
  const sizeInput = document.getElementById('alloc-size');
  const stratInput = document.getElementById('alloc-strategy');

  const pid = pidInput.value.trim();
  const size = parseInt(sizeInput.value);
  const strategy = stratInput.value;

  if (!pid) {
    showAlert('alloc-alert', 'Process ID is required.', 'error');
    return;
  }
  if (isNaN(size) || size <= 0) {
    showAlert('alloc-alert', 'Enter a valid positive integer size in KB.', 'error');
    return;
  }

  const result = memoryManager.allocate(pid, size, strategy);

  if (result.success) {
    showAlert('alloc-alert', result.message, 'success');
    showToast(result.message, 'success');
    addLogEntry('ALLOC', pid, size, result.strategyUsed, true, result.message);
    pidInput.value = '';
    sizeInput.value = '';
    pidInput.focus();
  } else {
    showAlert('alloc-alert', result.message, 'error');
    showToast(result.message, 'error');
    addLogEntry('ALLOC', pid, size, strategy, false, result.message);
  }

  refreshAllVisualizations();
}

function triggerDeallocate(pid) {
  const result = memoryManager.deallocate(pid);

  if (result.success) {
    showAlert('dealloc-alert', result.message, 'success');
    showToast(result.message, 'success');
    addLogEntry('DEALLOC', pid, result.freedSize, null, true, result.message);
  } else {
    showAlert('dealloc-alert', result.message, 'error');
    showToast(result.message, 'error');
    addLogEntry('DEALLOC', pid, null, null, false, result.message);
  }

  refreshAllVisualizations();
}

function handleDeallocateSubmit() {
  const pidInput = document.getElementById('dealloc-pid');
  const pid = pidInput.value.trim();
  if (!pid) {
    showAlert('dealloc-alert', 'Enter a Process ID to release.', 'error');
    return;
  }
  triggerDeallocate(pid);
  pidInput.value = '';
}

// ------------------------------------------------------------
// 5. Benchmark Comparison Runner
// ------------------------------------------------------------

function runAlgorithmBenchmark() {
  const inputEl = document.getElementById('comparison-workload');
  const raw = inputEl.value.trim();

  if (!raw) {
    showToast('Enter a workload string (e.g. P1:100, P2:200).', 'error');
    return;
  }

  const entries = raw.split(',').map(s => s.trim()).filter(Boolean);
  const workload = [];

  for (let i = 0; i < entries.length; i++) {
    const parts = entries[i].split(':');
    if (parts.length !== 2) {
      showToast(`Invalid entry "${entries[i]}". Use PID:Size.`, 'error');
      return;
    }
    const pid = parts[0].trim();
    const sz = parseInt(parts[1].trim());
    if (!pid || isNaN(sz) || sz <= 0) {
      showToast(`Invalid size in "${entries[i]}".`, 'error');
      return;
    }
    workload.push({ pid, size: sz });
  }

  const algorithms = [
    { key: 'first-fit', name: 'First Fit' },
    { key: 'best-fit', name: 'Best Fit' },
    { key: 'worst-fit', name: 'Worst Fit' },
    { key: 'adaptive', name: 'Adaptive' },
  ];

  const results = algorithms.map(alg => {
    const testMgr = new MemoryManager(1024);
    let successCount = 0;
    let failCount = 0;

    workload.forEach(item => {
      const res = testMgr.allocate(item.pid, item.size, alg.key);
      if (res.success) successCount++;
      else failCount++;
    });

    return {
      name: alg.name,
      allocated: `${successCount} / ${workload.length}`,
      freeMem: `${testMgr.getTotalFree()} KB`,
      holes: testMgr.getFreeBlockCount(),
      fragmentation: `${testMgr.getExternalFragmentation().toFixed(1)}%`,
      utilization: `${testMgr.getUtilization().toFixed(1)}%`,
    };
  });

  const tbody = document.getElementById('comparison-tbody');
  tbody.innerHTML = results.map(r => `
    <tr>
      <td><strong>${r.name}</strong></td>
      <td><code>${r.allocated}</code></td>
      <td>${r.freeMem}</td>
      <td>${r.holes}</td>
      <td>${r.fragmentation}</td>
      <td>${r.utilization}</td>
    </tr>
  `).join('');

  document.getElementById('comparison-results').style.display = 'block';
  showToast('Benchmark simulation completed.', 'success');
}

// ------------------------------------------------------------
// 6. Built-in Demos
// ------------------------------------------------------------

async function runQuickDemo() {
  memoryManager.reset();
  operationLog.length = 0;
  refreshAllVisualizations();
  showToast('Demonstration started.', 'info');

  const steps = [
    { action: 'alloc', pid: 'P1', size: 200, strat: 'first-fit', note: 'Allocated P1 (200 KB) via First Fit' },
    { action: 'alloc', pid: 'P2', size: 300, strat: 'first-fit', note: 'Allocated P2 (300 KB) via First Fit' },
    { action: 'alloc', pid: 'P3', size: 150, strat: 'first-fit', note: 'Allocated P3 (150 KB) via First Fit' },
    { action: 'dealloc', pid: 'P2', note: 'Deallocated P2 (300 KB hole created)' },
    { action: 'alloc', pid: 'P4', size: 250, strat: 'adaptive', note: 'Adaptive allocated P4 (250 KB) inside hole' },
  ];

  for (let i = 0; i < steps.length; i++) {
    const s = steps[i];
    await new Promise(r => setTimeout(r, 800));

    if (s.action === 'alloc') {
      const res = memoryManager.allocate(s.pid, s.size, s.strat);
      addLogEntry('ALLOC', s.pid, s.size, res.strategyUsed, res.success, res.message);
      showToast(s.note, 'info');
    } else if (s.action === 'dealloc') {
      const res = memoryManager.deallocate(s.pid);
      addLogEntry('DEALLOC', s.pid, res.freedSize, null, res.success, res.message);
      showToast(s.note, 'warning');
    }
    refreshAllVisualizations();
  }

  showToast('Demo completed.', 'success');
}

async function runFragmentationDemo() {
  memoryManager.reset();
  operationLog.length = 0;
  refreshAllVisualizations();
  showToast('Fragmentation demo started.', 'info');

  const steps = [
    { action: 'alloc', pid: 'P1', size: 150, strat: 'first-fit' },
    { action: 'alloc', pid: 'P2', size: 150, strat: 'first-fit' },
    { action: 'alloc', pid: 'P3', size: 150, strat: 'first-fit' },
    { action: 'alloc', pid: 'P4', size: 150, strat: 'first-fit' },
    { action: 'dealloc', pid: 'P1', note: 'Freed P1: 150 KB hole created' },
    { action: 'dealloc', pid: 'P3', note: 'Freed P3: 150 KB hole created' },
  ];

  for (let i = 0; i < steps.length; i++) {
    const s = steps[i];
    await new Promise(r => setTimeout(r, 650));

    if (s.action === 'alloc') {
      const res = memoryManager.allocate(s.pid, s.size, s.strat);
      addLogEntry('ALLOC', s.pid, s.size, res.strategyUsed, res.success, res.message);
    } else {
      const res = memoryManager.deallocate(s.pid);
      addLogEntry('DEALLOC', s.pid, res.freedSize, null, res.success, res.message);
    }
    refreshAllVisualizations();
  }

  await new Promise(r => setTimeout(r, 900));
  showToast('Requesting P5 (200 KB) &rarr; too large for individual 150 KB holes!', 'warning');
  const res = memoryManager.allocate('P5', 200, 'adaptive');
  addLogEntry('ALLOC', 'P5', 200, res.strategyUsed || 'Adaptive', res.success, res.message);
  refreshAllVisualizations();

  showToast('Notice fragmentation increase and how small holes cannot fit 200 KB.', 'info');
}

// ------------------------------------------------------------
// 7. Initialization & Event Binding
// ------------------------------------------------------------

document.addEventListener('DOMContentLoaded', () => {

  // Form Allocate
  const btnAlloc = document.getElementById('btn-allocate');
  if (btnAlloc) btnAlloc.addEventListener('click', handleAllocateSubmit);

  // Form Deallocate
  const btnDealloc = document.getElementById('btn-deallocate');
  if (btnDealloc) btnDealloc.addEventListener('click', handleDeallocateSubmit);

  // Keyboard navigation
  const allocPid = document.getElementById('alloc-pid');
  const allocSize = document.getElementById('alloc-size');
  if (allocPid) allocPid.addEventListener('keydown', e => { if (e.key === 'Enter') allocSize.focus(); });
  if (allocSize) allocSize.addEventListener('keydown', e => { if (e.key === 'Enter') handleAllocateSubmit(); });

  const deallocPid = document.getElementById('dealloc-pid');
  if (deallocPid) deallocPid.addEventListener('keydown', e => { if (e.key === 'Enter') handleDeallocateSubmit(); });

  // Reset
  const btnReset = document.getElementById('btn-reset');
  if (btnReset) {
    btnReset.addEventListener('click', () => {
      if (confirm('Reset memory back to initial state (1024 KB free)?')) {
        memoryManager.reset(1024);
        operationLog.length = 0;
        refreshAllVisualizations();
        showToast('Memory reset to 1024 KB free.', 'info');
      }
    });
  }

  // Quick fill sample
  const btnQuickFill = document.getElementById('btn-fill-quick');
  if (btnQuickFill) {
    btnQuickFill.addEventListener('click', () => {
      const activeCount = memoryManager.getActiveProcesses().length;
      document.getElementById('alloc-pid').value = `P${activeCount + 1}`;
      document.getElementById('alloc-size').value = Math.floor(Math.random() * 150) + 50;
      document.getElementById('alloc-pid').focus();
    });
  }

  // Clear Log
  const btnClearLog = document.getElementById('btn-clear-log');
  if (btnClearLog) {
    btnClearLog.addEventListener('click', () => {
      operationLog.length = 0;
      renderHistoryLog();
      showToast('Log cleared.', 'info');
    });
  }

  // Demo Buttons
  const btnDemoQuick = document.getElementById('btn-demo-quick');
  if (btnDemoQuick) btnDemoQuick.addEventListener('click', runQuickDemo);

  const btnDemoFrag = document.getElementById('btn-demo-frag');
  if (btnDemoFrag) btnDemoFrag.addEventListener('click', runFragmentationDemo);

  // Comparison
  const btnRunCompare = document.getElementById('btn-run-compare');
  if (btnRunCompare) btnRunCompare.addEventListener('click', runAlgorithmBenchmark);

  // Strategy hint updates
  const stratSelect = document.getElementById('alloc-strategy');
  const stratHint = document.getElementById('strategy-hint');
  if (stratSelect && stratHint) {
    stratSelect.addEventListener('change', () => {
      const v = stratSelect.value;
      if (v === 'adaptive') {
        stratHint.innerHTML = '<strong>Adaptive Strategy:</strong> Analyzes fragmentation and utilization in real time to pick between First Fit and Best Fit.';
      } else if (v === 'first-fit') {
        stratHint.innerHTML = '<strong>First Fit:</strong> Fast allocation. Scans from head and selects first free block large enough.';
      } else if (v === 'best-fit') {
        stratHint.innerHTML = '<strong>Best Fit:</strong> Exhaustive search. Selects smallest free block large enough to minimize slack.';
      } else if (v === 'worst-fit') {
        stratHint.innerHTML = '<strong>Worst Fit:</strong> Exhaustive search. Selects largest free block, leaving larger usable remainders.';
      }
    });
  }

  // Initial render
  refreshAllVisualizations();
});
