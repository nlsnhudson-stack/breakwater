// Phys::Patch. Bell chip bodies keep their original material on every part.
// Vehicle lanes -1..-24 identify the source bay. Old panel releases have
// lane zero and retain the original impulse-only response on replay.
namespace CarBits {
static bool tagged(const Rigid& b){return b.vehicle&&b.lane<0&&b.lane>=-24;}
struct Cell {
 V p,h,lo,hi;
 U ink;
 int zone,slot,root,next,id;
 bool struck;
};
static Pool<Cell> cells;
static int heads[24];
static void clear(){
 cells.n=0;
 for(int& head:heads)head=-1;
}
static int root(int i){
 while(cells[i].root!=i){
  cells[i].root=cells[cells[i].root].root;
  i=cells[i].root;
 }
 return i;
}
// Split long strips only at release. Weld touching layers and trim within
// a limited span so a thin panel flies with its handles and painted detail.
static void add(int zone,V p,V h,U ink,float span,int slot=-1,bool struck=true){
 if(h.x<=0||h.y<=0||h.z<=0)return;
 if(longest(h)*2>span){
  int edge=majorAxis(h);V d={};
  setAxis(d,edge,axis(h,edge)*.5f);
  add(zone,p-d,h-d,ink,span,slot,struck);
  add(zone,p+d,h-d,ink,span,-1,struck);
  return;
 }
 int n=cells.n;
 cells.add({p,h,p-h,p+h,ink,zone,slot,n,heads[zone],-1,struck});
 for(int i=heads[zone];i>=0;i=cells[i].next){
  auto& q=cells[i];if(q.struck!=struck||(q.ink>>24)!=(ink>>24))continue;
  bool wheel=zone>=20&&span==1.19f;
  if(!wheel&&!together(p-q.p,h+q.h+V{.004f,.004f,.004f}))continue;
  int a=root(i),b=root(n);if(a==b)continue;
  V lo=least(cells[a].lo,cells[b].lo),hi=most(cells[a].hi,cells[b].hi);
  if(longest(hi-lo)>span+.0001f)continue;
  if(b<a){int t=a;a=b;b=t;}
  cells[b].root=a;cells[a].lo=lo;cells[a].hi=hi;
 }
 heads[zone]=n;
}
// Mass in the same concrete-volume units as the traffic solver. No
// per-part mass floor, so splitting painted sheet metal conserves weight.
static float density(int zone,U ink){
 return (ink>>24)==5?.06525f:zone>=20?.2755f:.145f;
}
template<class Launch>static void build(int reuse,Launch launch){
 // Consume each original slot once on a second cut. A part may move
 // between rigid bodies but must never go missing from the render pool.
 for(int i=0;i<cells.n;i++){
  auto& c=cells[i];auto& g=cells[root(i)];
  if(g.id<0){
   g.id=reuse>=0?reuse:body(0,false);reuse=-1;changed06(g.id);
   auto& b=bodies[g.id];b={};b.first=b.anchor=-1;
   b.lane=-1-c.zone;b.vehicle=b.chip=true;b.material=int(c.ink>>24);
   b.center=(g.lo+g.hi)*.5f;b.half=(g.hi-g.lo)*.5f;
  }
  auto& b=bodies[g.id];Part part={c.p,c.h,0,b.first,c.ink};
  if(c.slot>=0){parts[c.slot]=part;b.first=c.slot;}
  else b.first=parts.add(part);
  b.mass+=8.f*volume(c.h)*density(c.zone,c.ink);
 }
 for(int i=0;i<cells.n;i++)if(cells[i].id>=0){
  int id=cells[i].id;
  bodies[id].mass=mx(.00000001f,bodies[id].mass);
  launch(id,cells[i]);
 }
}
// Slice a detached cluster in its rotating rest frame. The struck patch
// separates from connected remnants. A broad second blow across the
// entire cluster tears it along its longest dimension.
static int recut(int id,V local,V swept,Impact& a){
 Rigid parent=bodies[id];int zone=-1-parent.lane;
 int axisId=majorAxis(parent.half);
 float half=axis(parent.half,axisId),centre=axis(parent.center,axisId);
 float split=clamp(axis(local,axisId),centre-.55f*half,centre+.55f*half);
 V reach=swept+V{a.r,a.r,a.r};bool hit=false;
 clear();
 for(int k=parent.first;k>=0;k=parts[k].next){
  auto& q=parts[k];V low=q.at-q.h,high=q.at+q.h;
  if(dist2(local,q.at,q.h+swept)>=a.r*a.r){
   add(zone,q.at,q.h,q.paint,1.25f,k,false);continue;
  }
  hit=true;
  if(low.x>=high.x||low.y>=high.y||low.z>=high.z){
   // A clipped trim edge can be thinner than one ULP in local space.
   add(zone,q.at,q.h,q.paint,1.25f,k,true);continue;
  }
  V lo=most(low,local-reach),hi=least(high,local+reach);
  int slot=k;
  auto emitPiece=[&](V l,V u,bool struck){
   V h=(u-l)*.5f;
   if(h.x<=0||h.y<=0||h.z<=0)return;
   add(zone,l+h,h,q.paint,struck?.21f:1.25f,slot,struck);slot=-1;
  };
  // Peel up to six disjoint strips. Absorb tiny edge slivers into
  // the struck core instead of spawning copies of the same panel.
  for(int d=0;d<3;d++){
   if(axis(lo-low,d)>.022f){
    V u=high;setAxis(u,d,axis(lo,d));emitPiece(low,u,false);setAxis(low,d,axis(lo,d));
   }
   if(axis(high-hi,d)>.022f){
    V l=low;setAxis(l,d,axis(hi,d));emitPiece(l,high,false);setAxis(high,d,axis(hi,d));
   }
  }
  if(half>.041f&&split-axis(low,axisId)>.022f&&axis(high,axisId)-split>.022f){
   V u=high;setAxis(u,axisId,split);emitPiece(low,u,false);setAxis(low,axisId,split);
  }
  emitPiece(low,high,true);
 }
 if(!hit)return 0;
 int count=0;
 for(int i=0;i<cells.n;i++)if(i==cells[i].root)++count;
 if(count<2){impulse(id,a.p,a.v,a.r);return 1;}
 build(id,[&](int child,const Cell& c){
  remap(child,parent);auto& b=bodies[child];
  U seed=mix(frame*73u+child*157u+id*263u);
  V out=norm(b.p-a.p+V{noise(seed)-.5f,.23f,noise(seed+1)-.5f}*.21f);
  float kick=(c.struck?1.f:.37f)*(.9f+noise(seed+2)+mn(6,a.r*2.f));
  b.v+=(out+norm(a.v)*.69f+V{0,.36f,0})*kick;
  b.spin+=kick*(2*noise(seed+3)-1);b.roll+=kick*(2*noise(seed+4)-1);
  b.spinPitch+=kick*(2*noise(seed+5)-1);
 });
 puff({a.p,.34f,cells[0].ink&0xffffffu,PuffVisualOnly|U(parent.material),parent.v});
 ++a.rows;
 return count;
}
}
