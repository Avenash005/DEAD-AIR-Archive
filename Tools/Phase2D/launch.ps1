param([ValidateSet('Author','Play','Test','Resume','Record','Route','Lab','Lineup','Bare','Recover','Walk')][string]$Mode='Play',[switch]$Baseline)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$reserve=if ($Mode -eq 'Record') {16GB} else {16GB}
if ([IO.DriveInfo]::new([IO.Path]::GetPathRoot($root)).AvailableFreeSpace -lt $reserve) {throw 'Disk budget'}
$engine=$env:DEADAIR_UE_ROOT
if (!$engine) {
    $engine=(Get-ItemProperty -Path 'HKLM:\SOFTWARE\EpicGames\Unreal Engine\5.9' -ErrorAction SilentlyContinue).InstalledDirectory
}
if (!$engine) { $engine='D:\Unreal Engine Properties\UE_5.9' }
$exe=Join-Path $engine 'Engine\Binaries\Win64\UnrealEditor.exe'
if (!(Test-Path -LiteralPath $exe)) {throw 'Set DEADAIR_UE_ROOT to the UE 5.9 installation folder.'}
if ($Mode -eq 'Play') {
    $manifest=Join-Path $root 'Binaries\Win64\UnrealEditor.modules'
    $module=$null
    if (Test-Path -LiteralPath $manifest) {
        $module=Get-Item -ErrorAction SilentlyContinue -LiteralPath (Join-Path (Split-Path $manifest) (Get-Content $manifest -Raw | ConvertFrom-Json).Modules.Main01)
    }
    if (!$module -or (Get-ChildItem "$root\Source\Main01" -File | Where-Object LastWriteTime -gt $module.LastWriteTime)) {
        & "$engine\Engine\Build\BatchFiles\Build.bat" Main01Editor Win64 Development "-Project=$root\Main01.uproject" -WaitMutex -NoHotReloadFromIDE -NoXGE -MaxParallelActions=2
        if ($LASTEXITCODE) {throw 'Editor module build failed. Check for a locked DLL.'}
    }
}
$scratch=Join-Path $root 'Saved\Phase2D'
$null=New-Item -ItemType Directory -Force -Path $scratch
$null=New-Item -ItemType Directory -Force -Path (Join-Path $scratch 'Shots')
$options=@(
    ('"{0}\Main01.uproject"' -f $root)
    '-ModelContextProtocolPort=8765','-NoLiveCoding','-NoP4','-NoAnalytics','-NoXGEController','-NoZenLoader','-NoSplash',
    '-DDC=(EnginePak=InstalledEnginePak,Local)'
    ('-LocalDataCachePath="{0}\DerivedDataCache"' -f $root)
    ('-abslog="{0}\{1}.log"' -f $scratch,$(if($Baseline){'Marina'}else{$Mode}))
)
if ($Mode -eq 'Author') {
    $options+='-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
    $options+=('-ExecutePythonScript="{0}\author.py"' -f $PSScriptRoot)
    $options+='-AgentMode','-ExitTimeout=280','-NoAutoSave','-NoRestoreOpenAssetTabs','-RenderOffscreen','-NoSound'
} else {

    if ($Baseline -and $Mode -ne 'Route') {throw 'The comparison run uses Route -Baseline'}
    $map=if ($Baseline){'/Game/Evening/L_Marina'}else{'/Game/Ritual/L_Iravu'}
    if ($Mode -in 'Lab','Lineup') { $map='/Game/Ritual/L_Five' }
    if ($Mode -in 'Resume','Recover') { $map+='?ResumeAir' }
    $options=@($options[0],$map,'-game')+$options[1..($options.Length-1)]
    $options+='-windowed','-ResX=1920','-ResY=1080','-ForceRes','-NoVSync','-ExecCmds="t.MaxFPS 0,r.VSync 0"'
    if ($Mode -ne 'Play') {
        $options+='-AgentMode','-ExitTimeout=280','-RenderOffscreen','-DeadAirQA','-AudioMixer','-AudioMixerNull'
        $options+="-AirMode=$Mode"
        if ($Mode -eq 'Record') {
            $options+='-ini:Engine:[Audio]:UnfocusedVolumeMultiplier=1.0'
        }
    }
}
$start=@{FilePath=$exe;ArgumentList=$options;WorkingDirectory=$root;PassThru=$true}
if ($Mode -ne 'Play') {$start.WindowStyle='Hidden'}
$process=Start-Process @start
Write-Output "Unreal $Mode PID $($process.Id)"
if ($Mode -ne 'Play') {
    $deadline=(Get-Date).AddMinutes(6)
    $run=if ($Baseline){'Marina'}else{$Mode}
    $samples=Join-Path $scratch "$run-gpu.csv"
    $monitor=$null
    try {
        if ($Mode -in 'Route','Test','Bare','Walk') {
            # Keep a single sampler alive to avoid launching another process every second.
            $monitor=Start-Process -FilePath nvidia-smi.exe -ArgumentList '--query-gpu=timestamp,memory.total,memory.used,utilization.gpu --format=csv,nounits -l 1' -WindowStyle Hidden -RedirectStandardOutput $samples -PassThru
        }
        while (-not $process.WaitForExit(1000)) {
            if ((Get-Date) -gt $deadline) {throw 'Review the log for a stalled test'}
        }
    } finally {
        if ($monitor -and !$monitor.HasExited) { $monitor.Kill(); $monitor.WaitForExit() }
    }
    Get-Content "$scratch\$run.log" | Select-String 'DEADAIR (FAIL|VIEW|TIMING|END)|HOME_|LogPython: Error|Fatal error|Error: Assertion failed'
    if ($process.ExitCode) {exit $process.ExitCode}
    $result=Get-Content -Raw "$root\Saved\Logs\UnrealEditor-$($process.Id).result.json" | ConvertFrom-Json
    if ($result.reason -ne 'ok' -or $result.log.errors) {throw 'Review Unreal result file and log'}
    if ($Mode -eq 'Author') {
        if (-not (Select-String -Path "$scratch\$Mode.log" -Pattern 'HOME_AUTHORED' -Quiet)) {throw 'Authoring incomplete'}
    } elseif (-not (Select-String -Path "$scratch\$run.log" -Pattern 'DEADAIR END errors=0' -Quiet)) {throw 'Gameplay verification failed'}
}
