// The way in and out of each aircraft of a Studio map: a door on the port side
// near the nose, with steps that fold down or a slide that blows up below it.
// Whoever stands in the opening uses the same moving frame as in the cabin.
struct Doorway {float z,half,sill,height,run;int kind;float edge,deep;}; // kind 0 none, 1 steps, 2 slide
static Doorway doorway[count];
constexpr U doorBone=40,slideBone=41;
static float doorDrop(int model){return doorway[model].sill+fleet[model].spec.height;}
// A flight of steps brought up to the door (boarding.inc): then nobody needs the slide.
struct Stairs {V top;bool set;};static Stairs stairAt[4];static bool stairBusy[10];
static bool atStairs(const State& a,const Stairs& t){auto& d=doorway[a.model];return t.set&&d.kind==2&&len(a.p+a.orient().rotate({-d.edge,d.sill,d.z})-t.top)<.5f;}
static bool staired(const State& a){for(auto& t:stairAt)if(atStairs(a,t))return true;return false;}
static bool doorOpen(const State& a){return doorway[a.model].kind&&a.door&&a.swing>.8f;}
// Steps and slide only while the aircraft stands, or rolls slowly, on the ground.
static bool stepsDown(const State& a){return doorOpen(a)&&a.swing>.97f&&a.grounded&&!a.crashed&&len(a.v)<6&&!a.snapped;}
static bool inDoorway(const State& a,V p,float spare){
 auto& d=doorway[a.model];return doorOpen(a)&&p.x<0&&ab(p.z-d.z)<d.half-spare;
}
// Height of the steps at a point beside the aircraft, or -1000.
static float stepsAt(const State& a,V p){
 auto& d=doorway[a.model];if(!stepsDown(a)||ab(p.z-d.z)>d.half+.04f)return -1000;
 float out=(-p.x-d.edge)/d.run;if(-p.x<cabin[a.model].half-.12f||out>1.04f)return -1000;
 out=clamp(out,0,1);return d.sill-doorDrop(a.model)*out;
}
static void moveDoor(State& a);
static void doorTick(State& a,float dt){
 if(!a.exists||!doorway[a.model].kind)return;
 // Down, still, and in one piece: the crew get the door open.
 if(mapMode&&a.crashed&&!a.snapped&&!a.door&&chairs[a.model].n>=20&&a.crashAge>200&&len(a.v)<.5f&&a.orient().y.y>.8f)moveDoor(a);
 float to=a.door?1.f:0.f;a.swing+=clamp(to-a.swing,-dt*.85f,dt*.85f);
}
static bool nearDoor(const State& a,const Seat& s){
 auto& d=doorway[a.model];
 return d.kind&&s.inside&&ab(s.local.z-d.z)<d.half+.95f&&ab(s.local.y-cabin[a.model].floor)<.6f&&(!s.outside||s.local.x<0);
}
static void moveDoor(State& a){
 a.door=!a.door;auto& d=doorway[a.model];V at=a.p+a.orient().rotate({-d.edge,d.sill+.9f,d.z});
 SoundScene::tap(a.door?6:5,at,.6f,d.kind==1?.7f:.85f);
 notice(!a.door?"Door closing":!a.grounded?"Door open    /    Mind the drop":d.kind==1||staired(a)?"Door open    /    Walk down the steps":"Door open    /    Walk out and down the slide");
}
static void useDoor(int who){moveDoor(currentAir());currentAir().walkers[who].jump=0;}
static void adoptDoor(int i,const Traits& t){auto d=t.door;doorway[i]={d[0],d[1],d[2],d[3],d[4],int(d[5]),d[6],d[7]};}
