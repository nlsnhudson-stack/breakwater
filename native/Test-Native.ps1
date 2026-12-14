param([string]$Label="test",[string]$Name="Breakwater-London",[string]$Options="--bench",[int]$Width=3840,[int]$Height=2160,[string]$Dir="$PSScriptRoot\run")
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
if(-not ('BWDesktop' -as [type])){./Guard.ps1}
if($Label -notmatch '^[A-Za-z0-9-]+$'){throw 'tag'}
$prefix="$PWD\traces\$Label";$binary="$Dir\$Name.exe"
$managed=(Get-CimInstance Win32_ComputerSystem).AutomaticManagedPagefile -eq $true
if(!(Test-Path $binary)){throw 'no executable'}
$stamp=(Get-Date).ToUniversalTime()
$c=[BWDesktop]::Run($binary,"--test --width=$Width --height=$Height $Options",$Dir,"$prefix-memory.csv",$managed)
foreach($x in @('profile.log','frames.csv')){
 $p="$Dir\$x";if((Test-Path $p) -and (Get-Item $p).LastWriteTimeUtc -ge $stamp){Copy-Item $p -Destination ($prefix+[IO.Path]::GetExtension($p)) -Force}
}
Get-Content "$prefix.log" -Tail 10 -ErrorAction SilentlyContinue
"Exit $c"
if($c -ne 0){throw "Isolated test exit $c"}
