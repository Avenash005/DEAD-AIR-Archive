# Human review has a private user directory. Only copies of QA saves are writable.
param([ValidateSet('Cast','Opening','Window','Board','Storm','Blackout','Hall','Lighter','Prediction','Possession','Entrance','Entity','Street')][string]$Scene='Opening')
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$work="$root\Saved\Phase4B"
$exe="$work\Stage\Windows\Main01\Binaries\Win64\Main01.exe"
$slots=@{Board=300;Storm=303;Blackout=301;Hall=302;Lighter=302;Prediction=102;Possession=105;Entrance=205;Entity=209;Street=212}
$map='/Game/Line/L_Minsaram?FinalAir?NewAir'
$dir="$work\Review\$Scene"
$null=New-Item -ItemType Directory -Force "$dir\Saved\SaveGames"
if ($Scene -eq 'Cast') {
    & $exe $map "-UserDir=$dir" -NoSplash -NoAnalytics -windowed -ResX=1920 -ResY=1080 -DeadAirQA -AirMode=People -WatchCast -EchoSeed=4071
    exit $LASTEXITCODE
}
if ($slots.ContainsKey($Scene)) {
    $id=$slots[$Scene]
    $save="$work\After\Walk\Saved\SaveGames\FinalAir_Proof_$id.sav"
    if (!(Test-Path $save)) {throw 'Generate the isolated Walk saves with Tools\Phase4B\run.ps1 Walk first.'}
    Copy-Item -LiteralPath $save -Destination "$dir\Saved\SaveGames\FinalAir_v1.sav"
    $map+='?ResumeAir'
}
& $exe $map "-UserDir=$dir" -NoSplash -NoAnalytics -windowed -ResX=1920 -ResY=1080 '-ini:Engine:[/Script/WindowsTargetPlatform.WindowsTargetSettings]:AudioNumBuffersToEnqueue=3'


