@echo off
setlocal
cd /d "%~dp0"
set "game=Saved\Phase2F\LineStage\Windows\Main01\Binaries\Win64\FinalAir.exe"
if not exist "%game%" (
    powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools\Phase2H\build.ps1
    if errorlevel 1 exit /b 1
)
set "map=/Game/Line/L_Minsaram?FinalAir"
if /i "%~1"=="resume" set "map=%map%?ResumeAir"
"%game%" %map% -NoSplash -NoAnalytics -windowed -ResX=1920 -ResY=1080 -ini:Engine:[/Script/WindowsTargetPlatform.WindowsTargetSettings]:AudioNumBuffersToEnqueue=3
