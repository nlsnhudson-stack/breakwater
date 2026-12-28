// Bell tyres use a round footprint, intersecting the actual support at each
// end of each axle. Sample points on the radius are raised by the tyre arc.
// A small object touching the leading arc compresses the spring progressively.
static float climbHeight(const Type& t){
 return clamp(Coach::Street::plan(t.mesh).radius*.84f,.267f,.374f);
}
static bool bankHeight(V q,float reach,float& y){
 using namespace Phys::Mound;
 const auto* s=spot(at(q.x),at(q.z));
 return s&&s->base<=q.y+reach&&top(q.x,q.z,y);
}
// A shallow scatter is still driven through on its individual pieces.
// Look beyond both axles so a deep bank starts supporting the car at
// its foot, in either direction, before the bonnet can dig in.
static bool deepBank(V p,V f,const Type& t){
 using namespace Phys::Mound;
 if(!mapMode||!count)return false;
 for(int k=-2;k<=2;k++){
  const float end=k<0?t.rear:t.front;
  const V q=p+f*(k*(end+3*cellSize)*.5f);
  const auto* s=spot(at(q.x),at(q.z));
  if(s&&s->h>3*cellSize&&s->base<=p.y+climbHeight(t))return true;
 }
 return false;
}
static bool surface(Axles& a,const Type& t,V p,V f,V right,V h,int* row){
 const float radius=Coach::Street::plan(t.mesh).radius;
 const float reach=climbHeight(t);
 constexpr int samples=7;
 V patches[4][samples];float drop[samples]={};
 for(int k=0;k<samples;k++){
  float d=(k==1||k==2?.49f:k==3||k==4?.845f:0.f)*radius;
  float lateral=k>=5?.077f:0.f;
  V offset=(f*d+right*lateral)*(k&1?-1.f:1.f);
  drop[k]=radius-__builtin_sqrtf(radius*radius-d*d)+(lateral?.012f:0.f);
  for(int i=0;i<4;i++)patches[i][k]=a.foot[i]+offset;
 }
 h.x+=radius+.08f;h.z+=radius+.08f;h.y=.95f;
 V centre=p+V{0,reach-h.y,0};
 query(centre,h,[&](int j){
  const Box& b=boxes[j];if((b.flags&16384))return;
  float y=b.p.y+b.s.y*.5f;
  if(y>p.y+reach&&!Terrain::ignore(j))return;
  for(int i=0;i<4;i++){
   if(y<=a.height[i])continue;
   for(int k=0;k<samples;k++){
    V v=patches[i][k]-b.p;
    if(ab(v.x)>.5f*b.s.x||ab(v.z)>.5f*b.s.z)continue;
    float top=Terrain::topAt(j,patches[i][k]);
    if(top>p.y+reach||top-drop[k]<=a.height[i])continue;
    a.height[i]=top-drop[k];row[i]=j;
   }
  }
 });
 if(Ride::road)for(int i=0;i<4;i++)a.height[i]=mx(a.height[i],Ride::road(a.foot[i]));
 // A heap is a continuous surface, separate from the loose pieces on it.
 // Sample the tyre arcs even when a saved car is already sunk in the heap.
 // Ignore heaps on a different floor above us.
 bool heap=false;
 if(deepBank(p,f,t))for(int i=0;i<4;i++)for(int k=0;k<samples;k++){
  const V q=patches[i][k];float y;
  if(!bankHeight(q,reach,y)||y-drop[k]<=a.height[i])continue;
  a.height[i]=y-drop[k];row[i]=-2;heap=true;
 }
 if(!Phys::pieces)return heap;
 // A single broad-phase visit for all 28 contacts. Test rays in each
 // fragment's local axes so an angled board does not turn into a box step.
 for(int id=0;id<Phys::bodies.n;id++){
  if(id%Phys::spanSize==0&&id/Phys::spanSize<Phys::spans.n){
   const auto& span=Phys::spans[id/Phys::spanSize];
   if(!Phys::together(span.p-centre,span.h+h)){id+=Phys::spanSize-1;continue;}
  }
  auto& b=Phys::bodies[id];
  if(!Phys::together(b.p-centre,b.ext+h))continue;
  bool fixed=b.pinned||b.core;
  if(!fixed&&!b.asleep&&(b.v.y>1.15f||b.v.y< -1.8f||dot(b.v,b.v)>19.f))continue;
  V vertical=b.r.back({0,1,0});
  for(int i=0;i<4;i++){
   V v=a.foot[i]-b.p;
   if(ab(v.x)>b.ext.x+radius+.08f||ab(v.z)>b.ext.z+radius+.08f||b.p.y+b.ext.y<=a.height[i])continue;
   float cap=p.y+reach;
   if(!fixed)cap=mn(cap,a.height[i]+.268f);
   for(int k=0;k<samples;k++){
    V q=b.center+b.r.back(patches[i][k]-b.p);
    for(int part=b.first;part>=0;part=Phys::parts[part].next){
     auto& cell=Phys::parts[part];float lo=-10000,hi=10000;
     for(int j=0;j<3;j++){
      float x=Phys::axis(q-cell.at,j),extent=Phys::axis(cell.h,j),u=Phys::axis(vertical,j);
      if(ab(u)<.00001f){if(ab(x)>extent){lo=1;hi=-1;break;}continue;}
      float mid=-x/u,spread=extent/ab(u);lo=mx(lo,mid-spread);hi=mn(hi,mid+spread);
     }
     float top=p.y+hi;
     if(hi<lo||top>cap||top-drop[k]<=a.height[i])continue;
     a.height[i]=top-drop[k];row[i]=-2;
    }
   }
  }
 }
 return heap;
}
