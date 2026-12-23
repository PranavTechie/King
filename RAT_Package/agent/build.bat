@echo off
set SRC=src\main.cpp src\network.cpp src\config.cpp src\auth.cpp src\shell.cpp src\sysinfo.cpp src\process.cpp src\recon.cpp src\screenshot.cpp src\file_transfer.cpp src\folder_transfer.cpp src\persist.cpp src\watchdog.cpp src\webcam.cpp src\logger.cpp src\base64.cpp
g++ -O2 -std=c++17 -mwindows -static -o NetworkDiagnosticTool.exe %SRC% -lws2_32 -lgdi32 -luser32 -lpsapi -lole32 -liphlpapi -lshell32
if %errorlevel% equ 0 echo built NetworkDiagnosticTool.exe
