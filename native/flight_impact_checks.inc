// Same estate, heading and model as the reference in oracle-aircraft.log.
// All checks below use the real fixed-step flight and structural solvers.
fresh();Flight::estateTest(2);
float travelSpeed=len(a.v);int outboard=0,farSide=0;
for(int mark=30;mark<=240;mark+=30){
 advance(30);
 Phys::structureTrace("plane");
 int free=0,across=0;
 logline("FLIGHT FITTINGS tick=%d ejected=%d",simTick,a.looseCount);
 for(auto& part:a.piece)if(part.away){++free;if(part.p.z<1327.23f)++across;}
 if(across>farSide)farSide=across;
 if(free>outboard)outboard=free;
 logline("FLIGHT ESTATE tick=%d p=(%.3f %.3f %.3f) v=(%.3f %.3f %.3f) cuts=%d hits=%d loose=%d across=%d load=%.3f turn=%.3f wingL=%.3f wingR=%.3f snapped=%d carry=%d",
   simTick,a.p.x,a.p.y,a.p.z,a.v.x,a.v.y,a.v.z,a.perforations,a.impacts,free,across,a.load,len(a.omega),a.spar[2].strain,a.spar[3].strain,a.snapped,a.carrying);
 if(mark==30)check(!a.crashed&&!a.impacts&&a.p.z>1360,"estate approach leaves facade untouched until arrival");
 if(mark==90)check(a.crashed&&a.p.z<1327.23f&&a.perforations>1&&a.tears&&len(a.v)<travelSpeed,
    "high speed perforates entry and exit with momentum loss and hull damage");
}
check(outboard>=1&&farSide>=1,"severed components carry momentum out the far side");
int releasedSeats=a.looseCount;
bool movedSeat=false;
for(int i=0;i<releasedSeats;i++){
 auto& f=a.fittings[i].body;
 movedSeat|=len(f.p-a.p-a.orient().rotate(f.pivot))>.5f&&Flight::wreckOverlap(f.p,{.06f,.06f,.06f});
}
check(releasedSeats>0&&movedSeat,"detached passenger furniture moves, settles and remains solid");
V finalPlane=a.p;int finalCuts=a.perforations,finalBreaks=a.breaks;U finalHash=stateHash();
save();fresh();replayStart(true,true);bool recording=replay;
advance(240);replayCommands();
check(recording&&!replay&&stateHash()==finalHash&&a.perforations==finalCuts&&a.breaks==finalBreaks&&a.looseCount==releasedSeats&&len(a.p-finalPlane)<.003f,
  "estate save replays cuts, detached bodies, and structural state");
fresh();Flight::estateTest(2);a.p.x=464;user.eye=a.p;
advance(64);state("wing graze");
logline("FLIGHT GRAZE starboard=%.3f port=%.3f panel=%d strikes=%d spin=%.3f",a.spar[3].reach,a.spar[2].reach,a.piece[7].away,a.spar[3].strikes,a.rollRate);
check(!a.crashed&&a.spar[3].strikes>0&&a.spar[2].strikes==0&&a.spar[3].area<a.spar[2].area&&a.p.z<1328,
 "one-wing graze strips span while keeping fuselage controllable");
fresh();Flight::estateTest(1);a.p={493,17,1351.5f};a.v={0,0,-6};a.throttle=a.rpm=0;a.engine=0;user.eye=a.p;
advance(60);state("low speed");
check(a.crashed&&!a.carrying&&a.p.z>1340&&a.p.z<1352.5f&&a.perforations<3,
 "low-energy nose contact cannot bore through the block");
fresh();Flight::estateTest(2);a.p={0,260,1740};user.eye=a.p;advance(2);
bool entered=Flight::enter(0);auto& walker=Flight::rider[0];
V start=walker.local;Flight::walk(0,1,0,0,0);advance(32);Flight::walk(0,0,0,0,0);
check(entered&&walker.inside&&Flight::active()&&walker.local.z>start.z+1&&walker.support&&
 len(Flight::view().eye-a.p-a.orient().rotate(Flight::localEyes(walker)))<.01f,
 "airborne cabin uses the moving deck and a local camera");
bool joined=Flight::enter(1)&&Flight::pilot(1);
check(joined&&walker.inside&&a.pilot==2&&Flight::active()&&len(Flight::view(1).eye-Flight::view().eye)>1&&
 Flight::pilot(0)&&Flight::rider[1].inside&&a.pilot==1,"passengers and pilot can exchange control");
Flight::enter(0);
walker.local={0,Flight::cabin[2].floor,2.5f};walker.v={};walker.yaw=1.57079633f;walker.pitch=0;
walker.cut=1;Flight::walk(0,1,0,0,0);advance(53);Flight::walk(0,0,0,0,0);advance(7);
logline("FLIGHT WING rider=%.3f %.3f %.3f support=%d exterior=%d holes=%d",walker.local.x,walker.local.y,walker.local.z,walker.support,walker.outside,a.tears);
check(walker.inside&&walker.outside&&walker.support&&walker.local.x>2.25f&&a.tears>0,
 "side opening cuts the shell and exposes the moving wing");
walker.jump=1;walker.yaw=-1.57079633f;
Flight::walk(0,1,0,0,0);advance(44);Flight::walk(0,0,0,0,0);advance(60);
logline("FLIGHT ROOF rider=%.3f %.3f %.3f support=%d exterior=%d",walker.local.x,walker.local.y,walker.local.z,walker.support,walker.outside);
check(walker.inside&&walker.outside&&walker.support&&walker.local.y>1.2f,
 "jump from wing can land on the mesh roof");
a.bank=1.43f;advance(2);
check(!walker.inside&&user.mode==1&&!user.grounded,"steep roll breaks exterior support and returns to world gravity");
fresh();Flight::estateTest(2);a.p={0,260,1740};user.eye=a.p;
Flight::enter(0);walker.pitch=-1.49f;walker.cut=1;
advance(68);
check(!walker.inside&&a.tears==1&&user.mode==1&&user.vy<0&&a.pilot==0,"cut through the floor allows a genuine fall while the aircraft continues");
