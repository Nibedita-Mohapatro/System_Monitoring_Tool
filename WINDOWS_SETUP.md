# Running System Monitor on Windows

This guide explains how to download the project from Replit and run it on your Windows machine.

## Step 1: Download the Project from Replit

### Option A: Download Individual Files
1. In Replit, click on any file in the file tree (left sidebar)
2. Right-click the file → Select "Download"
3. Download these files:
   - `main.cpp`
   - `Makefile`
   - `README.md`

### Option B: Download Entire Folder (Explorer/Staff Users)
1. Click on the folder icon in Replit
2. Select "Download folder"
3. Extract the ZIP file on your computer

### Option C: Use Git Clone (If Available)
1. Open Command Prompt or PowerShell on Windows
2. Navigate to where you want to save the project
3. Run: `git clone <your-replit-git-url>`

## Step 2: Choose Your Approach

Since this is a **Linux-specific application** (it uses `/proc` filesystem), you have two options on Windows:

---

## ✅ RECOMMENDED: Option 1 - Use WSL (Windows Subsystem for Linux)

This is the **easiest and best** way to run Linux programs on Windows.

### Install WSL (One-time setup)

1. **Open PowerShell as Administrator**
   - Press `Windows + X`
   - Select "Windows PowerShell (Admin)" or "Terminal (Admin)"

2. **Install WSL with Ubuntu**
   ```powershell
   wsl --install
   ```

3. **Restart your computer** when prompted

4. **Set up Ubuntu**
   - After restart, Ubuntu will open automatically
   - Create a username and password when asked
   - Remember this password - you'll need it for `sudo` commands

### Install C++ Compiler in WSL

1. **Open Ubuntu** (search "Ubuntu" in Windows Start menu)

2. **Update package list**
   ```bash
   sudo apt update
   ```

3. **Install build tools**
   ```bash
   sudo apt install build-essential
   ```

### Copy Files to WSL

1. **Your Windows files are accessible in WSL at `/mnt/c/`**
   - If you downloaded to `C:\Users\YourName\Downloads\system_monitor\`
   - In WSL, navigate to: `/mnt/c/Users/YourName/Downloads/system_monitor/`

2. **Navigate to your project folder**
   ```bash
   cd /mnt/c/Users/YourName/Downloads/system_monitor
   ```

   Or **copy files to WSL home directory** (recommended):
   ```bash
   mkdir ~/system_monitor
   cp /mnt/c/Users/YourName/Downloads/system_monitor/* ~/system_monitor/
   cd ~/system_monitor
   ```

### Compile and Run

1. **Compile the program**
   ```bash
   make
   ```
   
   Or manually:
   ```bash
   g++ -std=c++17 -Wall -Wextra -O2 -o system_monitor main.cpp
   ```

2. **Run the system monitor**
   ```bash
   ./system_monitor
   ```

3. **You should see the real-time system monitor!**
   - Press `c` to sort by CPU
   - Press `m` to sort by Memory
   - Press `k` to kill a process
   - Press `p` to pause/resume
   - Press `q` to quit

---

## Option 2 - Native Windows Version (Requires Code Modification)

To run natively on Windows without WSL, the code needs to be modified to use Windows APIs instead of Linux `/proc` filesystem.

### Required Changes (Advanced)

The current code uses Linux-specific features that need Windows equivalents:

| Linux Feature | Windows Equivalent |
|---------------|-------------------|
| `/proc/stat` | Performance Data Helper (PDH) API |
| `/proc/[pid]/stat` | `CreateToolhelp32Snapshot()` |
| `/proc/meminfo` | `GlobalMemoryStatusEx()` |
| `kill()` signal | `TerminateProcess()` |
| `termios.h` (terminal) | Windows Console API |

### Windows Implementation Skeleton

If you want to implement Windows support, here's the structure:

```cpp
#ifdef _WIN32
    // Windows includes
    #include <windows.h>
    #include <pdh.h>
    #include <tlhelp32.h>
    #include <psapi.h>
#else
    // Linux includes (current code)
    #include <unistd.h>
    #include <sys/sysinfo.h>
    // ... etc
#endif

// Then in each function:
double SystemMonitor::getCPUUsage() {
    #ifdef _WIN32
        // Use PDH API for Windows
        // PDH code here...
    #else
        // Current Linux implementation
        // /proc/stat code here...
    #endif
}
```

This would require significant additional development and is beyond the scope of the LSP (Linux System Programming) assignment.

---

## Troubleshooting

### WSL Installation Issues

**Problem**: `wsl --install` fails
- **Solution**: Make sure you're running PowerShell as Administrator
- Enable virtualization in BIOS if needed
- Windows 10 version 2004 or higher required

**Problem**: Ubuntu doesn't start
- **Solution**: Open Command Prompt and run: `wsl --set-default-version 1`

### Compilation Issues

**Problem**: `make: command not found`
- **Solution**: Use the manual compilation command instead:
  ```bash
  g++ -std=c++17 -Wall -Wextra -O2 -o system_monitor main.cpp
  ```

**Problem**: Permission denied when running `./system_monitor`
- **Solution**: Make the file executable:
  ```bash
  chmod +x system_monitor
  ```

**Problem**: Can't kill processes with `k` command
- **Solution**: Some processes require sudo:
  ```bash
  sudo ./system_monitor
  ```

---

## Summary

**For Windows Users:**
1. ✅ **Use WSL** - Easy, works perfectly, monitors real Linux subsystem data
2. ⚠️ **Native Windows** - Requires significant code modifications

**Recommended Path:**
1. Install WSL + Ubuntu (one-time, 10 minutes)
2. Download project files from Replit
3. Copy to WSL
4. Compile with `make`
5. Run with `./system_monitor`
6. See real-time monitoring of your system!

---

## What Data Will You See?

When running in WSL:
- **Real CPU usage** from your Windows machine (as seen by Linux subsystem)
- **Real memory usage** from WSL environment
- **Real processes** running in WSL/Ubuntu
- **Live updates** every 2 seconds

The monitor shows **real system data**, not mock data!

---

## Video Tutorial Resources

Search YouTube for:
- "How to install WSL on Windows"
- "Running Linux programs on Windows with WSL"
- "WSL Ubuntu setup tutorial"

---

## Questions?

If you encounter issues:
1. Make sure WSL is installed correctly
2. Verify g++ is installed: `g++ --version`
3. Check file permissions: `ls -l main.cpp`
4. Try manual compilation instead of make

Happy monitoring! 🚀
