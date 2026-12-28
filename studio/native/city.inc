Blocks boxes;int nbox;B*removed;int *ownerStart;OwnerRows ownerRows;
constexpr int AX=1184,OFF=592,AZ=3456,GRID=AX*AZ;
inline int cell(float p){int v=fl(p*(1.f/12.f))+OFF;return v<0?0:v>=AX?AX-1:v;}
inline int cellZ(float p){int v=fl(p*(1.f/12.f))+AZ/2;return v<0?0:v>=AZ?AZ-1:v;}
int *gridStart,*gridRows;
// Where a square of the grid holds a tower, its rows are also listed by height, one
// storey at a time. Asking what stands near a desk on the tenth floor then looks at
// the tenth floor, not at every desk from the cellar to the roof.
namespace Storeys {
constexpr float deep=3,slack=.46f;constexpr int busy=700,mostBands=160;
struct Square {int g;float low;int bands,first,rows,total;};
static Square* square;static int* of;static int *start,*rows;static int n;
inline int band(const Square& q,float y){const int b=int((y-q.low)*(1.f/deep));return y<q.low||b<0?0:b>=q.bands?q.bands-1:b;}
}
struct Page{int start,n;V lo,hi;float radius;V center;};
constexpr int RC=448,RZ=1296,RP=RC*RZ;
Page *pages;U *renderRows;int renderCount;
inline int rc(float p){int v=fl(p/32.f)+RC/2;return v<0?0:v>=RC?RC-1:v;}
inline int pageOf(V p){return int(clamp(fl(p.z/32.f)+RZ/2,0,RZ-1))*RC+rc(p.x);}
inline V ext(Box b){V h=b.s*.5f;float k=(int(b.flags)>>16)*(1.f/4096.f);if(k>=2)h.x+=ab(k-4)*h.z;else h.z+=ab(k)*h.x;return h;}
namespace World {static float topAt(int row,float x,float z);static U pose(int row);constexpr U Unseen=0x40000000u,Untouched=0x20000000u;static float yawOf(U q);static float tiltOf(U q);static bool wet;}
extern bool mapMode;
// Ships, swimming and everything else on water: a map with water of its own.
inline bool afloat(){return mapMode&&World::wet;}
// A sheet of land lies tilted on its hill. Its box is only roughly where it is.
static bool onLand(int r,V p,V h){const float e=World::topAt(r,p.x,p.z);return p.y-h.y<=e+.0002f&&p.y+h.y>=e-mx(1.1f,boxes[r].s.y);}
// Most questions are about one spot: is there a floor here, does somebody fit. A
// square is twelve metres across and may list thousands of rows, so the first small
// question sorts them into patches of a metre and a half. The rows, and the order
// they come in, stay the same. What the lists hold never changes: what has been
// broken is still told by `removed`.
namespace Patches {
constexpr int side=8,lists=side*side,least=64;constexpr float wide=12.f/side,reach=.5f;constexpr U room=8u<<20; // rows, all together
struct Head {U id,words;U start[lists+1];};constexpr U head=sizeof(Head)/4;
static U *plain,*tall,*pool,used;static bool full,off;enum:U {None,Busy,Few,First}; // otherwise where in the pool, plus First
static void open(int bands){plain=(U*)VirtualAlloc(nullptr,sizeof(U)*size_t(GRID),0x3000,4);tall=(U*)VirtualAlloc(nullptr,sizeof(U)*size_t(bands+1),0x3000,4);pool=(U*)VirtualAlloc(nullptr,4*size_t(room),0x3000,4);used=0;full=false;if(!plain||!tall||!pool)off=true;}
static U& stateOf(U id){return id>>31?tall[id&0x7fffffffu]:plain[id];}
// Only between ticks, with nobody asking.
static void tidy(){
 if(!full)return;const U end=mn(used,room);
 for(U i=0;i+head<=end;){auto& c=*(Head*)(pool+i);if(!c.words)break;stateOf(c.id)=None;const U n=c.words;memset(pool+i,0,4*size_t(n));i+=n;}
 used=0;full=false;
}
static const Head* sort(U id,U* state,const int* row,int n,int g){
 U none=None;if(!__atomic_compare_exchange_n(state,&none,U(Busy),false,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))return nullptr;
 if(n<least){__atomic_store_n(state,U(Few),__ATOMIC_RELEASE);return nullptr;}
 const float x0=(g%AX-OFF)*12.f,z0=(g/AX-AZ/2)*12.f,more=reach+.01f;
 auto span=[&](const Box& b,int* q){
  auto patch=[](float v){const int k=fl(v*(1/wide));return k<0?0:k>=side?side-1:k;};
  q[0]=patch(b.p.x-.5f*b.s.x-more-x0);q[1]=patch(b.p.x+.5f*b.s.x+more-x0);q[2]=patch(b.p.z-.5f*b.s.z-more-z0);q[3]=patch(b.p.z+.5f*b.s.z+more-z0);
 };
 U count[lists]={},all=0;for(int i=0;i<n;i++){int q[4];span(boxes[row[i]],q);for(int z=q[2];z<=q[3];z++)for(int x=q[0];x<=q[1];x++){++count[z*side+x];++all;}}
 const U words=head+all,from=__atomic_fetch_add(&used,words,__ATOMIC_ACQ_REL);
 // No room left: ask the long way until the next tidy.
 if(from>room||words>room-from){__atomic_store_n(&full,true,__ATOMIC_RELAXED);__atomic_store_n(state,U(None),__ATOMIC_RELEASE);return nullptr;}
 auto& c=*(Head*)(pool+from);c.id=id;c.words=words;U to[lists];c.start[0]=0;for(int k=0;k<lists;k++){to[k]=c.start[k];c.start[k+1]=c.start[k]+count[k];}
 U* out=(U*)(&c+1);for(int i=0;i<n;i++){int q[4];span(boxes[row[i]],q);for(int z=q[2];z<=q[3];z++)for(int x=q[0];x<=q[1];x++)out[to[z*side+x]++]=U(row[i]);}
 __atomic_store_n(state,from+First,__ATOMIC_RELEASE);return &c;
}
// Cuts a list of rows down to those near this spot, if it can.
static inline void narrow(U id,int g,V p,const int*& row,int& n){
 U* state=&stateOf(id);const U s=__atomic_load_n(state,__ATOMIC_ACQUIRE);if(s==Few||s==Busy)return;
 if(s==None&&__atomic_load_n(&full,__ATOMIC_RELAXED))return;
 const Head* c=s==None?sort(id,state,row,n,g):(const Head*)(pool+(s-First));if(!c)return;
 const int x=fl((p.x-(g%AX-OFF)*12.f)*(1/wide)),z=fl((p.z-(g/AX-AZ/2)*12.f)*(1/wide)),k=(z<0?0:z>=side?side-1:z)*side+(x<0?0:x>=side?side-1:x);
 row=(const int*)(c+1)+c->start[k];n=int(c->start[k+1]-c->start[k]);
}
}
template<class F> void query(V p,V h,F fn){
 int x0=cell(p.x-h.x),z0=cellZ(p.z-h.z),x1=cell(p.x+h.x),z1=cellZ(p.z+h.z);
 const bool small=mapMode&&Patches::pool&&!Patches::off&&h.x<=Patches::reach&&h.z<=Patches::reach;
 for(int z=z0;z<=z1;z++)for(int x=x0;x<=x1;x++){
  int g=z*AX+x;const Storeys::Square* tall=Storeys::n&&Storeys::of[g]?Storeys::square+Storeys::of[g]-1:nullptr;
  int band=0,last=0;if(tall){band=Storeys::band(*tall,p.y-h.y-.01f);last=Storeys::band(*tall,p.y+h.y+.01f);}
  const int from=band;
  for(;band<=last;band++){
   const int at=tall?tall->first+band:g;const int* row=tall?Storeys::rows+Storeys::start[at]:gridRows+gridStart[g];int n=(tall?Storeys::start[at+1]:gridStart[g+1])-(tall?Storeys::start[at]:gridStart[g]);
   if(small&&n>=Patches::least)Patches::narrow(tall?U(at)|0x80000000u:U(g),g,p,row,n);
   for(int i=0;i<n;i++){
   const int r=row[i];if(removed[r])continue;
   const Box& b=boxes[r];if(band>from&&Storeys::band(*tall,b.p.y-.5f*b.s.y-Storeys::slack)<band)continue;
   const bool land=mapMode&&(b.flags&4096u);
   if(ab(b.p.y-p.y)>b.s.y*.5f+h.y+(land?.45f:0.f)||ab(b.p.x-p.x)>h.x+.5f*b.s.x||ab(b.p.z-p.z)>h.z+.5f*b.s.z)continue;
   if((x>x0&&cell(b.p.x-.5f*b.s.x)<x)||(z>z0&&cellZ(b.p.z-.5f*b.s.z)<z))continue;
   if(land&&!onLand(r,p,h))continue;
   fn(r);
   }
  }
 }
}
float floorY(V p,float down){
 float best=-1000;query({p.x,p.y-down*.5f,p.z},{.001f,.5f*down,.001f},[&](int i){
  if(Terrain::ignore(i))return;
  const Box& b=boxes[i];float y=mapMode&&(b.flags&4096u)?World::topAt(i,p.x,p.z):b.p.y+.5f*b.s.y;if(y<=p.y+.0001f&&y>=p.y-down&&y>best)best=y;
 });return best;
}
bool rayBox(V o,V d,V p,V h,float &dist,V &normal){
 float a=0,b=dist;V n={};V t=o-p;
 for(int i=0;i<3;i++){
  float r=(&t.x)[i],v=(&d.x)[i],half=(&h.x)[i];
  if(ab(v)<.0000001f){if(ab(r)>half)return false;continue;}
  float k=1/v,from=(-half-r)*k,to=(half-r)*k;
  float near=mn(from,to);if(near>a){a=near;n={};(&n.x)[i]=v>0?-1.f:1.f;}
  b=mn(b,mx(from,to));if(b<a)return false;
 }
 if(a>=dist)return false;
 normal=a>0?n:-d;dist=a;return true;
}
static int prefix(int* a,int n){
 int s=0;for(int i=0;i<n;i++){int k=a[i];a[i]=s;s+=k;}a[n]=s;return s;
}
int ownerCount;
U cityHash;
int sourceCount,streetFirst;
U streetHash;
int streetEnd;  // one past the last street or map row
// A save belongs to one map, exactly as it was drawn.
static U worldHash;static char worldName[32];
static U mapIdentity(){return mapMode?worldHash:streetHash;}
// Studio keeps its open sea apart from its street.
static int districtAt(float z){return !mapMode&&z>6020?2:1;}
static int activeDistrict(){return merseyMode?2:1;}
static inline U facadeInk(const Box&);
namespace HighStreet {void repaint();U taper(int);int extra();void append(int,V);}
namespace StreetField {int layout(Box*);}
namespace Streets {int extra();void append();void draw();}
namespace ClutterHouses {int extra();void append();}
#include "doors.inc"
#include "worldmap.inc"
static void indexCity(double t),indexMap(double t);
// Nothing but the map. A few unused rows first, so that row 0 means "none".
static void loadMap(){
 double t=now();World::open();
 constexpr int blank=64;const int rows=HighStreet::extra();
 static_assert(blank==World::blank);
 streetFirst=blank;nbox=streetEnd=blank+rows;
 HighStreet::append(streetFirst,streetOrigin);
 indexMap(t);
}
// Studio's own small world: Bell Street and its airfield, to look at one
// building, vehicle or ship at a time. The game itself is always a map.
void loadCity(){
 if(mapMode){loadMap();return;}
 double t=now();constexpr int blank=64;
 const int rows=HighStreet::extra(),apron=StreetField::layout(nullptr);
 streetFirst=blank;nbox=streetEnd=blank+rows+apron;
 boxes.plain=make<Box>(nbox);for(int r=0;r<blank;r++){boxes.plain[r]={};boxes.plain[r].flags=16384;}
 HighStreet::append(streetFirst,streetOrigin);
 if(StreetField::layout(boxes+streetFirst+rows)!=apron)fail("airfield row count");
 indexCity(t);
}
namespace Storeys {
static void measure(int from,int end){
 for(int k=from;k<end;k++){auto& q=square[k];float low=1e9f,high=-1e9f;const int a=gridStart[q.g],e=gridStart[q.g+1];
  for(int i=a;i<e;i++){const Box b=boxes[gridRows[i]];low=mn(low,b.p.y-.5f*b.s.y-slack);high=mx(high,b.p.y+.5f*b.s.y+slack);}
  q.low=low;q.bands=1;const int tall=int((high-low)/deep)+1;q.bands=tall>mostBands?mostBands:tall;q.total=0;
  for(int i=a;i<e;i++){const Box b=boxes[gridRows[i]];q.total+=band(q,b.p.y+.5f*b.s.y+slack)-band(q,b.p.y-.5f*b.s.y-slack)+1;}
 }
}
static void fill(int from,int end){
 for(int k=from;k<end;k++){auto& q=square[k];int at[mostBands]={};const int a=gridStart[q.g],e=gridStart[q.g+1];
  for(int turn=0;turn<2;turn++){
   for(int i=a;i<e;i++){const int r=gridRows[i];const Box b=boxes[r];for(int j=band(q,b.p.y-.5f*b.s.y-slack),to=band(q,b.p.y+.5f*b.s.y+slack);j<=to;j++){if(turn)rows[at[j]]=r;++at[j];}}
   if(!turn){int s=q.rows;for(int j=0;j<q.bands;j++){const int c=at[j];start[q.first+j]=at[j]=s;s+=c;}start[q.first+q.bands]=s;}
  }
 }
}
static void build(){
 const double t=now();n=0;for(int g=0;g<GRID;g++)n+=gridStart[g+1]-gridStart[g]>busy;if(!n)return;
 const int found=n;n=0;square=make<Square>(found);of=make<int>(GRID);for(int g=0;g<GRID;g++)if(gridStart[g+1]-gridStart[g]>busy)square[n++].g=g;
 parallel(found,16,measure);
 int bands=0,total=0;for(int k=0;k<found;k++){auto& q=square[k];of[q.g]=k+1;q.first=bands;bands+=q.bands+1;q.rows=total;total+=q.total;}
 start=make<int>(bands+1);rows=make<int>(total);parallel(found,16,fill);
 // The plain list of those squares is not needed any more.
 int kept=0;for(int g=0;g<GRID;g++)if(!of[g])kept+=gridStart[g+1]-gridStart[g];
 int* few=make<int>(kept+1);int at=0,from=gridStart[0];for(int g=0;g<GRID;g++){const int e=gridStart[g+1],c=of[g]?0:e-from;if(c)memcpy(few+at,gridRows+from,sizeof(int)*c);gridStart[g]=at;at+=c;from=e;}gridStart[GRID]=at;dealloc(gridRows);gridRows=few;
 logline("MAP storeys: %d busy squares, %d bands, %d entries, %d left plain, %.0f ms",found,bands,total,kept,1000*(now()-t));
}
}
static void indexCity(double t){
 removed=make<B>(nbox);
 ownerStart=make<int>(OWNER_MAX+1);gridStart=make<int>(GRID+1);pages=make<Page>(RP);
 int *temp=make<int>(GRID+1);

 streetHash=cityHash=2166136261u;
 for(int r=0;r<nbox;r++){
  const Box& b=boxes.plain[r];
  U id=b.group/100;
  if(id&&id<OWNER_MAX){ownerStart[id]++;if(ownerStart[id]==1)++ownerCount;}
  U& digest=r<streetFirst?cityHash:streetHash;
  // Finishes are looks only. Saves made before them still belong to this map.
  U kind=b.flags&255,ink=(kind==0||kind==6||kind==7)?b.rgb&0x0fffffffu:b.rgb;
  digest=(digest^b.group^b.flags^ink^U(int(b.p.x*10))) * 16777619u;
  if(r>=streetFirst){
   if(!(b.s.x>0&&b.s.y>0&&b.s.z>0&&(mapMode||b.p.z>4992)&&id<OWNER_MAX))fail("invalid street row");
   digest=(digest^U(int(b.p.z*100))^U(int(b.s.y*1000))) * 16777619u;
  }
  // Grass is expanded from Terrain::patches. Its source IDs stay intact.
  if(b.flags&16384)continue;
  Page& page=pages[pageOf(b.p)];
  V h=ext(b),low=b.p-h,high=b.p+h;
  if(!page.n){page.lo=low;page.hi=high;}else{
   for(int i=0;i<3;i++){float&u=(&page.lo.x)[i];float&v=(&page.hi.x)[i];u=mn(u,(&low.x)[i]);v=mx(v,(&high.x)[i]);}
  }
  page.n++;
  int x1=cell(b.p.x+.5f*b.s.x),z1=cellZ(b.p.z+.5f*b.s.z);
  for(int z=cellZ(b.p.z-.5f*b.s.z);z<=z1;z++)for(int x=cell(b.p.x-.5f*b.s.x);x<=x1;x++)gridStart[z*AX+x]++;
 }
 int members=prefix(ownerStart,OWNER_MAX),links=prefix(gridStart,GRID);
 int *dest=make<int>(OWNER_MAX);
 ownerRows.plain=make<int>(members);gridRows=make<int>(links);
 int ofs=0;for(int i=0;i<RP;i++){Page&q=pages[i];q.start=ofs;ofs+=q.n;q.n=0;q.radius=len(q.hi-q.lo)*.5f;q.center=(q.hi+q.lo)*.5f;}
 renderCount=ofs;renderRows=make<U>(renderCount);
 for(int r=0;r<nbox;r++){
  const Box& b=boxes.plain[r];U id=b.group/100;
  if(id&&id<OWNER_MAX)ownerRows.plain[ownerStart[id]+dest[id]++]=r;
  if(b.flags&16384)continue;
  auto &page=pages[pageOf(b.p)];renderRows[page.start+page.n++]=r;
  int x1=cell(b.p.x+.5f*b.s.x),z1=cellZ(b.p.z+.5f*b.s.z);
  for(int z=cellZ(b.p.z-.5f*b.s.z);z<=z1;z++)for(int x=cell(b.p.x-.5f*b.s.x);x<=x1;x++){
   int key=z*AX+x;gridRows[gridStart[key]+temp[key]++]=r;
  }
 }
 dealloc(temp);dealloc(dest);
 // Preserve the original identity for saved edits. Only the surface finishes change.
 HighStreet::repaint();
 Doors::reset();
 logline("MAP rows=%d owners=%d grouped=%d memberships=%d ms=%.2f hash=%08x physical=%d",nbox,ownerCount,members,links,1000*(now()-t),cityHash,renderCount);
}
// The same tables for a Studio map. The town is cut into strips 96 m deep.
// Each worker has strips to itself, so none waits for another and the tables
// come out the same however many there are.
namespace MapIndex {
constexpr int strips=AZ/8;
static_assert(RZ/3==strips);
static int* first;static int* list;static int* filled;
static void members(int s,bool fill){
 const int z0=s*8,z1=z0+7;
 for(int i=first[s];i<first[s+1];i++){
  const auto& c=Copies::list[list[i]];
  for(int k=0;k<c.rows;k++){
   const Box b=Copies::at(c,k);if(b.flags&16384)continue;
   const int page=pageOf(b.p);const U pose=World::poseOf(c,k);
   if(page/RC/3==s&&!(pose&World::Unseen)){
    Page& q=pages[page];
    if(fill)renderRows[q.start+q.n++]=c.first+k;
    else{
     V h=pose?World::poseReach(b,pose):ext(b),low=b.p-h,high=b.p+h;
     if(!q.n){q.lo=low;q.hi=high;}
     else{q.lo={mn(q.lo.x,low.x),mn(q.lo.y,low.y),mn(q.lo.z,low.z)};q.hi={mx(q.hi.x,high.x),mx(q.hi.y,high.y),mx(q.hi.z,high.z)};}
     ++q.n;
    }
   }
   if(pose&World::Untouched)continue;
   int a=cellZ(b.p.z-.5f*b.s.z),e=cellZ(b.p.z+.5f*b.s.z);if(a<z0)a=z0;if(e>z1)e=z1;if(a>e)continue;
   const int x0=cell(b.p.x-.5f*b.s.x),x1=cell(b.p.x+.5f*b.s.x);
   for(int z=a;z<=e;z++)for(int x=x0;x<=x1;x++){
    const int g=z*AX+x;if(fill)gridRows[gridStart[g]+filled[g]++]=c.first+k;else ++gridStart[g];
   }
  }
 }
}
static void count(int from,int end){for(int s=from;s<end;s++)members(s,false);}
static void fill(int from,int end){for(int s=from;s<end;s++)members(s,true);}
}
static void indexMap(double t){
 using namespace MapIndex;
 removed=make<B>(nbox);ownerStart=make<int>(OWNER_MAX+1);gridStart=make<int>(GRID+1);pages=make<Page>(RP);
 streetHash=cityHash=2166136261u;
 // Buildings and objects stand in the order of their numbers, so the rows of
 // each are found by counting.
 for(int i=0;i<Copies::n;i++)if(const auto& c=Copies::list[i];c.add){
  const int id=int(c.add/100)+1;ownerStart[id]=c.rows;++ownerCount;if(!ownerRows.shift)ownerRows.shift=c.first;
 }
 const int owned=prefix(ownerStart,OWNER_MAX);
 first=make<int>(strips+1);filled=make<int>(GRID);
 int* near=make<int>(Copies::n*2);
 for(int i=0;i<Copies::n;i++){
  float low,high;World::span(i,low,high);int a=cellZ(low)/8,b=cellZ(high)/8;
  near[2*i]=a;near[2*i+1]=b;for(int s=a;s<=b;s++)++first[s];
 }
 list=make<int>(prefix(first,strips));int* used=make<int>(strips);
 for(int i=0;i<Copies::n;i++)for(int s=near[2*i];s<=near[2*i+1];s++)list[first[s]+used[s]++]=i;
 parallel(strips,1,count);
 const int links=prefix(gridStart,GRID);gridRows=make<int>(links);
 int at=0;for(int i=0;i<RP;i++){Page& q=pages[i];q.start=at;at+=q.n;q.n=0;q.radius=len(q.hi-q.lo)*.5f;q.center=(q.hi+q.lo)*.5f;}
 renderCount=at;renderRows=make<U>(renderCount);
 parallel(strips,1,fill);
 dealloc(first);dealloc(list);dealloc(filled);dealloc(near);dealloc(used);
 Storeys::build();{int bands=0;for(int k=0;k<Storeys::n;k++)bands=mx(bands,Storeys::square[k].first+Storeys::square[k].bands+1);Patches::open(bands);}Doors::reset();
 logline("MAP rows=%d owners=%d grouped=%d memberships=%d ms=%.2f hash=%08x physical=%d",nbox,ownerCount,owned,links,1000*(now()-t),worldHash,renderCount);
}
constexpr int MAX_DRAW=2200000;
Draw *visible;int submitted,staticCount,overflowCount;
constexpr int MAX_EVENTS=32768;
Puff events[MAX_EVENTS];int eventCount;U totalEvents;
Camera camera;
void puff(Puff p){
 if(mapMode&&!(p.mat&(1048576u|524288u|PuffSpark))&&(p.mat&~PuffVisualOnly)!=257u&&(p.mat&255u)!=8u&&uproar<.3f){
  // A scrape along a wall says the same thing forty times over. Once will do.
  static struct {V p;int tick;U kind;} last[12];static int at;
  p.mat|=PuffCrisp;const U kind=p.mat&255u;
  if(p.mat&PuffVisualOnly||p.strength>.2f)for(auto& l:last)if(l.kind==kind+1&&puffClock>=l.tick&&puffClock-l.tick<9&&dot(l.p-p.p,l.p-p.p)<2.2f)p.mat|=PuffBare;
  if(!(p.mat&PuffBare)){last[at].p=p.p;last[at].tick=puffClock;last[at].kind=kind+1;at=(at+1)%12;}
 }
 if(eventCount<MAX_EVENTS)events[eventCount++]=p;++totalEvents;}
inline bool inView(V d,float r,float sq){
 if(sq<75*75)return true;
 float z=dot(d,camera.dir);
 if(z< -r)return false;
 float v=z*camera.tanHalfY;
 return ab(dot(d,camera.right))<=v*camera.aspect+r*(1.05f+camera.tanHalfY*camera.aspect)&&ab(dot(d,camera.up))<=v+1.5f*r;
}
void emit(Draw d){
 V to=d.p-camera.eye;
 if(!inView(to,len(d.h),dot(to,to)))return;
 if(submitted<MAX_DRAW)visible[submitted++]=d;else ++overflowCount;
}
template<class F,class W>void nearStatics06(F fn,W wants);
namespace Terrain {struct LeafRow;}static int leafRows06(Terrain::LeafRow* out,int room);
#include "detail.inc"
#include "systems06.inc"
#include "materials.inc"
#include "layers06.inc"
#include "merge06.inc"
#include "gpu_cull06.inc"
#include "sight.inc"
static void (*drawLifts)();
#include "visibility06.inc"

