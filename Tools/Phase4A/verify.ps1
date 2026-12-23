# Sequential runs keep capture and other QA processes out of timings.
param([switch]$UseWalk)
$ErrorActionPreference='Stop'
$work=Join-Path $PSScriptRoot '..\..\Saved\Phase4A'
$exe="$work\Stage\Windows\Main01\Binaries\Win64\Main01.exe"
if (!$UseWalk) { & "$PSScriptRoot\run.ps1" Walk }
if (!(Select-String -Path "$work\After\Walk\run.log" -SimpleMatch 'DEADAIR END errors=0' -Quiet)) {throw 'Review Walk'}
$failed=@()
function Invoke-Phase4AReview([string]$Mode,[int]$Beat=217,[int]$Picture=-1,[int]$Width=1920,[int]$Height=1080) {
    $case="$Mode $Beat $Picture ${Width}x$Height"
    Write-Output "Running $case"
    try {
        & "$PSScriptRoot\run.ps1" -Mode $Mode -Beat $Beat -Picture $Picture -Width $Width -Height $Height
    } catch {
        Write-Warning $_
        $script:failed+=$case
        if (Get-Process Main01 -ErrorAction SilentlyContinue | Where-Object {$_.Path -eq [IO.Path]::GetFullPath($exe)}) {throw}
    }
}
Invoke-Phase4AReview Costs
foreach ($beat in 302,206) { Invoke-Phase4AReview LightCosts $beat }
foreach ($picture in 1,0,2) { Invoke-Phase4AReview Inspect 10 $picture }
Invoke-Phase4AReview Take
foreach ($mode in 'Gallery','Presets','Resolution','Probe','Wake','Study') { Invoke-Phase4AReview $mode }
foreach ($beat in 300,301,302,303,105,206,209) {
    foreach ($picture in 1,0,2) { Invoke-Phase4AReview Inspect $beat $picture }
}
Invoke-Phase4AReview Gallery -Width 1280 -Height 800
& "$PSScriptRoot\recovery.ps1"
Invoke-Phase4AReview Test
if ($failed.Count) {throw "Review $failed"}
