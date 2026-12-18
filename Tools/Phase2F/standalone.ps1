param([ValidateSet('Walk','Recall','Recover','Study','Take')][string]$Mode='Walk',[int]$Seed=4071,[int]$Beat=15)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$work=Join-Path $root 'Saved\Phase2F'
$exe=Join-Path $work 'LineStage\Windows\Main01\Binaries\Win64\Main01.exe'
$log=Join-Path $work "Standalone$Mode.log"
if ($Mode -eq 'Recall') { $log=Join-Path $work "StandaloneRecall$Beat.log" }
$map='/Game/Line/L_Minsaram'
if ($Mode -in 'Recover','Recall') { $map+='?ResumeAir' }
$options=@($map,'-ini:Engine:[/Script/WindowsTargetPlatform.WindowsTargetSettings]:AudioNumBuffersToEnqueue=3','-NoSplash','-NoAnalytics','-unattended','-RenderOffscreen','-windowed',
    '-NoVSync','-ForceRes','-ResX=1920','-ResY=1080','-DeadAirQA',"-EchoSeed=$Seed","-AirMode=$Mode","-RecallBeat=$Beat",
    '-ExecCmds="t.MaxFPS 0,r.VSync 0"','-AudioMixer','-AudioMixerNull',"-abslog=""$log""")
if ($Mode -eq 'Take') {
    $disk=[IO.DriveInfo]::new([IO.Path]::GetPathRoot($root))
    if ($disk.AvailableFreeSpace -lt 15.85GB) {throw 'Insufficient reserve for the raw viewport cache'}
    $frames=Join-Path $work 'LineStage\Windows\Main01\Saved\Phase2F\Shots'
    $null=New-Item -ItemType Directory -Force -Path $frames
    # Only the new raw frame directory uses lossless filesystem compression.
    if ($disk.DriveFormat -eq 'NTFS') {compact.exe /C /Q "$frames" | Out-Null}
    $options+='-ini:Engine:[Audio]:UnfocusedVolumeMultiplier=1.0'
}
$monitor=$null
if ($Mode -eq 'Walk') {
    $monitor=Start-Process -FilePath nvidia-smi.exe -ArgumentList '--query-gpu=timestamp,memory.total,memory.used,utilization.gpu --format=csv,nounits -l 1' -WindowStyle Hidden -RedirectStandardOutput (Join-Path $work 'StandaloneWalk-gpu.csv') -PassThru
}
try {
$game=Start-Process -WindowStyle Hidden -FilePath $exe -ArgumentList $options -PassThru -WorkingDirectory (Split-Path $exe)
Write-Output "Windows $Mode PID $($game.Id)"
if (!$game.WaitForExit(660000)) { throw 'Standalone route timed out. Review the log.' }
} finally {
    if ($monitor -and !$monitor.HasExited) { $monitor.Kill(); $monitor.WaitForExit() }
}
Get-Content $log | Select-String 'DEADAIR (FAIL|END)|IRAVU (route|death|ritual|workUs)|Fatal error'
if ((Select-String -Path $log -Pattern "DEADAIR FAIL|Fatal error" -Quiet) -or $game.ExitCode -or !(Select-String -Path $log -Pattern 'DEADAIR END errors=0' -Quiet)) {throw 'Review standalone test failure.'}
