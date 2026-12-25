# Run after the real-time Walk. Each case opens its own packaged game process.
param([int[]]$Beats = ((201..217) + @(90,5,6,7,91,14) + (100..118)))
$ErrorActionPreference='Stop'
$work=Join-Path $PSScriptRoot '..\..\Saved\Phase4B\After\Walk'
if (!(Select-String -Path "$work\run.log" -SimpleMatch 'DEADAIR END errors=0' -Quiet)) {throw 'Run Walk first'}
$failed=@()
foreach ($id in $Beats) {
    try {
        & "$PSScriptRoot\run.ps1" Recall -Beat $id
    } catch {
        Write-Warning $_
        $failed+=$id
    }
}
& "$PSScriptRoot\run.ps1" Recover
if ($failed.Count) {throw "Check failed saves $failed"}

