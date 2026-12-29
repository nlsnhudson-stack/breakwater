// What the mound does to loose pieces, and they to it.
namespace Mound {
static V lowest(const Rigid& b,const Part& a){
 auto low=[](float y,float r){return y>0?-r:y<0?r:0.f;};
 return world(b,a)+b.r.turn({low(b.r.x.y,a.h.x),low(b.r.y.y,a.h.y),low(b.r.z.y,a.h.z)});
}
static int bearersOf(const Rigid& b){return b.lane>=StreetBreak::sectionLane&&!b.pinned?StreetBreak::bearers:1<<30;}
static bool carries(const Rigid& b){
 if(!count)return false;int left=bearersOf(b);
 for(int k=b.first;k>=0&&left--;k=parts[k].next){const V q=lowest(b,parts[k]);float y;if(top(q.x,q.z,y)&&q.y<y-sunk+.03f)return true;}
 return false;
}
static void bury(int i){
 changed06(i);const Rigid was=bodies[i];auto& b=bodies[i];
 for(int k=was.first;k>=0;){const int next=parts[k].next;StreetBreak::discard(k);k=next;}
 const int k=StreetBreak::place();parts[k]={was.center,{.02f,.02f,.02f},was.base,-1};
 b.first=k;b.half=b.ext={.02f,.02f,.02f};b.mass=.035f;b.lane=0;b.buried=b.chip=b.asleep=true;b.core=false;b.anchor=-1;b.v={};b.rest=b.quiet=0;b.spin=b.roll=b.spinPitch=0;++buried;
 // What is left of it goes under the ground, or it would hang in the air as a
 // speck wherever the piece was when the mound took it.
 b.p.y=mn(b.p.y-6,(b.owner>0&&StreetBreak::building(b.owner)?StreetBreak::owners[b.owner-StreetBreak::firstOwner].foot:b.p.y)-4);b.prev=b.restPoint=b.p;
}
static float solid(const Rigid& b){float v=0;for(int k=b.first;k>=0;k=parts[k].next)v+=8*volume(parts[k].h);return v;}
static bool swallow(int i){
 if(!StreetBreak::majorCollapse(bodies[i])||bodies[i].buried)return false;
 const Rigid b=bodies[i];const float bulk=solid(b);const int src=parts[b.first].src;
 const float foot=b.owner>0&&StreetBreak::building(b.owner)?StreetBreak::owners[b.owner-StreetBreak::firstOwner].foot:b.p.y-b.ext.y;
 // A large one is spread over all the ground it covers.
 const int n=int(clamp(bulk/.12f,1,18));for(int k=0;k<n;k++){const U s=mix(U(i)*61u+U(k)*17u);pour(b.p+(n>1?V{(noise(s)*2-1)*b.ext.x,0,(noise(s+1)*2-1)*b.ext.z}:V{}),bulk/n,boxes[src].rgb,b.material,foot);}
 bury(i);return true;
}
// A part of the pieces is looked over each tick. Those the mound has closed over are gone.
// Crumbs too small to matter lie on whatever they fell on. When that has moved
// or been swallowed they are gone too, sooner than hang where it was.
static void crumbs(){
 for(int p=frame&63;p<pages.n;p+=64)for(int i=p*32;i<(p+1)*32&&i<bodies.n;i++){
  auto& b=bodies[i];if(!b.asleep||b.first<0||b.pinned||b.vehicle||b.core||b.half.x<.021f||longest(b.half)>.09f||b.owner<=0||!StreetBreak::building(b.owner))continue;
  if(StreetBreak::majorCollapse(b)&&!restingContact(b))bury(i);
 }
}
static void step(){
 if(mapMode)crumbs();if(!count)return;slump();
 for(int p=frame&15;p<pages.n;p+=16){
  const auto& s=spans[p];float y;bool near=false;
  for(int k=0;k<5&&!near;k++)near=top(s.p.x+(k==1?s.h.x:k==2?-s.h.x:0)*.8f,s.p.z+(k==3?s.h.z:k==4?-s.h.z:0)*.8f,y);
  if(!near)continue;
  for(int i=p*32;i<(p+1)*32&&i<bodies.n;i++){
   auto& b=bodies[i];if(b.first<0||b.pinned||b.vehicle||b.core||b.half.x<.021f||!top(b.p.x,b.p.z,y))continue;
   if(StreetBreak::majorCollapse(b)&&b.p.y+(b.asleep?.55f*b.ext.y:b.ext.y+.5f)<y-.04f)bury(i);
  }
 }
}
// A blast digs a hollow, throws up a rim, and lets go what lay on it.
static void crater(V p,float r){
 if(!count)return;float y;if(!top(p.x,p.z,y)||p.y>y+r||p.y<y-r-2)return;r*=1.15f;
 for(int z=at(p.z-r);z<=at(p.z+r);z++)for(int x=at(p.x-r);x<=at(p.x+r);x++){
  Tile* t;Spot* s=spot(x,z,false,&t);if(!s||s->h<=0)continue;const float dx=(x+.5f)*cellSize-p.x,dz=(z+.5f)*cellSize-p.z,q=(dx*dx+dz*dz)/(r*r);if(q>=1)continue;
  const float cut=mn(s->h,.62f*r*(1-q));s->h-=cut;stir(*s,0x6f675c,.25f);wake(t,x,z);
  const float l=__builtin_sqrtf(dx*dx+dz*dz)+.1f;
  const int nx=at(p.x+dx/l*r*1.25f),nz=at(p.z+dz/l*r*1.25f);
  Tile* edge;Spot* e=spot(nx,nz,false,&edge);
  if(e&&e->state==Open){e->due+=cut*.45f;wake(edge,nx,nz);}
 }
 near06(p,{r+1,r+1,r+1},[&](int i){auto& b=bodies[i];if(b.asleep&&!b.pinned&&b.anchor==-1&&b.half.x>.021f){changed06(i);b.asleep=false;b.rest=b.quiet=b.friction=0;}return false;});
}
}
