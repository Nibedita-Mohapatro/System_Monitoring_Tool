@echo off
REM System Monitor - WSL Environment Setup
REM This script runs after WSL is installed and sets up the development environment

echo ============================================================
echo    System Monitor - WSL Environment Setup
echo ============================================================
echo.

REM Check if WSL is installed
wsl --status >nul 2>&1
if %errorLevel% NEQ 0 (
    echo [ERROR] WSL is not installed!
    echo Please run "setup_windows.bat" first.
    echo.
    pause
    exit /b 1
)

echo [OK] WSL is installed
echo.

REM Get the current directory path in Windows format
set "WIN_PATH=%~dp0"
set "WIN_PATH=%WIN_PATH:~0,-1%"

REM Convert Windows path to WSL path
REM C:\Users\Name\folder -> /mnt/c/Users/Name/folder
set "WSL_PATH=%WIN_PATH:\=/%"
set "WSL_PATH=%WSL_PATH::=%"
set "DRIVE_LETTER=%WSL_PATH:~0,1%"

REM Convert to lowercase for drive letter
for %%L in (A B C D E F G H I J K L M N O P Q R S T U V W X Y Z) do (
    call set "WSL_PATH=%%WSL_PATH:%%L=%%L%%"
)

set "WSL_PATH=/mnt/%DRIVE_LETTER%%WSL_PATH:~1%"

echo Project location: %WIN_PATH%
echo WSL path: %WSL_PATH%
echo.

echo ============================================================
echo Setting up C++ development environment in WSL...
echo ============================================================
echo.

REM Create and run the setup script inside WSL
echo Creating setup script...

wsl bash -c "cat > /tmp/system_monitor_setup.sh << 'SCRIPT_EOF'
#!/bin/bash
set -e

echo '============================================================'
echo '   Installing C++ Build Tools'
echo '============================================================'
echo ''

# Update package list
echo 'Updating package list...'
sudo apt update -qq

# Install build-essential
echo 'Installing build-essential (g++, make, etc.)...'
sudo apt install -y build-essential

echo ''
echo '[OK] Build tools installed successfully!'
echo ''

# Check versions
echo 'Installed versions:'
g++ --version | head -n 1
make --version | head -n 1

echo ''
echo '============================================================'
echo '   Setting up System Monitor project'
echo '============================================================'
echo ''

# Create project directory in WSL home
mkdir -p ~/system_monitor
cd ~/system_monitor

# Copy files from Windows directory
echo 'Copying project files...'
cp '$WSL_PATH'/main.cpp . 2>/dev/null || echo 'Warning: main.cpp not found'
cp '$WSL_PATH'/Makefile . 2>/dev/null || echo 'Warning: Makefile not found'
cp '$WSL_PATH'/README.md . 2>/dev/null || true

# List files
echo ''
echo 'Project files in ~/system_monitor:'
ls -lh

echo ''
echo '============================================================'
echo '   Compiling System Monitor'
echo '============================================================'
echo ''

# Compile the project
if [ -f main.cpp ]; then
    echo 'Compiling...'
    g++ -std=c++17 -Wall -Wextra -O2 -o system_monitor main.cpp
    
    if [ -f system_monitor ]; then
        echo ''
        echo '[SUCCESS] Compilation successful!'
        echo ''
        echo 'System Monitor is ready to run!'
        echo ''
        echo 'To run the system monitor:'
        echo '1. Open Ubuntu (WSL) from Start menu'
        echo '2. Navigate to project: cd ~/system_monitor'
        echo '3. Run: ./system_monitor'
        echo ''
        echo 'Or run: run_monitor.bat from Windows'
        echo ''
        
        # Make it executable
        chmod +x system_monitor
        
        # Create a quick launch script
        cat > ~/run_system_monitor.sh << 'LAUNCH_EOF'
#!/bin/bash
cd ~/system_monitor
./system_monitor
LAUNCH_EOF
        chmod +x ~/run_system_monitor.sh
        
        echo 'Created quick launch script: ~/run_system_monitor.sh'
    else
        echo '[ERROR] Compilation failed!'
        exit 1
    fi
else
    echo '[ERROR] main.cpp not found!'
    echo 'Please make sure main.cpp is in the same folder as this script.'
    exit 1
fi

SCRIPT_EOF
"

echo Running setup inside WSL...
echo.
wsl bash /tmp/system_monitor_setup.sh

if %errorLevel% EQU 0 (
    echo.
    echo ============================================================
    echo    Setup Complete!
    echo ============================================================
    echo.
    echo The System Monitor has been compiled successfully!
    echo.
    echo TO RUN THE SYSTEM MONITOR:
    echo.
    echo Option 1: Double-click "run_monitor.bat"
    echo Option 2: Open Ubuntu and run: cd ~/system_monitor ^&^& ./system_monitor
    echo.
    echo CONTROLS:
    echo   [c] Sort by CPU
    echo   [m] Sort by Memory
    echo   [k] Kill process
    echo   [p] Pause/Resume
    echo   [q] Quit
    echo.
) else (
    echo.
    echo [ERROR] Setup failed!
    echo Please check the error messages above.
    echo.
)

pause
exit /b %errorLevel%
