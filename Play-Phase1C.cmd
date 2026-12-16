@echo off
setlocal
cd /d "%~dp0"
if not exist "Binaries\Win64\UnrealEditor-Main01.dll" (
    call "D:\Unreal Engine Properties\UE_5.9\Engine\Build\BatchFiles\Build.bat" Main01Editor Win64 Development "-Project=%~dp0Main01.uproject" -WaitMutex -NoHotReloadFromIDE -MaxParallelActions=1 -NoXGE
    if errorlevel 1 exit /b 1
)
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0Tools\Phase1C\launch.ps1" -Mode Play
exit /b %ERRORLEVEL%
