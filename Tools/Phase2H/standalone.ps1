param([ValidateSet('Walk','Recall','Recover','Probe','Take','Study','Test')][string]$Mode='Walk',[int]$Seed=4071,[int]$Beat=217,[switch]$FullFilm)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$work=Join-Path $root 'Saved\Phase2H'
$stage=Join-Path $root 'Saved\Phase2F\LineStage\Windows\Main01'
$null=New-Item -ItemType Directory -Force -Path $work
$null=New-Item -ItemType Directory -Force -Path "$stage\Saved\Phase2H\Shots"
if ([IO.DriveInfo]::new([IO.Path]::GetPathRoot($root)).AvailableFreeSpace -lt 17.4GB) {throw 'Reserve plus capture budget required'}
$exe=Join-Path $stage 'Binaries\Win64\FinalAir.exe'
$log=Join-Path $work "Standalone$Mode.log"
if ($Mode -eq 'Recall') { $log=Join-Path $work "StandaloneRecall$Beat.log" }
$map='/Game/Line/L_Minsaram?FinalAir'
if ($Mode -in 'Recover','Recall') { $map+='?ResumeAir' }
$options=@($map,'-ini:Engine:[/Script/WindowsTargetPlatform.WindowsTargetSettings]:AudioNumBuffersToEnqueue=3','-NoSplash','-NoAnalytics','-unattended','-RenderOffscreen','-windowed',
    '-NoVSync','-ForceRes','-ResX=1920','-ResY=1080','-DeadAirQA',"-EchoSeed=$Seed","-AirMode=$Mode","-RecallBeat=$Beat",
    '-ExecCmds="t.MaxFPS 0,r.VSync 0"','-AudioMixer','-AudioMixerNull',"-abslog=""$log""")
if ($FullFilm) {
    if ($Mode -ne 'Walk' -or (Get-PSDrive D).Free -lt 25GB) {throw 'Need 10 GiB over reserve for full walk capture'}
    $log=Join-Path $work 'FullWalk.log'
    $null=New-Item -ItemType Directory -Force -Path "$work\Film\Saved\Phase2H\Shots"
    $options=$options[0..($options.Count-2)]+@("-abslog=""$log""",'-FullFilm',('-UserDir="{0}\Film"' -f $work),'-ini:Engine:[Audio]:UnfocusedVolumeMultiplier=1.0')
}
if ($Mode -eq 'Probe') { $options+='-benchmark','-fps=24' }
if ($Mode -eq 'Test') {
    # Isolate the previous still suite's files. Fixed steps are for assertions only.
    $options+=('-UserDir="{0}\Fixed"' -f $work),'-benchmark','-fps=30'
}
if ($Mode -eq 'Take') {
    $options+='-ini:Engine:[Audio]:UnfocusedVolumeMultiplier=1.0'
}
$monitor=$null
if ($Mode -eq 'Walk' -and !$FullFilm) {
    $monitor=Start-Process -FilePath nvidia-smi.exe -ArgumentList '--query-gpu=timestamp,memory.total,memory.used,utilization.gpu --format=csv,nounits -l 1' -WindowStyle Hidden -RedirectStandardOutput (Join-Path $work 'StandaloneWalk-gpu.csv') -PassThru
}
try {
$game=Start-Process -WindowStyle Hidden -FilePath $exe -ArgumentList $options -PassThru -WorkingDirectory (Split-Path $exe)
Write-Output "Windows $Mode PID $($game.Id)"
if (!$game.WaitForExit(850000)) { throw 'Standalone route timed out. Review the log.' }
} finally {
    if ($monitor -and !$monitor.HasExited) { $monitor.Kill(); $monitor.WaitForExit() }
}
Get-Content $log | Select-String 'DEADAIR (FAIL|END)|IRAVU (route|death|ritual|workUs)|Fatal error'
if ((Select-String -Path $log -Pattern "DEADAIR FAIL|Fatal error" -Quiet) -or $game.ExitCode -or !(Select-String -Path $log -Pattern 'DEADAIR END errors=0' -Quiet)) {throw 'Review standalone test failure.'}
