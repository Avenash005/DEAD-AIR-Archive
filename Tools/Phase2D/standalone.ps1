param([ValidateSet('Walk','Route','Recover')][string]$Mode='Walk')
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$work=Join-Path $root 'Saved\Phase2D'
$exe=Join-Path $work 'CastStage\Windows\Main01\Binaries\Win64\Main01.exe'
$log=Join-Path $work "Standalone$Mode.log"
$map='/Game/Ritual/L_Iravu'
if ($Mode -eq 'Recover') { $map+='?ResumeAir' }
$options=@($map,'-NoSplash','-NoAnalytics','-unattended','-RenderOffscreen','-windowed',
    '-NoVSync','-ForceRes','-ResX=1920','-ResY=1080','-DeadAirQA',"-AirMode=$Mode",
    '-ExecCmds="t.MaxFPS 0,r.VSync 0"','-AudioMixer','-AudioMixerNull',"-abslog=""$log""")
$game=Start-Process -WindowStyle Hidden -FilePath $exe -ArgumentList $options -PassThru -WorkingDirectory (Split-Path $exe)
Write-Output "Windows $Mode PID $($game.Id)"
if (!$game.WaitForExit(270000)) { throw 'Standalone route timed out. Review the log.' }
Get-Content $log | Select-String 'DEADAIR (FAIL|END)|IRAVU (route|death|ritual|workUs)|Fatal error'
if ($game.ExitCode -or !(Select-String -Path $log -Pattern 'DEADAIR END errors=0' -Quiet)) {throw 'Review standalone test failure.'}
