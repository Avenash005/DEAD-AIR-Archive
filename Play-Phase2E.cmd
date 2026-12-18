@echo off
cd /d "%~dp0"
if /i "%~1"=="standalone" (
    if not exist "Saved\Phase2E\EchoStage\Windows\Main01\Binaries\Win64\Main01.exe" (
        echo No local Phase 2E stage. Run Tools\Phase2E\retry.ps1 or launch without the standalone option.
        exit /b 1
    )
    "Saved\Phase2E\EchoStage\Windows\Main01\Binaries\Win64\Main01.exe" /Game/Echo/L_Osai -NoSplash -NoAnalytics -windowed -ResX=1920 -ResY=1080 -ini:Engine:[/Script/WindowsTargetPlatform.WindowsTargetSettings]:AudioNumBuffersToEnqueue=3
    exit /b
)
powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools\Phase2E\launch.ps1 Play
if errorlevel 1 pause
