// Hedges, bushes and low branches do not stop anything with an engine. What a
// car or a plane goes through is simply gone, a section at a time, in a burst
// of leaves, and costs a little speed. No pieces are made and nothing is worked
// out for them.
namespace Greenery {
static bool leafy(int row){return (boxes[row].flags&255u)==8u&&!removed[row]&&boxes[row].group>=100;}
static void clear(int row,V v,float burst){
 const Box b=boxes[row];edited(row);Phys::dropSupport06(-2-row);removed[row]=1;Phys::anchored[row]=0;Phys::dirty=true;
 const float size=mx(b.s.x,mx(b.s.y,b.s.z));V way=v*.16f;way.y=ab(way.y)+1.4f;
 puff({b.p,clamp(burst*(.16f+.13f*size),.12f,.62f),b.rgb&0xffffffu,8u,way});
}
// One section. Its place names it, so a saved game finds it again.
static int apply(const Command& cmd,bool remember){
 if(remember&&(replay||numEdits>=maxEdits()-64))return 0;
 int found=-1;query(cmd.p,{.03f,.03f,.03f},[&](int row){if(found<0&&leafy(row)&&len(boxes[row].p-cmd.p)<.02f)found=row;});
 if(found<0)return 0;
 clear(found,cmd.d,cmd.strength);if(remember)edits[numEdits++]=cmd;return 1;
}
// Everything leafy that touches one of up to three boxes laid along f, r and u.
struct Shape {V at,half;};
static float brush(V p,V f,V r,V u,const Shape* shapes,int n,V v,float far,int most){
 if(replay||!mapMode)return 0;
 int rows[24],k=0;most=most>24?24:most;
 // Use the projected extents of the fuselage and wings. The old
 // cube included entire streets far above and below a level aircraft.
 V reach{};
 const V along=Phys::mag(f),up=Phys::mag(u),side=Phys::mag(r);
 for(int i=0;i<n;i++){
  const auto& s=shapes[i];
  const V offset=f*s.at.x+u*s.at.y+r*s.at.z;
  const V extent=along*s.half.x+up*s.half.y+side*s.half.z;
  reach=Phys::most(reach,Phys::mag(offset)+extent);
 }
 reach=Phys::least(reach+V{.02f,.02f,.02f},{far,far,far});
 query(p,reach,[&](int row){
  if(k>=most||!leafy(row))return;
  const Box& b=boxes[row];const V d=b.p-p,h=b.s*.5f;const V q{dot(d,f),dot(d,u),dot(d,r)};
  const V e{ab(f.x)*h.x+ab(f.y)*h.y+ab(f.z)*h.z,ab(u.x)*h.x+ab(u.y)*h.y+ab(u.z)*h.z,ab(r.x)*h.x+ab(r.y)*h.y+ab(r.z)*h.z};
  for(int i=0;i<n;i++){const auto& s=shapes[i];
   if(ab(q.x-s.at.x)<s.half.x+e.x*.8f&&ab(q.y-s.at.y)<s.half.y+e.y*.8f&&ab(q.z-s.at.z)<s.half.z+e.z*.8f){rows[k++]=row;return;}}
 });
 float felt=0;
 for(int i=0;i<k;i++){const Box b=boxes[rows[i]];if(execute({simTick,-15,b.p,v,1.f,0,0},true))felt+=mn(4.f,b.s.x*b.s.y*b.s.z);}
 return felt;
}
static void car(float dt); // with the driving, in street_driving.inc
}
