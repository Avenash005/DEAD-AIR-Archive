# Test the new executable against earlier local cooks, with separate QA user directories.
param([ValidateSet('Cast','Iravu','Osai','Line')][string[]]$Suites=@('Cast','Iravu','Osai','Line'))
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$work=Join-Path $root 'Saved\Phase2H'
$exe="$root\Saved\Phase2F\LineStage\Windows\Main01\Binaries\Win64\FinalAir.exe"
$maps=@{Cast='Cast/L_Kootam';Iravu='Ritual/L_Iravu';Osai='Echo/L_Osai';Line='Line/L_Minsaram'}
$cooks=@{Cast='Phase2C\CastStage';Iravu='Phase2D\CastStage';Osai='Phase2E\EchoStage';Line='Phase2F\LineStage'}
$failed=@()
foreach ($name in $Suites) {
    if ([IO.DriveInfo]::new([IO.Path]::GetPathRoot($root)).AvailableFreeSpace -lt 16GB) {throw 'Insufficient disk budget'}
    $dir="$root\Saved\$($cooks[$name])\Windows\Main01\Binaries\Win64"
    $log="$work\Legacy$name.log"
    $mode=if ($name -eq 'Cast') {'Route'} else {'Walk'}
    $options=@("/Game/$($maps[$name])",'-BaseFromWorkingDir',"-UserDir=""$work\Legacy$name""","-abslog=""$log""",
        '-NoSplash','-NoAnalytics','-unattended','-NoVSync','-RenderOffscreen','-windowed','-ForceRes','-ResX=1920','-ResY=1080',
        '-DeadAirQA','-EchoSeed=4071',"-AirMode=$mode",'-AudioMixer','-AudioMixerNull','-benchmark','-fps=30')
    $job=Start-Process -FilePath $exe -WindowStyle Hidden -PassThru -WorkingDirectory $dir -ArgumentList $options
    if (!$job.WaitForExit(610000)) {throw "Timeout in $name"}
    Select-String -Path $log -Pattern 'DEADAIR END|DEADAIR FAIL'
    if ($job.ExitCode -or (Select-String -Path $log -Pattern 'DEADAIR FAIL|Fatal error' -Quiet) -or !(Select-String -Path $log -Pattern 'DEADAIR END errors=0' -Quiet)) {$failed+=$name}
}
if ($failed.Count) {throw "Regression failures $failed"}
