param([ValidateSet('Walk','Recover','Study','Take')][string]$Mode='Walk',[int]$Seed=4071)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$work=Join-Path $root 'Saved\Phase2E'
$exe=Join-Path $work 'EchoStage\Windows\Main01\Binaries\Win64\Main01.exe'
$log=Join-Path $work "Standalone$Mode.log"
$map='/Game/Echo/L_Osai'
if ($Mode -eq 'Recover') { $map+='?ResumeAir' }
$options=@($map,'-ini:Engine:[/Script/WindowsTargetPlatform.WindowsTargetSettings]:AudioNumBuffersToEnqueue=3','-NoSplash','-NoAnalytics','-unattended','-RenderOffscreen','-windowed',
    '-NoVSync','-ForceRes','-ResX=1920','-ResY=1080','-DeadAirQA',"-EchoSeed=$Seed","-AirMode=$Mode",
    '-ExecCmds="t.MaxFPS 0,r.VSync 0"','-AudioMixer','-AudioMixerNull',"-abslog=""$log""")
if ($Mode -eq 'Take') {
    $disk=[IO.DriveInfo]::new([IO.Path]::GetPathRoot($root))
    if ($disk.AvailableFreeSpace -lt 17.6GB) {throw 'Insufficient reserve for the raw viewport cache'}
    $frames=Join-Path $work 'EchoStage\Windows\Main01\Saved\Phase2E\Shots'
    $null=New-Item -ItemType Directory -Force -Path $frames
    $options+='-ini:Engine:[Audio]:UnfocusedVolumeMultiplier=1.0'
}
$monitor=$null
if ($Mode -eq 'Walk') {
    $monitor=Start-Process -FilePath nvidia-smi.exe -ArgumentList '--query-gpu=timestamp,memory.total,memory.used,utilization.gpu --format=csv,nounits -l 1' -WindowStyle Hidden -RedirectStandardOutput (Join-Path $work 'StandaloneWalk-gpu.csv') -PassThru
}
try {
$game=Start-Process -WindowStyle Hidden -FilePath $exe -ArgumentList $options -PassThru -WorkingDirectory (Split-Path $exe)
Write-Output "Windows $Mode PID $($game.Id)"
if (!$game.WaitForExit(480000)) { throw 'Standalone route timed out. Review the log.' }
} finally {
    if ($monitor -and !$monitor.HasExited) { $monitor.Kill(); $monitor.WaitForExit() }
}
Get-Content $log | Select-String 'DEADAIR (FAIL|END)|IRAVU (route|death|ritual|workUs)|Fatal error'
if ($game.ExitCode -or !(Select-String -Path $log -Pattern 'DEADAIR END errors=0' -Quiet)) {throw 'Review standalone test failure.'}
