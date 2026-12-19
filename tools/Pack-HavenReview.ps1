# Keep the release review usable without the large local capture set.
# Only the HTML previews are encoded. The links still open the untouched PNGs.
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
$directory=(Resolve-Path "$PSScriptRoot/../screenshots/Kingshaven").Path
$report=Join-Path $directory 'review.html'
$source=[IO.File]::ReadAllText($report)
$codec=[Drawing.Imaging.ImageCodecInfo]::GetImageEncoders() | Where-Object MimeType -eq 'image/jpeg'
$options=[Drawing.Imaging.EncoderParameters]::new(1)
$options.Param[0]=[Drawing.Imaging.EncoderParameter]::new([Drawing.Imaging.Encoder]::Quality,[long]86)
$refs=[regex]'<img src="((?:before-rework/|before/)?[a-z0-9-]+\.png)"'
$matchesFound=$refs.Matches($source)
if(!$matchesFound.Count){throw 'Regenerate review.html before packing previews'}
$embed=[Text.RegularExpressions.MatchEvaluator]{
 param($match)
 $file=Join-Path $directory $match.Groups[1].Value
 $full=[Drawing.Image]::FromFile($file)
 $scaled=$null
 $graphics=$null
 $mem=[IO.MemoryStream]::new()
 try{
  $w=[Math]::Min(768,$full.Width)
  $scaled=[Drawing.Bitmap]::new($w,[int]($full.Height*$w/$full.Width))
  $graphics=[Drawing.Graphics]::FromImage($scaled)
  $graphics.InterpolationMode=[Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
  $graphics.PixelOffsetMode=[Drawing.Drawing2D.PixelOffsetMode]::HighQuality
  $graphics.DrawImage($full,0,0,$w,$scaled.Height)
  $scaled.Save($mem,$codec,$options)
  return '<img src="data:image/jpeg;base64,'+[Convert]::ToBase64String($mem.ToArray())+'"'
 }finally{
  if($graphics){$graphics.Dispose()}
  if($scaled){$scaled.Dispose()}
  $full.Dispose()
  $mem.Dispose()
 }
}
try{
 $html=$refs.Replace($source,$embed)
 if([regex]::Matches($html,'data:image/jpeg;base64,').Count -ne $matchesFound.Count){throw 'Preview count mismatch'}
 [IO.File]::WriteAllText($report,$html,[Text.UTF8Encoding]::new($false))
 Write-Output "$($matchesFound.Count) embedded previews"
}finally{$options.Dispose()}
