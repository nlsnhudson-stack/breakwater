// Only changed bodies and their dependants cross the sleep boundary.
// IDs are stable. A page also caches its world bounds and render dirtiness.
struct Page06 { U awake,changed,paint,pins; };
struct Support06 { int child,prev,next,on; };
static Pool<Page06> pages;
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
static void updateCounts(){
 activeOwners=0;++stamp;pieces=parts.n;
 if(!bodies.n){
  if(!rowChild06)rowChild06=(int*)alloc(nbox*sizeof(int));
  for(int i=0;i<links06.n;i++)if(links06[i].on<-1)child06(links06[i].on)=0;
  spans.n=pages.n=changes06.n=links06.n=live06.n=paint06.n=moving=sleeping=0;
  resetGrid06();return;
 }
 while(pages.n*32<bodies.n){pages.add({});spans.add({});}
 links06.need(bodies.n);
 for(int i=links06.n;i<bodies.n;i++){links06.add({0,0,0,-1});changed06(i);}
 // Active bodies have no support links until their first resting tick.
 for(int j=0;j<live06.n;j++){
  int i=live06[j];if(bodies[i].asleep||links06[i].child)changed06(i);
 }
 // A refit can release an entire stack. Follow the actual support links
 // iteratively, including bodies on earlier pages. No idle polling.
 for(int j=0;j<changes06.n;j++){
  int i=changes06[j];unlink06(i);dropSupport06(i);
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
  pg.awake=(pg.awake&~bit)|(b.asleep?0:bit);
  pg.pins=(pg.pins&~bit)|(b.pinned?bit:0);
  pg.paint|=bit;
  if(b.asleep){refreshGrid06(i);if(i<answers.n)answers[i]={};}
 }
 changes06.n=live06.n=0;
 for(int p=0;p<pages.n;p++){
  auto& pg=pages[p];if(!pg.changed&&!pg.awake)continue;
  if(pg.changed||pg.awake){
   V lo{1.e9f,1.e9f,1.e9f},hi=-lo;
   for(int i=p*32;i<(p+1)*32&&i<bodies.n;i++){
    auto& b=bodies[i];lo=least(lo,b.p-b.ext);hi=most(hi,b.p+b.ext);
   }
   spans[p]={(lo+hi)*.5f,(hi-lo)*.5f+V{.002f,.002f,.002f}};pg.changed=0;
  }
  for(U bits=pg.awake;bits;bits&=bits-1){
   int i=p*32+__builtin_ctz(bits);live06.add(i);int id=bodies[i].owner;
   if(id&&id<OWNER_MAX&&ownerStamp[id]!=stamp){ownerStamp[id]=stamp;++activeOwners;}
  }
 }
 moving=live06.n;sleeping=bodies.n-moving;
}
