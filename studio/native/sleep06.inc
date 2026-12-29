// Only changed bodies and their dependants cross the sleep boundary.
// IDs are stable. A page also caches its world bounds and render dirtiness.
struct Page06 { U awake,changed,paint,pins,revision; };
struct Support06 { int child,prev,next,on;U revision; };
static Pool<Page06> pages;
// Bound 32 consecutive pages together. A sweep can skip 1024 distant
// bodies at once, retaining the original order for every overlap.
static Pool<Span> regions06;
static Pool<int> dirtyRegions06;
static Pool<B> regionDirty06;
static Pool<Support06> links06;
static Pool<int> live06,paint06,changes06;
static int* rowChild06;
static void refreshGrid06(int id);
static void resetGrid06();
static int& child06(int anchor){
 return anchor>=0?links06[anchor].child:rowChild06[-2-anchor];
}
static void unlink06(int i){
 auto& l=links06[i];
 if(l.on==-1)return;
 (l.prev?links06[l.prev-1].next:child06(l.on))=l.next;
 if(l.next)links06[l.next-1].prev=l.prev;
 l.on=-1;
}
static void changed06(int i){
 if(i>=links06.n)return;
 auto& page=pages[i/32];U bit=1u<<(i%32);
 if(page.changed&bit)return;
 page.changed|=bit;changes06.add(i);
}
static void dropSupport06(int anchor){
 if(anchor<-1)RoomPower::lost(-2-anchor);
 int& head=child06(anchor);
 while(head){
  int j=head-1;unlink06(j);
  auto& b=bodies[j];
  if(b.asleep&&!b.pinned){
   b.asleep=false;b.anchor=-1;b.rest=b.quiet=b.friction=0;
   changed06(j);
  }
 }
}
static bool noPins06(int i){
 return i%32==0&&i+32<=links06.n&&!pages[i/32].pins&&!pages[i/32].changed;
}
// Several aircraft contacts may cut the same street in one tick. Publish
// bounds, support changes and the exact moving count after each contact.
// Materialise the ordered iteration list only when a consumer needs it.
static bool liveDirty06;
static void syncLive06(){
 if(!liveDirty06)return;
 liveDirty06=false;live06.n=activeOwners=0;++stamp;
 for(int p=0;p<pages.n;p++)for(U bits=pages[p].awake;bits;bits&=bits-1){
  int i=p*32+__builtin_ctz(bits);live06.add(i);int id=bodies[i].owner;
  if(id&&id<OWNER_MAX&&ownerStamp[id]!=stamp){ownerStamp[id]=stamp;++activeOwners;}
 }
}
static U boundsRevision,worldGeneration;
static void updateCounts(bool edit=false){
 ++boundsRevision;
 pieces=parts.n;
 if(!bodies.n){
  ++worldGeneration;
  if(!rowChild06)rowChild06=(int*)alloc(nbox*sizeof(int));
  for(int i=0;i<links06.n;i++)if(links06[i].on<-1)child06(links06[i].on)=0;
  spans.n=pages.n=changes06.n=links06.n=live06.n=paint06.n=moving=sleeping=0;
  regions06.n=dirtyRegions06.n=regionDirty06.n=0;
  activeOwners=0;liveDirty06=false;resetGrid06();return;
 }
 while(pages.n*32<bodies.n){pages.add({});spans.add({});}
 links06.need(bodies.n);
 for(int i=links06.n;i<bodies.n;i++){links06.add({0,0,0,-1});changed06(i);}
 // Active bodies have no support links until their first resting tick.
 if(!edit)syncLive06();
 if(!edit)for(int j=0;j<live06.n;j++){
  int i=live06[j];if(bodies[i].asleep||links06[i].child)changed06(i);
 }
 // A refit can release an entire stack. Follow the actual support links
 // iteratively, including bodies on earlier pages. No idle polling.
 for(int j=0;j<changes06.n;j++){
  int i=changes06[j];links06[i].revision=boundsRevision;unlink06(i);dropSupport06(i);
 }
 for(int j=0;j<changes06.n;j++){
  int i=changes06[j];auto& b=bodies[i];
  if(b.asleep&&!b.pinned&&b.anchor!=-1){
   int a=b.anchor;
   if(a>=0?!bodies[a].asleep:removed[-2-a]!=0){
    b.asleep=false;b.rest=b.quiet=b.friction=0;b.anchor=-1;
   }else{
    int& head=child06(a);auto& l=links06[i];
    l.prev=0;l.next=head;l.on=a;if(head)links06[head-1].prev=i+1;head=i+1;
   }
  }
  auto& pg=pages[i/32];U bit=1u<<(i%32);
  moving+=int(!b.asleep)-int((pg.awake&bit)!=0);
  pg.awake=(pg.awake&~bit)|(b.asleep?0:bit);
  pg.pins=(pg.pins&~bit)|(b.pinned?bit:0);
  pg.paint|=bit;
  if(b.asleep){refreshGrid06(i);if(i<answers.n)answers[i]={};}
 }
 liveDirty06=true;
 auto refit=[](int p){
   auto& pg=pages[p];
   pg.revision=boundsRevision;
   const int region=p/32;
   while(regions06.n<=region){regions06.add({});regionDirty06.add(0);}
   if(!regionDirty06[region]){regionDirty06[region]=1;dirtyRegions06.add(region);}
   V lo{1.e9f,1.e9f,1.e9f},hi=-lo;
   for(int i=p*32;i<(p+1)*32&&i<bodies.n;i++){
    auto& b=bodies[i];lo=least(lo,b.p-b.ext);hi=most(hi,b.p+b.ext);
   }
   spans[p]={(lo+hi)*.5f,(hi-lo)*.5f+V{.002f,.002f,.002f}};pg.changed=0;
 };
 if(edit){
  for(int j=0;j<changes06.n;j++){
   int p=changes06[j]/32;if(pages[p].changed)refit(p);
  }
 }else{
  for(int p=0;p<pages.n;p++)if(pages[p].changed||pages[p].awake)refit(p);
  syncLive06();moving=live06.n;
 }
 for(int j=0;j<dirtyRegions06.n;j++){
  int region=dirtyRegions06[j];regionDirty06[region]=0;
  V lo{1.e9f,1.e9f,1.e9f},hi=-lo;
  for(int p=region*32;p<mn(pages.n,region*32+32);p++){
   const auto& s=spans[p];lo=least(lo,s.p-s.h);hi=most(hi,s.p+s.h);
  }
  regions06[region]={(lo+hi)*.5f,(hi-lo)*.5f+V{.002f,.002f,.002f}};
 }
 dirtyRegions06.n=changes06.n=0;sleeping=bodies.n-moving;
}
