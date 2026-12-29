// An aircraft that has come down is solid wherever its skin is whole. What stands
// in the way of it is cut out of the building, loose rubble is shouldered aside,
// and it comes to lie on top of what is left.
namespace SolidHull {
struct Body {Attitude q;V o;float z0,z1;int part;};
static int bodies(const State& a,Body* out){
 const float l=length(a.model)*.5f;int n=0;out[n++]={a.orient(),a.p,-l*.92f+a.crush,a.snapped?a.seam:l*.82f,0};
 if(a.snapped&&a.piece[1].away){const auto q=a.piece[1].orient();out[n++]={q,a.piece[1].p-q.rotate(a.piece[1].pivot),tailFrom(a),l*.82f,1};}return n;
}
// Whether the skin is whole on that side of the body, and a little way round.
static bool whole(const State& a,V s,float z,V d){
 const V across{-d.y,d.x,0};for(int k=0;k<5;k++)if(emptySkinOf(a,V{s.x,s.y,z}+d*(s.z*.97f)+(k==1?across*.35f:k==2?across*-.35f:k==3?V{0,0,.4f}:k==4?V{0,0,-.4f}:V{})))return false;return true;
}
struct Tally {int points,walls,remains,rubble,heap,land,own;};
// Whether that is inside of the tail that broke off, or of the length before it.
static bool inTail(const State& a,V p){
 if(!a.snapped)return false;for(int k=0;k<2;k++){const auto& b=a.piece[k?int(aftBay):1];if(!b.away)continue;const V l=b.orient().inverse(p-b.p)+b.pivot;
  const float lo=k?a.seam:tailFrom(a),hi=k?b.hi:length(a.model)*.40f;if(l.z<lo+.2f||l.z>hi)continue;const V s=CrashFX::section(fleet[a.model],l.z);if(len(V{l.x-s.x,l.y-s.y,0})<s.z*.92f)return true;}
 return false;
}
// For the checks: what there is inside of the body where nothing may have got in.
static bool tellPoke;static int told;
static Tally tally(const State& a){
 Tally t={};Body b[2];const int n=bodies(a,b);
 for(int e=0;e<n;e++)for(float z=b[e].z0+.5f;z<b[e].z1-.5f;z+=.7f){const V s=CrashFX::section(fleet[a.model],z);if(s.z<.5f)continue;
  for(int k=0;k<24;k++){const float an=(k%12)*.5235988f,f=k<12?.8f:.45f;const V d{cosf(an),sinf(an),0};if(!whole(a,s,z,d))continue;
   const V p=b[e].o+b[e].q.rotate(V{s.x,s.y,z}+d*(s.z*f));const V h{.03f,.03f,.03f};++t.points;bool wall=false,land=false;
   query(p,h,[&](int r){const Box& x=boxes[r];if(x.flags&4096u)land=true;else if(!Terrain::ignore(r)&&ab(p.x-x.p.x)<x.s.x*.5f&&ab(p.y-x.p.y)<x.s.y*.5f&&ab(p.z-x.p.z)<x.s.z*.5f)wall=true;});
   if(tellPoke&&told<26){if(land){++told;float g=-1000;query(p,{.05f,30,.05f},[&](int r){if(boxes[r].flags&4096u)g=mx(g,World::topAt(r,p.x,p.z));});logline("TELL land z %.1f angle %d f %.2f at %.1f %.2f %.1f land top %.2f terrain floor %.2f up %.2f nose %.2f v %.2f",z,k%12,f,p.x,p.y,p.z,g,Terrain::floor(p+V{0,.02f,0},60,-1000),b[e].q.y.y,b[e].q.z.y,len(a.v));}
    else query(p,h,[&](int r){const Box& x=boxes[r];if(!(x.flags&4096u)&&!Terrain::ignore(r)){++told;logline("TELL box z %.1f angle %d f %.2f flags %x group %u size %.2f %.2f %.2f",z,k%12,f,x.flags,x.group,x.s.x,x.s.y,x.s.z);}});}
   if(land&&Terrain::floor(p+V{0,.02f,0},60,-1000)<-900&&floorY(p+V{0,6,0},6)<p.y)land=false;
   bool fixed=false,loose_=false;Phys::near06(p,h,[&](int i){auto& r=Phys::bodies[i];if(r.first<0||r.half.x<.021f||r.vehicle||!Phys::together(r.p-p,r.ext+h))return false;for(int c=r.first;c>=0;c=Phys::parts[c].next){V nn;float depth;if(Phys::intersect(Phys::world(r,Phys::parts[c])-p,r.r,Phys::parts[c].h,Phys::flat,h,nn,depth)&&depth>.001f){(r.pinned?fixed:loose_)=true;if(tellPoke&&told<26){++told;logline("TELL body z %.1f angle %d pinned %d core %d asleep %d lane %d owner %d base flags %x half %.2f %.2f %.2f mass %.1f",z,k%12,r.pinned,r.core,r.asleep,r.lane,r.owner,boxes[r.base].flags,r.half.x,r.half.y,r.half.z,r.mass);}return false;}}return false;});
   float y;const bool heap=Phys::Mound::top(p.x,p.z,y)&&y>p.y&&y<p.y+8;
   t.own+=!e&&inTail(a,p);t.walls+=wall;t.land+=land;t.remains+=fixed;t.rubble+=loose_;t.heap+=heap;}}
 return t;
}
// ---- Rubble ---------------------------------------------------------------------
// One length of the body, as it lies: what is in it is moved out through the nearest
// side, crumbs are ground up, and a heap under it is pressed down. It is kept among
// the edits, so that a replay moves the same stones. Sectors with no skin are left.
constexpr int sectors=24,order=-16;
struct Length {V c,u,right,up;float half,r;int mask;bool last;};
static Length lengthOf(const Command& c){
 Length s;s.c=c.p;s.half=len(c.d);s.u=s.half>.01f?c.d/s.half:V{0,0,1};s.right=norm(cross(s.u,ab(s.u.y)>.95f?V{1,0,0}:V{0,1,0}));s.up=cross(s.right,s.u);s.r=c.strength;s.mask=c.mode;s.last=c.energy>.5f;return s;
}
static int sectorOf(const Length& s,V o){return int((atan2f(dot(o,s.up),dot(o,s.right))+3.14159265f)*(sectors/6.2831853f)+sectors)%sectors;}
static V sectorWay(const Length& s,int k){const float a=(k+.5f)*(6.2831853f/sectors)-3.14159265f;return s.right*cosf(a)+s.up*sinf(a);}
// How far into it a piece reaches, and on which side it would leave.
static float reaches(const Length& s,const Phys::Rigid& b,V& out){
 const V rel=b.p-s.c;const float along=dot(rel,s.u);
 const float bound=len(b.half);
 if(ab(along)>s.half+bound||len(rel-s.u*along)>s.r+bound)return 0;
 float most=0;for(int k=b.first;k>=0;k=Phys::parts[k].next){const auto& a=Phys::parts[k];const V at=Phys::world(b,a)-s.c;
  const V half=a.h;
  // Reject a complete member before the expensive sample lattice. The
  // bounding sphere covers every rotated corner, even of a long beam.
  const float axial=dot(at,s.u),reach=len(half)+.002f;
  if(ab(axial)>s.half+reach)continue;
  const V lateral=at-s.u*axial;
  const float radius=s.r+reach-most;
  if(dot(lateral,lateral)>radius*radius)continue;
  const int nx=half.x>.35f?2:1,ny=half.y>.35f?2:1,nz=half.z>.35f?2:1;
  for(int x=-nx;x<=nx;x++)for(int y=-ny;y<=ny;y++)for(int z=-nz;z<=nz;z++){const V p=at+b.r.turn({half.x*x/nx,half.y*y/ny,half.z*z/nz});const float l=dot(p,s.u);if(ab(l)>s.half)continue;const V o=p-s.u*l;const float in=s.r-len(o);if(in<=most)continue;if(!(s.mask>>sectorOf(s,o)&1))continue;most=in;}}
 if(most>0){V o=rel-s.u*along;if(len(o)<.12f*s.r)o=s.right*(dot(o,s.right)<0?-1.f:1.f);out=norm(o);if(out.y<-.45f){V side{out.x,0,out.z};side=side-s.u*dot(side,s.u);side.y=0;if(len(side)<.05f)side=V{s.right.x,0,s.right.z}*(dot(o,s.right)<0?-1.f:1.f);out=norm(norm(side)+V{0,.05f,0});}}
 return most;
}
// A rail, a frame, a gutter: too thin to be cut through, it is knocked off instead.
static bool thin(const Phys::Rigid& b){return b.pinned&&mn(b.half.x,mn(b.half.y,b.half.z))<.11f&&b.mass<.8f;}
static bool loosePiece(const Phys::Rigid& b){return b.first>=0&&(b.pinned||b.half.x>=.021f)&&!b.core&&!b.vehicle&&(!b.pinned||thin(b));}
static int apply(const Command& c,bool remember){
 if(!(c.strength>.2f&&c.strength<6&&len(c.d)<8))return 0;const Length s=lengthOf(c);int n=0;const V h=Phys::mag(s.u)*s.half+V{s.r,s.r,s.r};
 static int near_[2048];int found=0;Phys::near06(s.c,h,[&](int i){if(found<2048&&loosePiece(Phys::bodies[i])&&Phys::together(Phys::bodies[i].p-s.c,Phys::bodies[i].ext+h))near_[found++]=i;return false;});
 // Cell overlap may return the same piece repeatedly. Keep first-hit
 // order and the original candidate cap without a quadratic scan.
 int seen[4096]={};
 for(int e=0;e<found;e++){const int i=near_[e];int slot=Phys::mix(U(i))&4095;
  while(seen[slot]&&seen[slot]!=i+1)slot=(slot+1)&4095;
  if(seen[slot])continue;seen[slot]=i+1;
  auto& b=Phys::bodies[i];V out;const float deep=reaches(s,b,out);if(deep<.06f*s.r)continue;++n;const float big=mx(b.half.x,mx(b.half.y,b.half.z));
  if(Phys::StreetBreak::majorCollapse(b)&&((big<.17f&&deep>.22f*s.r)||(s.last&&deep>.16f*s.r))&&Phys::Mound::swallow(i))continue;
  Phys::changed06(i);if(b.pinned){b.pinned=false;b.age=0;}b.asleep=false;b.anchor=-1;b.rest=b.quiet=b.friction=0;b.p+=out*mn(deep*.6f,.30f);const float going=dot(b.v,out),want=1.2f+2.2f*mn(1,deep);if(going<want)b.v+=out*(want-going);
 }
 // The heap under it, and what of one has come up into it.
 for(float x=s.c.x-h.x;x<=s.c.x+h.x+.7f;x+=Phys::Mound::cellSize)for(float z=s.c.z-h.z;z<=s.c.z+h.z+.7f;z+=Phys::Mound::cellSize){
  Phys::Mound::Tile* t=nullptr;const int cx=Phys::Mound::at(x),cz=Phys::Mound::at(z);auto* q=Phys::Mound::spot(cx,cz,false,&t);if(!q||q->h<=.03f)continue;
  const V o{(cx+.5f)*Phys::Mound::cellSize-s.c.x,0,(cz+.5f)*Phys::Mound::cellSize-s.c.z};const float l=dot(o,s.u);const V across=o-s.u*l;const float w=__builtin_sqrtf(across.x*across.x+across.z*across.z);if(ab(l)>s.half+.4f||w>s.r*.98f)continue;
  const float bottom=s.c.y+s.u.y*l-__builtin_sqrtf(s.r*s.r-w*w);if(q->base+q->h<=bottom+.05f||q->base>s.c.y)continue;q->h=mx(0,bottom-q->base);q->due=0;if(q->h<.03f)q->h=0;Phys::Mound::wake(t,cx,cz);++n;}
 if(n)Phys::updateCounts(true);
 if(n&&remember&&numEdits<maxEdits())edits[numEdits++]=c;return n;
}
// ---- And whatever still stands ------------------------------------------------------
static int cuts,shoves; // for the checks
static void step(State& a){
 if(!mapMode||replay||!a.crashed||numEdits>maxEdits()-9000)return;const float v=len(a.v)+len(a.omega)*length(a.model)*.3f;const bool still=v<.6f;
 const int every=still?(a.crashAge>1200?60:a.crashAge>420?20:6):3;
 Body b[2];const int n=bodies(a,b);int cut_=0;const float r0=fleet[a.model].spec.radius,pace=r0*1.5f;
 for(int e=0;e<n;e++){const int m=int(clamp((b[e].z1-b[e].z0)/pace+.5f,1,40));const float each=(b[e].z1-b[e].z0)/m;
  // Each length has its turn, a few every tick, so that no one tick does the lot.
  for(int j=0;j<m;j++){if((a.age+a.model+j)%every)continue;const float z=b[e].z0+each*(j+.5f);const V s=CrashFX::section(fleet[a.model],z);if(s.z<.4f)continue;const float r=s.z*.96f;
   Command c{simTick,order,b[e].o+b[e].q.rotate({s.x,s.y,z}),b[e].q.z*(each*.5f),r,still&&a.crashAge>200?1.f:0.f,0};Length l=lengthOf(c);const V h=Phys::mag(l.u)*l.half+V{r,r,r};
   bool rubble=false,stands=false;V where{};l.mask=(1<<sectors)-1;float worst=.10f*r;
   auto masked=[&]{if(c.mode)return;for(int k=0;k<sectors;k++){const V w=b[e].q.inverse(sectorWay(l,k));if(whole(a,s,z,norm(V{w.x,w.y,0})))c.mode|=1<<k;}l.mask=c.mode;if(!c.mode)c.mode=1<<30;};
   Phys::near06(c.p,h,[&](int i){auto& q=Phys::bodies[i];if(q.first<0||q.half.x<.021f||q.vehicle||!Phys::together(q.p-c.p,q.ext+h))return false;const bool fixed=(q.pinned||q.core)&&!thin(q);if(rubble&&!fixed)return false;V out;float in=reaches(l,q,out);if(in<.06f*r)return false;if(!c.mode){masked();in=reaches(l,q,out);if(in<.06f*r)return false;}if(!fixed)rubble=true;else if(in>worst){worst=in;stands=true;}return false;});
   if(!rubble&&Phys::Mound::count)for(int k=-1;k<2&&!rubble;k++){float y;const V p=c.p+c.d*(.6f*k);rubble=Phys::Mound::top(p.x,p.z,y)&&y>p.y-r+.06f&&y<p.y+r*1.5f;if(rubble)masked();}
   if(!stands)query(c.p,h,[&](int i){if(stands||Terrain::ignore(i))return;const Box& x=boxes[i];if(x.flags&(4096u|512u))return;for(int k=-2;k<=2&&!stands;k++){const V at=c.p+c.d*(.5f*k);const V near_=Phys::least(Phys::most(at,x.p-x.s*.5f),x.p+x.s*.5f)-at;const V o=near_-l.u*dot(near_,l.u);if(len(near_)>r*.88f)continue;masked();stands=l.mask>>sectorOf(l,len(o)>.01f?o:l.up)&1;}});
   if(stands&&cut_<(still?3:2)&&a.cutCount<6){ // through what stands there, as wide as the body and no wider
    ++cut_;++a.cutCount;V way=a.v;if(len(way)<1.5f)way=b[e].q.z*-3.f;for(int k=-1;k<2;k+=2)cuts+=execute({simTick,0,c.p+c.d*(.5f*k),way,r*1.06f,.22f,0},true)>0;rubble=true;}
   if(rubble){masked();if(c.mode!=1<<30)shoves+=execute(c,true)>0;}
  }}
}
}
