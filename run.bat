@echo off
REM --- Build the project ---
cmake --build build --config Release

REM --- Run the executable ---
cd build
chess.exe

REM --- Pause to see output ---
pause
