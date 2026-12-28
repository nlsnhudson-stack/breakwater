// Nothing in a heap may lie as it could not lie. A piece whose weight is not over
// what carries it tips off, a slab on its edge falls flat, and one too large to
// have come through the fall whole breaks up.
namespace Mound {
enum Flaw {Sound,Massive,OnEdge,Tipping,Jutting};
constexpr float widest=1.15f;
static bool carried(int self,V q,float reach){
 float y;if(top(q.x,q.z,y)&&y>q.y-reach)return true;
 const V h{.06f,.5f*reach+.03f,.06f},p=q-V{0,.5f*reach-.03f,0};bool found=false;
 query(p,h,[&](int row){if(found||Terrain::ignore(row))return;const Box& b=boxes[row];found=ab(b.p.y-p.y)<b.s.y*.5f+h.y&&ab(b.p.x-p.x)<b.s.x*.5f+h.x&&ab(b.p.z-p.z)<b.s.z*.5f+h.z;});
 if(found||Terrain::overlap(p,h))return true;
 near06(p,h,[&](int i){
  if(i==self)return false;auto& b=bodies[i];if(b.first<0||b.half.x<.021f||!together(b.p-p,b.ext+h))return false;
  for(int k=b.first;k>=0;k=parts[k].next){V n;float depth;if(intersect(world(b,parts[k])-p,b.r,parts[k].h,flat,h,n,depth)&&depth>.001f)return found=true;}
  return false;
 });
 return found;
}
// What is wrong with the way it lies, and which way it would go.
static int flaw(int i,V& way){
 const Rigid& b=bodies[i];const float size=longest(b.half);way={};
 if(size>widest||8*volume(b.half)>1.5f)return Massive;
 const V rise{ab(b.r.x.y),ab(b.r.y.y),ab(b.r.z.y)};const int up=majorAxis(rise),u=(up+1)%3,v=(up+2)%3;
 const int thin=axis(b.half,u)<axis(b.half,v)?u:v;
 V across=b.r.col(thin);across.y=0;
 if(axis(b.half,up)>1.7f*axis(b.half,thin)&&axis(b.half,up)>.34f){way=norm(across)*(noise(U(b.base)*7u)<.5f?-1.f:1.f);return OnEdge;}
 const V down=b.r.col(up)*((up==0?b.r.x.y:up==1?b.r.y.y:b.r.z.y)>0?-axis(b.half,up):axis(b.half,up));
 const V a=b.r.col(u)*(axis(b.half,u)*.86f),c=b.r.col(v)*(axis(b.half,v)*.86f);const float reach=.09f+.10f*size;
 V met[9];int n=0;float out=0;
 for(int k=0;k<9;k++){const V arm=a*float(k%3-1)+c*float(k/3-1);if(carried(i,b.p+down+arm,reach))met[n++]=arm;}
 if(!n){V m;float y;way=top(b.p.x,b.p.z,y,&m)?m:across;way.y=0;way=norm(way);return Tipping;}
 for(int k=0;k<8;k++){
  const V e{sinf(k*.7853982f),0,cosf(k*.7853982f)};float most=-1e9f;for(int j=0;j<n;j++)most=mx(most,dot(met[j],e));
  if(most<-.05f*size){way=e;return Tipping;}
  const float end=ab(dot(a,e))+ab(dot(c,e));if(end-most>out){out=end-most;way=e;}
 }
 return out>.62f&&out>.62f*size?Jutting:Sound;
}
static void fall(int i,V way){
 changed06(i);auto& b=bodies[i];b.asleep=false;b.rest=b.quiet=b.friction=0;b.anchor=-1;++b.falls;
 const V turn=cross(V{0,1,0},way);const float gain=1.9f+.5f*b.falls;
 b.roll+=dot(turn,rotation(b.yaw,0).z)*gain;b.spinPitch+=dot(turn,b.r.x)*gain;b.v+=way*(.75f+.25f*b.falls)+V{0,.25f,0};
}
static int crumbledAt,crumbled,stirred;
static bool loose(const Rigid& b){return b.first>=0&&!b.pinned&&!b.vehicle&&!b.core&&b.owner>=70000&&StreetBreak::building(b.owner)&&longest(b.half)>.27f;}
// True where the piece is no longer to be left as it is.
static bool judge(int i){
 if(!loose(bodies[i]))return false;V way;const int f=flaw(i,way);if(!f)return false;
 if((f==OnEdge||f==Tipping)&&bodies[i].falls<3){fall(i,way);return true;}
 if(crumbledAt!=frame){crumbledAt=frame;crumbled=0;}
 if(++crumbled>5){auto& b=bodies[i];if(b.asleep)return false;b.rest=b.quiet=0;return true;}
 const V p=bodies[i].p;const float size=longest(bodies[i].half);if(!mapMode||frame-stirred<90)puff({p,clamp(.25f+.3f*size,.3f,1.f),0x94897a,PuffVisualOnly|1048576u|3u,{0,.3f,0}});
 Answer a{};a.impact=p;a.normal={0,1,0};a.force=3;a.count=1;a.struck=-2;
 if(!StreetBreak::shatter(i,a,true))swallow(i,1);
 return true;
}
// Those already at rest are looked at again while anything is still moving.
static void review(){
 if(!count)return;if(moving>40)stirred=frame;if(frame-stirred>560||frame<stirred)return;
 // Review four neighbours at a time instead of all 32 from a dense
 // page together. Every sleeper still gets a turn every 256 ticks.
 const int group=(frame>>5)&7;
 for(int p=frame&31;p<pages.n;p+=32){
  const int first=p*32+4*((group+(p>>5))&7);
  for(int i=first;i<first+4&&i<bodies.n;i++)if(bodies[i].asleep)judge(i);
 }
}
}
