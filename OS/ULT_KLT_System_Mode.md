## Notes: Kernel Mode vs Kernel-Level Threads

### 1. CPU Has Two Privilege Modes

**User Mode (restricted):**
- Where almost all application code runs: loops, conditions, arithmetic, normal function calls.
- Cannot execute privileged operations like direct disk access, hardware access, accessing other process memory, modifying page tables.
- If user code tries, CPU raises a fault.

**Kernel Mode (privileged):**
- Where trusted OS kernel code runs.
- Can execute all privileged instructions and access all hardware and memory.
- Entered only for short, controlled bursts.

Purpose is **protection** - a user program should not be able to harm the system or other processes.

### 2. What "CPU Enters Kernel Mode" Means

It means the hardware:
1. Flips the privilege bit from restricted to privileged
2. Switches to a safe kernel stack
3. Jumps to a predefined kernel handler, not to any address chosen by user program

It happens only through controlled entries:
- System call (`read()`, `write()`, `fork()`)
- Page fault, exception
- Hardware interrupt

Normal function call stays in user mode. System call crosses into kernel mode and returns.

**System call flow for `read()`:**
User code in user mode -> library wrapper puts syscall number in registers -> `trap/syscall` instruction -> CPU enters kernel mode -> kernel validates arguments and permissions -> kernel does work on behalf of process -> return result -> CPU back to user mode.

### 3. Kernel-Level Threads Is A Different Concept

The word "kernel" is used in two different meanings, which causes confusion.

**a) Kernel mode:** how much privilege the CPU has *right now*.

**b) Kernel-level thread:** a thread the OS scheduler knows about and can schedule on a CPU core.

Thread models:
- **One-to-One (Linux, modern Windows):** 1 user thread = 1 kernel thread. Kernel sees all.
- **Many-to-One:** Many user threads multiplexed on 1 kernel thread. Kernel sees only 1. If it blocks, all block.
- **Many-to-Many:** Many user threads on smaller number of kernel threads. Kernel sees and schedules only the kernel threads.

User-level threads never run directly on CPU. They run only when their underlying kernel thread is running.

### 4. How They Combine

From the scheduler's view, **what is placed on a CPU core is always a kernel-level thread.**

But that same kernel thread keeps changing privilege mode:

- Running `x = x + 1` -> kernel thread running in **user mode**
- Doing `read()` syscall -> same thread causes CPU to switch to **kernel mode**, then switch back to user mode after

Exception: kernel-only threads like `kworker`, migration threads have no user memory and always stay in kernel mode.

### 5. Key Correction

Statement: "Doesn't all execution happen in kernel mode only?" — **No.**

Opposite is true. 99% of time your code runs in user mode. Kernel mode is entered only briefly to do something privileged safely.

### One-Line Summary

**Kernel thread = who the scheduler runs. User / Kernel mode = how much privilege the CPU has while running it.**