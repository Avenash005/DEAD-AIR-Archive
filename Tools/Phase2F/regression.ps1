param([ValidateSet('Prototype','Cast','Iravu','Osai')][string[]]$Suites=@('Prototype','Cast','Iravu','Osai'))
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$engine=$env:DEADAIR_UE_ROOT
if (!$engine) {$engine='D:\Unreal Engine Properties\UE_5.9'}
$editor=Join-Path $engine 'Engine\Binaries\Win64\UnrealEditor.exe'
$maps=@{Prototype='Phase1C1/L_Monsoon';Cast='Cast/L_Kootam';Iravu='Ritual/L_Iravu';Osai='Echo/L_Osai'}
foreach($name in $Suites) {
    if ([IO.DriveInfo]::new([IO.Path]::GetPathRoot($root)).AvailableFreeSpace -lt 15.35GB) {throw 'Disk budget'}
    $mode=if ($name -in 'Iravu','Osai') {'Walk'} else {'Route'}
    $log="$root\Saved\Phase2F\$name.log"
    $argsList=@(('"{0}\Main01.uproject"' -f $root),"/Game/$($maps[$name])",'-game','-NoLiveCoding','-NoP4','-NoAnalytics','-NoXGEController',
        '-NoZenLoader','-NoSplash','-DDC=(EnginePak=InstalledEnginePak,Local)',('-LocalDataCachePath="{0}\DerivedDataCache"' -f $root),
        '-ModelContextProtocolPort=18766','-unattended','-RenderOffscreen','-windowed','-ResX=1920','-ResY=1080','-ForceRes','-NoVSync',
        '-ExecCmds="t.MaxFPS 0,r.VSync 0"','-AudioMixer','-AudioMixerNull','-DeadAirQA',"-AirMode=$mode",'-EchoSeed=1998',('-abslog="{0}"' -f $log))
    $job=Start-Process -FilePath $editor -ArgumentList $argsList -WorkingDirectory $root -WindowStyle Hidden -PassThru
    Write-Output "$name PID $($job.Id)"
    if (!$job.WaitForExit(620000)) {throw "Timeout in $name"}
    Select-String -Path $log -Pattern 'DEADAIR END|DEADAIR FAIL'
    if ($job.ExitCode -or (Select-String -Path $log -Pattern 'DEADAIR FAIL|Fatal error' -Quiet) -or !(Select-String -Path $log -Pattern 'DEADAIR END errors=0' -Quiet)) {throw "Check $log"}
}
