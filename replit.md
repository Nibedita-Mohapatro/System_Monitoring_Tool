# System Monitor Tool - Capstone Project Assignment 3

## Project Overview
A complete C++ console-based system monitor application that displays real-time information about system processes, memory usage, and CPU load, similar to the Linux 'top' command. This project fulfills all requirements for Assignment 3 (LSP) of the Capstone Project.

## Current State
**Status**: Complete ✅  
**Last Updated**: November 9, 2025

All 5 days of assignment requirements have been implemented:
- Day 1: UI layout and system data gathering ✅
- Day 2: Process list display with CPU/memory usage ✅
- Day 3: Process sorting by CPU and memory ✅
- Day 4: Process killing functionality ✅
- Day 5: Real-time updates with keyboard controls ✅

## Recent Changes
- November 9, 2025: Initial implementation completed
  - Created main.cpp with full system monitor functionality
  - Implemented /proc filesystem reading for Linux
  - Added color-coded console UI
  - Implemented keyboard controls (c, m, k, p, q)
  - Added real-time auto-refresh (2 second intervals)
  - Created Makefile for easy compilation
  - Added comprehensive README.md with usage instructions

## Project Architecture

### File Structure
```
.
├── main.cpp           # Main system monitor implementation
├── Makefile           # Build configuration
├── README.md          # User documentation and instructions
├── .gitignore         # Git ignore rules
└── replit.md          # Project documentation (this file)
```

### Key Components

#### SystemMonitor Class (main.cpp)
The core class that handles all monitoring functionality:

1. **System Data Collection**
   - `getTotalMemory()` - Reads total system memory
   - `getCPUUsage()` - Calculates overall CPU usage from /proc/stat
   - `getMemoryInfo()` - Gets used and available memory

2. **Process Data Collection**
   - `gatherProcesses()` - Scans /proc for all running processes
   - `getProcessName()` - Reads process name from /proc/[pid]/comm
   - `getProcessState()` - Gets process state (R, S, Z, etc.)
   - `getProcessCPU()` - Calculates per-process CPU usage
   - `getProcessMemory()` - Reads VmRSS from /proc/[pid]/status

3. **Display & UI**
   - `displayHeader()` - Shows system stats with color coding
   - `displayProcessList()` - Formatted table of top 25 processes
   - `displayControls()` - Shows available keyboard commands
   - `clearScreen()` - ANSI escape codes for screen clearing
   - `setColor()` / `resetColor()` - Terminal color formatting

4. **Interactive Features**
   - `sortProcesses()` - Sorts by CPU or memory
   - `handleKillProcess()` - Process termination with confirmation
   - `getKeyPress()` - Non-blocking keyboard input
   - Terminal raw mode for responsive controls

### Technical Implementation

#### Linux System Calls Used
- `/proc/stat` - System-wide CPU statistics
- `/proc/[pid]/stat` - Per-process CPU and state info
- `/proc/[pid]/status` - Memory usage (VmRSS)
- `/proc/[pid]/comm` - Process command name
- `sysinfo()` - System memory information
- `kill()` - Send signals to processes
- `opendir()/readdir()` - Directory traversal

#### Libraries & Headers
- Standard: `<iostream>`, `<fstream>`, `<vector>`, `<algorithm>`
- Threading: `<thread>`, `<chrono>`
- System: `<unistd.h>`, `<sys/sysinfo.h>`, `<dirent.h>`
- Terminal: `<termios.h>`, `<fcntl.h>`
- Signals: `<csignal>`, `<cstring>`

### Features Implemented

#### Real-Time Monitoring
- Auto-refresh every 2 seconds
- Live CPU usage calculation
- Dynamic memory statistics
- Process count tracking

#### Interactive Controls
| Key | Function |
|-----|----------|
| c | Sort by CPU usage |
| m | Sort by Memory usage |
| k | Kill process (with confirmation) |
| p | Pause/Resume updates |
| q | Quit program |

#### Visual Design
- Color-coded metrics (red > 80%, yellow > 50%, green normal)
- Bold headers and section dividers
- Sort indicator (▼) shows active sort column
- Status indicators ([PAUSED] when paused)
- Top 25 processes displayed

#### Error Handling
- Permission denied on kill (EPERM)
- Invalid PID handling
- Missing /proc entries
- Safe terminal mode cleanup

## Compilation & Usage

### Build Commands
```bash
make              # Compile the program
make clean        # Remove binary
make run          # Compile and run
```

### Manual Compilation
```bash
clang++ -std=c++17 -Wall -Wextra -O2 -o system_monitor main.cpp
g++ -std=c++17 -Wall -Wextra -O2 -o system_monitor main.cpp
```

### Running
```bash
./system_monitor
```

## Cross-Platform Compatibility

### Current Platform
- **Linux** (fully supported)
- Uses /proc filesystem
- Tested on Replit Linux containers

### Future Enhancements
- **Windows** support via Windows API
  - Use Pdh.h for performance data
  - Use TlHelp32.h for process enumeration
  - Conditional compilation with `#ifdef _WIN32`

## Assignment Requirements Checklist

✅ **Day 1: Design UI layout and gather system data**
- Console UI with formatted layout
- /proc/stat for CPU data
- sysinfo() for memory data

✅ **Day 2: Display process list with CPU and memory**
- Process enumeration via /proc directory
- CPU percentage calculation
- Memory usage in KB and percentage

✅ **Day 3: Implement process sorting**
- Sort by CPU usage (key: c)
- Sort by memory usage (key: m)
- Visual indicator for active sort

✅ **Day 4: Add functionality to kill processes**
- Interactive PID input
- Confirmation prompt
- Error handling with strerror()

✅ **Day 5: Implement real-time update feature**
- 2-second auto-refresh
- Pause/resume capability
- Non-blocking keyboard input

## Educational Value

This project demonstrates understanding of:
1. **Linux System Programming**: /proc filesystem, system calls
2. **C++ Programming**: Classes, STL containers, modern C++17
3. **Process Management**: CPU calculation, memory tracking, signals
4. **Terminal UI**: ANSI escape codes, raw mode, non-blocking I/O
5. **Real-Time Systems**: Periodic updates, concurrent input handling

## Deployment Notes

When downloaded and run on a local machine:
- Monitors **real system data** (not mock data)
- Works on any Linux distribution with /proc
- Requires compilation with C++17 compiler
- May need sudo for killing certain processes
- Portable single-file implementation

## License
Educational project for Capstone Assignment 3 (LSP).
