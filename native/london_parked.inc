// The marked bays on London's closes contain ordinary cuttable street rows.
// On first impact release the intact set, then let motorPush's normal -8
// sweep supply the impulse. Replay needs neither a live driver nor a new
// actor slot. A previously cut car retains its existing fragment physics.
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
 if(cmd.id!=-12||cmd.mode||cmd.strength!=0||dot(cmd.d,cmd.d)!=0||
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
 if(!valid(cmd)||(remember&&(replay||numEdits>=8192)))return 0;
 int owner=int(cmd.energy);
 auto r=rows(owner);
 for(int i=r.first;i<r.end;i++)if(removed[i])return 0;
 int id=Phys::body(r.first,false);
 for(int k=ownerStart[owner];k<ownerStart[owner+1];k++){
  int i=ownerRows[k];
  const auto& b=boxes[i];
  Phys::dropSupport06(-2-i);
  removed[i]=1;Phys::anchored[i]=0;
  Phys::attach(id,b.p,b.s*.5f,i);
 }
 Phys::seal(id);
 // Match the London hatchback mass scale. Keep real source materials so
 // further cuts still work on the displaced assembly.
 auto& body=Phys::bodies[id];
 body.mass=mx(body.half.x,body.half.z)>2.1f?.84f:.68f;
 Phys::updateCounts();
 if(remember)edits[numEdits++]=cmd;
 return 1;
}
static bool release(int row,V point,float inward){
 if(streetMode||replay||numEdits>8190||inward<.45f||row<londonBase||row>=streetFirst)return false;
 const auto& b=boxes[row];
 int owner=b.group/100;
 auto r=rows(owner);
 if(row<r.first||row>=r.end||Phys::dist2(point,b.p,b.s*.5f)>.001f)return false;
 return apply({simTick,-12,boxes[r.first].p,{},0,float(owner),0},true)!=0;
}
}
