// Per-page residency for Bell Street. Near tiles keep the full-detail draw
// list plus the original row numbers for lossless cut/repair invalidation.
// The far path continues to use the ranked city projection. Each camera
// contributes to the cache lifetime, even when facing in opposite directions.
namespace StreetPages {
struct Leaf {int row,offset;};
struct Resident {U* ids;Draw* stream;Leaf* leaves;int count,live,foliage,leafCapacity;bool merge;int seen;};
static int stamp;
static Resident* table;
static int* keys,nKeys;
static Q bytes,peak,loads,evictions,rebuilds;
static int savings,hits;
static constexpr U hidden=0x80000000u;
static int compare(const void* l,const void* r){
 U i=*(const U*)l&RowMask,j=*(const U*)r&RowMask;
 const Box& a=boxes[i];const Box& b=boxes[j];
 if(a.group!=b.group)return a.group<b.group?-1:1;
 if(a.flags!=b.flags)return a.flags<b.flags?-1:1;
 if(a.rgb!=b.rgb)return a.rgb<b.rgb?-1:1;
 // Group coplanar material strips for one-dimensional greedy extension.
 if(a.p.z!=b.p.z)return a.p.z<b.p.z?-1:1;
 if(a.p.y!=b.p.y)return a.p.y<b.p.y?-1:1;
 if(a.p.x!=b.p.x)return a.p.x<b.p.x?-1:1;
 return int(i)-int(j);
}
static void prepare(){
 table=make<Resident>(RP);keys=make<int>(tileN);
 for(int i=0;i<tileN;i++){
  int key=tiles[i].key;const Page& p=pages[key];
  if(int(renderRows[p.start]&RowMask)>=streetFirst)keys[nKeys++]=key;
 }
}
static void trim(){
 savings=hits=0;
 for(int i=0;i<nKeys;i++){
  int k=keys[i];auto& c=table[k];if(!c.ids)continue;
  auto& p=pages[k];
  bool near=false;
  for(int j=0;j<=int(Live::split);j++)if(eyes[j].frame&&len(eyes[j].eye-p.center)<p.radius+220.f)near=true;
  if(streetMode&&Stream06::enabled&&near)continue;
  dealloc(c.ids);dealloc(c.stream);dealloc(c.leaves);
  bytes-=sizeof(Leaf)*c.leafCapacity;c={};++evictions;bytes-=(sizeof(U)+sizeof(Draw))*p.n;
 }
}
static bool join(Draw& a,const Box& b){
 if(a.rgb!=facadeInk(b)||a.mat!=b.flags||b.flags&0xffffc800u||(b.flags&255)==5||(b.flags&255)==8)return false;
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
static void acquire(Task& t){
 const Page& p=pages[t.key];auto& c=table[t.key];c.seen=stamp;
 bool dirty=!c.ids||c.merge!=Merge06::enabled;
 if(!c.ids){
  c.ids=make<U>(p.n);c.stream=make<Draw>(p.n);++loads;
  bytes+=(sizeof(U)+sizeof(Draw))*p.n;if(bytes>peak)peak=bytes;
  for(int i=0;i<p.n;i++){
   c.ids[i]=renderRows[p.start+i]&RowMask;
   if((boxes[c.ids[i]].flags&255)==8)++c.leafCapacity;
  }
  if(c.leafCapacity)c.leaves=make<Leaf>(c.leafCapacity);
  bytes+=sizeof(Leaf)*c.leafCapacity;
  qsort(c.ids,p.n,sizeof(U),compare);
 }
 for(int i=0;i<p.n;i++){
  U r=c.ids[i]&RowMask;
  U row=(removed[r]||Terrain::ignore(r)||Doors::owns(r))?r|hidden:r;
  if(row!=c.ids[i]){dirty=true;c.ids[i]=row;}
 }
 if(dirty){
  ++rebuilds;c.count=c.live=c.foliage=0;c.merge=Merge06::enabled;
  U owner=~0u;int begin=0;
  for(int i=0;i<p.n;i++){
   U r=c.ids[i];if(r&hidden)continue;
   const Box& b=boxes[r];++c.live;
   U taper=HighStreet::taper(r);
   if(owner!=b.group||!c.count||b.flags!=c.stream[c.count-1].mat||facadeInk(b)!=c.stream[c.count-1].rgb)begin=c.count;
   if(c.merge&&!taper){
    // Interleaved orthogonal seams: extend any recent matching span in
    // this material run. Never move rows or cross an owner boundary.
    bool found=false;
    for(int j=c.count-1;j>=begin&&j>=c.count-48;--j){
     if(join(c.stream[j],b)){found=true;break;}
    }
    if(found)continue;
   }
   if((b.flags&255)==8)c.leaves[c.foliage++]={int(r),c.count};
   c.stream[c.count++]={b.p,b.s*.5f,facadeInk(b),b.flags|taper,0,0};owner=b.group;
  }
 }else ++hits;
 t.cached=true;t.count=c.count;savings+=c.live-c.count;
}
}
