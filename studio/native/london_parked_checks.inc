// Exercise the generated street fixtures, not a list of fixed owner IDs.
namespace LondonParkedQA {
static void transfers(){
 namespace P=LondonParked;
 int count=P::O::parked,small=0,large=0;
 V foot={},dir={};U paint=0;int kind=0;
 if(count!=194||P::driverData(-1,foot,dir,kind,paint)||P::driverData(count,foot,dir,kind,paint)||
    P::takeDriver(-1)||P::takeDriver(count))fail("London fixture bounds");
 int bodies=Phys::bodies.n,parts=Phys::parts.n;
 for(int j=0;j<count;j++){
  auto rows=P::rows(P::O::parkingBays[j].owner);
  if(!P::driverData(j,foot,dir,kind,paint))fail("London fixture metadata");
  const auto& base=boxes[rows.first];
  float bottom=base.p.y;
  for(int i=rows.first;i<rows.end;i++)bottom=mn(bottom,boxes[i].p.y-boxes[i].s.y*.5f);
  if(ab(foot.y-bottom)>.002f||ab(dot(dir,dir)-1)>.001f||
     len(base.p-foot-V{0,.3165f,0})>.001f||paint!=boxes[rows.first+1].rgb||
     kind!=(ab(dot(dir,base.s))<4?11:0)){
   logline("CAR POSE row=%d y=%.5f bottom=%.5f f=%.1f,%.1f base=%.3f,%.3f kind=%d",j,
           foot.y,bottom,dir.x,dir.z,base.s.x,base.s.z,kind);
   fail("London fixture pose");
  }
  // Last grille stroke lies at the front. Detect reversed headings on
  // both road axes even though the two static bodies are symmetric.
  if(dot(boxes[rows.end-1].p-foot,dir)<1.9f)fail("London fixture direction");
  if(kind==11)small++;else large++;
  V flank={-dir.z,0,dir.x},eye=foot+V{0,1.61f,0}+flank*1.9f;
  float best=2.2f;
  if(P::findDriver(eye,best)!=j){
   eye=eye-flank*3.8f;
   best=2.2f;
   if(P::findDriver(eye,best)!=j)fail("London fixture missing approach");
  }
  if(!(best>.7f&&best<1.3f))fail("London fixture lateral distance");
  best=.1f;
  if(P::findDriver(eye,best)>=0||best!=.1f)fail("London fixture nearer candidate");
  best=99;
  if(P::findDriver(eye+V{0,4,0},best)>=0)fail("London fixture beyond reach");
  if(!j){
   // A partially cut fixture must remain in the debris simulation.
   removed[rows.end-1]=2;
   if(P::findDriver(eye,best)==j||P::takeDriver(j)||numEdits)fail("London fixture partial cut");
   removed[rows.end-1]=0;
  }
  if(!P::takeDriver(j)||P::takeDriver(j)||P::findDriver(eye,best)==j||
     numEdits!=j+1||edits[j].id!=-13||!P::valid(edits[j])||
     Phys::bodies.n!=bodies||Phys::parts.n!=parts)fail("London fixture double transfer");
  for(int i=rows.first;i<rows.end;i++)if(removed[i]!=1)fail("London fixture ghost");
 }
 if(!small||!large)fail("London fixture variants");
 replayStart(false,true);
 if(!replay)fail("London fixture replay start");
 replayCommands();
 if(replay||Phys::bodies.n!=bodies||Phys::parts.n!=parts)fail("London fixture replay debris");
 for(int j=0;j<count;j++){
  auto rows=P::rows(P::O::parkingBays[j].owner);
  for(int i=rows.first;i<rows.end;i++)if(removed[i]!=1)fail("London fixture replay ghost");
 }
 logline("LONDON PARKED transfer fixtures=%d hatch=%d saloon=%d journal=%d",count,small,large,numEdits);
}
static void run(){
 if(!isTest)fail("Private London parking test only");
 if(split)toggleSplit();
 if(streetMode)leaveStreet();
 Menu::open(Menu::NONE);
 auto start=[](){
  replay=false;numEdits=0;motorChoice=0;clearWorld();motorReset();
  memset(keys,0,sizeof keys);
 };
 start();
 transfers();
 start();
 // A solid fragment between the driver's eyes and the door blocks entry.
 {
  auto& bay=HighStreet::Outskirts::parkingBays[0];
  V side={-bay.dir.z,0,bay.dir.x};
  V eye=bay.foot+V{0,1.61f,0}+side*1.9f;
  float distance=3;
  if(LondonParked::findDriver(eye,distance)!=0){
   side=-side;eye=bay.foot+V{0,1.61f,0}+side*1.9f;
  }
  int row=LondonParked::rows(bay.owner).first,id=Phys::body(row,true);
  Phys::attach(id,eye-side*.45f,{.15f,.7f,.15f},row);
  Phys::seal(id);Phys::updateCounts();
  distance=3;
  if(LondonParked::findDriver(eye,distance)==0)fail("London fixture obscured door");
 }
 start();
 int count=0,parts=0;
 for(int owner=160001;owner<170000;owner++){
  auto r=LondonParked::rows(owner);if(!r.first)continue;
  V p=boxes[r.first].p;
  int i=Phys::bodies.n;
  if(LondonParked::release(r.first,p,.1f)||!LondonParked::release(r.first,p,4)||
     Phys::bodies.n!=i+1||!Road::movable(Phys::bodies[i])||
     LondonParked::release(r.first,p,4))fail("London parked release");
  Command bad=edits[numEdits-1];bad.p.x+=1;
  if(LondonParked::valid(bad))fail("London parked stale pose");
  bad=edits[numEdits-1];bad.energy+=.5f;
  if(LondonParked::valid(bad))fail("London parked owner validation");
  int members=0;
  for(int k=Phys::bodies[i].first;k>=0;k=Phys::parts[k].next){
   int row=Phys::parts[k].src;
   if(row<r.first||row>=r.end||!removed[row])fail("London parked stale row");
   members++;
  }
  if(members!=r.end-r.first)fail("London parked incomplete body");
  parts+=members;count++;
 }
 if(count!=194||count!=HighStreet::Outskirts::parked||numEdits!=count)fail("London parked population");
 start();
 // Sweep across the road into a car on each axis, clear of the bay ends.
 // Begin just outside the mirror. Use the same hull and impulse as driving.
 int hits=0;
 for(int axis=0;axis<2;axis++){
  bool hit=false;
  for(int owner=160001;owner<170000&&!hit;owner++){
   auto r=LondonParked::rows(owner);if(!r.first)continue;
   const auto& base=boxes[r.first];if((base.s.x>base.s.z)!=axis)continue;
   V center=base.p;center.y=.144f;
   for(int side=-1;side<=1&&!hit;side+=2){
    V f=axis?V{0,0,float(side)}:V{float(side),0,0};
    float span=0;
    for(int j=r.first;j<r.end;j++)span=mx(span,dot(center-boxes[j].p,f)+ab(dot(boxes[j].s,f))*.5f);
    V foot=center-f*(span+Actors::halfLength(Road::spec(0).mesh)+.028f);
    user.eye=foot+V{0,1.12f,0};user.yaw=atan2f(f.x,-f.z);
    user.mode=2;user.grounded=true;user.v=9;
    if(Road::blocked(foot,user.yaw,true))continue;
    V dx=f*.15f;bool loose=false;
    if(!Road::blocked(foot+dx,user.yaw,false,&loose)||Road::sweep.row<r.first||Road::sweep.row>=r.end)continue;
    int before=numEdits,b=Phys::bodies.n;
    londonDriveStep(dx,1.f/60);
    if(numEdits<before+2||edits[before].id!=-12||edits[numEdits-1].id!=-8||
       Phys::bodies.n<=b||dot(Phys::bodies[b].v,f)<.1f||!(user.v>0&&user.v<9))
     fail("London parked momentum transfer");
    logline("LONDON PARKED impact owner=%d speed=%.3f pushed=%.3f",owner,user.v,dot(Phys::bodies[b].v,f));
    hit=true;hits++;
   }
  }
  if(!hit)fail("London parked missing clear approach");
 }
 for(int i=0;i<8;i++)tick();
 int end=simTick,n=numEdits;U digest=stateHash();
 save();replayStart(true,true);
 if(!replay||numEdits!=n)fail("London parked save");
 for(int i=0;i<end;i++)tick();
 replayCommands();
 if(replay||stateHash()!=digest)fail("London parked replay");
 logline("LONDON PARKED PASS fixtures=%d parts=%d impacts=%d edits=%d hash=%08x",count,parts,hits,n,digest);
}
}
