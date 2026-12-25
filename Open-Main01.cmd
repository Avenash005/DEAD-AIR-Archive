@echo off
setlocal
echo Launching the original D:\Main01 project in Unreal Engine 5.9 with local MCP on port 8765.
"C:\Python314\python.exe" -I "%~dp0open_main01.py" --open
if errorlevel 1 pause
