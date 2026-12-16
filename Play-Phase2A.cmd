@echo off
cd /d "%~dp0"
powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools\Phase2A\launch.ps1 Play
if errorlevel 1 pause
