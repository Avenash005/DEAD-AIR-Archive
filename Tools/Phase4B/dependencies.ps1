# Independent asset registry traversal. No map changes or cooking.
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$engine=$env:DEADAIR_UE_ROOT
if (!$engine) { $engine='D:\Unreal Engine Properties\UE_5.9' }
if ((Get-PSDrive D).Free -lt 17GB) {throw 'Disk reserve'}
$work="$root\Saved\Phase4B"
$null=New-Item -ItemType Directory -Force -Path $work
$options=@("""$root\Main01.uproject""",'-run=pythonscript',"-script=""$PSScriptRoot\dependencies.py""",
    '-unattended','-NoSplash','-NoP4','-NoAnalytics','-NoSound','-NullRHI','-NoLiveCoding','-NoAutoSave','-NoXGEController',
    '-NoZenLoader','-DDC=(EnginePak=InstalledEnginePak,Local)',"-LocalDataCachePath=""$root\DerivedDataCache""",
    '-ModelContextProtocolPort=18769',"-abslog=""$work\Registry.log""")
$job=Start-Process -FilePath "$engine\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" -ArgumentList $options -WindowStyle Hidden -WorkingDirectory $root -PassThru
if (!$job.WaitForExit(360000)) {throw 'Registry check timeout'}
if ($job.ExitCode) {throw 'Inspect Saved\Phase4B\Registry.log'}
Get-Content "$work\Dependencies.txt" -First 1

