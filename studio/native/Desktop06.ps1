# Create only the new 0.6 shortcut. Do not launch any process.
$ErrorActionPreference='Stop'
$root=(Resolve-Path -LiteralPath "$PSScriptRoot\..\..\outputs").Path
$dir=Join-Path $root 'Breakwater-London-Native-0.6'
$bin=Join-Path $dir 'Breakwater-London.exe'
$proof=Join-Path $root 'NativeLondon06'
if((Get-FileHash -LiteralPath $bin).Hash -ne 'A19A25C2250824698224B9FFC24E8FD3C526D473E17C41881D8C5062BACEB85E'){throw 'incorrect executable'}
if(!(Select-String -LiteralPath "$proof\verify.log" -SimpleMatch 'Package audit complete' -Quiet)){throw 'verify package first'}
$desktop=[Environment]::GetFolderPath('DesktopDirectory')
$path=Join-Path $desktop 'Native Breakwater 0.6.lnk'
$other=@(Get-ChildItem -LiteralPath $desktop -Filter 'Native Breakwater*.lnk' -File | Where-Object FullName -ne $path | Get-FileHash)
if(Test-Path -LiteralPath $path){throw '0.6 shortcut already present, inspect before making changes'}
$ws=New-Object -ComObject WScript.Shell
$link=$ws.CreateShortcut($path)
$link.TargetPath=$bin
$link.WorkingDirectory=$dir
$link.IconLocation="$bin,0"
$link.Description='Breakwater London 0.6'
$link.Save()
$q=$ws.CreateShortcut($path)
if(!(Test-Path -LiteralPath $path) -or $q.TargetPath -ne $bin -or $q.WorkingDirectory -ne $dir -or $q.Arguments -ne ''){throw 'shortcut verification'}
foreach($x in $other){if((Get-FileHash -LiteralPath $x.Path).Hash -ne $x.Hash){throw "other link changed"}} 
@("Shortcut $path","Target $($q.TargetPath)","Working folder $($q.WorkingDirectory)","Verified $($other.Count) existing shortcuts unchanged","SHA256 $((Get-FileHash -LiteralPath $bin).Hash)") | Tee-Object -FilePath "$proof\shortcut.txt"
