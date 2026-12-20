# Run the Bell Street acceptance checks on Breakwater's private Windows desktop.
# Each reel uses a temporary 3.73 GB raw file inside native/run.
param([string]$Ffmpeg = 'ffmpeg')
$ErrorActionPreference='Stop'
$root=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
Push-Location $root
try {
    $encoder=(Get-Command $Ffmpeg -CommandType Application -ErrorAction Stop).Source
    function Invoke-BellStreetTest([string]$Label,[string]$Options,[int]$Scale=1) {
        try {
            & ./native/Test-Native.ps1 -Label $Label -Options $Options -Width (1920*$Scale) -Height (1080*$Scale)
        } finally {Set-Location -LiteralPath $root}
    }
    & ./native/build.ps1
    $runs=[ordered]@{
        'bell-4k'='--seconds=5'
        'bell-walk'='--walk-only --seconds=4'
        'bell-upload'='--walk-only --reupload --seconds=4'
        'bell-direct'='--walk-only --direct --seconds=4'
        'bell-loose'='--walk-only --unmerged --seconds=4'
        'bell-dust'='--load-only --seconds=5'
        'bell-noise'='--load-only --math-noise --seconds=5'
    }
    foreach ($label in $runs.Keys) {Invoke-BellStreetTest $label ("--bell-bench "+$runs[$label]) 2}
    foreach ($mode in 'deck06','persistence07','cabin07','wing06','mobility06','dense06','cinematic06','visibility06','fracture06','paving06') {
        Invoke-BellStreetTest "check-$mode" "--$mode"
    }
    foreach ($mode in 'input','rooms','stream','shots','motors','collapse','heavy','fire','sound','plough','arcade','torque','crush','fun','car-settings') {
        Invoke-BellStreetTest "$mode-review" "--bell-$mode"
    }
    Invoke-BellStreetTest 'impacts-review' '--bell-impacts --shots'
    Invoke-BellStreetTest 'film-review' '--bell-reel'
    Invoke-BellStreetTest 'driving-review' '--bell-drive-reel'
    Invoke-BellStreetTest 'rubble-review' '--bell-rubble-reel'
    Invoke-BellStreetTest 'crash-review' '--bell-crash-reel'
    node tools/bell-screens.cjs
    if ($LASTEXITCODE) {throw 'PNG conversion failed'}
    node tools/bell-metrics.cjs @($runs.Keys)
    if ($LASTEXITCODE) {throw 'Timing validation failed'}
    if ((Get-Item -LiteralPath native/run/bell-row.bgr).Length -ne 3732480000) {throw 'Frame count mismatch'}
    & $encoder -hide_banner -loglevel error -y -f rawvideo -pix_fmt bgr24 -s 1920x1080 -framerate 60 -i native/run/bell-row.bgr -i native/run/London-soundtrack.wav -vf vflip -c:v libx264 -threads 8 -crf 17 -preset fast -pix_fmt yuv420p -c:a aac -b:a 224k -movflags +faststart screenshots/three-shop-collapse.mp4
    if ($LASTEXITCODE) {throw 'Reel encoding failed'}
    if ((Get-Item -LiteralPath native/run/bell-drive.bgr).Length -ne 3732480000) {throw 'Drive reel length'}
    & $encoder -hide_banner -loglevel error -y -f rawvideo -pix_fmt bgr24 -s 1920x1080 -framerate 60 -i native/run/bell-drive.bgr -i native/run/Bell-drive.wav -vf vflip -c:v libx264 -threads 8 -crf 17 -preset fast -pix_fmt yuv420p -c:a aac -b:a 224k -movflags +faststart screenshots/bell-drive.mp4
    if ($LASTEXITCODE) {throw 'Drive reel encoding failed'}
    if ((Get-Item -LiteralPath native/run/bell-plough.bgr).Length -ne 3732480000) {throw 'Rubble reel length'}
    & $encoder -hide_banner -loglevel error -y -f rawvideo -pix_fmt bgr24 -s 1920x1080 -framerate 60 -i native/run/bell-plough.bgr -i native/run/Bell-plough.wav -vf vflip -c:v libx264 -threads 8 -crf 17 -preset fast -pix_fmt yuv420p -c:a aac -b:a 224k -movflags +faststart screenshots/bell-plough.mp4
    if ($LASTEXITCODE) {throw 'Rubble reel encoding failed'}
    Copy-Item -LiteralPath native/run/Bell-contacts.wav -Destination screenshots/Bell-contacts.wav
    if ((Get-Item -LiteralPath native/run/bell-crash.bgr).Length -ne 3732480000) {throw 'Damage reel length'}
    & $encoder -hide_banner -loglevel error -y -f rawvideo -pix_fmt bgr24 -s 1920x1080 -framerate 60 -i native/run/bell-crash.bgr -i native/run/Bell-crash.wav -vf vflip -c:v libx264 -threads 8 -crf 17 -preset fast -pix_fmt yuv420p -c:a aac -b:a 224k -movflags +faststart screenshots/bell-crash.mp4
    if ($LASTEXITCODE) {throw 'Damage reel encoding failed'}
    node tools/bell-report.cjs
    if ($LASTEXITCODE) {throw 'Review validation failed'}
    Remove-Item -LiteralPath native/run/bell-row.bgr,native/run/bell-drive.bgr,native/run/bell-plough.bgr,native/run/bell-crash.bgr
} finally {
    Pop-Location
}
