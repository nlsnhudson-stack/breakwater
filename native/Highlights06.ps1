param([int]$BuildingFrames=240,[int]$PlaneFrames=240,[int]$WingFrames=102)
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$proof=(Resolve-Path ../../outputs/NativeLondon06).Path
$ff='C:\Users\Camp\Documents\Codex\2026-11-10\ok-then-nelson-player-on-android\artifacts\firetv-nelson-home\video-tools\imageio_ffmpeg\binaries\ffmpeg-win-x86_64-v9.0.2.exe'
if($WingFrames -lt 80 -or $WingFrames -gt 102 -or $BuildingFrames -lt 30 -or $BuildingFrames -gt 240 -or $PlaneFrames -lt 30 -or $PlaneFrames -gt 240){throw 'bad frame count'}
$films='Flight','Buildings','Aircraft'
$lengths=$WingFrames,$BuildingFrames,$PlaneFrames
$inputs=@()
$mix=''
$frames=0
for($j=0;$j -lt 3;$j++){
 $name=$films[$j]
 $av=$j*2
 $audio=$av+1
 $inputs+=@('-i',"$proof\$name.mp4",'-i',"$proof\$name.wav")
 $take=$lengths[$j]
 $samples=1600*$take
 $out=$samples-480
 $frames+=$take
 $mix+="[$($av):v]trim=end_frame=$take,setpts=PTS-STARTPTS[v$j];[$($audio):a]atrim=end_sample=$samples,afade=t=in:ss=0:ns=480,afade=t=out:ss=$($out):ns=480,asetpts=PTS-STARTPTS[a$j];"
}
$mix+='[v0][a0][v1][a1][v2][a2]concat=n=3:v=1:a=1[video][audio]'
$target="$proof\Highlights.mp4"
& $ff -nostdin -hide_banner -loglevel error @inputs -filter_complex $mix -map '[video]' -map '[audio]' -pix_fmt yuv420p -c:v libx264 -threads 6 -preset fast -crf 16 -c:a aac -b:a 224k -movflags +faststart -y $target
if($LASTEXITCODE){throw 'join'}
$log="$proof\traces\decode-Highlights.log"
& $ff -nostdin -hide_banner -i $target -f null - 2>&1 |Out-File $log
if($LASTEXITCODE -or !((Get-Content $log -Raw) -match "frame=\s*$frames\s")){throw 'decode'}
Write-Output "$frames frames, $($frames/30) s, complete decode"
Get-Content $log -Tail 2
