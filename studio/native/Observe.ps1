param($Folder="final",$Seconds=18,$Label="sample")
$ErrorActionPreference='Stop'
$cs=@('\GPU Adapter Memory(*)\Dedicated Usage','\GPU Adapter Memory(*)\Shared Usage','\GPU Process Memory(*)\Dedicated Usage','\GPU Process Memory(*)\Shared Usage','\Processor(_Total)\% Processor Time','\GPU Engine(*engtype_3D)\Utilization Percentage','\Memory\Available MBytes','\Memory\Pages Input/sec')
function Measure-GameThreads($child){
 $t=@{}
 foreach($thread in $child.Threads){try{$t[$thread.Id]=$thread.TotalProcessorTime.TotalSeconds}catch{}}
 $t
}
$bin=$Folder
$filename="$PSScriptRoot\traces\$Label-hardware.csv"
$lastGame=-1
$cores=[Environment]::ProcessorCount
"unix_ms,pid,game_cpu,thread,cpu_total,game_gpu_3d,gpu_total_3d,gpu_mem_mib,game_gpu_mib,game_shared_mib,game_ram_mib,free_ram_mib,pages_in,threads_1pct,threads_5pct,threads_20pct,logical_busy" | Set-Content $filename
for($iteration=0;$iteration -lt $Seconds;$iteration++){
 if(Test-Path "$bin\meter-done"){break}
 $sample=Get-Counter -ErrorAction SilentlyContinue -Counter $cs -MaxSamples 1
 $time=[DateTimeOffset]::Now.ToUnixTimeMilliseconds()
 $ps=Get-Process -Name Breakwater-London -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq "$bin\Breakwater-London.exe" } | Select-Object -First 1
 if($ps){
 $ram=$ps.WorkingSet64
 $threads=Measure-GameThreads $ps
 $cpu=$ps.CPU
 if($ps.Id -eq $lastGame) {
 $elapsed=($time-$prior)/1000.
 $game=0;$shared=0;$adapter=0;$load=0;$sys=0;$free=0;$pages=0;$other=0;$top=0.0
 foreach($s in $sample.CounterSamples) {
  $v=$s.CookedValue
  if($s.Path -like '*gpu adapter memory*dedicated usage'){$adapter+=$v}
  elseif($s.Path -like '*available mbytes'){$free=$v}
  elseif($s.Path -like '*pages input/sec'){$pages=$v}
  elseif($s.Path -like '*processor time'){$sys=$v}
  elseif($s.InstanceName -match '^pid_(\d+)_'){
   $gameId=[int]$Matches[1]
   if($s.Path -like '*utilization percentage'){
    $other+=$v
    if($gameId -eq $ps.Id){$load+=$v}
   }elseif($gameId -eq $ps.Id){
    if($s.Path -like '*dedicated usage'){$game+=$v}
    elseif($s.Path -like '*shared usage'){$shared+=$v}
   }
  }
 }
 $busy=0;$med=0;$heavy=0;foreach($id in $threads.Keys){if($last.ContainsKey($id)){$loadThread=($threads[$id]-$last[$id])/$elapsed*100;if($loadThread -ge 1){$busy++};if($loadThread -ge 5){$med++};if($loadThread -ge 20){$heavy++};$top=[Math]::Max($top,$loadThread)}}
 $row=@($time,$ps.Id,(($cpu-$prev)*100/$elapsed/$cores),$top,$sys,$load,$other,($adapter/1MB),($game/1MB),($shared/1MB),($ram/1MB),$free,$pages,$busy,$med,$heavy,(($cpu-$prev)/$elapsed))
 ($row -join ',') | Add-Content $filename
 }
 $lastGame=$ps.Id
 $prior=$time
 $last=$threads
 $prev=$cpu
 }
 Start-Sleep -Milliseconds 800
}






