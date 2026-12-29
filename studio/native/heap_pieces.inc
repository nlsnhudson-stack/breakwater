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
// Do not trade a visible face for a mound. Even a small rotated piece can
// straddle a cell boundary. Check every column under every member.
static bool swallow(int i){
 if(!StreetBreak::exposedTrial){
  const Rigid& b=bodies[i];
  if(!StreetBreak::landed(b))return false;
  const float foot=StreetBreak::owners[b.owner-StreetBreak::firstOwner].foot;
  const int src=parts[b.first].src;
  V p=b.p;p.y-=b.ext.y;
  if(!pour(p,solid(b),boxes[src].rgb,materialOf(src),foot))return false;
  bury(i);
  return true;
 }
 const Rigid& b=bodies[i];
 if(!count||b.buried||b.first<0||!StreetBreak::majorCollapse(b))return false;
 for(int k=b.first;k>=0;k=parts[k].next){
  const Part& a=parts[k];if(!StreetBreak::masonry(a.src))return false;
  const V p=world(b,a),h=b.r.extent(a.h);
  for(int z=at(p.z-h.z);z<=at(p.z+h.z);z++)for(int x=at(p.x-h.x);x<=at(p.x+h.x);x++){
   const Spot* s=spot(x,z);
   if(!s||s->h<.1f||p.y+h.y>s->base+s->h-.18f||p.y-h.y<s->base-.2f)return false;
  }
 }
 bury(i);return true;
}
// A sleeper keeps its exact pose until a support is disturbed. Only
// inspect the cells a moving heap can actually cover.
static void step(){
 if(!count)return;
 slump();
 for(int j=0;j<count;j++){
  const Tile& t=*all[j];if(!t.busy)continue;
  for(int row=0;row<side;row++)for(U bits=t.active[row];bits;bits&=bits-1){
   const int col=__builtin_ctz(bits);
   const auto& s=t.spot[row*side+col];
   if(s.h<.1f)continue;
   V p{(t.x*side+col+.5f)*cellSize,s.base+s.h*.5f,(t.z*side+row+.5f)*cellSize};
   near06(p,{.375f,s.h*.5f,.375f},[&](int i){
    auto& b=bodies[i];
    if(!b.asleep||b.buried||!StreetBreak::majorCollapse(b)||b.p.y+b.ext.y>s.base+s.h-.04f)return false;
    if(at(b.p.x)!=t.x*side+col||at(b.p.z)!=t.z*side+row)return false;
    if(StreetBreak::exposedTrial)swallow(i);
    else{
     if(b.ext.x>.375f||b.ext.z>.375f)return false;
     for(int k=b.first;k>=0;k=parts[k].next)if(!StreetBreak::masonry(parts[k].src))return false;
     if(b.p.y-b.ext.y>=s.base-.2f)bury(i);
    }
    return false;
   });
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
