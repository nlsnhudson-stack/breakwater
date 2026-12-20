param([string]$ToolchainBin=$env:BREAKWATER_LLVM_BIN)
$ErrorActionPreference='Stop'
$native=(Resolve-Path "$PSScriptRoot/../native").Path
$test=New-Item -ItemType Directory -Force -Path (Join-Path $native 'obj/rubble-sweep')
$tc=if($ToolchainBin){$ToolchainBin}else{"$env:LOCALAPPDATA/Android/Sdk/ndk/27.1.12297006/toolchains/llvm/prebuilt/windows-x86_64/bin"}
function Get-Section([string]$file,[string]$from,[string]$to){
 $src=Join-Path $native $file
 $data=[IO.File]::ReadAllText($src)
 $a=$data.IndexOf($from)
 $b=if($to){$data.IndexOf($to,$a)}else{$data.Length}
 if($a -lt 0 -or $b -lt $a){throw "$file $from $to"}
 $data.Substring($a,$b-$a)
}
$coach=(Get-Section 'coach_street.inc' 'namespace Street {' 'static void uploadModel').Replace('#include "street_cells.inc"',(Get-Section 'street_cells.inc' 'constexpr U EngineMetal' 'static void flushCuts'))
$part0=Get-Section 'physics.inc' 'namespace Phys {' '#include "sleep06.inc"'
$part1=Get-Section 'carve.inc' 'static float volume(' 'static float reach('
$part2=Get-Section 'physics_contact.inc' 'static bool intersect(' 'static void constrain('
$part3=Get-Section 'physics_contact.inc' 'static void recordLanding(' 'void tick(float'
$part4=Get-Section 'motoring.inc' 'namespace Road {' 'static float approach('
$part5=Get-Section 'motoring.inc' 'static Phys::Basis axes(' '#include "street_hull.inc"'
$part6=Get-Section 'street_driving.inc' 'static float mass(' 'static V sideOf('
$part7=Get-Section 'street_car_rubble.inc' 'namespace Road {'
$cues=Get-Section 'street_bearings.inc' 'enum Phase {' 'static int triggers'
$source=@"
#include "win.h"
#include "cars06.inc"
constexpr bool merseyMode=true,streetMode=true;
constexpr int motorChoice=9;
int numEdits;bool replay;
#define LONDON_PLUS 1
Box* boxes;
$part0
struct Page{U awake;};Page pages[1];
void changed06(int){} void updateCounts(){}
$part1
$part2
$part3
namespace StreetBreak{
static bool active;
$cues
}
}
namespace Actors{U displayRows(char){return 0;}}
namespace Coach {
#include "coach_blocks06.inc"
struct Model {U vao,vertex,index,count[3];};
Model cars[modelCount];
$coach
}
}
namespace Terrain {float floor(V,float,float v){return v;}}
float floorY(V,float){return 0;}
namespace Audio {int mat=-1;void streetCarImpact(V,float,float,U m,float){mat=m;}}
namespace CarCuts{struct History{U off;};History past[Coach::modelCount];}
struct Command{int tick,id;V p,d;float strength,energy;int mode;};
V forward(float yaw){return {sinf(yaw),0,-cosf(yaw)};}
$part4
$part5
$part6
}
$part7
#include "rubble-sweep.hpp"
"@
$source | Set-Content -Path "$test\sweep.cpp" -Encoding ascii
& "$tc\clang++.exe" --target=x86_64-pc-windows-msvc -std=c++17 -O3 -ffreestanding -fno-builtin -ffp-contract=off -fno-stack-protector -fno-exceptions -fno-rtti -fno-math-errno -mno-stack-arg-probe "-msse4.1" "-I$PSScriptRoot" "-I$native" -c "$test\sweep.cpp" -o "$test\sweep.obj"
if($LASTEXITCODE){throw 'compile'}
& "$tc\ld.lld.exe" -flavor link /entry:mainCRTStartup /subsystem:console /machine:x64 /nodefaultlib /opt:ref /opt:icf /stack:16777216,16777216 /dynamicbase /nxcompat "/out:$test\sweep.exe" "$test\sweep.obj" "$native\obj\kernel32.lib" "$native\obj\msvcrt.lib"
if($LASTEXITCODE){throw 'link'}

$process=Start-Process "$test\sweep.exe" -WorkingDirectory $test -WindowStyle Hidden -Wait -PassThru
Get-Content "$test\sweep.log"
if($process.ExitCode){throw "test exit $($process.ExitCode)"}
