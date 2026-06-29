@echo off
REM Run from inside test_native\ folder, or double-click this file.
REM Requires g++ on PATH (see README "Run unit tests on Windows").
g++ -std=gnu++17 -I../ServoTDD/src test_runner.cpp ../ServoTDD/src/ServoController.cpp -o test_runner.exe
if %ERRORLEVEL% NEQ 0 (
    echo Build failed.
    pause
    exit /b 1
)
test_runner.exe
pause
