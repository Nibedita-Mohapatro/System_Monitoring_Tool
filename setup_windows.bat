@echo off
REM System Monitor - Windows Setup Script
REM This script helps automate the setup process for Windows

echo ============================================================
echo    System Monitor - Windows Setup Wizard
echo ============================================================
echo.

REM Check if running as administrator
net session >nul 2>&1
if %errorLevel% NEQ 0 (
    echo [ERROR] This script requires Administrator privileges!
    echo.
    echo Please right-click this file and select "Run as administrator"
    echo.
    pause
    exit /b 1
)

echo [OK] Running with Administrator privileges
echo.

REM Check Windows version
for /f "tokens=4-5 delims=. " %%i in ('ver') do set VERSION=%%i.%%j
echo Detected Windows version: %VERSION%
echo.

REM Check if WSL is already installed
wsl --status >nul 2>&1
if %errorLevel% EQU 0 (
    echo [OK] WSL is already installed!
    echo.
    goto :WSL_INSTALLED
)

echo [INFO] WSL is not installed. Installing now...
echo This will take a few minutes and require a restart.
echo.

choice /C YN /M "Do you want to install WSL now"
if errorlevel 2 goto :CANCELLED
if errorlevel 1 goto :INSTALL_WSL

:INSTALL_WSL
echo.
echo Installing WSL with Ubuntu...
echo.
wsl --install -d Ubuntu

if %errorLevel% NEQ 0 (
    echo.
    echo [ERROR] WSL installation failed!
    echo Please install manually:
    echo 1. Open PowerShell as Administrator
    echo 2. Run: wsl --install
    echo.
    pause
    exit /b 1
)

echo.
echo ============================================================
echo WSL Installation Complete!
echo ============================================================
echo.
echo NEXT STEPS:
echo 1. RESTART your computer now
echo 2. After restart, Ubuntu will open automatically
echo 3. Create a username and password when prompted
echo 4. Run "setup_wsl.bat" to continue the setup
echo.
echo Creating desktop shortcut for next step...

REM Create a batch file for post-restart setup
echo @echo off > "%~dp0setup_after_restart.bat"
echo echo Running post-restart setup... >> "%~dp0setup_after_restart.bat"
echo echo. >> "%~dp0setup_after_restart.bat"
echo echo Please complete Ubuntu setup if not done: >> "%~dp0setup_after_restart.bat"
echo echo 1. Ubuntu should have opened automatically >> "%~dp0setup_after_restart.bat"
echo echo 2. Create username and password >> "%~dp0setup_after_restart.bat"
echo echo 3. Then run setup_wsl.bat >> "%~dp0setup_after_restart.bat"
echo echo. >> "%~dp0setup_after_restart.bat"
echo pause >> "%~dp0setup_after_restart.bat"

echo.
choice /C YN /M "Restart computer now"
if errorlevel 2 goto :MANUAL_RESTART
if errorlevel 1 shutdown /r /t 30 /c "Restarting for WSL installation. Save your work!"

:MANUAL_RESTART
echo.
echo Please restart your computer manually, then run "setup_wsl.bat"
pause
exit /b 0

:WSL_INSTALLED
echo Checking WSL status...
wsl --list --verbose
echo.
echo ============================================================
echo WSL is installed! Ready for the next step.
echo ============================================================
echo.
echo Run "setup_wsl.bat" to set up the development environment
echo inside WSL and compile the System Monitor.
echo.
pause
exit /b 0

:CANCELLED
echo.
echo Setup cancelled by user.
echo.
pause
exit /b 0
