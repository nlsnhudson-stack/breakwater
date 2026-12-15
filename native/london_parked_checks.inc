// Exercise the generated street fixtures, not a list of fixed owner IDs.
namespace LondonParkedQA {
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
