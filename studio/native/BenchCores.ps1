$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
$ev=(Resolve-Path '..\..\outputs\NativeLondonReview').Path
./build.ps1 -Name PhysBench -Unit physbench.cpp
$hash=''
foreach($workers in 16,8,4,1){
 $out="$ev\traces\physics-$workers.log"
 $task=Start-Process -FilePath "$PWD\run\PhysBench.exe" -WindowStyle Hidden -ArgumentList "--physics --ticks=600 --workers=$workers" -PassThru -Wait
 if($task.ExitCode){throw "Physics $workers"}
 Copy-Item -LiteralPath 'run\physics.log' -Destination $out
 $summary=(Get-Content $out -Tail 3) -join ' '
 if(!($summary -match 'moving=0.+hash=([0-9a-f]+) grounded graph missing=0')){throw $summary}
 if($hash -and $hash -ne $Matches[1]){throw 'determinism'}
 $hash=$Matches[1]
 Get-Content $out -Tail 2
}

