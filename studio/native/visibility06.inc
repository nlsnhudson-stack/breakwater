// All collision and damaged geometry remains resident. This separate, read-only
// projection of the London rows has no eviction and never substitutes a solid
// block for an open facade. The renderer still receives exact source poses.
#ifdef LONDON_PLUS
namespace Live { extern int simTick,numEdits; extern bool split; static void lostRoad(V p,float r); }
namespace Render { extern float daylight; }
#endif
namespace Phys {static bool broken(int owner);}
namespace Visibility06 {
// Keep all eight projection bits without limiting a shared world to 16M rows.
constexpr U RowMask=0x7fffffffu,Indoors=0x80000000u;
// On a map, the same bit of a chosen row asks for the block behind its walls.
constexpr U BehindWall=0x80000000u;
// Window glass is solid to look at from 119 m.
constexpr float glassShut=125.f;
static B* rowRank;
constexpr int groupSide=8, groups=RC/groupSide, layers=12;
struct Group { V center;float radius;int first,end; };
struct Tile { V center;float radius;int key;U head; };
struct Task { int key,count,start; int band; bool cached; int base; int roofs,roofN; int block; };
// Sloping roofs among the rows sent this frame. They are drawn on their own, and
// the workers note where they are, so nobody has to go through every row again.
static int* roofAt;static int roofTotal;
struct History { V eye,dir,velocity,turn;int tick;U frame; };
struct Demand { int count[2]; U frame[2]; };
struct View {
 V ahead,turn,travel,shadowDrop;
 float casterDistance;
 float focal,altitude,tx,ty,nx,ny;
 U frame;
 int channel,prepareCount;
 bool jumped;
};
static View view;
static History eyes[2];
static Group region[groups*(RZ/groupSide)];
static Tile* tiles;
static Demand* visits;
static Task* tasks;
// This frame's chosen rows, one page after another. Room is taken as needed.
static U* scratch;static Q scratchRoom;
static void needScratch(Q rows){
 Q bytes=(rows*4+0xffffff)&~Q(0xffffff),most=(Q(renderCount)*5+0x1ffffff)&~Q(0xffffff);
 if(bytes>most)bytes=most;if(bytes<=scratchRoom)return;
 if(!VirtualAlloc((B*)scratch+scratchRoom,bytes-scratchRoom,0x1000,4))fail("Row selection");
 scratchRoom=bytes;
}
static B* retained;
static int tileN,regionN,taskN,shadowEnd,wideEnd,skylineCount;
static float reach2[256];
static inline U mixRow(U r){
 r^=r>>16;r*=0x7feb352du;r^=r>>15;r*=0x846ca68bu;return r^(r>>16);
}

// Rank encodes projected area at a 2160 px reference height and 63 degree FOV.
// The second axis matters: a drainpipe and a facade of equal length should
// never turn on together. A stable per-row phase overlaps neighbouring scales.
// 255 means a real silhouette member, independent of distance or altitude.
static U rank(int r){
 const Box& b=boxes[r];V s=b.s;
 float w=mx(s.x,s.z),h=s.y,d=mn(s.x,s.z),a=mx(w,h),second=mx(d,mn(h,w));
 int mat=b.flags&255;
 bool building=b.group>=100,room=b.flags&(512|8192),street=b.flags&1024;
 #ifdef LONDON_PLUS
 if(r<detailRows&&Details::tapers[r])return 255;
 #endif
 if(!room&&!street&&!(b.flags&2048)){
  // Every original ground edge, including banks and small islands, cuts the
  // existing dynamic Thames surface. Never replace it with a distant plane.
  // The bed of a river or the sea is only ever seen from close by.
  if(mapMode&&!building&&mat==1&&b.p.y+.5f*h< -6.5f)return 75;
  if(!building&&(mat==1||(mat==2&&d>=2.f)||(w>44&&d>1)))return 255;
  if(building){
   float top=b.p.y+.5f*h;
   bool wall=mat==3||mat==5||mat==0||mat==4;
   if((wall&&h>.42f&&w*h>18.f)||(h>8&&w>.45f)||
      (top>4&&w*d>55&&h>.08f&&mat!=7)||(top>34&&wall&&w*h>4.6f)){
    // A map is many miles across: a house wall goes once it is two or three
    // pixels in the haze, and a tower stays on the skyline from anywhere.
    if(mapMode){const float size=__builtin_sqrtf(a*second)*.925f+a*.075f,range=1100.f+330.f*size+(top>34?2500.f:0);if(range<8000)return U(__builtin_sqrtf(range*8.f)+.5f);}
    return 255;}
  }
 }
 float face=__builtin_sqrtf(a*second);
 if(mapMode&&World::indoors(r))return U(__builtin_sqrtf(8.f*clamp(15.f+450.f*(face*.925f+a*.075f),30.f,240.f))+.5f);
 float size=face*.925f+a*.075f;
 // The pieces of one wire come and go together, or it hangs in the air in bits.
 if(mapMode&&street&&mat==4&&(b.rgb&0xffffffu)==0x18232au&&d<.075f&&h<.15f&&w>.45f)return U(__builtin_sqrtf(8.f*(d>.04f?1300.f:260.f))+.5f);
 float range;
 if(room){
  // The pane shader reaches full opacity at 119m. Screen out small furniture
  // sooner on steep views, retain full close interiors including lift portals.
  range=110+mn(78,size*40);
 }else if(b.flags&2048)range=166+size*238;
 else if(street)range=mapMode&&mat==8?mn(3600,260+640*size):121+mn(1380,205*size); // hedges and woods shape a view for miles
 else if(building){
  float priority=(mat==5?307.f:mat==3?274.f:mat==0?211.f:mat==4?184.f:160.f);
  range=119+priority*size;
 }else range=117+size*211;
 // Staggering independent pieces avoids turning a whole city block on at
 // once. The full-detail core and pane handoff are never staggered away.
 float phase=(mixRow(U(r))&65535)*(1.f/65535.f);
 range=mx(room?119.f:116.f,range*(.83f+.34f*phase));
 return U(mn(254, __builtin_sqrtf(range*8.f)+.5f));
}
// Stable counting sort. No job ever writes to another page's rows. The same
// workspace becomes the per-view compaction buffer after the launch barrier.
static void order(int from,int end){
 int widest=0;for(int i=from;i<end;i++)widest=pages[tiles[i].key].n>widest?pages[tiles[i].key].n:widest;
 U* hold=make<U>(widest);
 for(int i=from;i<end;i++){
  Tile& tile=tiles[i];const Page& p=pages[tile.key];
  int counts[256]={};
  U* rows=renderRows+p.start;
  for(int j=0;j<p.n;j++){
   U row=rows[j],v=rank(row);++counts[v];rowRank[row]=B(v);
  }
  int offset=0;
  for(int k=255;k>=0;k--){int n=counts[k];counts[k]=offset;offset+=n;}
  for(int j=0;j<p.n;j++)hold[counts[rowRank[rows[j]]]++]=rows[j];
  memcpy(rows,hold,sizeof(U)*p.n);
  if(mapMode)for(int j=0;j<p.n;j++)if(World::indoors(int(rows[j])))rows[j]|=Indoors;
  tile.head=rowRank[rows[0]&RowMask];
  int solid=0;while(solid<p.n&&rowRank[rows[solid]&RowMask]==255)++solid;
  __atomic_fetch_add(&skylineCount,solid,__ATOMIC_RELAXED);
 }
 dealloc(hold);
}
static float eased(float);
// One block as it is drawn.
static inline Draw drawn(int r){
 const Box& b=boxes[r];U flags=b.flags;
 #ifdef LONDON_PLUS
 if(Details::rotated(r)){auto& q=Details::pose(r);return {b.p,q.h,b.rgb,flags,q.yaw,q.tilt};}
 if(mapMode)if(const U q=World::pose(r))return {b.p,b.s*.5f,facadeInk(b),flags,World::yawOf(q),World::tiltOf(q)};
 if(r<detailRows)flags|=Details::tapers[r];
 else if(r>=streetFirst||(londonBase&&r>=londonBase))flags|=HighStreet::taper(r);
 #endif
 return {b.p,b.s*.5f,r>=streetFirst||r<4143488||r>=londonLots?facadeInk(b):b.rgb,flags,0,0};
}
#include "street_pages.inc"
#include "far_blocks.inc"
void prepare(){
 if(tiles)return;
 if(nbox>int(RowMask))fail("London rows exceed render key");
 double start=now();
 for(int i=0;i<255;i++){float d=i*i*.125f;reach2[i]=d*d;}
 reach2[255]=1.e30f;
 int active=0;
 for(int k=0;k<RP;k++)active+=pages[k].n!=0;
 tiles=make<Tile>(active);tasks=make<Task>(active);
 visits=make<Demand>(RP);
 rowRank=make<B>(nbox);scratch=(U*)VirtualAlloc(nullptr,(Q(renderCount)*5+0x1ffffff)&~Q(0xffffff),0x2000,4);if(!scratch)fail("Row selection");retained=make<B>(renderCount);
 visible=make<Draw>(MAX_DRAW);
 for(int gz=0;gz<RZ/groupSide;gz++)for(int gx=0;gx<groups;gx++){
  int first=tileN;
  V low{1.e7f,1.e7f,1.e7f},high=-low;
  for(int zz=0;zz<groupSide;zz+=FarBlocks::side)for(int xx=0;xx<groupSide;xx+=FarBlocks::side)
  for(int z=zz;z<zz+FarBlocks::side;z++)for(int x=xx;x<xx+FarBlocks::side;x++){
   int key=(gz*groupSide+z)*RC+gx*groupSide+x;
   const Page& p=pages[key];if(!p.n)continue;
   tiles[tileN++]={p.center,p.radius,key,0};
   for(int j=0;j<3;j++){
    (&low.x)[j]=mn((&low.x)[j],(&p.lo.x)[j]);
    (&high.x)[j]=mx((&high.x)[j],(&p.hi.x)[j]);
   }
  }
  if(first!=tileN)region[regionN++]={(low+high)*.5f,.5f*len(high-low),first,tileN};
 }
 parallel(tileN,16,order);
 StreetPages::prepare();FarBlocks::prepare();
 if(!mapMode)Merge06::analyse(renderRows,renderCount);
 logline("VIS06 prepare regions=%d pages=%d rows=%d permanent=%d ms=%.2f",
   regionN,tileN,renderCount,skylineCount,(now()-start)*1000);
}
// The histories are independent. A cut/teleport never needs a preparatory
// frame. Existing rows already cover turns through 180 degrees at both eyes.
static void predict(int channel){
 History& eye=eyes[channel];
 #ifdef LONDON_PLUS
 int tick=Live::simTick;float pixelScale=clamp(float(Quality::lines())/2160.f,.94f,1.28f);
 #else
 int tick=eye.tick+1;float pixelScale=1;
 #endif
 V delta=camera.eye-eye.eye;
 int step=tick-eye.tick;
 view.jumped=!eye.frame||step<0||step>12||dot(delta,delta)>45*45||dot(eye.dir,camera.dir)<.62f;
 if(view.jumped)eye.velocity=eye.turn={};
 else if(step>0){
  float rate=60.f/float(step);
  V v=delta*rate,spin=(camera.dir-eye.dir)*rate;
  eye.velocity=eye.velocity*.54f+v*.46f;
  eye.turn=eye.turn*.62f+spin*.38f;
 }
 if(view.jumped||step>0){eye.eye=camera.eye;eye.dir=camera.dir;eye.tick=tick;}
 view.frame=++eye.frame;view.channel=channel;
 view.travel=eye.velocity*mn(.72f,125.f/mx(1,len(eye.velocity)));
 view.ahead=camera.eye+view.travel;
 view.turn=norm(camera.dir+eye.turn*mn(.26f,.74f/mx(.01f,len(eye.turn))));
 view.ty=camera.tanHalfY;view.tx=view.ty*camera.aspect;
 view.nx=__builtin_sqrtf(1+view.tx*view.tx);view.ny=__builtin_sqrtf(1+view.ty*view.ty);
 view.altitude=clamp((camera.eye.y-14.f)/330.f,0.f,1.f);
 view.focal=clamp(.615f*pixelScale/camera.tanHalfY,.94f,1.6f)*(1+.10f*view.altitude);
 #ifdef LONDON_PLUS
 view.focal*=Quality::reach[Quality::picks.distance];
 #endif
 float day=1.f;
 #ifdef LONDON_PLUS
 day=Render::daylight;
 #endif
 float altitude=.162f+(streetView(camera.eye)?.395f:.58f)*clamp((day-.32f)/.68f,0,1)+.46f*(1-clamp(day/.32f,0,1));
 view.shadowDrop={.684f/altitude,-1.f,-.434f/altitude};
 view.casterDistance=388.f+mn(760,view.altitude*760);
 #ifdef LONDON_PLUS
 view.casterDistance*=Quality::casters[Quality::picks.shadows];
 #endif
 view.prepareCount=0;
}
static inline bool frustum(V delta,float radius,float z){
 return z>=-radius&&ab(dot(delta,camera.right))<=z*view.tx+radius*view.nx&&
        ab(dot(delta,camera.up))<=z*view.ty+radius*view.ny;
}
// A tower outside the camera cone may project into it. Test the swept
// sphere against all five planes, in the same solar direction as the two
// shadow maps, down to the original river bed. No dependence on prior frames.
static inline bool castsIntoView(V d,float r,float top){
 if(top<2.f)return false;
 V e=d+view.shadowDrop*(top+4.3f);
 float z=dot(d,camera.dir),w=dot(e,camera.dir);
 if(mx(z,w)<-r)return false;
 float a=dot(d,camera.right),b=dot(e,camera.right),x=z*view.tx,y=w*view.tx;
 if(mx(a+x,b+y)<-r*view.nx||mx(x-a,y-b)<-r*view.nx)return false;
 a=dot(d,camera.up);b=dot(e,camera.up);x=z*view.ty;y=w*view.ty;
 return mx(a+x,b+y)>=-r*view.ny&&mx(x-a,y-b)>=-r*view.ny;
}
static inline bool fullTile(V delta,float radius,float z){
 return z>=radius&&ab(dot(delta,camera.right))+radius*view.nx<=z*view.tx&&
        ab(dot(delta,camera.up))+radius*view.ny<=z*view.ty;
}
constexpr int casterBand=4;
// In a very wide view, things beyond a hundred metres are simplified a little
// sooner, so there is always room for what moves: ships, cars and people.
constexpr int roomy=1750000;constexpr float untouched=110;
static float easing[8]={1,1,1,1,1,1,1,1};
static float eased(float closest){return closest>untouched?easing[view.channel&7]:1.f;}
static inline int layer(float dist){
 // Coarse front-to-back order reduces fragments shaded through solid blocks.
 // Unlike a draw limit, crossing these boundaries never retires geometry.
 if(dist<240)return int(mx(0.f,dist)*(4.f/240.f));
 if(dist<1024)return 4+int((dist-240)*(4.f/784.f));
 return int(mn(float(layers-1),8+(dist-1024)/755.f));
}
// The undamaged deep line is enclosed except at the nine stairheads.
// Bound every possible sightline to an above-ground page at the ceiling
// plane. A shadow caster inside the existing shadow range stays live.
// Once there is any edit the ordinary path handles arbitrary openings.
static bool portalCull=true;
static bool hiddenByRoof(const Page& p){
 V eye=camera.eye;
 if(p.lo.y<-.92f)return false;
 float a=(-.96f-eye.y)/(p.hi.y-eye.y);
 float b=(-.96f-eye.y)/(p.lo.y-eye.y);
 V l=p.lo-eye,h=p.hi-eye;
 auto low=[&](float v){return mn(v*a,v*b);};
 auto high=[&](float v){return mx(v*a,v*b);};
 float z0=eye.z-merseyOrigin.z+low(l.z),z1=eye.z-merseyOrigin.z+high(h.z);
 if(z0< -1918||z1>2398)return false;
 if(eye.x+low(l.x)>-301||eye.x+high(h.x)<-313)return true;
 int stop=fl((z0-54)/480)+1;
 return z1<stop*480+30;
}
// A section in reach, before it is known whether something stands in front of it.
struct Candidate {int tile;float depth,closest;bool caster,veiled,casts,full;int block;};
static Candidate* candidates;static int candidateN,candidateRoom;
static void veil(int from,int end){
 for(int k=from;k<end;k++){auto& c=candidates[k];if(c.caster||c.closest<=34.f)continue;if(c.block){const auto& b=FarBlocks::all[c.block-1];c.veiled=Sight::hidden(b.lo,b.hi);continue;}const Page& p=pages[tiles[c.tile].key];c.veiled=Sight::hidden(p.lo,p.hi);}
}
// What else has to be known of each: does it throw a shadow into view, and is
// all of it in view.
static void weigh(int from,int end){
 for(int k=from;k<end;k++){auto& c=candidates[k];if(c.block){const auto& b=FarBlocks::all[c.block-1];c.casts=(c.veiled||c.caster)&&c.closest<=view.casterDistance&&castsIntoView(b.center-camera.eye,b.radius,b.hi.y);continue;}const Tile& t=tiles[c.tile];const V d=t.center-camera.eye;const float r=t.radius;
  c.casts=(c.veiled||c.caster)&&c.closest<=view.casterDistance&&castsIntoView(d,r,pages[t.key].hi.y);
  c.full=!c.veiled&&!c.caster&&(fullTile(d,r,c.depth)||(dot(d,d)<(76-r)*(76-r)&&r<=76));}
}
// Groups of blocks in reach, and where each may put what it finds.
struct Reach {int group,at,n,close,far;};static Reach* reaches;static int reachN,reachRoom;static float reachScale06;
static void seek(int from,int end){
 const bool blocks=FarBlocks::usable();const float farFrom=FarBlocks::from();
 for(int q=from;q<end;q++){
  Reach& out=reaches[q];const Group& group=region[out.group];out.n=out.close=out.far=0;
  for(int i=group.first;i<group.end;i++){
   if(blocks){const int key=tiles[i].key,k=FarBlocks::at[key/RC/FarBlocks::side*FarBlocks::across+key%RC/FarBlocks::side];const auto& b=FarBlocks::all[k];
    if(b.first==i){const V d=b.center-camera.eye;const float away=len(d)-b.radius;
     if(away>farFrom){i=b.end-1;out.far+=b.end-b.first;if(!b.upTo[FarBlocks::band(b,away)])continue;const float depth=dot(d,camera.dir);
      candidates[out.at+out.n++]={b.first,depth,away,!frustum(d,b.radius,depth),false,false,false,k+1};continue;}}}
   const Tile& tile=tiles[i];V d=tile.center-camera.eye;
   float depth=dot(d,camera.dir),r=tile.radius;
   float sq=dot(d,d),closest=mx(0,__builtin_sqrtf(sq)-r);
   // Tile streaming: detailed bubble near players, silhouette-only far.
   // Far non-silhouette tiles use a tightened reach so detail budget/RAM
   // working set stays flat however dense the city gets; rank-255
   // silhouette members always pass. Collision/damage stay resident.
   float reachScale=reachScale06;
   if(Stream06::enabled&&closest>420.f&&tile.head<255)reachScale*=.72f;
   if(closest<=420.f)++out.close;else ++out.far;
   if(mapMode)reachScale*=eased(closest);
   if(closest*closest>reach2[tile.head]*reachScale*reachScale)continue;
   bool caster=closest>76&&!frustum(d,r,depth);
   candidates[out.at+out.n++]={i,depth,closest,caster,false,false,false,0};
  }
 }
}
static void gather(){
 bool bell=streetView(camera.eye);
 bool underground=portalCull&&merseyMode&&!Live::numEdits&&camera.eye.y< -2.8f&&camera.eye.y> -7.4f&&
  ab(camera.eye.x+302.f)<9.8f&&ab(camera.eye.z-merseyOrigin.z-240)<2150;
 Sight::begin(view.channel);
 StreetPages::Backstage::take();StreetPages::spread();StreetPages::trim();++StreetPages::stamp;taskN=0;Stream06::detailedTiles=Stream06::silhouetteTiles=0;
 float scale=view.focal*1.16f;
 if(candidateRoom<tileN){candidateRoom=tileN;candidates=make<Candidate>(tileN);}
 candidateN=reachN=0;int room=0;
 for(int k=0;k<regionN;k++){
  const Group& group=region[k];V g=group.center-camera.eye;
  if(districtAt(group.center.z)!=activeDistrict())continue;
  float z=dot(g,camera.dir);
  float lead=235.f+view.altitude*525.f;
  float pad=group.radius+mx(lead,view.casterDistance);
  if(!frustum(g,group.radius,z)&&dot(g,g)>pad*pad)continue;
  if(reachN==reachRoom){const int room=reachRoom?reachRoom*2:4096;auto* p=make<Reach>(room);if(reaches){memcpy(p,reaches,sizeof(Reach)*size_t(reachN));dealloc(reaches);}reaches=p;reachRoom=room;}
  reaches[reachN++]={k,room,0,0,0};room+=group.end-group.first;
 }
 reachScale06=scale;parallel(reachN,16,seek);
 for(int q=0;q<reachN;q++){const Reach& a=reaches[q];if(a.n&&a.at!=candidateN)__builtin_memmove(candidates+candidateN,candidates+a.at,sizeof(Candidate)*size_t(a.n));candidateN+=a.n;if(Stream06::enabled){Stream06::detailedTiles+=a.close;Stream06::silhouetteTiles+=a.far;}}
 if(Sight::ready())parallel(candidateN,64,veil);
 parallel(candidateN,64,weigh);
 int veiled=0;for(int k=0;k<candidateN;k++)veiled+=candidates[k].veiled;
 Sight::told(candidateN,veiled);
 const float lead=235.f+view.altitude*525.f;
 if(FarBlocks::usable()){for(int q=0;q<candidateN;q++)if(const int k=candidates[q].block)FarBlocks::want(k-1);FarBlocks::refresh();}
 {
  for(int q=0;q<candidateN;q++){
   const auto& it=candidates[q];
   if(it.block){
    if((it.veiled||it.caster)&&!it.casts)continue;
    const auto& b=FarBlocks::all[it.block-1];const int k=FarBlocks::band(b,it.closest),n=b.upTo[k];
    if(n)tasks[taskN++]={tiles[b.first].key,n,0,layer(it.closest),true,k,0,0,it.block};
    continue;
   }
   const Tile& tile=tiles[it.tile];
   const float r=tile.radius,closest=it.closest;const bool caster=it.caster;
   // Lamps within 30 m light the street whether they are in sight or not.
   if(it.veiled){
    if(bell&&Stream06::enabled&&closest<=138.f)StreetPages::later(tile.key,closest);
    if(it.casts)tasks[taskN++]={tile.key,-3,0,layer(closest),false,0};
    continue;
   }
   if(caster&&!it.casts){
    // A sliding guard band on the outside of the live frustum. Pre-touch
    // the sorted working sets for impending turns without submitting them.
    V future=tile.center-view.ahead;
    if(closest<lead&&dot(future,view.turn)>-r&&view.prepareCount<64){
     const Page& p=pages[tile.key];
     __builtin_prefetch(renderRows+p.start,0,2);
     if(boxes.plain)__builtin_prefetch(boxes+(renderRows[p.start]&RowMask),0,2);
     ++view.prepareCount;
    }
    continue;
   }
   if(underground&&closest>98&&hiddenByRoof(pages[tile.key])&&!it.casts)continue;
   int band=layer(closest);
   // Negative count tells the worker that the whole page is in view.
   bool full=it.full;
   Task& task=tasks[taskN++];task={tile.key,caster?-2:full?-1:0,0,band,false,0};
   // Always submit every near row. A fast vehicle can cross a page in
   // either direction with no missing frame while residency catches up.
   if(bell&&Stream06::enabled&&closest<=138.f)StreetPages::want(taskN-1,closest);
  }
 }
 StreetPages::acquireAll();
}
// Compact independent row ranges. Hysteresis applies only to rows actually
// eligible at the preceding frame in this view. Stale page bits cannot keep
// a removed row, a hidden glyph, tree or altered road alive.
static void selectRows(int from,int end){
 const float whole=view.focal*view.focal;
 float shut=glassShut;
 #ifdef LONDON_PLUS
 shut*=mn(1.f,Quality::reach[Quality::picks.distance]);
 #endif
 const float shut2=shut*shut;
 int channel=view.channel;B mask=B(1<<channel);
 for(int k=from;k<end;k++){
  Task& t=tasks[k];if(t.cached)continue;const Page& p=pages[t.key];Demand& old=visits[t.key];
  int prior=!view.jumped&&old.frame[channel]+1==view.frame?old.count[channel]:0;
  bool full=t.count==-1,behind=t.count==-3,shadowOnly=t.count==-2||behind;
  int n=0,at=0;
  float centerDist=len(p.center-camera.eye);
  float nearD=mx(0,centerDist-p.radius);
  const float ease=mapMode?eased(nearD):1,focal2=whole*ease*ease;
  float lo=nearD*nearD/(focal2*1.16f*1.16f);
  float hi=(centerDist+p.radius)*(centerDist+p.radius)/focal2;
  for(;at<p.n;at++){
   int source=p.start+at;U entry=renderRows[source];int r=int(entry&RowMask);
   float threshold=reach2[rowRank[r]];if(threshold<lo)break;
   if(removed[r]||Doors::veiled(r))continue;
   #ifdef LONDON_PLUS
   if((r<detailRows&&Details::hidden[r])||Terrain::hide(r,camera.eye))continue;
   #endif
   const Box& b=boxes[r];
   if(entry&Indoors){V d=b.p-camera.eye;if(dot(d,d)>shut2&&!Phys::broken(int(b.group/100)))continue;}
   if(threshold<hi||!full||(b.flags&(512|8192))){
    V delta=b.p-camera.eye;
    float sq=dot(delta,delta);
    if((b.flags&(512|8192))&&ab(delta.y)>23.f&&sq>78.f*78.f)continue;
    if(!full&&(behind||sq>76*76)){
     if(shadowOnly&&((b.flags&(512|8192))||(entry&Indoors)))continue;
     float radius=len(ext(b));
     if(shadowOnly||!frustum(delta,radius,dot(delta,camera.dir))){
      if((b.flags&(512|8192))||(b.flags&255)==5||radius<.85f||
         sq>view.casterDistance*view.casterDistance||!castsIntoView(delta,radius,b.p.y+b.s.y*.5f))continue;
     }
    }
    if(threshold<hi){
     float ahead=dot(delta,camera.dir);
     // Approximate projected pixel area between radial and axial depth.
     float projected=.86f*sq+.14f*ahead*ahead;
     B& bits=retained[source];bool keep=at<prior&&(bits&mask);
     if(projected>threshold*focal2*(keep?1.14f:1.f)){
      bits&=B(~mask);continue;
     }
    }
   }
   // Only rows close to their projected cutoff need a history bit.
   if(threshold<hi*1.35f)retained[source]|=mask;
   scratch[t.base+n++]=r;
   if(mapMode&&b.s.y<.95f&&b.s.x*b.s.z>=20&&n<p.n+p.n/4){
    const V d=b.p-camera.eye;if(dot(d,d)>150*150&&(!Phys::broken(int(b.group/100))||StreetPages::closed(U(b.group)))&&World::backed(r))scratch[t.base+n++]=U(r)|BehindWall;}
  }
  old.count[channel]=at;old.frame[channel]=view.frame;t.count=n;
 }
}
// Greedy-merge compaction (live): replace a selected run with one marker
// instance. A run merges only when every constituent was selected
// consecutively in this task, all are alive (runAlive), and none carries
// per-row dressing (rotated pose, taper, joinery role) a merged Draw would
// lose. Anything else falls back to individual rows, so carve/damage is
// never masked. Toggle: Merge06::enabled (Settings > Engine).
static void mergeTasks(int from,int end){
 if(!Merge06::enabled||!Merge06::runs)return;
 for(int k=from;k<end;k++){
  Task& t=tasks[k];if(t.cached)continue;int read=t.base;
  int write=0;
  for(int i=0;i<t.count;){
   int r=int(scratch[read+i]);
   int runIdx=(r<nbox&&Merge06::rowRun)?Merge06::rowRun[r]-1:-1;
   bool merged=false;
   if(runIdx>=0&&runIdx<Merge06::runN){
    const Merge06::Run& run=Merge06::runs[runIdx];
    if(run.count>1&&i+run.count<=t.count&&
       Merge06::constituent(run,renderRows,0)==r&&
       Merge06::runAlive(run,renderRows)){
     merged=true;
     for(int j=0;j<run.count&&merged;j++){
      int c=Merge06::constituent(run,renderRows,j);
      if(int(scratch[read+i+j])!=c||(boxes[c].rgb&0x03000000u))merged=false;
      #ifdef LONDON_PLUS
      else if(Details::rotated(c)||(c<detailRows&&Details::tapers[c])||
              (c>=londonBase&&c<streetFirst&&londonBase&&HighStreet::taper(c)))merged=false;
      else if(Details::Joinery06::roles&&c<Details::Joinery06::limit&&Details::Joinery06::roles[c])merged=false;
      #endif
     }
     if(merged){
      scratch[read+write++]=Merge06::markRun(runIdx);
      i+=run.count;
     }
    }
   }
   if(!merged)scratch[read+write++]=scratch[read+i++];
  }
  t.count=write;
 }
}
static void submit(int from,int end){
 for(int k=from;k<end;k++){
  Task& t=tasks[k];int read=t.base;t.roofN=0;
  if(t.block)continue; // on the graphics card already
  if(t.cached){
   int n=t.start+t.count>MAX_DRAW?MAX_DRAW-t.start:t.count;
   // The rest is on the graphics card already.
   if(mapMode&&n>StreetPages::table[t.key].foliage)n=StreetPages::table[t.key].foliage;
   if(n>0)memcpy(visible+t.start,StreetPages::table[t.key].stream,n*sizeof(Draw));
   continue;
  }
  for(int i=0;i<t.count&&t.start+i<MAX_DRAW;i++){
   U entry=scratch[read+i];
   if(mapMode&&(entry&BehindWall)){visible[t.start+i]=World::backingOf(int(entry&RowMask));continue;}
   if(Merge06::isMarker(entry)){
    const Box& b=Merge06::runs[Merge06::markerRun(entry)].merged;
    visible[t.start+i]={b.p,b.s*.5f,facadeInk(b),b.flags,0,0};continue;
   }
   visible[t.start+i]=drawn(int(entry));
  }
  const int last=mn(t.start+t.count,MAX_DRAW);int roofs=0;for(int i=t.start;i<last;i++)roofs+=(visible[i].mat&49152u)==49152u;
  if(!roofs)continue;
  int at=__atomic_fetch_add(&roofTotal,roofs,__ATOMIC_RELAXED);t.roofs=at;t.roofN=roofs;
  for(int i=t.start;i<last;i++)if((visible[i].mat&49152u)==49152u)roofAt[at++]=i;
 }
}
static double other[6]; // extras, sun and lights, window scan, sending, casting, rest
static double spent[5]; // choosing pages, rows, merging, copying; frames
static void resolve(int channel){
 double t0=now(),t1,t2;predict(channel);
 for(int go=0;;go++){
 gather();
 Q chosen=0;for(int k=0;k<taskN;k++)if(!tasks[k].cached){tasks[k].base=int(chosen);const int room=pages[tasks[k].key].n;chosen+=room+(mapMode?room/4+1:0);}
 needScratch(chosen);
 t1=now();parallel(taskN,10,selectRows);
 t2=now();
 parallel(taskN,10,mergeTasks);
 if(!mapMode)break;
 Q rows=0;for(int k=0;k<taskN;k++)rows+=tasks[k].count;
 float& ease=easing[channel&7];
 if(rows>roomy&&ease>.3f&&go<4){ease*=mx(.6f,__builtin_sqrtf(.94f*roomy/float(rows)));continue;}
 if(rows<roomy*.84f&&ease<1)ease=mn(1,ease*1.006f);
 break;
 }
 int offset[layers+1]={};
 for(int k=0;k<taskN;k++)offset[tasks[k].band]+=tasks[k].count;
 submitted=prefix(offset,layers);
 shadowEnd=offset[casterBand];
 // Include the far receiver frustum and potential casters between it and
 // the sun. Whole-page bounds can reach across the band at either edge.
 float h=mx(0,camera.eye.y-16);
 int wideBand=layer(670.f+mn(4*h,2200.f))+1;
 wideEnd=offset[wideBand];
 for(int k=0;k<taskN;k++){Task& t=tasks[k];t.start=offset[t.band];offset[t.band]+=t.count;}
 if(submitted>MAX_DRAW){overflowCount=submitted-MAX_DRAW;submitted=MAX_DRAW;
  if(wideEnd>submitted)wideEnd=submitted;
  if(shadowEnd>submitted)shadowEnd=submitted;
 }
 staticCount=submitted;
 if(!roofAt)roofAt=make<int>(MAX_DRAW);
 roofTotal=0;
 double t3=now();parallel(taskN,10,submit);
 spent[0]+=t1-t0;spent[1]+=t2-t1;spent[2]+=t3-t2;spent[3]+=now()-t3;spent[4]+=1;
}
}
#include "room_power.inc"
#include "rooms.inc"
void collect(Camera cam,int eye=0){
 Figures::begin();
 Visibility06::prepare();
 RoomPower::update();
 camera=cam;
 #ifdef LONDON_PLUS
 Details::letters(cam);
 #endif
 submitted=overflowCount=0;
 Visibility06::resolve(eye);
 Phys::draw();
 Doors::draw(Live::simTick,[](int r){return Visibility06::StreetPages::table[pageOf(boxes[r].p)].seen==Visibility06::StreetPages::stamp;});
 if(drawLifts)drawLifts();
 #ifdef STREET_KIT
 if(!mapMode)Streets::draw();
 #endif
}
// Few sections hold a tree or a hedge, and none grows one: each is looked
// through once for something that gets dressed, then left alone.
static B* dressed;static U* dressedRow;static Page* dressedOf;static int dressedRows;
static void dressing(){
 using namespace Visibility06;
 if(!dressed)dressed=make<B>(RP);
 if(dressedOf!=pages||dressedRows!=nbox){if(dressedRow)dealloc(dressedRow);dressedRow=make<U>((U(nbox)>>5)+1);memset(dressed,0,RP);dressedOf=pages;dressedRows=nbox;}
}
// On a map only trees and hedges are dressed. Every core looks through some of
// the sections, and what they find is put together in order.
static int leafRows06(Terrain::LeafRow* out,int room){
 using namespace Visibility06;dressing();
 static Terrain::LeafRow* found;static int* foundN;static int foundRoom;if(!found)found=make<Terrain::LeafRow>(MAX_DRAW);
 if(foundRoom<taskN){if(foundN)dealloc(foundN);foundRoom=taskN+4096;foundN=make<int>(foundRoom);}
 parallel(taskN,32,[](int from,int to){for(int k=from;k<to;k++){
  const Task& t=tasks[k];int n=0;foundN[k]=0;if(t.band>=3||t.start>=MAX_DRAW)continue;
  Terrain::LeafRow* put=found+t.start;const int most=MAX_DRAW-t.start;
  if(t.cached){
   auto& cache=StreetPages::table[t.key];
   for(int j=0;j<cache.foliage&&n<most;++j){const int row=cache.leaves[j].row,i=t.start+cache.leaves[j].offset;if(i<MAX_DRAW&&(boxes[row].flags&255)==8)put[n++]={row,i};}
   foundN[k]=n;continue;
  }
  B& has=dressed[t.key];if(!has){has=1;const Page& p=pages[t.key];for(int j=0;j<p.n;j++){const U r=renderRows[p.start+j]&RowMask;if((boxes[int(r)].flags&255)==8){has=2;__atomic_fetch_or(&dressedRow[r>>5],1u<<(r&31),__ATOMIC_RELAXED);}}}
  if(has==1)continue;
  for(int i=0;i<t.count&&i<most;i++){const U entry=scratch[t.base+i];if(!Merge06::isMarker(entry)&&(dressedRow[entry>>5]>>(entry&31)&1))put[n++]={int(entry),t.start+i};}
  foundN[k]=n;
 }});
 int n=0;for(int k=0;k<taskN;k++){const int c=mn(foundN[k],room-n);if(c>0){memcpy(out+n,found+tasks[k].start,sizeof(Terrain::LeafRow)*size_t(c));n+=c;}}
 return n;
}
template<class F,class W>void nearStatics06(F fn,W wants){
 using namespace Visibility06;
 dressing();
 for(int k=0;k<taskN;k++){
  const Task& t=tasks[k];
  if(t.band>=3)continue;
  if(t.cached){
   auto& cache=StreetPages::table[t.key];
   for(int j=0;j<cache.foliage;++j)fn(cache.leaves[j].row,t.start+cache.leaves[j].offset);
   continue;
  }
  const bool picked=mapMode;
  if(picked){
   B& has=dressed[t.key];if(!has){has=1;const Page& p=pages[t.key];for(int j=0;j<p.n;j++){const U r=renderRows[p.start+j]&RowMask;if(wants(int(r))){has=2;dressedRow[r>>5]|=1u<<(r&31);}}}
   if(has==1)continue;
  }
  int start=t.base;
  for(int i=0;i<t.count;i++){
   U entry=scratch[start+i];
   if(Merge06::isMarker(entry)){
    // Merged rows carry no joinery role (mergeTasks excludes dressed rows),
    // so there is nothing to dress per constituent here.
    continue;
   }
   if(picked&&!(dressedRow[entry>>5]>>(entry&31)&1))continue;
   fn(int(entry),t.start+i);
  }
 }
}
