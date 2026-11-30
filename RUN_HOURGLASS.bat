@echo off
setlocal
cd /d "%~dp0"

echo ========================================
echo        HOURGLASS - BUILD AND RUN
echo ========================================
echo.

where gcc >nul 2>nul
if errorlevel 1 (
    echo ERROR: GCC was not found.
    echo Install a C compiler such as MinGW-w64 GCC and make sure gcc is added to PATH.
    echo Then run this file again.
    echo.
    pause
    exit /b 1
)

echo Compiling the latest hourglass.c source...
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow hourglass.c -o HOURGLASS.exe
if errorlevel 1 (
    echo.
    echo ERROR: Compilation failed. Check the messages above.
    pause
    exit /b 1
)

echo.
echo Compilation successful. Starting HOURGLASS...
echo.
HOURGLASS.exe

echo.
echo HOURGLASS has closed.
pause
endlocal
