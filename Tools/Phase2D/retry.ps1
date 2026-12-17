# Bounded Win64 development probe. Only use -PriorBinary with the matching Phase 2B executable.
param([switch]$PriorBinary)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$engine=$env:DEADAIR_UE_ROOT
if (!$engine) {$engine='D:\Unreal Engine Properties\UE_5.9'}
$work=Join-Path $root 'Saved\Phase2D'
$null=New-Item -ItemType Directory -Force $work
$disk=[IO.DriveInfo]::new([IO.Path]::GetPathRoot($root))
if ($disk.AvailableFreeSpace -lt 20GB) {throw 'Insufficient space for a bounded package probe'}
$target=if ($PriorBinary) {'/Game/Evening/L_Marina'} else {'/Game/Ritual/L_Iravu'}
$build=if ($PriorBinary) {'-skipbuild'} else {'-build'}
$stage=if ($PriorBinary) {'Stage'} else {'CastStage'}
$prefix=if ($PriorBinary) {'UAT'} else {'CastUAT'}
$log=Join-Path $work "$prefix.log"
$opt=@('BuildCookRun',"-project=`"$root\Main01.uproject`"",'-noP4','-unattended','-NoCompileEditor','-SkipBuildEditor',
  '-platform=Win64','-clientconfig=Development',$build,'-iterate','-cook',"-map=$target",'-stage','-pak',
  "-stagingdirectory=`"$work\$stage`"",'-NoXGE','-UbtArgs=-MaxParallelActions=2',
  '-AdditionalCookerOptions="-ExitTimeout=890 -NoXGEController -ModelContextProtocolPort=8765 -corelimit=6"')
$job=Start-Process -FilePath "$engine\Engine\Build\BatchFiles\RunUAT.bat" -ArgumentList $opt -WorkingDirectory $root -WindowStyle Hidden -PassThru -RedirectStandardOutput $log -RedirectStandardError "$work\$prefix-err.log"
Write-Output "UAT PID $($job.Id)"
$stop=(Get-Date).AddMinutes(16)
while (!$job.WaitForExit(3000)) {
    if ($disk.AvailableFreeSpace -lt 17GB -or (Get-Date) -gt $stop) {
        # Only the new UAT job and its own children.
        taskkill.exe /PID $job.Id /T /F
        throw 'Stopped package probe at resource limit'
    }
}
Get-Content $log -Tail 12
exit $job.ExitCode
