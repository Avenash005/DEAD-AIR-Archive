# Keep the original executable alongside the updated target. Both read the unchanged Line cook.
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$engine=$env:DEADAIR_UE_ROOT
if (!$engine) { $engine='D:\Unreal Engine Properties\UE_5.9' }
if ([IO.DriveInfo]::new([IO.Path]::GetPathRoot($root)).AvailableFreeSpace -lt 18GB) {throw 'Need 3 GiB above reserve to build'}
$stage="$root\Saved\Phase2F\LineStage\Windows\Main01"
if (!(Test-Path "$stage\Content\Paks\*pak")) {throw 'Missing Line cook. Run Tools\Phase2F\retry.ps1 -LocalCook first.'}
$null=New-Item -ItemType Directory -Force "$root\Saved\Phase2H"
& "$engine\Engine\Build\BatchFiles\Build.bat" Main01 Win64 Development "-Project=$root\Main01.uproject" -WaitMutex -NoHotReloadFromIDE -NoXGE -MaxParallelActions=4
if ($LASTEXITCODE) {throw 'Development build failed'}
if (Get-Process FinalAir -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq "$stage\Binaries\Win64\FinalAir.exe" }) {
    throw 'Close the Phase 2H game before replacing the staged executable.'
}
Copy-Item -LiteralPath "$root\Binaries\Win64\Main01.exe" -Destination "$stage\Binaries\Win64\FinalAir.exe"
if ((Get-FileHash "$stage\Binaries\Win64\FinalAir.exe").Hash -ne (Get-FileHash "$root\Binaries\Win64\Main01.exe").Hash) {throw 'Copy mismatch'}
