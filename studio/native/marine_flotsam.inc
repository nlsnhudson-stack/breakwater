// Transient debris lives independently of boat visibility. Small splinters
// have their own quota so a fresh impact cannot evict all deck furniture.
namespace Flotsam {
constexpr int capacity=512,smallLimit=112,perHull=72;
struct Item {
 const Damage* parent;
 V p,v,h,local;
 float yaw,bank,pitch,spin,age,phase,life,section,pool;
 bool enclosed;
 int pieces;Piece parts[3];
 bool small,held,wet;
};
static Item items[capacity];
static int count,tiny;
// One table of pieces for each of the last few wrecks, so that two sinking at
// once do not take turns to have the same one drawn up again.
struct Link {int i,next;};
struct Table {const Skin* of;U revision,nodes,split,used;Phys::Pool<Link> links;int heads[96*32*24];};
static Table* tables[8];static Table* table;static U asked;
static void reset(){count=tiny=0;for(auto* t:tables)if(t)t->of=nullptr;}
static bool floats(const Piece& q){
 if(q.divider!=none)return false;
 // Material 6 is wood, upholstery and marker floats. The legacy launch
 // has compact rubber fenders and the tours use orange life rings.
 return Materials::get(q.mat).buoyant||((q.mat&255)==4&&mx(q.h.x,mx(q.h.y,q.h.z))<.45f&&
        (q.rgb==0xe66a26||q.rgb==0x171f23));
}
static Item* spawn(V p,V h,V v,float yaw,U paint,U mat,U seed,bool small=false){
 if(count>=capacity||(small&&tiny>=smallLimit))return nullptr;
 auto& a=items[count++];a={};
 a.p=p;a.h=h;a.v=v;a.yaw=yaw;a.phase=6.2831853f*random01(seed+8);
 a.spin=(random01(seed+4)-.5f)*6.7f;a.life=(small?16.f:145.f)*(1+.46f*random01(seed+2));
 a.small=small;a.pieces=1;a.parts[0]={{},h,paint,mat&255};if(small)tiny++;
 return &a;
}
static bool fragment(const Damage& d,const Piece& q,V at,V h,V speed,float yaw,U seed){
 if(!floats(q))return false;
 auto* a=spawn(at,h,speed,yaw,q.rgb,q.mat,seed);
 if(!a)return false;
 // A piece can be above the outside sea at release, or below it
 // in a dry room. Always resolve its compartment before buoyancy.
 a->parent=&d;a->section=q.p.x;a->local=q.p;a->held=true;
 a->enclosed=true;a->pool=-500;
 return true;
}
static void chips(U first,U last){
 int budget=12;
 for(U i=first;i<last;i++){
  auto& f=flakes[i%768];
  if(f.mat!=6||budget<=0)continue;
  if(spawn(f.p,f.h,f.v,f.yaw,f.rgb,6,i+19,true)){f.key=nullptr;--budget;}
 }
}
static void release(const Damage& d,int vessel,Model model,float speed){
 auto& skin0=skin(d,vessel);
 if(sunk(d)){skin0.checkAt=0;return;}
 for(U i=0;i<skin0.tornCount&&i<26;i++){
  auto& p=skin0.torn[i];
  V pos=world(model,place(d,p.p));
  V v=model.f*speed+model.r*(random01(i+7)*4-2)+V{0,1.1f+random01(i+3),0};
  fragment(d,p,pos,p.h,v,model.yaw,hash(i+61));
 }
}
// A small fixed spatial hash keeps floating chairs and boards apart.
// The particles can touch the quay, but never affect player collision.
static void surface(float sea){
 int heads[1024]={};
 struct Entry{int x,z,next;float radius;};
 static Entry entries[capacity];
 auto cell=[](int x,int z){return (U(x)*73856093u^U(z)*19349663u)&1023u;};
 for(int i=0;i<count;i++){
  auto& a=items[i];
  if(a.parent||!a.wet||ab(a.p.y-sea)>.57f)continue;
  float r=mn(1.1f,__builtin_sqrtf(a.h.x*a.h.x+a.h.z*a.h.z));
  int x=fl(a.p.x*.4f),z=fl(a.p.z*.4f);
  if(!a.small){
   int budget=24;
   for(int u=x-1;u<=x+1&&budget;u++)for(int v=z-1;v<=z+1&&budget;v++){
    for(int link=heads[cell(u,v)];link&&budget;link=entries[link-1].next){
     int j=link-1;auto& e=entries[j];if(e.x!=u||e.z!=v)continue;
     --budget;
     auto& b=items[j];V d=a.p-b.p;d.y=0;
     float reach=r+e.radius,sq=dot(d,d);if(sq>=reach*reach)continue;
     float dist=__builtin_sqrtf(sq);
     V normal=dist>.0001f?d/dist:V{1,0,0};
     V shift=normal*mn(.09f,(reach-dist)*.48f);
     a.p+=shift;b.p=b.p-shift;
     V push=normal*(.54f*mx(0,dot(b.v-a.v,normal)));
     a.v+=push;b.v=b.v-push;
    }
   }
   int& h=heads[cell(x,z)];entries[i]={x,z,h,r};h=i+1;
  }
  // Check the actual world boxes at the waterline, including quay walls
  // and pier posts. Stagger the shortest-lived chips over several ticks.
  if(a.small&&((int(a.age*60)+i)&3))continue;
  query({a.p.x,sea,a.p.z},{r,.086f,r},[&](int j){
   const auto& b=boxes[j];V delta=a.p-b.p;
   float dx=b.s.x*.5f+r-ab(delta.x),dz=b.s.z*.5f+r-ab(delta.z);
   float depth=mn(dx,dz);if(depth<=0||depth>2*r+.27f)return;
   V n=dx<dz?V{delta.x>0?1.f:-1.f,0,0}:V{0,0,delta.z>0?1.f:-1.f};
   a.p+=n*mn(.24f,depth);a.v+=n*mx(0,-1.2f*dot(a.v,n));
  });
 }
}
// Integrate buoyancy at the fixed simulation rate, once for both eyes.
// Surface displacement follows fragment draft. Fragments shed below the
// waterline travel up through the water and can never pop to the surface.
static void step(float dt){
 float level=seaLevel();
 for(int i=count-1;i>=0;i--){
  auto& a=items[i];
  a.age+=dt;
  if(a.age>=a.life){
   tiny-=a.small;items[i]=items[--count];continue;
  }
  float t=a.phase+a.age;
  float chop=.044f*sinf(2.1f*t+.13f*a.p.x)+.024f*cosf(3.3f*t+.25f*a.p.z);
  float depth=(a.enclosed?a.pool:level+chop)-a.p.y;
  float extent=a.h.y;
  if(a.parent){
   Frame f(*a.parent,a.section);
   extent=ab(f.s)*a.h.x+ab(f.c*f.a)*a.h.y+ab(f.c*f.b)*a.h.z;
  }
  if(depth< -extent)a.wet=false;
  if(!a.wet&&depth>-a.h.y*.44f){
   a.wet=true;
   if(a.v.y<0)a.v.y*=.33f;
   a.v.x*=.66f;a.v.z*=.66f;
  }
  if(!a.wet){
   a.v.y-=9.81f*dt;
   a.pitch+=a.spin*.61f*dt;
  }else{
   float drag=depth>.32f?2.35f:1.41f;
   // The foam seat rides above the water on a partly immersed plinth.
   float trim=a.pieces==3?mn(.16f,.4f*extent):-.12f*extent;
   float force=clamp((depth+trim)*21,-9.81f,3.81f);
   a.v.y+=(force-a.v.y*(depth>.21f?2.09f:4.85f))*dt;
   // Neighbouring pieces share a downstream current. A different eddy
   // at each release site fans the original rows of seats apart.
   a.v.x+=(.168f+.105f*sinf(.54f*t)+.127f*cosf(a.phase)-a.v.x)*dt*drag;
   a.v.z+=(.081f*cosf(.41f*t)+.061f+.124f*sinf(a.phase)-a.v.z)*dt*drag;
   a.spin*=1-1.9f*dt;
   a.pitch+=(.083f*sinf(2.12f*t)+(a.pieces==3?.22f*cosf(a.phase):0)-a.pitch)*dt*4;
   a.bank+=(.063f*cosf(1.62f*t)-a.bank)*dt*4;
  }
  if(!a.parent){a.p+=a.v*dt;a.yaw+=(a.spin+.086f*cosf(.41f*t))*dt;}
 }
 if(count)surface(level);
}
// Hull::bins already partitions the vessel's local frame into 2 m cells.
// Reuse one index between queries, rebuilding only after a material change.
static void index(const Skin& m){
 ++asked;int spare=0;
 for(int i=0;i<8;i++){
  if(tables[i]&&tables[i]->of==&m){spare=i;break;}
  if(!tables[i]||(tables[spare]&&tables[i]->used<tables[spare]->used))spare=i;
 }
 if(!tables[spare])tables[spare]=make<Table>(1);table=tables[spare];auto& t=*table;t.used=asked;
 if(t.of==&m&&t.revision==m.edits&&t.nodes==U(m.n)&&t.split==m.prior)return;
 t.of=&m;t.revision=m.edits;t.nodes=m.n;t.split=m.prior;
 memset(t.heads,0,sizeof t.heads);t.links.n=0;
 for(int i=0;i<m.n;i++)bins(m.part[i],0,[&](int k){
  t.heads[k]=1+t.links.add({i,t.heads[k]});
 });
}
struct Doors {
 struct Leaf {V p,h;} leaf[256];
 int count;
};
static bool blocked(const Skin& m,const Item& a,V target,const Doors* doors){
 if(doors)for(int i=0;i<doors->count;i++){
  auto& q=doors->leaf[i];
  if(m.prior&&((a.section>=m.seam)!=(q.p.x>=m.seam)))continue;
  V h=a.h+q.h,d=Phys::mag(target-q.p);
  if(d.x<h.x&&d.y<h.y&&d.z<h.z)return true;
 }
 bool stop=false;
 Piece shape={target,a.h};
 bins(shape,.005f,[&](int k){
  if(stop)return;
  for(int l=table->heads[k];l;l=table->links[l-1].next){
   auto& p=m.part[table->links[l-1].i];
   if(m.prior&&((a.section>=m.seam)!=(p.p.x>=m.seam)))continue;
   V h=a.h+p.h,d=Phys::mag(target-p.p);
   if(d.x>=h.x-.001f||d.y>=h.y-.001f||d.z>=h.z-.001f)continue;
   // A cushion can begin slightly inside its seat frame. Allow it to
   // separate, but do not let that overlap open a route through a wall.
   V old=Phys::mag(a.local-p.p);
   if(old.x<h.x&&old.y<h.y&&old.z<h.z&&
      (d.y>old.y||d.x>old.x||d.z>old.z))continue;
   stop=true;break;
  }
 });
 return stop;
}
static void move(Item& a,const Skin& m,V change,const Doors* doors=nullptr){
 float stride=mn(.053f,mn(a.h.x,mn(a.h.y,a.h.z))+.013f);
 int steps=1+int(mx(ab(change.x),mx(ab(change.y),ab(change.z)))/stride);
 V delta=change*(1.f/steps);
 if(steps>12)steps=12;
 for(int j=0;j<steps;j++)for(int axis=0;axis<3;axis++){
  float& amount=(&delta.x)[axis];
  if(ab(amount)<.000001f)continue;
  V to=a.local;(&to.x)[axis]+=amount;
  if(blocked(m,a,to,doors)){amount=0;continue;}
  a.local=to;
 }
}
// A chair is released as a unit, including its plinth and backrest. Keep
// the upright bounds of all members when testing a hatch or ceiling.
static void collect(Skin& m,const Damage& d,Model model,float speed,const Cabin::Water* cabins){
 if(m.released>=perHull||m.n==0||count>=capacity)return;
 float sea=seaLevel();
 U type=MarineKit::craft(m.vessel).type;
 const int before=m.n;
 // A liner has far more pieces than can be asked at once, so a share each time.
 const bool own=type>=U(MarineKit::Own::firstType);constexpr int share=6000;
 const int first=own&&m.scan<before?m.scan:0,last=own?mn(before,first+share):before;m.scan=last<before?last:0;
 for(int pass=0;pass<3;pass++)for(int i=first;i<last&&m.released<perHull&&count<capacity;i++){
  Piece p=m.part[i];
  if(p.h.x<=0||p.p.y<deck[type]-.012f||!floats(p))continue;
  // Reserve space for upper deck furniture which submerges much later
  // than an ocean liner's first flooded saloon.
  bool open=type>=U(MarineKit::Own::firstType)?!p.inside:type!=6||p.p.y>18.3f||ab(p.p.z)>9.5f||p.p.x<-52;
  bool chair=ab(p.h.x-.29f)<.002f&&ab(p.h.y-.08f)<.002f;
  if(pass!=(chair?(open?0:1):2)||(!open&&m.cabin>=18))continue;
  if(chair&&m.released-m.loose>=50)continue;
  if(!chair&&(type==6||type>=U(MarineKit::Own::firstType))&&!sunk(d)&&m.loose>=22)continue;
  float span=mx(p.h.x,mx(p.h.y,p.h.z));
  if(!chair&&(span<.19f||span>1.3f||p.h.y<.039f))continue;
  // Keep a plinth and back for their matching cushion on this pass.
  if(!chair&&(ab(p.h.x-.225f)<.002f||ab(p.h.x-.065f)<.002f))continue;
  bool enclosed=interiorWater(d,m.vessel,cabins,p.p,model.p.y,sea);
  if(world(model,place(d,p.p)).y>sea-.075f)continue;
  int group[3]={i};int n=1;
  V lo=p.p-p.h,hi=p.p+p.h;
  if(chair)for(int j=i>6?i-6:0;j<before&&j<=i+6&&n<3;j++){
   auto& q=m.part[j];V diff=Phys::mag(q.p-p.p);
   if(i==j||!floats(q)||diff.z>.003f||q.h.x<=0)continue;
   if(!((ab(q.h.x-.225f)<.001f&&diff.x<.002f&&ab(diff.y-.27f)<.002f)||
        (ab(q.h.x-.065f)<.001f&&ab(diff.x-.27f)<.002f&&ab(diff.y-.33f)<.002f)))continue;
   group[n++]=j;lo=minimum(lo,q.p-q.h);hi=maximum(hi,q.p+q.h);
  }
  V centre=(lo+hi)*.5f;
  Frame f(d,p.p.x);V pos=world(model,f.at(centre));
  if(pos.y>sea-.035f)continue;
  auto* a=spawn(pos,(hi-lo)*.5f,model.f*(speed*.49f),model.yaw,p.rgb,p.mat,hash(i+73*m.vessel));
  if(!a)break;
  a->parent=&d;a->section=p.p.x;a->local=centre;
  a->enclosed=enclosed;a->pool=sea;
  a->pieces=n;a->held=true;a->wet=true;a->life=212.f;
  for(int j=0;j<n;j++){
   auto& q=m.part[group[j]];
   a->parts[j]=q;a->parts[j].p=a->parts[j].p-centre;
   // Remove exactly these panels from the live cut/trace/draw geometry.
   q.h.x=0;
  }
  m.released++;if(!open)m.cabin++;if(!chair)m.loose++;
 }
 int keep=0;bool gone=false;for(int i=first;i<last&&!gone;i++)gone=m.part[i].h.x<=0;if(!gone)return;
 for(int i=0;i<before;i++)if(m.part[i].h.x>0){
  if(i!=keep)m.part[keep]=m.part[i];
  keep++;
 }
 m.n=keep;
 if(keep!=before){m.bound();supports(m);}
}
static bool attached(const Damage& d){
 for(int i=0;i<count;i++)if(items[i].parent==&d)return true;
 return false;
}
static void hull(const Damage& d,int vessel,Model model,float speed,float dt,const Cabin::Water* cabins=nullptr){
 bool submerged=d.depth>.21f||ab(d.list)>.16f||parted(d)||sunk(d);
 if(!submerged&&!count)return;
 auto& m=skin(d,vessel);
 if(submerged&&m.checkAt<=clockTime){
  collect(m,d,model,speed,cabins);
  m.checkAt=clockTime+(MarineKit::own(vessel)?.034f:sunk(d)?.85f:.24f);
 }
 U type=MarineKit::craft(vessel).type;
 Doors doors;doors.count=0;
 if(cabins&&count)Cabin::panels(*cabins,vessel,[&](int,V p,V h,bool,int){
  if(doors.count<256)doors.leaf[doors.count++]={p,h};
 });
 for(int i=0;i<count;i++){
  auto& a=items[i];
  // An outside chip can wash in through a breach or be overtaken by
  // the hull. Transfer it before it can bob on the sea inside a room.
  if(!a.parent&&large(type)){
   V diff=a.p-model.p;
   if(dot(diff,diff)>125*125)continue;
   V p=local(d,{dot(model.f,diff),diff.y,dot(model.r,diff)});
   float level;
   if(!interiorWater(d,vessel,cabins,p,model.p.y,level))continue;
   a.parent=&d;a.section=p.x;a.local=p;a.held=true;
   a.enclosed=true;a.pool=level;
   if(a.p.y-a.h.y>level){a.wet=false;a.v.y=mn(0,a.v.y);}
  }
  if(a.parent!=&d)continue;
  index(m);
  Frame frame(d,a.section);
  V delta=a.p-model.p;
  V old=frame.from({dot(model.f,delta),delta.y,dot(model.r,delta)});
  if(!a.held){a.local=old;a.held=true;}
  V v=frame.undo({dot(model.f,a.v),a.v.y,dot(model.r,a.v)});
  V change=old-a.local+v*dt;
  move(a,m,change,&doors);
  a.p=world(model,frame.at(a.local));
  a.enclosed=interiorWater(d,vessel,cabins,a.local,model.p.y,a.pool);
  if(a.enclosed){
   float extent=ab(frame.s)*a.h.x+ab(frame.c*frame.a)*a.h.y+ab(frame.c*frame.b)*a.h.z;
   if(a.p.y-extent>a.pool){
    if(a.wet)a.v.y=mn(a.v.y,0);
    a.wet=false;
   }
  }
  a.bank=frame.roll;a.pitch=frame.trim;a.yaw=model.yaw;
  V edge=Phys::mag(a.local)-a.h;
  if(edge.x>MarineKit::length[type]+.12f||edge.z>MarineKit::beam[type]+.12f||
     a.local.y-a.h.y>MarineKit::height[type]+.1f||
     (m.prior&&ab(a.local.x-m.seam)<.15f&&ab(d.end[0].draft-d.end[1].draft)>2)){
   a.parent=nullptr;a.enclosed=false;a.spin+=2.4f*sinf(a.phase);
  }
 }
}
static void wake(Model model,int vessel,float speed,float dt){
 if(ab(speed)<1.f)return;
 U type=MarineKit::craft(vessel).type;
 float beam=MarineKit::beam[type],half=MarineKit::length[type];
 for(int i=0;i<count;i++){
  auto& a=items[i];if(a.parent||!a.wet||ab(a.p.y-seaLevel())>1.2f)continue;
  V d=a.p-model.p;float x=dot(d,model.f),z=dot(d,model.r);
  if(x>half+1||x<-half-20)continue;
  float wake=mx(0,-x-half),spread=beam+1.1f+wake*.32f;
  if(ab(z)>=spread+1)continue;
  float strength=mn(5.f,ab(speed)*.45f)*clamp(spread+1-ab(z),0,1)/(1+.12f*wake);
  a.v+=(model.r*(z<0?-1.f:1.f)+model.f*.34f)*strength*dt;
  a.v.y+=sinf(7.3f*a.age+wake)*dt*strength*.86f;
 }
}
static void draw(){
 for(int i=0;i<count;i++){
  auto& a=items[i];V delta=a.p-camera.eye;float r2=dot(delta,delta);
  if(r2>(a.small?72*72:395*395))continue;
  float f=mn(1,(a.life-a.age)*.6f);
  V forward={cosf(a.yaw),0,-sinf(a.yaw)},right={-forward.z,0,forward.x};
  float c=cosf(a.pitch),s=sinf(a.pitch),u=cosf(a.bank),v=sinf(a.bank);
  for(int j=0;j<a.pieces;j++){
   auto& q=a.parts[j];
   float y=q.p.y*u-q.p.z*v,z=q.p.y*v+q.p.z*u;
   V pos=a.p+(forward*(q.p.x*c-y*s)+right*z+V{0,q.p.x*s+y*c,0})*f;
   emit({pos,q.h*f,q.rgb|0x08000000u,(q.mat&255)|(U(int(a.bank*8192))<<16),a.yaw,a.pitch});
  }
 }
}
}
