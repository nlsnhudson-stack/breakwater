# Verify the installed build on a private desktop. Never run tests in run/.
param([ValidateSet('All','Scenes','Benchmarks','Regression','Waterfront','Report')][string]$Part='All',[switch]$Candidate)
$ErrorActionPreference='Stop'
Push-Location "$PSScriptRoot/.."
try {
 $qa=New-Item -Force -ItemType Directory native/obj/kingshavenQA
 $exe='native/run/Breakwater-London.exe'
 $copy=Join-Path $qa 'Breakwater-London.exe'
 if($Candidate){
  if($Part -eq 'Report'){throw 'Report verification requires the installed executable'}
  $exe=$copy
 }else{Copy-Item -LiteralPath $exe -Destination $copy -Force}
 $hash=(Get-FileHash -LiteralPath $exe).Hash
 if((Get-FileHash -LiteralPath $copy).Hash -ne $hash){throw 'QA binary mismatch'}
 $dir=New-Item -ItemType Directory -Force screenshots/Kingshaven
 $before=New-Item -ItemType Directory -Force "$dir/before"
 function Invoke-HavenTrial([string]$TestName,[string]$Flags,[int]$Pixels=1920) {
  $tag="kh-$TestName"
  # A failed attempt must never retain the stamp of an earlier success.
  Set-Content -LiteralPath "native/traces/$tag.sha" -Value 'pending' -Encoding ascii
  $tail=& "$PSScriptRoot/Test-Kingshaven.ps1" -Label $tag -Options $Flags -Width $Pixels -Height ($Pixels*9/16)
  if($tail[-1] -ne 'Exit 0'){throw "Check $tag failed"}
  $result=Get-Content "native/traces/$tag.log" -Raw
  $testDiagnostics=$result -replace '(?m)^HAVEN LOCAL .*$', ''
  if($testDiagnostics -match 'ERROR |HAVEN BLOCKED|failed=[1-9]|overflow=[1-9]'){throw "Check the $tag log"}
  & node tools/bell-screens.cjs --haven
  if($LASTEXITCODE){throw "Capture conversion failed for $tag"}
  if((Get-FileHash -LiteralPath $copy).Hash -ne $hash){throw "QA executable changed during $tag"}
  Set-Content -Path "native/traces/$tag.sha" -Value $hash -Encoding ascii
  Write-Output "$tag passed"
 }
 if($Part -in 'All','Waterfront'){
  New-Item -ItemType Directory -Force "$dir/before-rework" | Out-Null
  Invoke-HavenTrial boroughs-old '--boroughs --legacy-boroughs'
  Invoke-HavenTrial boroughs '--boroughs'
  Invoke-HavenTrial thames '--thames-boats'
  Invoke-HavenTrial boats '--haven-boats'
  Invoke-HavenTrial showcase '--showcase'
  Invoke-HavenTrial respawn '--respawn06' 1280
  Invoke-HavenTrial cabin '--cabinkit06' 1280
  Invoke-HavenTrial london-old '--borough-bench --seconds=4 --legacy-boroughs' 3840
  foreach($name in 'walk','dusk','split','towers','collapse'){
   Copy-Item -LiteralPath "$dir/london-$name.png" -Destination "$dir/before-rework" -Force
  }
  Invoke-HavenTrial london '--borough-bench --seconds=4' 3840
  Invoke-HavenTrial boating '--haven-boats --boat-perf' 3840
  Invoke-HavenTrial sailing '--thames-boats --boat-perf' 3840
 }
 if($Part -in 'All','Scenes'){
  Invoke-HavenTrial clutter '--haven-clutter' 1280
  Invoke-HavenTrial cars '--haven-cars' 1280
  foreach($name in 'review','menu','transit','motor-save','slots','save','fire','air','service'){
   Invoke-HavenTrial $name "--haven-$name"
  }
  Invoke-HavenTrial original-maps '--original-maps'
  Invoke-HavenTrial places '--haven-catalogue --first=0 --last=55' 1280
  Invoke-HavenTrial santa '--haven-santa'
 }
 if($Part -in 'All','Benchmarks'){
  Invoke-HavenTrial plain '--haven-partial --plain-transition'
  Copy-Item -Path "$dir/partial-*.png" -Destination $before -Force
  Invoke-HavenTrial partial '--haven-partial'
  Copy-Item -LiteralPath "$qa/Bell-partial-plain.wav" -Destination "$before/corner.wav" -Force
  Copy-Item -LiteralPath "$qa/Bell-partial.wav" -Destination "$dir/corner.wav" -Force
  $load='--haven-bench --load-only --seconds=6'
  Invoke-HavenTrial raw "$load --raw-rubble --plain-transition" 3840
  Copy-Item -LiteralPath "$dir/settled.png" -Destination "$before/settled.png" -Force
  Invoke-HavenTrial cache "$load --plain-transition" 3840
  Copy-Item -LiteralPath "$dir/settled.png" -Destination "$dir/cache-settled.png" -Force
  Invoke-HavenTrial corner-old "$load --corner --plain-transition" 3840
  Invoke-HavenTrial corner "$load --corner" 3840
  Invoke-HavenTrial metro-old '--haven-bench --districts --metro-only --seconds=5 --plain-tunnel' 3840
  Invoke-HavenTrial metro '--haven-bench --districts --metro-only --seconds=5' 3840
  foreach($switch in 'direct','unmerged','uncached','reupload','normal'){
   $flags='--haven-bench --walk-only --seconds=4'
   if($switch -ne 'normal'){$flags+=" --$switch"}
   Invoke-HavenTrial $switch $flags 3840
  }
  Invoke-HavenTrial districts '--haven-bench --districts --seconds=3' 3840
  Invoke-HavenTrial 4k '--haven-bench --seconds=6' 3840
 }
 if($Part -in 'All','Regression'){
  foreach($name in 'bell-fire','bell-stream','bell-sound','bell-input','bell-impacts','bell-car-settings','bell-fun','bell-plough','visibility06','persistence07','dense06','cinematic06','fracture06','holiday','bell-motors'){
   Invoke-HavenTrial $name "--$name" 1280
  }
 }
 if(!$Candidate -and $Part -in 'All','Report'){
  & node tools/haven-catalogue.cjs
  if($LASTEXITCODE){throw 'Catalogue'}
  & node tools/haven-report.cjs
  if($LASTEXITCODE){throw 'Report'}
  & node tools/estuary-report.cjs
  if($LASTEXITCODE){throw 'London and Kingshaven review'}
  & "$PSScriptRoot/Pack-HavenReview.ps1"
 }
} finally {Pop-Location}
