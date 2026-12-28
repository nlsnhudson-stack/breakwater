// Included in Terrain. The rails and sleepers of a railway are drawn strips with
// nothing solid behind them. A blast near them snaps the rail, bends what is
// left and throws the rest off; where the ground under them goes, so do they.
struct Snap {V p;float r;};
struct Doubt {V p;float r;int until;};
static Phys::Pool<Snap> snaps;
static Doubt doubts[24];static int doubtAt;
namespace Bridges {static void clear();}
static void clearTrack(){Bridges::clear();snaps.n=doubtAt=0;for(auto& d:doubts)d={};}
// 1 a rail, 2 a sleeper.
static int trackKind(int row){ // broken or not
 const Box& b=boxes[row];const U m=b.flags&255u;if(b.group||(b.flags&4096u)||b.s.y<.15f||b.s.y>.18f)return 0;
 if(m==4&&b.s.z<.09f)return World::pose(row)&World::Untouched?1:0;
 return m==6&&ab(b.s.x-.27f)<.02f&&ab(b.s.z-2.5f)<.05f&&(World::pose(row)&World::Untouched)?2:0;
}
static int trackPart(int row){return removed[row]?0:trackKind(row);}
// Every hit anywhere asks for the rails near it, a wreck in a tower several times a
// tick. Which rows of a page are track never changes, so each page is gone through
// once. In the order of the page, as before.
static Phys::Pool<int> trackRows;static int *trackFrom,*trackCount; // from is one more than where, or 0
static void pageTrack(int page,int& from,int& n){
 if(!trackFrom){trackFrom=make<int>(RP);trackCount=make<int>(RP);}
 if(!trackFrom[page]){const Page& g=pages[page];const int at=trackRows.n;for(int k=0;k<g.n;k++){const int row=int(renderRows[g.start+k]&0x7fffffffu);if(trackKind(row))trackRows.add(row);}trackFrom[page]=at+1;trackCount[page]=trackRows.n-at;}
 from=trackFrom[page]-1;n=trackCount[page];
}
template<class F> static void eachStrip(V p,float r,F fn,bool track=false){
 int near[9],most=0;
 for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){const int g=pageOf(p+V{i*24.f,0,j*24.f});bool seen=false;for(int q=0;q<most;q++)seen|=near[q]==g;if(!seen)near[most++]=g;}
 for(int q=0;q<most;q++){const Page& g=pages[near[q]];if(!g.n||p.x+r<g.lo.x||p.x-r>g.hi.x||p.z+r<g.lo.z||p.z-r>g.hi.z)continue;
  int from=0,n=g.n;if(track)pageTrack(near[q],from,n);
  for(int k=0;k<n;k++){const int row=track?trackRows[from+k]:int(renderRows[g.start+k]&0x7fffffffu);const Box& b=boxes[row];const float e=.5f*mx(b.s.x,b.s.z)+r+.2f;if(ab(b.p.x-p.x)>e||ab(b.p.z-p.z)>e||ab(b.p.y-p.y)>r+2)continue;fn(row);}}
}
template<class F> static void eachTrack(V p,float r,F fn){eachStrip(p,r,[&](int row){if(const int part=trackPart(row))fn(row,part);},true);}
static void piece(int row,V p,float half,V from,float force,float yaw){
 const Box& b=boxes[row];const int id=Phys::body(row,false);const bool rail=b.s.z<.09f;Phys::attach(id,p,{half,.5f*b.s.y,rail?.0375f:1.25f},row);Phys::seal(id);auto& q=Phys::bodies[id];q.r=Phys::rotation(yaw,0);q.chip=half<.35f;
 if(force>0)Phys::impulse(id,from,p-from+V{0,1.2f,0},force);
}
// Takes out the stretch of a strip between two places along it.
static bool sever(int row,float from,float to){
 const Box& b=boxes[row];int n=-1;for(int i=0;i<sheets.n;i++)if(sheets[i].row==row)n=i;const float hx=.5f*b.s.x,hz=.5f*b.s.z;from=mx(from,-hx);to=mn(to,hx);if(to-from<.05f)return false;
 if(n<0){Sheet s=sheetOf(row);s.head=flakes.add({-hx,-hz,hx,hz,0,b.rgb,-1});n=sheets.add(s);++sheetCuts;edited(row);cut[row>>3]|=B(1<<(row&7));}
 int at=sheets[n].head,head=-1;bool changed=false;auto keep=[&](Flake f,float a,float e,float lift){if(e-a<.03f)return;f.x=a;f.X=e;f.lift+=lift;f.next=head;head=flakes.add(f);};
 while(at>=0){const int id=at;const Flake f=flakes[id];at=f.next;if(f.X<=from-.9f||f.x>=to+.9f){flakes[id].next=head;head=id;continue;}
  changed|=f.X>from&&f.x<to;
  // The ends stand up a little where the steel was wrenched.
  keep(f,f.x,mn(f.X,from-.9f),0);keep(f,mx(f.x,from-.9f),mn(f.X,from-.4f),.035f);keep(f,mx(f.x,from-.4f),mn(f.X,from),.10f);
  keep(f,mx(f.x,to),mn(f.X,to+.4f),.10f);keep(f,mx(f.x,to+.4f),mn(f.X,to+.9f),.035f);keep(f,mx(f.x,to+.9f),f.X,0);}
 sheets[n].head=head;return changed;
}
static int tear(V p,float r,float force){
 if(!mapMode||flakes.n>400000)return 0;int hits=0;static int list[384];int n=0;eachTrack(p,r,[&](int row,int){if(n<384)list[n++]=row;});
 for(int k=0;k<n;k++){
  const int row=list[k];const bool rail=trackPart(row)==1;const Box& b=boxes[row];const Sheet s=sheetOf(row);const V o=inSheet(s,p);const float hx=.5f*b.s.x,x=clamp(o.x,-hx,hx),y=b.p.y+x*s.rise-p.y,z=rail?o.z:o.z-clamp(o.z,-1.25f,1.25f),near=y*y*.5f+z*z;if(near>r*r)continue;
  const float w=__builtin_sqrtf(r*r-near);auto spot=[&](float t){return b.p+V{t*s.cy,t*s.rise,-t*s.sy};};
  if(!rail){if(ab(o.x)>w)continue;removed[row]=1;edited(row);++hits;if(Phys::bodies.n<30000&&(force>0||row%2))piece(row,b.p,.135f,p,force*.7f,s.yaw);continue;}
  const float a=mx(-hx,o.x-w),e=mn(hx,o.x+w);if(e-a<.05f||!sever(row,a,e))continue;++hits;
  for(float t=a;t<e-.1f;t+=3.2f)snaps.add({spot(.5f*(t+mn(e,t+3.2f))),.5f*(mn(e,t+3.2f)-t)+.1f});
  const int parts=mx(1,int((e-a)/1.7f+.5f));for(int i=0;i<parts;i++)if(Phys::bodies.n<30000){const float h=(e-a)/parts;piece(row,spot(a+(i+.5f)*h),h*.48f,p,force,s.yaw);}
 }
 if(hits)Phys::updateCounts();
 return hits;
}
// Bites a round piece out of a strip that lies flat.
static bool punch(int row,V p,float r){
 const Box& b=boxes[row];int n=-1;for(int i=0;i<sheets.n;i++)if(sheets[i].row==row)n=i;const Sheet s=n<0?sheetOf(row):sheets[n];const V o=inSheet(s,p);const float hx=.5f*b.s.x,hz=.5f*b.s.z,R=r*1.15f;
 const float x=mx(-hx,fl((o.x-R)*2)*.5f),z=mx(-hz,fl((o.z-R)*2)*.5f),X=mn(hx,-fl((-o.x-R)*2)*.5f),Z=mn(hz,-fl((-o.z-R)*2)*.5f);if(X-x<.01f||Z-z<.01f)return false;
 if(n<0){Sheet q=s;q.head=flakes.add({-hx,-hz,hx,hz,0,b.rgb,-1});n=sheets.add(q);++sheetCuts;edited(row);cut[row>>3]|=B(1<<(row&7));}
 int at=sheets[n].head,head=-1;bool changed=false;auto keep=[&](Flake f,float a,float c,float e,float g){if(e-a<.004f||g-c<.004f)return;f.x=a;f.z=c;f.X=e;f.Z=g;f.next=head;head=flakes.add(f);};
 while(at>=0){const int id=at;const Flake f=flakes[id];at=f.next;const float a=mx(x,f.x),c=mx(z,f.z),e=mn(X,f.X),g=mn(Z,f.Z);if(e-a<.004f||g-c<.004f){flakes[id].next=head;head=id;continue;}
  keep(f,f.x,f.z,a,f.Z);keep(f,e,f.z,f.X,f.Z);keep(f,a,f.z,e,c);keep(f,a,g,e,f.Z);
  for(float u=a;u<e-.003f;){const float U_=mn(e,.5f*(fl(u*2+.001f)+1));float from=c;bool open=false;
   for(float v=c;v<g-.003f;){const float V_=mn(g,.5f*(fl(v*2+.001f)+1));const float dx=.5f*(u+U_)-o.x,dz=.5f*(v+V_)-o.z,q=r*(.86f+.28f*lump(.25f*u,.25f*v+row%7));const bool gone=dx*dx+dz*dz<q*q;
    if(gone){if(open)keep(f,u,from,U_,v);open=false;changed=true;}else if(!open){open=true;from=v;}v=V_;}
   if(open)keep(f,u,from,U_,g);u=U_;}}
 sheets[n].head=head;return changed;
}
// Blows a hole through a road or railway in the air, or knocks out its side
// wall. The deck is unseen blocks to stand on and strips to look at; both go.
static int breach(V p,float r,bool walls){
 if(!mapMode||flakes.n>400000)return 0;int cells[128],n=0;float deck=-1e9f;
 query(p,{r,r+1.2f,r},[&](int row){const Box& b=boxes[row];if(n>=128||removed[row]||b.group||b.rgb!=0x808080u||(b.flags&255u)||ab(b.s.x-1.5f)>.01f||ab(b.s.z-1.5f)>.01f||(ab(b.s.y-.8f)>.01f&&ab(b.s.y-1.8f)>.01f)||!(World::pose(row)&World::Unseen))return;
  const bool side=b.s.y>1.5f;if(walls&&!side)return;const float dx=b.p.x-p.x,dz=b.p.z-p.z,top=b.p.y+.5f*b.s.y-(side?1.05f:0);if(dx*dx+dz*dz>r*r||ab(top-p.y)>r+1)return;
  const V low=b.p-V{0,.5f*b.s.y+.06f,0};const float under=groundY(low,60);if(low.y-under<1.2f||low.y-under>58)return;cells[n++]=row;deck=mx(deck,top);});
 if(!n)return 0;
 for(int i=0;i<n;i++){const int row=cells[i];edited(row);Phys::dropSupport06(-2-row);removed[row]=1;Phys::anchored[row]=0;for(int j=0;j<layers.n;j++)if(layers[j].source==row){layers[j].head=-1;indexDirty06=true;}}
 static int list[256];int m=0,base=-1,wall=-1;eachStrip(p,r+1.5f,[&](int row){if(m>=256||removed[row]||boxes[row].group||!(World::pose(row)&World::Untouched)||trackPart(row))return;const Box& b=boxes[row];const Sheet s=sheetOf(row);const V o=inSheet(s,p);const float y=b.p.y+clamp(o.x,-.5f*b.s.x,.5f*b.s.x)*s.rise;if(y>deck+2||y<deck-2.4f-r*.4f||(walls&&y<deck+.2f))return;
  const float dx=mx(0,ab(o.x)-.5f*b.s.x),dz=mx(0,ab(o.z)-.5f*b.s.z);if(dx*dx+dz*dz>r*r)return;list[m++]=row;if(b.s.y>.6f&&b.s.y<1.4f){if(y<deck)base=row;else wall=row;}});
 for(int i=0;i<m;i++){const Box& b=boxes[list[i]];const V d=b.p-p;if(mx(b.s.x,b.s.z)<1.7f){if(d.x*d.x+d.z*d.z<r*r){edited(list[i]);removed[list[i]]=1;}}else if(b.s.y<2.4f)punch(list[i],p,r);}
 // What falls out of it.
 const int count=int(mn(34.f,walls?5+3*r:r*r*2.6f));for(int i=0;i<count&&Phys::bodies.n<30000;i++){
  const U k=U(i)*977u+U(strikes)*131u+U(cells[0]);const int row=wall>=0&&(walls||i%4==0)?wall:base;if(row<0)break;const float a=i*2.39996f,q=r*__builtin_sqrtf((i+.5f)/count)*.92f,h=.16f+.36f*Phys::noise(k)*Phys::noise(k+1);
  const Box& c=boxes[cells[i%n]];const V at=walls?V{c.p.x+(Phys::noise(k+4)-.5f)*1.2f,deck+.2f+.7f*Phys::noise(k+5),c.p.z+(Phys::noise(k+6)-.5f)*1.2f}:V{p.x+q*cosf(a),deck-.45f,p.z+q*sinf(a)};
  const int id=Phys::body(row,false);Phys::attach(id,at,{h,h*(.5f+.4f*Phys::noise(k+2)),h*(.7f+.5f*Phys::noise(k+3))},row);Phys::seal(id);Phys::impulse(id,p,at-p+V{0,.2f,0},.6f);}
 Phys::updateCounts();++strikes;gradeHash=Phys::mix(gradeHash^U(n)*7919u^U(m)*104729u);Phys::lastDamage.work=mx(Phys::lastDamage.work,walls?1.1f:3.f);
 return n;
}
#include "bridges.inc"
// A hit on the world, and what it does to a line near it.
static int trackHit(V p,float strength,int mode,float push){
 if(mode==5)return push>8&&strength>1.2f?breach(p,strength*.9f,true):0;if(strength<.9f)return 0;const int holed=(strength>1.9f?breach(p,mn(5.f,strength*.72f),false):0)+Bridges::hit(p,strength,mode);const float r=mode==2?strength*1.05f:strength*.8f+.25f;const int n=tear(p,r,mn(4.f,strength));
 bool near=n||holed;if(!near&&strength>1.5f)eachTrack(p,strength*2+9,[&](int,int){near=true;});
 if(near)doubts[doubtAt++%24]={p,strength*2+9,Live::simTick+720};return n+holed;
}
// Steel does not hang in the air once the bridge under it has gone.
static void trackTick(){
 Bridges::step();
 if(!mapMode||!doubtAt)return;
 // Nor does a length of it stand on end.
 bool fresh=false;for(auto& d:doubts)fresh|=d.until>Live::simTick;
 if(fresh&&Live::simTick%16==0)for(int i=0;i<Phys::bodies.n;i++){auto& b=Phys::bodies[i];if(!b.asleep||b.pinned||b.base<0||b.first<0||b.falls>5)continue;const Box& c=boxes[b.base];const U m=c.flags&255u;if(c.group||c.s.y<.15f||c.s.y>.18f||!((m==4&&c.s.z<.09f)||(m==6&&ab(c.s.z-2.5f)<.05f)))continue;
  const V a=b.half.x>b.half.z?b.r.x:b.r.z;if(ab(a.y)<.3f||mx(b.half.x,b.half.z)<.3f)continue;V way{a.x,0,a.z};if(a.y<0)way=-way;if(dot(way,way)<.01f)way={Phys::noise(U(i))-.5f,0,.4f};Phys::Mound::fall(i,norm(way));}
 for(auto& d:doubts)if(d.until>Live::simTick&&(d.until-Live::simTick)%24==0){
  V bare[96];int n=0;eachTrack(d.p,d.r,[&](int row,int part){const Box& b=boxes[row];const Sheet s=sheetOf(row);
   if(part==2){if(n<96&&groundY(b.p+V{0,.4f,0},1.7f)<b.p.y-1.2f)bare[n++]=b.p;return;}
   for(float t=-.5f*b.s.x+.4f;t<.5f*b.s.x;t+=.8f){const V p=b.p+V{t*s.cy,t*s.rise,-t*s.sy};if(n>=96||len(p-d.p)>d.r)continue;if(groundY(p+V{0,.4f,0},1.7f)<p.y-1.2f){bool gone=false;for(int i=0;i<snaps.n&&!gone;i++)gone=len(snaps[i].p-p)<snaps[i].r;if(!gone)bare[n++]=p;}}});
  for(int i=0;i<n;i++)tear(bare[i],.45f,0);
 }
}
// Is the steel broken at this place on a rail?
static bool snapped(V p,float r){for(int i=0;i<snaps.n;i++){const V d=snaps[i].p-p;const float w=snaps[i].r+r;if(d.x*d.x+d.z*d.z<w*w&&ab(d.y)<1.5f)return true;}return false;}
