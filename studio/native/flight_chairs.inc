// Cabin furniture uses original interior triangles and one independent
// moving contact per liberated seat, as in wreck.gd. Loose seats do not
// trigger another structural breach. They tumble and settle on world support.
struct ChairList {U groupSize,indices,n,first[640];};
#include "chair_indices.inc"
static V centreOfSeat[count][640],extentOfSeat[count][640];
// A seat's movement box also encloses the passenger's chest. Keep the
// actual triangles for shots, quantised in seat space to about 4 mm.
struct ChairPoint {B x,y,z;};
static ChairPoint* cover[count];
static void mapSeats(Model& m,int id,B* data){
 auto& list=chairs[id];auto& s=m.spec;
 if(list.groupSize!=s.sections[3])fail("Flight cabin index mismatch");
 if(mapMode&&list.n&&!cover[id])cover[id]=make<ChairPoint>(list.n*list.indices);
 U* ix=(U*)(data+s.vertices*32)+(s.indices-list.groupSize);
 for(U j=0;j<list.n;j++){
  V low={100,100,100},high=-low;
  for(U k=list.first[j];k<list.first[j]+list.indices;k++){
   V p=*(V*)(data+32*ix[k]);
   low=Phys::least(low,p);high=Phys::most(high,p);
  }
  centreOfSeat[id][j]=(low+high)*.5f;extentOfSeat[id][j]=(high-low)*.5f;
  if(cover[id])for(U k=0;k<list.indices;k++){
   const V p=*(V*)(data+32*ix[list.first[j]+k])-low,h=high-low;
   auto pack=[](float v,float span){return B(clamp(v*255.f/mx(span,.0001f)+.5f,0,255));};
   cover[id][j*list.indices+k]={pack(p.x,h.x),pack(p.y,h.y),pack(p.z,h.z)};
  }
 }
}
static void loosenSeat(V point,V velocity);
// Defined beside the wing, nacelle and tail solver so chairs use its
// moving-deck contacts, friction and support checks.
static void tumbleChair(Debris& b,float dt);
