param([ValidateSet('Gallery','Presets','People','PeopleCosts','Resolution','Costs','Test','Probe','Wake','Study','Walk','Recall','Recover','Take','Inspect','LightCosts')][string]$Mode='Gallery',
      [int]$Beat=217,[int]$Picture=-1,[switch]$Before,[switch]$Fixed,[int]$Width=1920,[int]$Height=1080,[switch]$Profile)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$work="$root\Saved\Phase4B"
if ((Get-PSDrive D).Free -lt 18GB) {throw 'Reserve plus QA budget required'}
$exe="$work\Stage\Windows\Main01\Binaries\Win64\Main01.exe"
$label='After'
if ($Before) {
    $exe="$root\Saved\Phase4A\Stage\Windows\Main01\Binaries\Win64\Main01.exe"
    $label='Before'
}
$run=$Mode
$map='/Game/Line/L_Minsaram?FinalAir'
if ($Mode -eq 'Wake') {$map='/Game/Line/L_Minsaram?Wake';$run='Probe'}
if ($Mode -in 'Recall','Recover','Inspect','LightCosts') {$map+='?ResumeAir'}
if ($Picture -ge 0) {$label+="-$Picture"}
if ($Width -ne 1920 -or $Height -ne 1080) {$label+="-$Width-$Height"}
if ($Fixed) {$label+='-Fixed'}
if ($Profile) {
    if ($Before -or $Mode -ne 'Costs' -or $Fixed) {throw 'Profile requires the real-time Phase 4B Costs run'}
    $label+='-Profile'
}
$user=if ($Mode -in 'Recall','Recover') {'Walk'} else {$Mode}
if ($Mode -eq 'LightCosts') {
    if ($Before -or $Beat -notin 206,302) {throw 'Supply the new lighter or threshold checkpoint'}
    $user+=$Beat
}
$dir="$work\$label\$user"
foreach ($p in '2B','2D','2E','2F','2G','2H') {$null=New-Item -ItemType Directory -Force "$dir\Saved\Phase$p\Shots"}
$log=if ($Mode -eq 'Recall') {"$dir\Recall$Beat.log"} elseif ($Mode -eq 'Recover') {"$dir\Recover.log"} else {"$dir\run.log"}
if ($Mode -in 'Inspect','LightCosts') {
    if ($Before -or ($Mode -eq 'Inspect' -and $Picture -notin 0,1,2) -or $Beat -notin 10,300,301,302,303,105,206,209) {throw 'Provide a Phase 4B picture and review checkpoint'}
    $null=New-Item -ItemType Directory -Force "$dir\Saved\SaveGames"
    Copy-Item -LiteralPath "$work\After\Walk\Saved\SaveGames\FinalAir_Proof_$Beat.sav" -Destination "$dir\Saved\SaveGames\FinalAir_QA_$Mode.sav"
    if ($Mode -eq 'Inspect') {$log="$dir\Beat$Beat.log"}
}
$opts=@($map,'-ini:Engine:[/Script/WindowsTargetPlatform.WindowsTargetSettings]:AudioNumBuffersToEnqueue=3','-NoSplash','-NoAnalytics','-unattended','-RenderOffscreen','-windowed','-NoVSync','-ForceRes',"-ResX=$Width","-ResY=$Height",'-DeadAirQA','-EchoSeed=4071',"-AirMode=$run","-RecallBeat=$Beat",'-AudioMixer','-AudioMixerNull',"-abslog=$log","-UserDir=$dir",'-ExecCmds="t.MaxFPS 0,r.VSync 0"')
if ($Mode -eq 'Test' -and !$Before) {$opts+='-CastReel'}
if ($Picture -ge 0) {$opts+="-AirPicture=$Picture"}
if ($Profile) {$opts+='-csvGpuStats','-csvCategories=Exclusive,GPU','-csvCaptureFrames=4700'}
if ($Mode -notin 'Walk','Take','Recall','Recover','Costs','PeopleCosts','LightCosts' -or $Fixed) {$opts+='-benchmark','-fps=30'}
if ($Mode -eq 'Take') {$opts+='-ini:Engine:[Audio]:UnfocusedVolumeMultiplier=1.0'}
$monitor=$null
if ($Mode -in 'Walk','Costs','LightCosts') {
    $monitor=Start-Process -FilePath nvidia-smi.exe -ArgumentList '--query-gpu=timestamp,memory.total,memory.used,utilization.gpu --format=csv,nounits -l 1' -WindowStyle Hidden -RedirectStandardOutput "$dir\gpu.csv" -PassThru
}
try {
    $job=Start-Process -FilePath $exe -WindowStyle Hidden -WorkingDirectory (Split-Path $exe) -PassThru -ArgumentList $opts
    if (!$job.WaitForExit(900000)) {throw "Timeout $Mode"}
} finally {
    if ($monitor -and !$monitor.HasExited) {$monitor.Kill();$monitor.WaitForExit()}
}
Select-String -Path $log -Pattern 'DEADAIR (END|FAIL)|IRAVU route|SIGNAL panels'
if ($job.ExitCode -or (Select-String -Path $log -Pattern 'DEADAIR FAIL|Fatal error|Failed to load /Game/|LogLinker: Error|Failed to compile Material|Assertion failed' -Quiet) -or !(Select-String -Path $log -Pattern 'DEADAIR END errors=0' -Quiet)) {throw "Review $log"}
if (!$Before -and !(Select-String -Path $log -Pattern 'SIGNAL panels=[1-9]' -Quiet)) {throw 'Missing Phase 4B materials'}
if ($Mode -eq 'Walk') {(Get-FileHash $exe).Hash | Set-Content "$dir\sha256.txt" -Encoding Ascii}

