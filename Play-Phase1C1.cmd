@echo off
cd /d "%~dp0"
powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools\Phase1C1\launch.ps1 -Mode Play
if errorlevel 1 pause
