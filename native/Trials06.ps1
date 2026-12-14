param([ValidateSet('checks','timed','film','all','repeat','angles')][string]$Group='checks',[string]$Only='')
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$out=(Resolve-Path ../../outputs).Path
$dest="$out\Breakwater-London-Native-0.6"
$proof="$out\NativeLondon06"
$checks=[ordered]@{
 Wing='--wing06 --shots'; Recovery='--respawn06 --shots'; Fracture='--fracture06'; Visibility='--visibility06 --visibility-shots'
 Matched='--matched06'; Scrape='--scrape06'; Dives='--dives --shots'; Pairs='--pairs --shots'; Tape='--tape --shots'
 Pilots='--pilots --shots'; Airline='--airline --shots'; Proof='--proof --shots'; Holiday='--holiday --shots'
 Extra='--extra'; Verify='--verify'; Reload='--reload'; Structure='--structure'; Cuts='--cuts'; Carve='--carve --shots'
 Showcase='--showcase'; Pictures='--pictures'; Audio='--audio-demo'
}
$timed=[ordered]@{
 Five='--owners=5'; Warm='--owners=5'; Tour='--tour'; TourWarm='--tour'; Split='--owners=5 --split'; Impact='--impact'
 One='--owners=1'; Three='--owners=3'; Extreme='--extreme --owners=5'; SkySplit='--duo-air --split'; Breach='--breach'
}
$sets=@()
if($Group -eq 'repeat'){
 $extra=[ordered]@{}
 foreach($tag in 'Split','Impact','One','Three','Extreme','SkySplit','Breach'){$extra[('Repeat'+$tag)]=$timed[$tag]}
 $timed=$extra
 $sets+=$timed
}
if($Group -eq 'angles'){$sets+=[ordered]@{Buildings='--motion04';Aircraft='--motion05'}}
if($Group -in 'all','timed'){$sets+=$timed}
if($Group -in 'all','checks'){$sets+=$checks}
if($Group -in 'all','film'){$sets+=[ordered]@{Film='--motion06'}}
$hash=Get-Content "$proof\candidate-sha256.txt"
$errors=@()
foreach($set in $sets){
 foreach($key in $set.Keys){
  if($Only -and $key -notin $Only.Split(',')){continue}
  $opts=$set[$key]
  $width=if($key -in 'Film','Buildings','Aircraft'){1920}else{3840}
  $height=if($key -in 'Film','Buildings','Aircraft'){1080}else{2160}
  if((Get-FileHash "$dest\Breakwater-London.exe").Hash -ne $hash){throw 'unexpected exe'}
  $tag="v6$key"
  $record="$tag --test --width=$width --height=$height $opts"
  Write-Output $record
  Add-Content "$proof\invocations.txt" "$(Get-Date -Format o) $hash $record"
  try {
   ./Test-Native.ps1 -Label $tag -Dir $dest -Options $opts -Width $width -Height $height | Select-Object -Last 3
   if(Select-String -Path "traces\$tag.log" -Pattern '^ERROR|\bFAIL\b|^REPLAY .*match=0' -Quiet){throw 'validation'}
   if($set -eq $timed -and !(Select-String -Path "traces\$tag.log" -Pattern 'RESULT .*overflow=0' -Quiet)){throw 'invalid timing'}
   Copy-Item "traces\$tag.log","traces\$tag-memory.csv" -Destination "$proof\traces" -Force
   if(Test-Path "traces\$tag.csv"){Copy-Item "traces\$tag.csv" -Destination "$proof\traces" -Force}
  }catch{
   Write-Output "$tag failed $_"
   $errors+=$tag
   if($_ -match 'exit 12[456]'){throw}
  }
 }
}
if($errors.Count){throw "Check $errors"}
