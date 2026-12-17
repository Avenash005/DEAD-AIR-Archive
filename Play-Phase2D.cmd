@echo off
cd /d "%~dp0"
if /i "%~1"=="standalone" (
    if not exist "Saved\Phase2D\CastStage\Windows\Main01\Binaries\Win64\Main01.exe" (
        echo No local Phase 2D stage. Run Tools\Phase2D\retry.ps1 or launch without the standalone option.
        exit /b 1
    )
    "Saved\Phase2D\CastStage\Windows\Main01\Binaries\Win64\Main01.exe" /Game/Ritual/L_Iravu -NoSplash -NoAnalytics -windowed -ResX=1920 -ResY=1080
    exit /b
)
powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools\Phase2D\launch.ps1 Play
if errorlevel 1 pause
