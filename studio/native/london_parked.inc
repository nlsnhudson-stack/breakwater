// The marked bays on London's closes contain ordinary cuttable street rows.
// On first impact release the intact set, then let motorPush's normal -8
// sweep supply the impulse. Replay needs neither a live driver nor a new
// actor slot. Boarding (-13) instead transfers an intact fixture to an
// actor without also spawning debris. Previously cut cars stay physical.
namespace LondonParked {
namespace O=HighStreet::Outskirts;
static O::ParkingRows rows(int owner){
 if(owner<=160000||owner>=170000)return {};
 return O::parkingRows[owner-160000];
}
static bool car(const Phys::Rigid& b){
 auto range=rows(b.owner);
 return range.first&&range.first==b.base&&len(b.half)<2.8f;
}
// A save can only release the exact fixture registered at this position.
// Validate the immutable row table here, then check live cuts on execution.
static bool valid(const Command& cmd){
 if((cmd.id!=-12&&cmd.id!=-13)||(cmd.id==-13&&streetMode)||
    cmd.mode||cmd.strength!=0||dot(cmd.d,cmd.d)!=0||
    !(cmd.energy>160000&&cmd.energy<170000&&cmd.energy==int(cmd.energy)))return false;
 int owner=int(cmd.energy);
 auto r=rows(owner);
 if(!r.first||r.first<londonBase||r.end>streetFirst||r.end<=r.first||
    r.end-r.first!=ownerStart[owner+1]-ownerStart[owner])return false;
 V delta=cmd.p-boxes[r.first].p;
 if(dot(delta,delta)!=0)return false;
 for(int i=r.first;i<r.end;i++){
  const auto& b=boxes[i];
  if(ownerRows[ownerStart[owner]+i-r.first]!=i||b.group!=U(owner*100)||
     !(b.flags&1024u)||(b.flags&(256u|4096u|16384u)))return false;
 }
 return true;
}
static int apply(const Command& cmd,bool remember){
 if(!valid(cmd)||(remember&&(replay||numEdits>=maxEdits())))return 0;
 int owner=int(cmd.energy);
 auto r=rows(owner);
 for(int i=r.first;i<r.end;i++)if(removed[i])return 0;
 int id=cmd.id==-12?Phys::body(r.first,false):-1;
 for(int k=ownerStart[owner];k<ownerStart[owner+1];k++){
  int i=ownerRows[k];
  const auto& b=boxes[i];
  Phys::dropSupport06(-2-i);
  removed[i]=1;Phys::anchored[i]=0;
  if(id>=0)Phys::attach(id,b.p,b.s*.5f,i);
 }
 if(id>=0){
  Phys::seal(id);
  // Match the London hatchback mass scale. Keep real source materials so
  // further cuts still work on the displaced assembly.
  auto& body=Phys::bodies[id];
  body.mass=mx(body.half.x,body.half.z)>2.1f?.84f:.68f;
 }
 Phys::dirty=true;
 Phys::updateCounts();
 if(remember)edits[numEdits++]=cmd;
 return 1;
}
// Immutable lookup is also used to rebuild actor seeds after loading.
static bool driverData(int row,V& foot,V& dir,int& kind,U& colour){
 if(U(row)>=U(O::parked))return false;
 auto& bay=O::parkingBays[row];
 auto r=rows(bay.owner);
 if(!r.first||r.end<=r.first+1)return false;
 // Read back the installed chassis centre so any final street levelling
 // or whole-fixture adjustment also moves the actor's spawn.
 const auto& base=boxes[r.first];
 foot=base.p-V{0,.3165f,0};dir=bay.dir;
 kind=mx(base.s.x,base.s.z)<4?11:0;
 colour=boxes[r.first+1].rgb;
 return true;
}
static int findDriver(V eye,float& best){
 if(streetMode||replay||numEdits>=maxEdits())return -1;
 int result=-1;
 for(int row=0;row<O::parked;row++){
  auto& bay=O::parkingBays[row];
  auto r=rows(bay.owner);
  V delta=eye-boxes[r.first].p;
  if(dot(delta,delta)>25.f)continue;
  // The bays face cardinal directions. Unioning their actual world rows
  // includes the mirrors and bumpers and respects the narrower bay track.
  V lo=boxes[r.first].p,hi=lo;
  bool intact=true;
  for(int i=r.first;i<r.end;i++){
   if(removed[i]){intact=false;break;}
   const auto& b=boxes[i];V h=b.s*.5f;
   lo=Phys::least(lo,b.p-h);hi=Phys::most(hi,b.p+h);
  }
  if(!intact)continue;
  float distance=__builtin_sqrtf(Phys::dist2(eye,(lo+hi)*.5f,(hi-lo)*.5f));
  if(distance>2.2f||distance>=best)continue;
  V sight=boxes[r.first+1].p-eye,normal={};
  float range=len(sight);
  if(range>.001f){
   sight=sight*(1.f/range);
   int hit=ray(eye,sight,range,normal);
   if(hit<r.first||hit>=r.end||Actors::trafficRay(eye,sight,range,normal)>=0)continue;
  }
  best=distance;result=row;
 }
 return result;
}
static bool takeDriver(int row){
 if(streetMode||U(row)>=U(O::parked))return false;
 int owner=O::parkingBays[row].owner;
 auto r=rows(owner);
 return r.first&&apply({simTick,-13,boxes[r.first].p,{},0,float(owner),0},true)!=0;
}
static bool release(int row,V point,float inward){
 if(streetMode||replay||numEdits>maxEdits()-2||inward<.45f||row<londonBase||row>=streetFirst)return false;
 const auto& b=boxes[row];
 int owner=b.group/100;
 auto r=rows(owner);
 if(row<r.first||row>=r.end||Phys::dist2(point,b.p,b.s*.5f)>.001f)return false;
 return apply({simTick,-12,boxes[r.first].p,{},0,float(owner),0},true)!=0;
}
}
