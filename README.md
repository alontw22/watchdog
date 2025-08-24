# WatchDog – Dynamic Process Protection & Recovery System  

### Project Overview  
Designed and implemented a robust **watchdog system** that ensures continuous operation of a target program by providing automatic failure detection and recovery.  

- Monitors both the **user process** and the **watchdog process**. If either crashes, the other immediately **revives** it, guaranteeing **high availability** and resilience.  
- Uses **interprocess communication (IPC)** via signals (`SIGUSR1`, `SIGUSR2`) and a custom **scheduler** to manage process lifecycles.  
- Implements **multithreading and synchronization** to maintain seamless monitoring and recovery.  
- Built as a **dynamic library** for integration with user projects.  
- **Debug mode** prints log information to the terminal, while **Release mode** runs silently for production.  

**Tech Stack:** C, Signals (IPC), Dynamic Libraries, Custom Scheduler, Multithreading, Synchronization  

---

## How the Project Works  

This is a **multiprocess** and **multithreaded** project. It consists of:  

- **User Process** – the program being protected.  
- **Watchdog Process** – monitors the user process.  
- **Dynamic Library** – provides the API (`WatchDogStart()`, `WatchDogStop()`) for integration.  
- **watchdog.out** – executable watchdog helper process.  

The system works using a **keep-alive mechanism**:  
- Both processes run a **scheduler thread**.  
- Each scheduler has two recurring tasks:  
  1. **Send Signal** (`SIGUSR1`) to the other process.  
  2. **Check Signal** – if no signal is received within the counter limit (default: `> 5`), the process revives the missing partner.  

**Revival Rules:**  
- If the **user process** dies → the watchdog revives it and creates a **new watchdog**.  
- If the **watchdog** dies → the user process revives a **new watchdog**.  
- When a process receives a signal, its counter is reset to 0, so if a counter exceeds 5, the alive process treats the other process as unresponsive and **triggers revive**.

This ensures **self-healing behavior** with no manual intervention required.  

---

## Usage Options  

You can use this project in **two different ways**:  



### 1️⃣ Demonstration Mode (Testing & Playing Around)  

If you just want to **see how the project works**:  

```bash
# Build in debug mode
make

# Run in debug mode
make run

# Or build in release mode
make MODE=release

# Run in release mode
make run
```

⚠️ **Important:** This must be run from the terminal (not an IDE).  

**Test the recovery mechanism:**  
1. Open a second terminal.  
2. In **Debug mode**, the **first terminal** already prints the **PID** of both the user process and the watchdog process, along with their counters.  
   Example:  
   ```
   User PID: 12345 | Counter: 4
   Watchdog PID: 12346 | Counter: 4
   ```  
   You can simply use these printed PIDs.
3. Kill one of them manually:  
   ```bash
   kill ____ (enter here the one of the pid from the terminal)
   ```  
   - If you kill the **user process** → the watchdog detects it and triggers revive. As part of that flow, the watchdog intentionally terminates itself, and the revive procedure relaunches both a new user process and a new watchdog process.  
   - If you kill the **watchdog** → the user process will revive a new watchdog, while continuing to run itself.  

---

### 2️⃣ Integration Mode (Using in Your Own Project)  

If you want to integrate this watchdog into your own program:  

1. **Copy the following files** into your project directory (after building this project):  
   - `build/watchdog.out`  
   - The dynamic library:  
     - `build/lib_data_structers_debug.so` (debug build)  
     - **OR** `build/lib_data_structers_release.so` (release build)  
   - Header for the API:  
     - `include/watchdog_dynamic_library.h`    

2. Use the following example **Makefile** (adjust `SRC` and `TARGET` to match your filenames):  

```makefile
CC       := gcc
CFLAGS   := -Wall -Wextra -std=c11 -pthread -I.
TARGET   := test1        # Replace with your program name
SRC      := test1.c      # Replace with your source file

MODE ?= debug

ifeq ($(MODE),debug)
    LIBNAME  := lib_data_structers_debug.so
    CFLAGS  += -g -O0
else ifeq ($(MODE),release)
    LIBNAME  := lib_data_structers_release.so
    CFLAGS  += -O3 -DNDEBUG
else
    $(error MODE must be 'debug' or 'release')
endif

LDFLAGS  := -L. -l_data_structers_$(MODE) -Wl,-rpath,'$$ORIGIN'

all: $(TARGET)

$(TARGET): $(SRC) watchdog_dynamic_library.h $(LIBNAME) watchdog.out
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o $(TARGET)

run: $(TARGET)
	@echo "[RUN] ./$(TARGET) ./watchdog.out"
	./$(TARGET) ./watchdog.out

clean:
	rm -f $(TARGET)
```

3. Example **integration code**:  

```c
#include "watchdog_dynamic_library.h"

int main(int argc, char *argv[]) {
    // Pass argv so WatchDogStart knows the path to watchdog.out
    WatchDogStart(argv);
    
    // your code here

    WatchDogStop();
    return 0;
}
```

4. **How to build & run:**  

```bash
# Compile in Debug mode (default)
make

# if release mode, compile explicitly in Release mode
make MODE=release

# Run (both modes require passing watchdog.out as argv[1])
make run
```

⚠️ **Note:**  
`WatchDogStart(argv)` expects the **path to `watchdog.out` as `argv[1]`**.  
- That’s why the `make run` command is written as `./test1 ./watchdog.out`.  
- If `watchdog.out` is not provided (or the path is wrong), the watchdog process cannot be launched and monitoring will fail.  

---

## Implementation Details  

- **Self-Implemented Scheduler (Core of the System):**  
  The scheduler was entirely **built from scratch** – no external libraries were used.  
  It is responsible for running all recurring tasks (sending signals, checking signals, reviving processes) and acts as the **heartbeat of the watchdog system**.  

  To achieve this, the scheduler is layered on top of a hierarchy of **custom data structures**, all of which were also implemented from scratch:  
  - **Doubly Linked List** → base foundation for ordered storage.  
  - **Sorted List** → built on top of the doubly linked list, maintains tasks sorted by execution time.  
  - **Task** → abstraction for executable jobs (stores function pointer, interval, UID).  
  - **Priority Queue** → built on top of the sorted list, efficiently selects the next task.  
  - **Scheduler** → uses the priority queue to run tasks in the right order, reschedule recurring tasks, and manage process lifecycles.  


- **Signals (IPC):**  
  - `SIGUSR1` → keep-alive signal that resets counters to 0.  
  - `SIGUSR2` → clean shutdown signal that stops the scheduler and terminates the watchdog.  

- **Counters & Recovery Logic:**  
  Both the user process and the watchdog maintain counters that increment if no signal is received.  
  - If a counter exceeds the threshold (`> 5` missed signals), the process assumes its partner is dead and **revives** it immediately.  

- **Debug vs Release Modes:**  
  - **Debug Mode:** Prints PIDs, counters, and actions to the terminal (ideal for testing).  
    - The first terminal in debug mode prints:  
      - **User PID** and its **counter** → number of consecutive scheduler cycles **since it last received `SIGUSR1` from the watchdog** (resets to 0 on receipt).  
      - **Watchdog PID** and its **counter** → number of consecutive scheduler cycles **since it last received `SIGUSR1` from the user** (resets to 0 on receipt).  
      - You can manually kill one of these PIDs (e.g., `kill <PID>`) to observe the **revival** behavior.  
  - **Release Mode:** Silent execution with no logs (ideal for production integration).
 

---

## Files Provided

- `include/watchdog_dynamic_library.h` → Header with the API (`WatchDogStart`, `WatchDogStop`).
- `build/watchdog.out` → Executable watchdog helper process (built by `make`).
- `build/lib_data_structers_debug.so` → Debug dynamic library.
- `build/lib_data_structers_release.so` → Release dynamic library.

## Key Features  

- Automatic **revival** of crashed processes.  
- Symmetric monitoring: user ↔ watchdog.  
- Multiprocess & multithreaded design.  
- Dynamic library for easy integration.  
- Debug & release modes.  
- Custom scheduler built from scratch.  

