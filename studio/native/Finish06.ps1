param([switch]$Convert,[switch]$Movie,[switch]$Christmas,[switch]$Seal,[ValidateSet('Flight','Buildings','Aircraft')][string]$Stem='Flight')
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$out=(Resolve-Path ../../outputs).Path
$release=Join-Path $out 'Breakwater-London-Native-0.6'
$proof=Join-Path $out 'NativeLondon06'
if((Resolve-Path $release).Path -ne $release -or (Resolve-Path $proof).Path -ne $proof){throw 'unexpected path'}
$raw=Join-Path $proof traces
$env:ROOT=$release
$env:DEST=Join-Path $proof frames
$env:SMALL=1
$ff='C:\Users\Camp\Documents\Codex\2026-11-10\ok-then-nelson-player-on-android\artifacts\firetv-nelson-home\video-tools\imageio_ffmpeg\binaries\ffmpeg-win-x86_64-v9.0.2.exe'
if($Convert){
 $names=@(Get-ChildItem -LiteralPath $release -Filter '*.tga' -File|ForEach-Object BaseName)
 if($names.Count){
  & node frames06.cjs @names
  if($LASTEXITCODE){throw 'convert'}
  foreach($n in $names){
   $f="$release\$n.tga";$png="$env:DEST\$n.png"
   if((Get-Item -LiteralPath $f).Length -ne 24883218 -or (Get-Item -LiteralPath $png).Length -lt 20000){throw "Dimensions of $n"}
   $data=[IO.File]::ReadAllBytes($png)
   if([BitConverter]::ToString($data,0,8) -ne '89-50-4E-47-0D-0A-1A-0A' -or [BitConverter]::ToString($data,16,8) -ne '00-00-0F-00-00-00-08-70'){throw $png}
   Remove-Item -LiteralPath $f
  }
 }
}
if($Movie -or $Christmas){
 if($Christmas){$stem='Christmas'}
 $clip="$proof\$stem.mp4"
 $wav="$release\London-soundtrack.wav"
 if((Get-Item -LiteralPath $wav).Length -ne 1536044){throw 'movie audio'}
 $footage="$release\footage.bgr"
 if((Get-Item -LiteralPath $footage).Length -ne 1492992000){throw 'movie source'}
 & $ff -hide_banner -nostdin -loglevel error -f rawvideo -pix_fmt bgr24 -s:v 1920x1080 -framerate 30 -i $footage -i $wav -c:a aac -b:a 192k -vf 'vflip,format=yuv420p' -c:v libx264 -threads 5 -preset fast -crf 16 -movflags +faststart -y $clip
 if($LASTEXITCODE){throw 'encode'}
 & $ff -nostdin -hide_banner -i $clip -f null - 2>&1 | Out-File "$raw\decode-$stem.log"
 if($LASTEXITCODE -or !((Get-Content "$raw\decode-$stem.log" -Raw) -match 'frame=\s*240\s')){throw 'decode'}
 Move-Item -LiteralPath $wav -Destination "$proof\$stem.wav" -Force
 Remove-Item -LiteralPath $footage
}
if($Seal){
 if(Test-Path "$release\London-sound-check.wav"){Move-Item -LiteralPath "$release\London-sound-check.wav" -Destination $proof}
 foreach($file in 'profile.log','frames.csv','native-check.bin'){
  $item=Join-Path $release $file
  if(Test-Path -LiteralPath $item){Move-Item -LiteralPath $item -Destination "$raw\test-$file" -Force}
 }
 Get-ChildItem traces -File | Where-Object { $_.Name -match '^(v6|ref6)' } | Copy-Item -Destination $raw
 $files=Get-ChildItem $release -File -Recurse
 if(($files|Where-Object Extension -eq '.bin').Count -ne 9 -or ($files|Where-Object Extension -eq '.ttf').Count -ne 4){throw 'assets'}
 $files|ForEach-Object {[pscustomobject]@{Path=$_.FullName.Substring($release.Length+1);Bytes=$_.Length;SHA256=(Get-FileHash -LiteralPath $_.FullName).Hash}}|Export-Csv "$proof\package.csv" -NoTypeInformation
 Get-ChildItem -File |Get-FileHash |Export-Csv "$proof\source.csv" -NoTypeInformation
}

