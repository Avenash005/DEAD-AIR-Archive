# Independent stage and file writer. Retain the Line stage and its saves.
param([switch]$CodeOnly)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$engine=$env:DEADAIR_UE_ROOT
if (!$engine) {$engine='D:\Unreal Engine Properties\UE_5.9'}
$work=Join-Path $root 'Saved\Phase4B'
$null=New-Item -ItemType Directory -Force $work
$disk=[IO.DriveInfo]::new([IO.Path]::GetPathRoot($root))
if ($disk.AvailableFreeSpace -lt 20GB) {throw 'Reserve plus build space required'}
$exe="$work\Stage\Windows\Main01\Binaries\Win64\Main01.exe"
if (Get-Process Main01 -ErrorAction SilentlyContinue | Where-Object {$_.Path -eq $exe}) {throw 'Close Phase 4B before updating'}
if ($CodeOnly) {
    if (!(Test-Path $exe)) {throw 'Run the full build first'}
    & "$engine\Engine\Build\BatchFiles\Build.bat" Main01 Win64 Development "-Project=$root\Main01.uproject" -WaitMutex -NoHotReloadFromIDE -NoXGE -MaxParallelActions=4
    if ($LASTEXITCODE) {throw 'Build failed'}
    Copy-Item -LiteralPath "$root\Binaries\Win64\Main01.exe" -Destination $exe
} else {
    $log="$work\Package.log"
    $opt=@('BuildCookRun',('-project="{0}\Main01.uproject"' -f $root),'-noP4','-unattended','-NoCompileEditor','-SkipBuildEditor',
        '-platform=Win64','-clientconfig=Development','-build','-cook','-map=/Game/Line/L_Minsaram','-stage','-pak',
        ('-stagingdirectory="{0}\Stage"' -f $work),'-NoXGE','-UbtArgs=-MaxParallelActions=4',
        ('-CookOutputDir="{0}\FileCook\Windows"' -f $work),
        ('-AdditionalCookerOptions="-CookDir={0}\Content\Signal4A -SkipZenStore -DDC=(EnginePak=InstalledEnginePak,Local) -LocalDataCachePath={0}\DerivedDataCache -ExitTimeout=2100 -NoXGEController -ModelContextProtocolPort=18767 -corelimit=12"' -f $root))
    $job=Start-Process -FilePath "$engine\Engine\Build\BatchFiles\RunUAT.bat" -ArgumentList $opt -WorkingDirectory $root -WindowStyle Hidden -PassThru -RedirectStandardOutput $log -RedirectStandardError "$work\Package-err.log"
    while (!$job.WaitForExit(3000)) {
        if ($disk.AvailableFreeSpace -lt 16GB) {
            taskkill.exe /PID $job.Id /T /F
            throw 'Reached storage guard'
        }
    }
    Get-Content $log -Tail 10
    if ($job.ExitCode -or !(Select-String -Path $log -SimpleMatch 'BUILD SUCCESSFUL' -Quiet) -or (Select-String -Path $log -Pattern 'Failed to compile Material|Shader error' -Quiet)) {throw 'Check Package.log'}
}
if ((Get-FileHash $exe).Hash -ne (Get-FileHash "$root\Binaries\Win64\Main01.exe").Hash) {throw 'Check executable'}
Get-FileHash $exe

