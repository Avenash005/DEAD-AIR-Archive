# Incremental Win64 Development build for the Line map.
param([switch]$ReuseCook)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$engine=$env:DEADAIR_UE_ROOT
if (!$engine) {$engine='D:\Unreal Engine Properties\UE_5.9'}
$work=Join-Path $root 'Saved\Phase2F'
$null=New-Item -ItemType Directory -Force $work
$disk=[IO.DriveInfo]::new([IO.Path]::GetPathRoot($root))
$minimum=if ($ReuseCook) {15.95GB} else {17GB}
if ($disk.AvailableFreeSpace -lt $minimum) {throw 'Insufficient space for a bounded package probe'}
if ($ReuseCook -and !(Test-Path -LiteralPath "$root\Saved\Cooked\Windows\Main01\Metadata\DevelopmentAssetRegistry.bin")) {throw 'Run the full cook once first'}
$cook=if ($ReuseCook) {'-skipcook'} else {'-cook'}
$target='/Game/Line/L_Minsaram'
$build='-build'
$stage='LineStage'
$prefix='LineUAT'
$log=Join-Path $work "$prefix.log"
$opt=@('BuildCookRun',"-project=`"$root\Main01.uproject`"",'-noP4','-unattended','-NoCompileEditor','-SkipBuildEditor',
  '-platform=Win64','-clientconfig=Development',$build,'-iterate',$cook,"-map=$target",'-stage','-pak',
  "-stagingdirectory=`"$work\$stage`"",'-NoXGE','-UbtArgs=-MaxParallelActions=2',
  '-AdditionalCookerOptions="-ExitTimeout=890 -NoXGEController -ModelContextProtocolPort=8765 -corelimit=6"')
$job=Start-Process -FilePath "$engine\Engine\Build\BatchFiles\RunUAT.bat" -ArgumentList $opt -WorkingDirectory $root -WindowStyle Hidden -PassThru -RedirectStandardOutput $log -RedirectStandardError "$work\$prefix-err.log"
Write-Output "UAT PID $($job.Id)"
$stop=(Get-Date).AddMinutes(16)
while (!$job.WaitForExit(3000)) {
    if ($disk.AvailableFreeSpace -lt 15.4GB -or (Get-Date) -gt $stop) {
        # Only the new UAT job and its own children.
        taskkill.exe /PID $job.Id /T /F
        throw 'Stopped package probe at resource limit'
    }
}
Get-Content $log -Tail 12
if (!(Select-String -Path $log -SimpleMatch 'BUILD SUCCESSFUL' -Quiet)) {throw 'BuildCookRun failed. Review LineUAT.log'}
exit $job.ExitCode
