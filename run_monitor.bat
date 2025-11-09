@echo off
REM System Monitor - Quick Launch Script
REM Run the System Monitor application in WSL

echo Starting System Monitor...
echo.
echo Controls:
echo   [c] Sort by CPU
echo   [m] Sort by Memory
echo   [k] Kill process
echo   [p] Pause/Resume
echo   [q] Quit
echo.
echo ============================================================
echo.

REM Run the system monitor in WSL
wsl bash -c "cd ~/system_monitor && ./system_monitor"

if %errorLevel% NEQ 0 (
    echo.
    echo [ERROR] Failed to run System Monitor
    echo.
    echo Possible reasons:
    echo 1. WSL is not installed - Run "setup_windows.bat"
    echo 2. Project not set up - Run "setup_wsl.bat"
    echo 3. Compilation failed - Check error messages
    echo.
    pause
)

exit /b %errorLevel%
