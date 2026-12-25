// What a cut or a collapse leaves behind must still be held up by something.
// Once a building has gone quiet, start at its footings and walk through every
// piece that touches the last, a few thousand a tick. Whatever is never
// reached was only hanging in the air, and comes down.
//
// Some parts never quite touched anything, such as a picture hung just clear of
// its wall. The same walk is made through the building as it was put up, so that
// only what has lost its hold can fall.
namespace StreetBreak {
namespace Hanging {
struct Item {V p,h;int row,id;float bulk;B mat;B state;};
enum : B {Gone=1,Cut=2,Held=4,Built=8};
struct Entry {int item,next;};
struct Job {int owner,due,last;};
static Pool<Item> items;
static Pool<Entry> entries;
static Pool<Job> jobs;
static Pool<int> open;
constexpr int slots=65536,budget=2600;constexpr float cellSize=1.7f,slack=.016f;
static int* heads;
static int owner,stage,at,from,loosened,passes;
static float bed;static bool stale;
static int waiting(){return jobs.n+(owner!=0);}
static bool finished,away;
static void rejoin(){if(away){Jobs::settle();away=false;}}
static void reset(){rejoin();jobs.n=items.n=entries.n=open.n=0;owner=stage=at=loosened=passes=0;stale=false;}
static void touch(int id){
 if(!mapMode||!building(id))return;
 if(id==owner)stale=true;
 for(int i=0;i<jobs.n;i++)if(jobs[i].owner==id){jobs[i].due=mn(frame+24,jobs[i].last);return;}
 jobs.add({id,frame+24,frame+140});
}
static U slot(int x,int y,int z){return mix(U(x)*73856093u^U(y)*19349663u^U(z)*83492791u)&(slots-1);}
template<class F>static void cells(V p,V h,F fn){
 const int x0=fl((p.x-h.x)/cellSize),x1=fl((p.x+h.x)/cellSize),y0=fl((p.y-h.y)/cellSize),y1=fl((p.y+h.y)/cellSize),z0=fl((p.z-h.z)/cellSize),z1=fl((p.z+h.z)/cellSize);
 for(int x=x0;x<=x1;x++)for(int y=y0;y<=y1;y++)for(int z=z0;z<=z1;z++)fn(slot(x,y,z));
}
static void add(V p,V h,int row,int id,B state){
 const int i=items.add({p,h,row,id,8*volume(h),B(boxes[row].flags&255),state});
 cells(p,h+V{slack,slack,slack},[&](U s){entries.add({i,heads[s]});heads[s]=entries.n;});
}
// Side by side, or one on the other. A corner that only meets a corner is no hold.
static bool joined(const Item& a,const Item& b,float gap){
 V d=a.h+b.h-mag(a.p-b.p);
 if(d.x<-gap||d.y<-gap||d.z<-gap)return false;
 return (d.x>.004f)+(d.y>.004f)+(d.z>.004f)>=2;
}
// A window or a lampshade does not carry a floor.
static bool carries(const Item& a,const Item& b){
 if(a.mat==5||a.mat==7||a.mat==8)return b.bulk<.012f;
 return a.bulk*90>=b.bulk;
}
static bool present(const Item& a,bool built){return built?!(a.state&Cut):!(a.state&Gone);}
static void sow(bool built){
 const B mark=built?Built:Held;open.n=0;at=0;
 for(int i=0;i<items.n;i++){auto& a=items[i];if(present(a,built)&&a.p.y-a.h.y<=bed+.22f){a.state|=mark;open.add(i);}}
}
static bool walk(bool built,int most){
 const B mark=built?Built:Held;
 for(int n=0;at<open.n&&n<most;n++){
  const Item a=items[open[at++]];
  cells(a.p,a.h+V{slack,slack,slack},[&](U s){for(int e=heads[s];e;e=entries[e-1].next){
   const int j=entries[e-1].item;auto& b=items[j];
   if((b.state&mark)||!present(b,built)||!carries(a,b)||!joined(a,b,slack))continue;
   b.state|=mark;open.add(j);
  }});
 }
 return at>=open.n;
}
static void gather(int id){
 if(!heads)heads=make<int>(slots);
 __builtin_memset(heads,0,slots*sizeof(int));items.n=entries.n=0;bed=1.e7f;
 for(int k=ownerStart[id];k<ownerStart[id+1];k++){
  const int row=ownerRows[k];const Box& b=boxes[row];if(b.flags&Structure::fixedFlags)continue;
  bed=mn(bed,b.p.y-.5f*b.s.y);add(b.p,ext(b),row,-1,removed[row]?Gone:0);
 }
 for(int i=0;i<bodies.n;i++){
  if(noPins06(i)){i+=31;continue;}
  const auto& b=bodies[i];if(b.pinned&&b.owner==id)add(b.p,b.half,b.base,i,Cut);
 }
}
// Something else may carry it: the house next door, or the ground on a slope.
static bool leans(const Item& a){
 bool found=false;
 query(a.p,a.h+V{slack,slack,slack},[&](int row){
  if(found||removed[row])return;const Box& b=boxes[row];const int id=b.group/100;
  if(id==owner||(b.flags&255)==8||(b.flags&255)==5||fixture(id)||8*volume(b.s*.5f)*90<a.bulk)return;
  V d=a.h+ext(b)-mag(a.p-b.p);found=(d.x>.004f)+(d.y>.004f)+(d.z>.004f)>=2;
 });
 return found;
}
static bool lost(const Item& a){
 if((a.state&(Gone|Held)))return false;
 if(a.state&(Built|Cut))return true;
 // It never touched anything. It goes when all that was near it has gone.
 bool near=false,had=false;
 cells(a.p,a.h+V{.34f,.34f,.34f},[&](U s){for(int e=heads[s];e&&!near;e=entries[e-1].next){
  auto& b=items[entries[e-1].item];if(b.row==a.row||!(b.state&(Built|Held))||!together(a.p-b.p,a.h+b.h+V{.34f,.34f,.34f}))continue;
  had=true;near=b.state&Held;}});
 return had&&!near;
}
static int drop(){
 open.n=at=0;
 // Anything leaning on a neighbour holds up what is joined to it in turn.
 for(int i=0;i<items.n;i++){auto& a=items[i];if(!(a.state&(Gone|Held))&&(a.state&(Built|Cut))&&a.bulk>.004f&&leans(a)){a.state|=Held;open.add(i);}}
 while(!walk(false,1<<30));
 int n=0;for(int i=0;i<items.n;i++)n+=lost(items[i]);
 return n;
}
static void fall(){
 const int going=drop();if(!going)return;
 auto& a=owners[owner-firstOwner];const int first=a.first;const V point=a.point;
 V middle{};float bulk=0;int low=levels;
 for(int i=0;i<items.n;i++)if(lost(items[i])){auto& q=items[i];middle+=q.p*(q.bulk+1e-5f);bulk+=q.bulk+1e-5f;low=mn(low,int(boxes[q.row].group%100));}
 a.point=middle/bulk;a.first=low;current=&a;wave=-1;lo=a.point-V{1,1,1};hi=a.point+V{1,1,1};
 heaps();grain=1;
 for(int i=0;i<items.n;i++)if(lost(items[i])){
  auto& q=items[i];int id=q.id;
  if(id<0){dropSupport06(-2-q.row);anchored[q.row]=0;edited(q.row);removed[q.row]=1;}
  else{if(!bodies[id].pinned)continue;anchored[q.row]=mx(0,anchored[q.row]-q.bulk);changed06(id);}
  topple(q.row,id<0?boxes[q.row].p:q.p,id<0?boxes[q.row].s*.5f:q.h,id,mix(q.row*211u+i*37u));++loosened;
 }
 heaped();a.first=first;a.point=point;
 // Contacts pass over a missing wall by themselves. Listing them all afresh
 // is only worth its time when a great many have gone.
 if(going>3000)invalidate();
 updateCounts();
}
// The walk touches nothing but its own lists, so it goes on beside the rest of
// the tick. What it found is only looked at in the next one.
static void send(){finished=false;away=true;Jobs::send([]{finished=walk(stage==1,budget);});}
static void step(){
 rejoin();
 if(!owner){
  for(int i=0;i<jobs.n;i++)if(jobs[i].due<=frame){owner=jobs[i].owner;jobs[i]=jobs[--jobs.n];stage=0;stale=false;break;}
  if(!owner)return;
 }
 // Hit again meanwhile: it has been put back in the queue.
 if(stale){owner=0;stale=false;return;}
 if(stage==0){gather(owner);sow(true);stage=1;send();return;}
 if(stage==1){if(finished){sow(false);stage=2;}send();return;}
 if(stage==2&&!finished){send();return;}
 const int id=owner;++passes;fall();stale=false;owner=0;(void)id;
}
// For the checks: how many pieces of a building hang in the air just now.
static int count(int id){
 rejoin();const int was=owner;owner=id;gather(id);sow(true);while(!walk(true,1<<30));sow(false);while(!walk(false,1<<30));const int n=drop();int told=0;
 for(int i=0;i<items.n&&told<8;i++)if(lost(items[i])){++told;auto& a=items[i];logline("HANGING row=%d pin=%d mat=%d at %.2f %.2f %.2f half %.2f %.2f %.2f state=%d",a.row,a.id,int(a.mat),a.p.x,a.p.y,a.p.z,a.h.x,a.h.y,a.h.z,int(a.state));}
 logline("HANGING owner=%d pieces=%d adrift=%d dropped=%d passes=%d",id,items.n,n,loosened,passes);owner=was;stale=was;return n;
}
}
}
