param([string]$Folder="screenshots/Kingshaven",[string]$Label="Kingshaven")
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
Push-Location "$PSScriptRoot/.."
try {
$null=New-Item -ItemType Directory -Force $Folder
foreach($image in 'layout','centre'){
$bitmap=[Drawing.Bitmap]::new(2160,1840,[Drawing.Imaging.PixelFormat]::Format32bppRgb)
$data=$bitmap.LockBits([Drawing.Rectangle]::new(0,0,2160,1840),[Drawing.Imaging.ImageLockMode]::WriteOnly,$bitmap.PixelFormat)
$raw=[IO.File]::ReadAllBytes((Resolve-Path "native/obj/$image.raw"))
[Runtime.InteropServices.Marshal]::Copy($raw,0,$data.Scan0,$raw.Length)
$bitmap.UnlockBits($data)
$g=[Drawing.Graphics]::FromImage($bitmap)
$g.TextRenderingHint=[Drawing.Text.TextRenderingHint]::AntiAliasGridFit
$font=[Drawing.Font]::new('Segoe UI',14,[Drawing.FontStyle]::Bold)
$ink=[Drawing.SolidBrush]::new([Drawing.Color]::FromArgb(222,24,43,48))
function Add-PlanLabel($title,$x,$z){
 $size=$g.MeasureString($title,$font)
 $g.FillRectangle($ink,[single]$x,[single]$z,[single]($size.Width+16),[single]($size.Height+8))
 $g.DrawString($title,$font,[Drawing.Brushes]::White,[single]($x+8),[single]($z+4))
}
if($image -eq 'layout'){
Add-PlanLabel "$Label    /    NORTH UP" 50 35
Add-PlanLabel 'Airport' 510 312
Add-PlanLabel 'Port' 850 1700
Add-PlanLabel 'Pier' 1222 1712
Add-PlanLabel 'Redcliff Castle' 1729 364
Add-PlanLabel 'Observatory' 556 1272
Add-PlanLabel 'City centre' 1040 842
Add-PlanLabel 'Elmwick' 1819 1380
Add-PlanLabel 'Wrenford' 1814 994
Add-PlanLabel 'Marlbridge' 171 994
Add-PlanLabel 'Ashbury' 215 1394
Add-PlanLabel 'Crag Fell' 207 498
Add-PlanLabel 'Barford Market' 1771 510
Add-PlanLabel 'Langsett' 401 225
Add-PlanLabel 'Dunley' 1340 383
Add-PlanLabel 'River Aven' 1119 117
Add-PlanLabel 'Northern fells' 1440 110
$g.FillRectangle($ink,50,1733,1286,65)
$left=80
$legend=[ordered]@{'Roads'='fff9e4';'Farm tracks'='e3c993';'Railway'='593950';'Buildings'='986b54';'Landmarks'='c14b2b';'Woodland'='59835f'}
foreach($name in $legend.Keys){
 $fill=[Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml('#'+$legend[$name]))
 $g.FillRectangle($fill,$left,1753,29,24)
 $g.DrawString($name,$font,[Drawing.Brushes]::White,($left+42),1752)
 $fill.Dispose()
 $left+=209
}
Add-PlanLabel '1 km' 1740 1742
$g.FillRectangle([Drawing.Brushes]::White,1740,1786,200,7)
}else{
 Add-PlanLabel 'KINGSHAVEN    /    CENTRAL DISTRICTS    /    NORTH UP' 44 39
 Add-PlanLabel 'West Mills' 51 373
 Add-PlanLabel 'Kingshaven Central' 215 1465
 Add-PlanLabel 'Station Quarter' 299 1245
 Add-PlanLabel 'Buttermarket' 450 1116
 Add-PlanLabel 'High Street' 681 914
 Add-PlanLabel 'Jubilee Bridge' 1000 999
 Add-PlanLabel 'Maritime Museum' 786 1528
 Add-PlanLabel 'The Exchange' 1320 864
 Add-PlanLabel 'St Cuthbert''s' 1307 671
 Add-PlanLabel 'Theatre' 1570 1048
 Add-PlanLabel 'Eastbank' 1810 753
 Add-PlanLabel 'Mill Road' 303 432
 Add-PlanLabel 'Aven Quays' 1047 242
 Add-PlanLabel 'Old Foundry' 1668 1425
 Add-PlanLabel '200 m' 1860 1608
 $g.FillRectangle([Drawing.Brushes]::White,1860,1652,200,7)
 $g.FillRectangle($ink,40,1720,1800,79)
 $left=76
 $legend=[ordered]@{'Homes'='b78162';'Shops and food'='992e52';'Offices'='31507c';'Public and hotel'='7b52a4';'Industry'='585d58';'Landmarks'='c14b2b';'Rail'='593950';'Roads'='fff9e4'}
 foreach($name in $legend.Keys){
  $fill=[Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml('#'+$legend[$name]))
  $g.FillRectangle($fill,$left,1747,28,25)
  $g.DrawString($name,$font,[Drawing.Brushes]::White,($left+42),1747)
  $fill.Dispose()
  $left+=212
 }
}
$g.Dispose()
$font.Dispose()
$ink.Dispose()
$bitmap.Save("$PWD/$Folder/$image.png",[Drawing.Imaging.ImageFormat]::Png)
$small=[Drawing.Bitmap]::new($bitmap,1080,920)
$small.Save("$PWD/native/obj/$image-review.png",[Drawing.Imaging.ImageFormat]::Png)
$small.Dispose()
$bitmap.Dispose()
}
}finally{Pop-Location}
