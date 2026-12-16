param([switch]$Offscreen, [string]$RunName = 'development')

$ErrorActionPreference = 'Stop'
$project = Join-Path $PSScriptRoot 'Main01.uproject'
$editor = 'D:\Unreal Engine Properties\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe'
$scratch = Join-Path $PSScriptRoot 'Saved\Phase1A'
if (-not (Test-Path -LiteralPath $editor -PathType Leaf) -or
    -not (Test-Path -LiteralPath $project -PathType Leaf)) {
    throw 'Expected the development project and installed Unreal Editor.'
}
if ($RunName -notmatch '^[a-zA-Z0-9_-]+$') { throw 'Invalid run name.' }
$listener = [Net.Sockets.TcpListener]::new([Net.IPAddress]::Loopback, 8765)
try { $listener.Start() } finally { $listener.Stop() }
$null = New-Item -ItemType Directory -Path $scratch -Force
$arguments = @(
    ('"{0}"' -f $project)
    '-ModelContextProtocolStartServer'
    '-ModelContextProtocolPort=8765'
    '-NoXGEController'
    '-NoZenLoader'
    '-DDC=(EnginePak=InstalledEnginePak,Local)'
    ('-LocalDataCachePath="{0}"' -f (Join-Path $PSScriptRoot 'DerivedDataCache'))
    ('-abslog="{0}"' -f (Join-Path $scratch "$RunName.log"))
)
if ($Offscreen) {
    $arguments += '-RenderOffScreen', '-Unattended', '-NoAutoSave', '-NoRestoreOpenAssetTabs', '-NoSound', '-NoP4', '-NoLiveCoding', '-NoAnalytics', '-ResX=960', '-ResY=540', '-corelimit=8', '-ExecCmds="t.MaxFPS 20"'
}
$originalTemp = $env:TEMP
$originalTmp = $env:TMP
try {
    $env:TEMP = $scratch
    $env:TMP = $scratch
    $startOptions = @{ FilePath = $editor; ArgumentList = $arguments; WorkingDirectory = $PSScriptRoot; PassThru = $true }
    if ($Offscreen) { $startOptions.WindowStyle = 'Hidden' }
    Start-Process @startOptions | Select-Object Id, ProcessName
} finally {
    $env:TEMP = $originalTemp
    $env:TMP = $originalTmp
}
