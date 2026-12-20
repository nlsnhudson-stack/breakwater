$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
foreach($tag in 'Buildings','Aircraft'){
 ./Trials06.ps1 -Group angles -Only $tag
 ./Finish06.ps1 -Movie -Stem $tag
}
./Finish06.ps1 -Seal
