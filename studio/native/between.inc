// The world moves sixty times a second and the picture whenever it is ready.
// What anyone drives, rides in or watches go by is drawn part of the way between
// its last two places, so it goes by evenly at any frame rate. Nothing but the
// picture sees this: everything is put back straight after.
namespace Between {
struct Who {V start,shift;float yaw,turn;int mode;};static Who who[2];
struct Plane {V p;float yaw,pitch,bank;int model;bool exists;};
struct Thing {V p,dir;bool on;};
constexpr int planesMost=96;
static Plane planeWas[planesMost],planeIs[planesMost];static Thing trainWas[Cars06::merseySlots],trainIs[Cars06::merseySlots],boatWas[256],boatIs[256];
static int at=-1;static bool on;static User real[2];
static float turned(float a){return a-6.28318531f*fl(a/6.28318531f+.5f);}
static int boats(){return merseyMode||mapMode?int(mn(256,Marine::total())):0;}
static void before(){
 at=simTick;if(!mapMode)return;
 for(int i=0;i<2;i++){const User& u=i?guest:user;who[i]={u.eye,{},u.yaw,0,u.mode};}
 for(int i=0,n=mn(planesMost,Flight::totalPlanes());i<n;i++){auto& a=Flight::at(i);planeWas[i]={a.p,a.yaw,a.pitch,a.bank,a.model,a.exists!=0};}
 for(int s=0;s<Cars06::merseySlots;s++){auto& a=Actors::states[Actors::nRoad+s];trainWas[s]={a.p,a.dir,Rail::mine(WorldTraffic::role[s])&&!a.hidden};}
 for(int j=0;j<boats();j++){auto& b=Marine::fleet.boats[j];boatWas[j]={b.m.p,b.m.dir,true};}
}
static void after(){
 if(!mapMode||at!=simTick-1)return;
 // What the step itself did to them. Walking about is done between the steps.
 for(int i=0;i<2;i++){const User& u=i?guest:user;Who& w=who[i];w.shift=u.eye-w.start;w.turn=turned(u.yaw-w.yaw);if(u.mode!=w.mode||dot(w.shift,w.shift)>144||ab(w.turn)>.5f||Lifts::aboard(i)){w.shift={};w.turn=0;}}
}
static bool thing(const Thing& was,Thing& is,V& p,V& dir,float back){
 is.on=false;if(!was.on)return false;const V d=p-was.p;const float far=dot(d,d);if(far<1e-8f||far>9||dot(dir,was.dir)<.9f)return false;
 is={p,dir,true};p-=d*back;dir=norm(dir-(dir-was.dir)*back);return true;
}
static void enter(){
 on=mapMode&&!replay&&!pause&&at==simTick-1;if(!on)return;const float back=1-clamp(Phys::blend,0,1);
 for(int i=0;i<2;i++){User& u=i?guest:user;real[i]=u;u.eye-=who[i].shift*back;u.yaw-=who[i].turn*back;}
 for(int i=0;i<planesMost;i++)planeIs[i].exists=false;
 for(int i=0,n=mn(planesMost,Flight::totalPlanes());i<n;i++){
  auto& a=Flight::at(i);const Plane& w=planeWas[i];if(!a.exists||!w.exists||w.model!=a.model)continue;const V d=a.p-w.p;const float far=dot(d,d),y=turned(a.yaw-w.yaw),p=a.pitch-w.pitch,b=turned(a.bank-w.bank);
  if(far>144||(far<1e-8f&&ab(y)+ab(p)+ab(b)<1e-5f))continue;planeIs[i]={a.p,a.yaw,a.pitch,a.bank,a.model,true};a.p-=d*back;
  // Going over the top the nose is said to point the other way all at once.
  if(ab(y)<.4f&&ab(p)<.4f&&ab(b)<.4f){a.yaw-=y*back;a.pitch-=p*back;a.bank-=b*back;}
 }
 for(int s=0;s<Cars06::merseySlots;s++){auto& a=Actors::states[Actors::nRoad+s];thing(trainWas[s],trainIs[s],a.p,a.dir,back);}
 for(int j=0;j<boats();j++){auto& b=Marine::fleet.boats[j];thing(boatWas[j],boatIs[j],b.m.p,b.m.dir,back);}
}
static void leave(){
 if(!on)return;on=false;user=real[0];guest=real[1];
 for(int i=0,n=mn(planesMost,Flight::totalPlanes());i<n;i++)if(planeIs[i].exists){auto& a=Flight::at(i);a.p=planeIs[i].p;a.yaw=planeIs[i].yaw;a.pitch=planeIs[i].pitch;a.bank=planeIs[i].bank;}
 for(int s=0;s<Cars06::merseySlots;s++)if(trainIs[s].on){auto& a=Actors::states[Actors::nRoad+s];a.p=trainIs[s].p;a.dir=trainIs[s].dir;}
 for(int j=0;j<boats();j++)if(boatIs[j].on){auto& b=Marine::fleet.boats[j];b.m.p=boatIs[j].p;b.m.dir=boatIs[j].dir;}
}
}
