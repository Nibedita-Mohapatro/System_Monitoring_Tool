# System Monitor Tool

A cross-platform C++ console-based system monitor that displays real-time process information, CPU/memory usage, with sorting and process management capabilities similar to the 'top' command.

## Features

### Day 1: UI Layout & System Data Gathering
- ✅ Console-based UI with formatted display layout
- ✅ Real-time system data gathering using /proc filesystem (Linux)
- ✅ CPU usage monitoring
- ✅ Memory statistics (total, used, available)

### Day 2: Process List Display
- ✅ Process list retrieval with PID, name, state
- ✅ CPU percentage per process
- ✅ Memory usage per process (KB and percentage)
- ✅ Color-coded output for better readability

### Day 3: Process Sorting
- ✅ Sort by CPU usage (press 'c')
- ✅ Sort by Memory usage (press 'm')
- ✅ Visual indicators for current sort mode

### Day 4: Process Management
- ✅ Kill processes by PID (press 'k')
- ✅ Confirmation prompt before killing
- ✅ Error handling for permission issues
- ✅ Feedback on operation success/failure

### Day 5: Real-Time Updates
- ✅ Auto-refresh every 2 seconds
- ✅ Pause/Resume functionality (press 'p')
- ✅ Keyboard controls for all operations
- ✅ Clean exit handling (press 'q')

## Requirements

### Linux
- C++17 or higher compiler (g++, clang++)
- Linux operating system with /proc filesystem
- Standard libraries: unistd.h, sys/sysinfo.h, dirent.h, signal.h

### Windows (Future Enhancement)
- Windows.h, Pdh.h, TlHelp32.h for process enumeration
- Conditional compilation with #ifdef _WIN32

## Compilation

### Using Makefile (Linux)
```bash
make
```

### Manual Compilation (Linux)
```bash
clang++ -std=c++17 -Wall -Wextra -O2 -o system_monitor main.cpp
```

### Manual Compilation (g++)
```bash
g++ -std=c++17 -Wall -Wextra -O2 -o system_monitor main.cpp
```

## Usage

### Run the program
```bash
./system_monitor
```

### Keyboard Controls
- **c** - Sort by CPU usage
- **m** - Sort by Memory usage
- **k** - Kill a process (enter PID)
- **p** - Pause/Resume updates
- **q** - Quit the program

## How It Works

### System Data Collection (Linux)
1. **/proc/stat** - Overall CPU usage statistics
2. **/proc/[pid]/stat** - Per-process CPU usage
3. **/proc/[pid]/status** - Process memory usage (VmRSS)
4. **/proc/[pid]/comm** - Process name
5. **/proc/meminfo** - System memory information

### Process Monitoring
The tool reads from the `/proc` filesystem to gather:
- Process ID (PID)
- Process name
- State (R=Running, S=Sleeping, Z=Zombie, etc.)
- CPU usage percentage
- Memory usage in KB and percentage

### Real-Time Updates
- Updates every 2 seconds automatically
- Non-blocking keyboard input allows interaction while refreshing
- Pause feature stops updates while maintaining current view

### Color Coding
- **Red** - High usage (CPU > 80%, Memory > 10%)
- **Yellow** - Medium usage (CPU > 50%, Memory > 5%)
- **Green** - Normal usage
- **Cyan** - Headers and labels

## Assignment Completion

This implementation fulfills all requirements from the 5-day assignment:

✅ **Day 1**: UI layout design and system data gathering via system calls  
✅ **Day 2**: Process list display with CPU and memory usage  
✅ **Day 3**: Process sorting by CPU and memory  
✅ **Day 4**: Process killing functionality with error handling  
✅ **Day 5**: Real-time updates with configurable refresh rate  

## Platform Compatibility

**Primary Platform**: Linux (Fully Implemented)
- Ubuntu, Debian, Fedora, Replit containers
- Requires /proc filesystem
- Complete functionality: all features working

**Windows**: Structure Ready for Future Implementation
- Conditional compilation framework prepared (#ifdef _WIN32)
- Windows API integration points identified:
  - Pdh.h for CPU/memory metrics
  - TlHelp32.h for process enumeration  
  - Windows Console API for terminal control
- Requires additional development to complete

**Note**: This is a **Linux System Programming (LSP)** assignment. The Linux implementation is complete and production-ready. Windows support would be a future enhancement beyond the assignment scope.

## Error Handling

- Permission denied when killing processes (EPERM)
- Invalid PID handling
- Missing /proc entries for short-lived processes
- Safe cleanup on program exit

## Download & Deployment

### For Linux Users
When you download this application to your Linux machine:

1. Ensure you have a C++ compiler installed (g++ or clang++)
   ```bash
   sudo apt install build-essential  # Ubuntu/Debian
   sudo yum install gcc-c++          # Fedora/RHEL
   ```
2. Compile using the commands in the Compilation section
3. Run the executable: `./system_monitor`
4. The tool will monitor **real system data** from your machine
5. No mock data - all metrics are live from your OS

### For Windows Users
This LSP (Linux System Programming) assignment focuses on Linux implementation. To run on Windows:
- Use WSL (Windows Subsystem for Linux) - Recommended
- Or wait for future Windows native implementation
- All assignment requirements are met on Linux platform

## License

Educational project for Capstone Assignment 3.
