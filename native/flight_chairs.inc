// Cabin furniture uses original interior triangles and one independent
// moving contact per liberated seat, as in wreck.gd. Loose seats do not
// trigger another structural breach. They tumble and settle on world support.
struct ChairList {U groupSize,indices,n,first[640];};
#include "chair_indices.inc"
static V centreOfSeat[count][640],extentOfSeat[count][640];
static void mapSeats(Model& m,int id,B* data){
 auto& list=chairs[id];auto& s=m.spec;
 if(list.groupSize!=s.sections[3])fail("Flight cabin index mismatch");
 U* ix=(U*)(data+s.vertices*32)+(s.indices-list.groupSize);
 for(U j=0;j<list.n;j++){
  V low={100,100,100},high=-low;
  for(U k=list.first[j];k<list.first[j]+list.indices;k++){
   V p=*(V*)(data+32*ix[k]);
   low=Phys::least(low,p);high=Phys::most(high,p);
  }
  centreOfSeat[id][j]=(low+high)*.5f;extentOfSeat[id][j]=(high-low)*.5f;
 }
}
static void loosenSeat(V point,V velocity){
 auto& a=currentAir();
 constexpr int cap[]={2,4,6,10,8,4,7,10};
 if(a.looseCount>=cap[a.model])return;
 float distance=64.f;int item=-1;
 for(U i=0;i<chairs[a.model].n;i++){
  V delta=centreOfSeat[a.model][i]-point;float d=dot(delta,delta);
  if(d>=distance)continue;
  bool loose=false;
  for(int j=0;j<a.looseCount;j++)if(a.fittings[j].item==i)loose=true;
  if(!loose){item=int(i);distance=d;}
 }
 if(item<0)return;
 // Keep ranges sorted to skip each chair in the original interior pass.
 int slot=a.looseCount++;
 while(slot&&a.fittings[slot-1].item>U(item)){a.fittings[slot]=a.fittings[slot-1];--slot;}
 auto& chair=a.fittings[slot];chair={};chair.item=U(item);
 auto& b=chair.body;b.away=1;b.pivot=centreOfSeat[a.model][item];
 // Retain the motion of the mounting point, including angular velocity.
 // Off-axis tearing imparts a local spin around the seat pedestal.
 auto q=a.orient();V arm=q.rotate(deformed(a,b.pivot)),mount=q.rotate({0,-extentOfSeat[a.model][item].y,0});
 V inherited=a.v;
 if(a.impactTick&&a.age-a.impactTick<16){
  float carry=clamp(.71f-.042f*float(a.age-a.impactTick),0,.71f);
  inherited+=(a.impactV-inherited)*carry;
 }
 V pull=velocity-inherited;
 if(len(velocity)*2<len(inherited))pull=velocity;
 float side=b.pivot.x<0?-1.f:1.f;
 V release=norm(pull)*mn(len(pull)*.31f,5.f)+
           q.rotate({side*mn(2.6f,.021f*len(inherited)),.53f+.016f*len(inherited),0});
 b.p=a.p+arm;b.v=inherited+cross(a.omega,arm)+release;b.mass=.075f;
 b.yaw=a.yaw;b.pitch=a.pitch;b.bank=a.bank;
 V w=a.omega+cross(mount,release)*2.86f;
 b.omega=norm(w)*mn(5.8f,len(w));
}
// Defined beside the wing, nacelle and tail solver so chairs use its
// moving-deck contacts, friction and support checks.
static void tumbleChair(Debris& b,float dt);
