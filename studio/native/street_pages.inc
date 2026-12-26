// Per-page residency for Bell Street. Near tiles keep the full-detail draw
// list plus the original row numbers for lossless cut/repair invalidation.
// The far path continues to use the ranked city projection. Each camera
// contributes to the cache lifetime, even when facing in opposite directions.
namespace StreetPages {
struct Leaf {int row,offset;};
struct Resident {U* ids;Draw* stream;Leaf* leaves;int count,live,foliage,leafCapacity;bool merge;int seen;int upTo[24];U buffer;bool fresh;int* special;int specials;U checked;};
static void (*dropBuffer)(U);
// Windows, lamps and pitched roofs, which each frame looks through.
static bool notable(const Draw& d){U k=d.mat&255;return k==5||k==7||(d.mat&32768u);}
// How far off one drawn block is still about a pixel, at this screen height.
static float worth(const Draw& d,bool inside){
 if((d.mat&255)==8)return 1.e9f;
 float w=mx(d.h.x,d.h.z),n=mn(d.h.x,d.h.z),a=mx(w,d.h.y),b=mx(n,mn(d.h.y,w)),size=2*(__builtin_sqrtf(a*b)*.925f+a*.075f);
 float k=mx(1.f,float(Ht)/1080.f);return (inside?15.f+450.f*size:25.f+900.f*size)*k;
}
static int stamp;
static Resident* table;
static int* keys,nKeys;
static Q bytes,peak,loads,evictions,rebuilds;
static int savings,hits;
static constexpr U hidden=0x80000000u;
static int compare(const Box& a,const Box& b,U i,U j){
 if(a.group!=b.group)return a.group<b.group?-1:1;
 if(a.flags!=b.flags)return a.flags<b.flags?-1:1;
 if(a.rgb!=b.rgb)return a.rgb<b.rgb?-1:1;
 // Group coplanar material strips for one-dimensional greedy extension.
 if(a.p.z!=b.p.z)return a.p.z<b.p.z?-1:1;
 if(a.p.y!=b.p.y)return a.p.y<b.p.y?-1:1;
 if(a.p.x!=b.p.x)return a.p.x<b.p.x?-1:1;
 return int(i)-int(j);
}
// Rows of one page in drawing order. A merge sort over the blocks themselves,
// so no comparison has to look one up.
static void arrange(U* ids,int n){
 struct Item {Box b;U id;};Item* all=make<Item>(n);U* order=make<U>(n*2);U* spare=order+n;
 for(int i=0;i<n;i++){all[i]={boxes[int(ids[i])],ids[i]};order[i]=U(i);}
 for(int w=1;w<n;w*=2){
  for(int a=0;a<n;a+=2*w){
   const int m=a+w<n?a+w:n,e=a+2*w<n?a+2*w:n;int i=a,j=m,k=a;
   if(m>=e||compare(all[order[m-1]].b,all[order[m]].b,all[order[m-1]].id,all[order[m]].id)<=0){memcpy(spare+a,order+a,4*(e-a));continue;}
   while(i<m&&j<e){const Item& l=all[order[i]];const Item& r=all[order[j]];if(compare(l.b,r.b,l.id,r.id)<=0)spare[k++]=order[i++];else spare[k++]=order[j++];}
   while(i<m)spare[k++]=order[i++];while(j<e)spare[k++]=order[j++];
  }
  U* t=order;order=spare;spare=t;
 }
 for(int i=0;i<n;i++)ids[i]=all[order[i]].id;
 dealloc(all);dealloc(order<spare?order:spare);
}
static void prepare(){
 table=make<Resident>(RP);keys=make<int>(tileN);
 for(int i=0;i<tileN;i++){
  int key=tiles[i].key;const Page& p=pages[key];
  if(int(renderRows[p.start]&RowMask)>=streetFirst)keys[nKeys++]=key;
 }
}
// The pages which are ready, so the rest of the country need not be looked through.
static int* held;static int heldN;
static void hold(int key){if(!held)held=make<int>(tileN);held[heldN++]=key;}
static void trim(){
 savings=hits=0;
 for(int i=0;i<heldN;i++){
  int k=held[i];auto& c=table[k];if(!c.ids){held[i--]=held[--heldN];continue;}
  auto& p=pages[k];
  bool near=false;
  for(int j=0;j<=int(Live::split);j++)if(eyes[j].frame&&len(eyes[j].eye-p.center)<p.radius+220.f)near=true;
  if(streetMode&&Stream06::enabled&&near)continue;
  dealloc(c.ids);dealloc(c.stream);dealloc(c.leaves);dealloc(c.special);if(dropBuffer)dropBuffer(c.buffer);
  bytes-=sizeof(Leaf)*c.leafCapacity;c={};++evictions;bytes-=(sizeof(U)+sizeof(Draw))*p.n;held[i--]=held[--heldN];
 }
}
static bool join(Draw& a,const Box& b){
 if(a.yaw!=0||a.tilt!=0||a.rgb!=facadeInk(b)||a.mat!=b.flags||b.flags&0xffffc800u||(b.flags&255)==5||(b.flags&255)==8)return false;
 V d=b.p-a.p,h=b.s*.5f;
 for(int k=0;k<3;k++){
  int x=(k+1)%3,y=(k+2)%3;
  if(ab(ab((&d.x)[k])-(&a.h.x)[k]-(&h.x)[k])>.0006f)continue;
  if(ab((&d.x)[x])>.0002f||ab((&d.x)[y])>.0002f||
     ab((&a.h.x)[x]-(&h.x)[x])>.0002f||ab((&a.h.x)[y]-(&h.x)[y])>.0002f)continue;
  if((b.flags&255)==7&&(&a.h.x)[k]+(&h.x)[k]>.21f)continue;
  (&a.p.x)[k]+=((&d.x)[k]>0?1.f:-1.f)*(&h.x)[k];(&a.h.x)[k]+=(&h.x)[k];
  return true;
 }
 return false;
}
// The near pages of this frame. Each is checked by one worker. Only a few new
// ones are made ready at a time, the nearest first: until its turn a page is
// drawn row by row, which looks the same and only costs a little more.
struct Near {int task;float away;};
static Near* nearby;static int nearN,due;
constexpr int perFrame=5;
// Out of sight, but only just round a corner. These are made ready when there
// is nothing more pressing, so they have all their detail once they show.
static Near soon[64];static int soonN;
static void later(int key,float away){
 if(table[key].ids)return;
 int at=soonN<64?soonN++:-1;if(at<0){at=0;for(int i=1;i<64;i++)if(soon[i].away>soon[at].away)at=i;if(soon[at].away<=away)return;}
 soon[at]={key,away};
}
static void ready(int key);
static void readySome(int from,int end){for(int i=from;i<end;i++)ready(soon[i].task);}
static void acquire(Task& t);
static float* awayOf;
static void want(int task,float away){
 if(!awayOf)awayOf=make<float>(tileN);
 awayOf[task]=away;
 if(!nearby)nearby=make<Near>(tileN);
 if(table[tasks[task].key].ids){nearby[nearN++]={task,away};return;}
 // Keep the new ones at the end of the list, sorted by distance.
 nearby[tileN-1-due++]={task,away};
}
static void acquireSome(int from,int end){for(int i=from;i<end;i++)acquire(tasks[nearby[i].task]);}
static bool behind();
static void acquireAll(){
 if(behind())return;
 for(int k=0;k<perFrame&&due;k++){
  int best=0;for(int i=1;i<due;i++)if(nearby[tileN-1-i].away<nearby[tileN-1-best].away)best=i;
  Near pick=nearby[tileN-1-best];nearby[tileN-1-best]=nearby[tileN-due];--due;
  nearby[nearN++]=pick;
 }
 if(!due&&soonN){
  const int most=mn(soonN,2);
  for(int k=0;k<most;k++){int best=k;for(int i=k+1;i<soonN;i++)if(soon[i].away<soon[best].away)best=i;Near t=soon[k];soon[k]=soon[best];soon[best]=t;}
  parallel(most,1,readySome);
 }
 due=soonN=0;if(nearN)parallel(nearN,1,acquireSome);
 nearN=0;if(bytes>peak)peak=bytes;
}
static void build(int key,Resident& c);
static void ready(int key){table[key].seen=stamp;build(key,table[key]);}
// On a map the pages are made ready behind the scenes. A frame never waits for
// one: it takes over those that are finished and asks for the next few.
namespace Backstage {
enum {Free,Asked,Busy,Done};
struct Job {int key,state;U edits;Resident page;};
constexpr int slots=12,hands=3;static Job jobs[slots];static H bell;static bool started;
static U work(H){
 for(;;){
  WaitForSingleObject(bell,0xffffffff);
  for(int i=0;i<slots;i++){auto& j=jobs[i];int want=Asked;
   if(!__atomic_compare_exchange_n(&j.state,&want,int(Busy),false,__ATOMIC_ACQUIRE,__ATOMIC_RELAXED))continue;
   build(j.key,j.page);__atomic_store_n(&j.state,int(Done),__ATOMIC_RELEASE);i=-1;}
 }
}
static bool usable(){
 if(!mapMode)return false;
 if(!started){started=true;bell=CreateEventA(nullptr,0,0,nullptr);for(int i=0;i<hands;i++)CreateThread(nullptr,1024*1024,work,nullptr,0,nullptr);}
 return true;
}
static bool asked(int key){for(auto& j:jobs)if(j.state!=Free&&j.key==key)return true;return false;}
static bool ask(int key){
 if(asked(key))return true;
 for(auto& j:jobs)if(__atomic_load_n(&j.state,__ATOMIC_ACQUIRE)==Free){j.key=key;j.edits=worldEdits;j.page={};__atomic_store_n(&j.state,int(Asked),__ATOMIC_RELEASE);SetEvent(bell);return true;}
 return false;
}
static void take(){
 if(started)for(auto& j:jobs)if(__atomic_load_n(&j.state,__ATOMIC_ACQUIRE)==Done){
  auto& c=table[j.key];
  if(!c.ids){c=j.page;c.checked=0;hold(j.key);} // looked over again before its first use
  else{dealloc(j.page.ids);dealloc(j.page.stream);dealloc(j.page.leaves);dealloc(j.page.special);}
  j.page={};__atomic_store_n(&j.state,int(Free),__ATOMIC_RELEASE);
 }
}
}
// The last change to each page. Only those are looked over again.
}
namespace FarBlocks {static void touch(int);static void touchAll();}
namespace StreetPages {
static U* changedAt;static U told,everywhere=1;
// Which storeys have something knocked out of them. From far off only those are
// left open to look through, not the whole of the building.
static U* gaped;static int gapedN;static bool gapedAll;constexpr U gapedRoom=1u<<17;
static void gape(int row){
 const U g=U(boxes[row].group);if(g<100||gapedAll)return;if(!gaped)gaped=make<U>(gapedRoom);if(gapedN>int(gapedRoom/2)){gapedAll=true;return;}
 for(U i=mixRow(g)&(gapedRoom-1);;i=(i+1)&(gapedRoom-1)){if(gaped[i]==g)return;if(!gaped[i]){gaped[i]=g;++gapedN;return;}}
}
static bool holed(U g){for(U i=mixRow(g)&(gapedRoom-1);gaped[i];i=(i+1)&(gapedRoom-1))if(gaped[i]==g)return true;return false;}
static bool closed(U group){return !gapedAll&&(!gapedN||(!holed(group)&&!holed(group-1)&&!holed(group+1)));}
static void spread(){
 if(!changedAt)changedAt=make<U>(RP);
 if(worldEdits-told>16384u){everywhere=worldEdits;gapedAll=true;FarBlocks::touchAll();}
 else for(U e=told;e!=worldEdits;e++){const int row=editRows[e&16383];if(row<0){everywhere=worldEdits;FarBlocks::touchAll();if(gapedN)memset(gaped,0,size_t(gapedRoom)*4);gapedN=0;gapedAll=false;}else{const int key=pageOf(boxes[row].p);changedAt[key]=worldEdits;FarBlocks::touch(key);gape(row);}}
 told=worldEdits;
}
static bool stale(int key,const Resident& c){return !c.checked||!changedAt||int(changedAt[key]-c.checked)>0||int(everywhere-c.checked)>0;}
static void build(int key,Resident& c){
 const Page& p=pages[key];
 bool dirty=!c.ids||c.merge!=Merge06::enabled;
 if(!c.ids){
  if(&c==&table[key]){static int lock;while(__atomic_exchange_n(&lock,1,__ATOMIC_ACQUIRE))__builtin_ia32_pause();hold(key);__atomic_store_n(&lock,0,__ATOMIC_RELEASE);}
  c.ids=make<U>(p.n);c.stream=make<Draw>(p.n);__atomic_fetch_add(&loads,1,__ATOMIC_RELAXED);
  __atomic_fetch_add(&bytes,(sizeof(U)+sizeof(Draw))*p.n,__ATOMIC_RELAXED);
  for(int i=0;i<p.n;i++){
   c.ids[i]=renderRows[p.start+i]&RowMask;
   if((boxes[c.ids[i]].flags&255)==8)++c.leafCapacity;
  }
  if(c.leafCapacity)c.leaves=make<Leaf>(c.leafCapacity);
  __atomic_fetch_add(&bytes,sizeof(Leaf)*c.leafCapacity,__ATOMIC_RELAXED);
  arrange(c.ids,p.n);
 }
 if(!mapMode||dirty||stale(key,c))for(int i=0;i<p.n;i++){
  U r=c.ids[i]&RowMask;
  U row=(removed[r]||Terrain::ignore(r)||Doors::owns(r))?r|hidden:r;
  if(row!=c.ids[i]){dirty=true;c.ids[i]=row;}
 }
 c.checked=worldEdits;
 if(dirty){
  __atomic_fetch_add(&rebuilds,1,__ATOMIC_RELAXED);c.count=c.live=c.foliage=0;c.merge=Merge06::enabled;
  U owner=~0u;int begin=0;B* inside=mapMode?make<B>(p.n):nullptr;
  for(int i=0;i<p.n;i++){
   U r=c.ids[i];if(r&hidden)continue;
   const Box& b=boxes[r];++c.live;
   U taper=HighStreet::taper(r);const U pose=mapMode?World::pose(int(r)):0;
   if(owner!=b.group||!c.count||b.flags!=c.stream[c.count-1].mat||facadeInk(b)!=c.stream[c.count-1].rgb)begin=c.count;
   if(c.merge&&!taper&&!pose){
    // Interleaved orthogonal seams: extend any recent matching span in
    // this material run. Never move rows or cross an owner boundary.
    bool found=false;
    for(int j=c.count-1;j>=begin&&j>=c.count-48;--j){
     if(join(c.stream[j],b)){found=true;if(inside&&!World::indoors(int(r)))inside[j]=0;break;}
    }
    if(found)continue;
   }
   if(inside)inside[c.count]=World::indoors(int(r));
   if((b.flags&255)==8)c.leaves[c.foliage++]={int(r),c.count};
   c.stream[c.count++]={b.p,b.s*.5f,facadeInk(b),b.flags|taper,pose?World::yawOf(pose):0,pose?World::tiltOf(pose):0};owner=b.group;
  }
  // What can be seen from furthest off goes first, so leaving out the rest is
  // only a matter of stopping early.
  if(inside){
   constexpr int bands=24;Draw* old=make<Draw>(c.count+1);int* to=make<int>(c.count+1);B* band=make<B>(c.count+1);int n[bands+1]={},led=0;
   memcpy(old,c.stream,c.count*sizeof(Draw));
   for(int i=0;i<c.foliage;i++)inside[c.leaves[i].offset]=2;
   for(int i=0;i<c.count;i++){if(inside[i]==2){band[i]=255;++led;continue;}int k=int(mn(float(bands-1),worth(old[i],inside[i])*(1.f/6.f)));band[i]=B(k);++n[k];}
   int at=led,leaf=0,first[bands];for(int k=bands-1;k>=0;k--){first[k]=at;at+=n[k];c.upTo[k]=at;}
   for(int i=0;i<c.count;i++){to[i]=band[i]==255?leaf++:first[band[i]]++;c.stream[to[i]]=old[i];}
   for(int i=0;i<c.foliage;i++)c.leaves[i].offset=to[c.leaves[i].offset];
   c.specials=0;for(int i=0;i<c.count;i++)c.specials+=notable(c.stream[i]);
   dealloc(c.special);c.special=make<int>(c.specials+1);c.specials=0;for(int i=0;i<c.count;i++)if(notable(c.stream[i]))c.special[c.specials++]=i;
   c.fresh=true;
   dealloc(old);dealloc(to);dealloc(band);dealloc(inside);
  }
 }else __atomic_fetch_add(&hits,1,__ATOMIC_RELAXED);
 __atomic_fetch_add(&savings,c.live-c.count,__ATOMIC_RELAXED);
}
static void acquire(Task& t){
 ready(t.key);auto& c=table[t.key];t.cached=true;t.count=c.count;
 if(mapMode)t.count=c.upTo[int(clamp(awayOf[&t-tasks]*(1.f/6.f),0,23))];
}
static bool behind(){
 if(!Backstage::usable())return false;
 for(int k=0;k<Backstage::slots&&due;k++){
  int best=0;for(int i=1;i<due;i++)if(nearby[tileN-1-i].away<nearby[tileN-1-best].away)best=i;
  const Near pick=nearby[tileN-1-best];if(!Backstage::ask(tasks[pick.task].key))break;
  nearby[tileN-1-best]=nearby[tileN-due];--due;
 }
 if(!due)for(int k=0;k<soonN;k++){int best=k;for(int i=k+1;i<soonN;i++)if(soon[i].away<soon[best].away)best=i;Near t=soon[k];soon[k]=soon[best];soon[best]=t;if(!Backstage::ask(soon[k].task))break;}
 due=soonN=0;if(nearN)parallel(nearN,1,acquireSome);
 nearN=0;if(bytes>peak)peak=bytes;return true;
}
}
