# Run after the packaged Walk. Load an untouched copy of each QA entry point in a fresh process.
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$work=Join-Path $root 'Saved\Phase2H'
if (!(Select-String -Path "$work\StandaloneWalk.log" -SimpleMatch 'DEADAIR PASS only Mani Ravi Selva lost' -Quiet)) {throw 'Run standalone.ps1 Walk first.'}
$failures=@()
foreach ($id in (201..217)+@(90,5,6,7,91,14)+(100..118)) {
    powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$PSScriptRoot\standalone.ps1" Recall -Beat $id
    if ($LASTEXITCODE) {$failures+=$id}
}
if ($failures.Count) {throw "Failed recall entries $failures"}
