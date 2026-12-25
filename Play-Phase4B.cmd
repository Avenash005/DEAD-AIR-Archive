@echo off
setlocal
cd /d "%~dp0"
set "game=Saved\Phase4B\Stage\Windows\Main01\Binaries\Win64\Main01.exe"
if not exist "%game%" (
    powershell.exe -NoProfile -ExecutionPolicy Bypass -File Tools\Phase4B\build.ps1
    if errorlevel 1 exit /b 1
)
set "map=/Game/Line/L_Minsaram?FinalAir"
if /i "%~1"=="resume" set "map=%map%?ResumeAir"
"%game%" %map% -NoSplash -NoAnalytics -windowed -ResX=1920 -ResY=1080 -ini:Engine:[/Script/WindowsTargetPlatform.WindowsTargetSettings]:AudioNumBuffersToEnqueue=3

