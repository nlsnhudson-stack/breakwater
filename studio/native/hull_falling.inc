// Inside Hull, after Flotsam. A funnel, a mast or a length of deck that has
// lost its support comes down in one piece: it slides off the ship, turns as
// it goes, and sinks. For show only, so it is not kept in a save.
namespace Wreckage {
struct Lump {
 Piece* part;int n;V p,v,half;float yaw,trim,roll,spinTrim,spinRoll,age,scrape;
 const Damage* from;int vessel;bool wet,lying;
};
constexpr int most=24,pieces=60000;
static Lump lumps[most];static int count;
static struct {V p;float loud;} noise; // played by whoever steps the ships
static void drop(int i){dealloc(lumps[i].part);for(int j=i+1;j<count;j++)lumps[j-1]=lumps[j];--count;}
static void reset(){while(count)drop(count-1);}
static Frame pose(const Lump& a){Damage d;__builtin_memset(&d,0,sizeof d);d.trim=a.trim;d.list=a.roll;return Frame(d);}
static V reach(const Lump& a,const Frame& f){
 V h=a.half;float y=ab(f.a)*h.y+ab(f.b)*h.z,z=ab(f.b)*h.y+ab(f.a)*h.z;return {ab(f.c)*h.x+ab(f.s)*y,ab(f.s)*h.x+ab(f.c)*y,z};
}
// Whatever the last holes shook loose. One owner at a time, after the hit.
static void take(const Damage& d,int vessel,Model model,float speed){
 if(!d.count)return;auto& m=skin(d,vessel);
 while(m.fall){
  auto* f=m.fall;m.fall=f->next;int total=f->n;for(int i=0;i<count;i++)total+=lumps[i].n;
  while(count&&(count==most||total>pieces)){total-=lumps[0].n;drop(0);}
  Frame at(d,f->mid.x);auto& a=lumps[count++];a={};
  a.part=f->part;a.n=f->n;a.half=f->half;a.p=world(model,at.at(f->mid));a.yaw=model.yaw;a.trim=at.trim;a.roll=at.roll;
  a.from=&d;a.vessel=vessel;
  U seed=hash(U(f->mid.x*31)+U(vessel)*977u+U(f->n));float side=f->mid.z>.3f?1.f:f->mid.z<-.3f?-1.f:random01(seed)<.5f?-1.f:1.f;
  a.v=model.f*speed+model.r*(side*.5f);a.spinRoll=side*(.05f+.10f*random01(seed+1));a.spinTrim=(random01(seed+2)-.5f)*.12f;
  // Dust and grit along the break.
  for(int i=0;i<6;i++){auto& q=a.part[hash(seed+i)%U(a.n)];V p=a.p+model.f*q.p.x+model.r*q.p.z+V{0,-a.half.y*.8f,0};puff({p,.5f,q.rgb,PuffVisualOnly|(q.mat&255),model.r*(side*1.5f)+V{0,1,0}});}
  dealloc(f);
 }
}
// The ship a piece came off is still beneath it: it rides on the deck, slides
// outward and goes over the side.
static void over(const Damage& d,int vessel,Model model,float dt){
 for(int i=0;i<count;i++){
  auto& a=lumps[i];if(a.from!=&d||a.wet||a.lying||a.age>40)continue;
  Frame f=pose(a);V h=reach(a,f);float drop=mx(0,-a.v.y*dt)+.25f,gap=drop+1;
  V away=a.p-model.p;V local={dot(away,model.f),away.y,dot(away,model.r)};
  for(int k=0;k<5;k++){
   V q=local+V{k&&k<5?(k&1?-.8f:.8f)*h.x:0,-h.y+.5f,k?(k>2?.6f:-.6f)*h.z:0};
   float range=drop+.5f;V n;if(probe(d,vessel,q,{0,-1,0},range,n)&&range-.5f<gap)gap=range-.5f;
  }
  if(gap>drop)continue;
  a.p.y+=mx(-drop,-gap)<0?mn(.12f,-gap):-gap;float side=local.z>=0?1.f:-1.f;
  if(a.v.y<-2&&a.scrape<=0){puff({a.p-V{0,h.y,0},.9f,0x9a958cu,PuffVisualOnly|1u,V{0,1.4f,0}});noise={a.p,.8f};a.scrape=.4f;}
  a.v.y=mx(a.v.y,0);a.v+=model.r*(side*4.5f*dt);a.spinRoll+=side*.22f*dt;a.spinRoll=clamp(a.spinRoll,-.5f,.5f);
 }
}
static void step(float dt){
 float sea=seaLevel();
 for(int i=count-1;i>=0;i--){
  auto& a=lumps[i];a.age+=dt;a.scrape-=dt;Frame f=pose(a);V h=reach(a,f);
  float floor=floorY({a.p.x,mx(a.p.y,sea-60),a.p.z},130);floor=mx(floor,seaBed());
  if(a.age>150||(a.lying&&a.age>90)){drop(i);continue;}
  if(a.lying)continue;
  float under=clamp((sea-(a.p.y-h.y))/mx(.1f,2*h.y),0,1);
  if(under>0&&!a.wet){
   a.wet=true;const float hard=mn(1.f,.25f+ab(a.v.y)*.08f);
   for(int k=0;k<10;k++){float t=k*.628f;V out={cosf(t),0,sinf(t)};puff({{a.p.x+out.x*h.x*.8f,sea+.2f,a.p.z+out.z*h.z*.8f},(.35f+.12f*mn(6.f,h.x))*hard,0xdfeaea,PuffVisualOnly|7u,out*(2.4f*hard)+V{0,4.6f*hard,0}});}
   noise={a.p,hard};
  }
  // Steel goes down, slowed by the water it has to push aside.
  a.v.y+=dt*(-9.81f*(1-.84f*under)-under*(.35f*a.v.y+.30f*a.v.y*ab(a.v.y)));
  float still=1-mn(.9f,dt*(.02f+.9f*under));a.v.x*=still;a.v.z*=still;a.spinRoll*=1-dt*.5f*under;a.spinTrim*=1-dt*.5f*under;
  a.p+=a.v*dt;a.trim+=a.spinTrim*dt;a.roll+=a.spinRoll*dt;
  if(a.p.y-h.y<floor){a.p.y=floor+h.y;if(ab(a.v.y)<1.5f||a.wet)a.lying=true;a.v=a.v*.5f;a.v.y=0;a.spinRoll*=.5f;a.spinTrim*=.5f;}
 }
}
static void draw(){
 for(int i=0;i<count;i++){
  auto& a=lumps[i];V to=a.p-camera.eye;float d2=dot(to,to);if(d2>1200*1200||!inView(to,len(a.half),d2))continue;
  Frame f=pose(a);V ahead={cosf(a.yaw),0,-sinf(a.yaw)},right={-ahead.z,0,ahead.x};U bank=U(int(f.roll*8192))<<16;
  for(int k=0;k<a.n;k++){
   auto& q=a.part[k];float size=mx(q.h.x,mx(q.h.y,q.h.z));if(size*size<d2*3.e-6f)continue;
   V t=f.turn(q.p),at=a.p+ahead*t.x+right*t.z+V{0,t.y,0};
   if(q.mat>>28){Passage::Rivercraft::shaped(q,at,a.yaw,f);continue;}
   emit({at,q.h,q.rgb|0x08000000u,(q.mat&255)|bank,a.yaw,f.trim});
  }
 }
}
}
