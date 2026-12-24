// Bell Street vehicle cuts have their own replay opcodes. A single 5 cm
// local bounding box takes two exact 24-bit integers in the old command
// layout. Preserve the original models and -9 events for old journals.
namespace CarCuts {
using namespace Coach::Street;
struct History {
 U off,hash;
 int cuts,engineHits;
 float engine,mount[4],seam[24];
};
static History past[Coach::modelCount];
// Bell has one destructible shell per model. London reuses its immutable
// sources but owns separate cut pieces and stresses. Journal the owner,
// since a replay can cross districts without visiting the original map.
constexpr int LondonKit=1<<25;
// On a map the player's car shows what it hit: deeper bites from the bodywork,
// with less of the loss charged to the engine, the hubs and the frame.
constexpr int Shown=1<<26;
static History londonPast[18];
static Cells::Car londonCells[18];
static int activeLondon=-1;
struct LondonShell {
 int id=-1;
 void exchange(){
  auto tmp=Cells::bank[id];Cells::bank[id]=londonCells[id];londonCells[id]=tmp;
  auto h=past[id];past[id]=londonPast[id];londonPast[id]=h;
 }
 LondonShell(int type,bool london){
  if(!london||activeLondon>=0||type<9||type>=18)return;
  id=type;auto& car=londonCells[id];
  if(!car.source.n){
   Cells::prepare(id);
   car.source=Cells::bank[id].source;car.original=Cells::bank[id].original;
   Cells::restore(car);
  }
  activeLondon=id;exchange();
 }
 ~LondonShell(){if(id>=0){exchange();activeLondon=-1;}}
};
static void reset(){
 memset(past,0,sizeof(past));memset(londonPast,0,sizeof(londonPast));resetCuts();
 for(auto& car:londonCells)if(car.changed)Cells::restore(car);
}
static const Plan& model(int type){
 if(type>=18)return plan(Cars06::merseyFirst+type-18);
 for(auto& t:fleet)if(Coach::streetType(t.kind)==type)return t;
 return fleet[0];
}
static bool valid(const Command& e){
 if(!(e.d.z>=9&&e.d.z<(cityFleet()?Coach::modelCount:18)&&int(e.d.z)==e.d.z&&int(e.d.z)!=16&&
     ab(e.d.x)<3.15f&&ab(e.d.y)<=100&&len(e.p)<18000&&U(e.mode)<=(mapMode?0x7ffffffu:0x3ffffffu)))return false;
 if((e.mode&LondonKit)&&e.d.z>=18)return false;
 if(e.id==-11&&e.mode==LondonKit&&e.energy==0)return e.strength==0&&e.d.y==0;
 if(e.id==-11)return e.energy>=1&&e.energy<=16777215&&U(e.energy)==e.energy&&e.strength==0;
 if(!(e.strength>=0&&e.strength<=16777215&&e.energy>=0&&e.energy<=16777215&&
      U(e.strength)==e.strength&&U(e.energy)==e.energy))return false;
 for(int j=0;j<24;j+=8)if(((U(e.strength)>>j)&255)>=((U(e.energy)>>j)&255))return false;
 return true;
}
static U pack(V p){
 return U(clamp(fl(p.x*20+.5001f)+128,0,255))|
       (U(clamp(fl(p.y*20+.5001f)+32,0,255))<<8)|
       (U(clamp(fl(p.z*20+.5001f)+128,0,255))<<16);
}
static V unpack(U bits){
 return V{float(int(bits&255)-128),float(int((bits>>8)&255)-32),float(int(bits>>16)-128)}*.05f;
}
static float volume(V h){return mx(0,h.x)*mx(0,h.y)*mx(0,h.z);}
static float strength(U k){if(Cars06::mersey(k))return merseyTune(k).strength;return k==1?1.72f:k==8?1.32f:k==3?1.23f:k==2?1.06f:k==11?.91f:1.f;}
static V hub(const Plan& t,int i){return {i<2?t.front:-t.rear,tyreRadius(t,i),Cars06::bike(t.kind)?0.f:i&1?t.track:-t.track};}
// The physical motor core occupies the cast block behind the grille.
// Wings, lamps and bumper strips keep their paint without feeding a fire.
static void stress(int type,V lo,V hi,float severity,U missing,bool lip,bool shown=false){
 auto& s=live(type);auto& a=past[type];auto& t=model(type);
 float load=severity/strength(t.kind),loss=0,core=0;
 for(U mask=s.available&~missing;mask;mask&=mask-1){
  int zone=__builtin_ctz(mask);auto& boxes=s.zone[zone];
  float total=0,torn=0;
  for(int j=0;j<boxes.n;j++){
   auto& b=boxes[j];
   float v=volume(b.h)*8;
   float gone=volume(Phys::least(hi,b.p+b.h)-Phys::most(lo,b.p-b.h));
   total+=v;torn+=gone;
   if(b.ink&EngineMetal){core+=v;loss+=gone;}
  }
  if(torn>.0000005f&&total>0){
   float frac=mn(1,torn/total);
   a.seam[zone]+=(shown&&zone==Floor?.3f:1.f)*frac+mn(.55f,load*.014f)*__builtin_sqrtf(frac);
  }
 }
 // Count stress for mounts in the intrusion path. The tyre and hub
 // spin as one assembly until the knuckle shears off.
 // The lip is another cut volume from the same contact. Charge its
 // missing metal, never a second blow to the hub.
 for(int i=0;!lip&&i<4;i++){
  if(missing&(1u<<(Wheel+i)))continue;
  float distance=__builtin_sqrtf(Phys::dist2(hub(t,i),(lo+hi)*.5f,(hi-lo)*.5f));
  float contact=clamp((t.radius+.055f-distance)/(t.radius+.02f),0,1);
  a.mount[i]+=contact*load/(shown?44.f:28.f);
 }
 if(core>0&&loss>0){
  if(!lip&&loss/core>.025f)++a.engineHits;
  if(shown)loss*=.17f;
  a.engine=mn(1,a.engine+(1-a.engine)*mn(1,loss/core));
 }
}
static void apply(const Command& e){
 int type=int(e.d.z);
 if(!Coach::shells[type].available)init();
 LondonShell owner(type,(e.mode&LondonKit)!=0);
 auto& t=model(type);auto& a=past[type];
 if(e.id==-11){
  if(e.mode==LondonKit&&e.energy==0){
   a={};Cells::restore(Cells::bank[type]);return;
  }
  U zones=U(e.energy)&~a.off; a.off|=zones;
  if(zones)streetSevered(type,e.p,e.d.x,e.d.y,t.colour,zones);
  a.hash=Phys::mix(a.hash+zones+419u);return;
 }
 V lo=unpack(U(e.strength)),hi=unpack(U(e.energy));
 stress(type,lo,hi,ab(e.d.y),U(e.mode)&0xffffffu,(e.mode&0x1000000)!=0,(e.mode&Shown)!=0);
 streetChips(type,lo,hi,e.p,e.d.x,e.d.y,t.colour,U(e.mode)&0xffffffu);
 cut(type,lo,hi);
 ++a.cuts;a.hash=Phys::mix(a.hash^Phys::mix(U(e.strength))^U(e.energy)^U(e.mode));
}
static U digest(){
 U h=0;
 for(int i=9;i<Coach::modelCount;i++)if(past[i].hash)h=Phys::mix(h^past[i].hash^U(i));
 for(int i=9;i<18;i++)if(londonPast[i].hash)h=Phys::mix(h^londonPast[i].hash^U(i+LondonKit));
 return h;
}
// London V and menu spawns create a fresh player car. Replay this boundary
// as well, so old debris remains in the world without re-cutting its replacement.
static void replaceLondon(U mesh){
 int type=Coach::streetType(mesh);
 if(streetMode||replay||type>=18||numEdits>=maxEdits())return;
 if(!londonPast[type].cuts&&!londonPast[type].off)return;
 auto& e=edits[numEdits++];
 e={simTick,-11,{},{0,0,float(type)},0,0,LondonKit};apply(e);
}
static void sever(int type,V foot,V f,float speed,U release){
 if(!release||replay||numEdits>=maxEdits())return;
 auto& e=edits[numEdits++];
 e={simTick,-11,foot,{atan2f(-f.z,f.x),clamp(speed,-100,100),float(type)},0,float(release),0};
 if(activeLondon==type)e.mode|=LondonKit;
 apply(e);
}
static void slice(int type,V foot,V f,float speed,V lo,V hi,U missing){
 if(numEdits>=maxEdits())return;
 auto& e=edits[numEdits];
 e={simTick,-10,foot,{atan2f(-f.z,f.x),clamp(speed,-100,100),float(type)},float(pack(lo)),float(pack(hi)),int(missing)};
 if(activeLondon==type)e.mode|=LondonKit;
 if(!valid(e))return;
 ++numEdits;apply(e);
}
static U connections(int type,const Actors::Damage& d,V q,float effort,bool roof,bool direct){
 const auto& t=model(type);auto& a=past[type];auto& s=live(type);
 U avail=Coach::shells[type].available;
 U loose=0;
 for(U m=avail&~d.missing;m;m&=m-1){
  int zone=__builtin_ctz(m);
  auto& b=s.zone[zone];bool gone=b.n==0;
  if(zone>=Wheel){
   int i=zone-Wheel;
   float near=len(hub(t,i)-q);
   bool directMount=near<t.radius+.11f;
   if(a.mount[i]>=1.f||(directMount&&(effort>27.5f||(direct&&effort>17))))gone=true;
  }else if(zone>=RearGlass){
   if(a.seam[zone]>.33f)gone=true;
  }else if(zone==Bonnet||zone==Boot){
   bool nose=zone==Bonnet;
   bool end=nose?q.x>t.l-.41f:q.x<.41f-t.l;
   if(a.seam[zone]>.64f||(!roof&&end&&effort>=23.f&&q.y<t.belt+.19f&&ab(q.z)<.55f))gone=true;
  }else if(zone>=RearL&&zone<=DoorR){
   if(a.seam[zone]>.83f)gone=true;
  }else if(zone==Roof){
   if(a.seam[zone]>1.08f)gone=true;
  }else if(zone==Floor&&a.seam[zone]>.8f){
   // A dent at the tail can leave both frame rails and most of the
   // underbody intact. Measure surviving metal against the original
   // floor instead of adding lost percentages of ever smaller remnants.
   auto metal=[](const Phys::Pool<Coach::Block06>& group){
    float total=0;
    for(int i=0;i<group.n;i++)total+=volume(group.v[i].h);
    return total;
   };
   float intact=metal(b)/mx(.00001f,metal(Coach::shells[type].zone[Floor]));
   if(intact<.31f&&d.count>=4)gone=true;
  }
  if(gone)loose|=1u<<zone;
 }
 for(int z=RearL;z<=DoorR;z++)if(loose&(1u<<z))loose|=1u<<(z+10);
 if(loose&(1u<<Roof))loose|=Cars06::bus(t.kind)?0xffc00u:(1u<<Windshield)|(1u<<RearGlass);
 // Once the load-bearing floor itself goes there is no rigid chassis
 // to which the remaining pieces can stay attached.
 if(loose&(1u<<Floor))loose=avail;
 return loose&avail&~d.missing;
}
static void hit(Actors::Damage& d,U mesh,V foot,V f,V q,float speed,bool direct=false,
                bool roof=false,float lip=0,float span=0,bool reinforced=false){
 if(replay||numEdits>maxEdits()-5)return;
 int type=Coach::streetType(mesh);
 const Plan& t=plan(mesh);
 auto& a=past[type];
 // Only the occupied car has extra crush resistance. Record lower
 // stress on the actual cut so damage to mounts also survives a reload.
 if(reinforced)speed*=.59f;
 float v=ab(speed),effort=v/strength(mesh);
 float energy=v*(.74f+v*.013f);
 float before=d.wear;
 auto hit=Cars06::assessHit(q.x,q.y,q.z,energy,Actors::toughness06(mesh),
                            before,d.crumple[0],d.crumple[1],d.fuel);
 bool old=d.disabled;
 d.add(q,clamp(.20f+.022f*effort,.23f,.83f));d.disabled=old;
 // Distinguish a glancing dent from an impact which reaches the frame.
 // Truck rails spread an equal blow over a longer crossmember.
 float crush=mx(mx(d.crumple[0],d.crumple[1]),mx(d.crumple[2],d.crumple[3]));
 float load=energy/(104.f+.62f*Actors::toughness06(mesh));
 float frame=roof?.48f:1.f;
 float heavy=mn(.21f,.013f*mx(0,effort-25));
 // The shell still tears at the contact. Small scrapes use less of the
 // chassis reserve, so shuffling through fragments won't ruin a car.
 float wearScale=direct?1.f:.82f*clamp(.25f+.1875f*(effort-4.f),.25f,1.f);
 if(reinforced)wearScale*=.32f;
 d.wear=mn(1,before+wearScale*frame*(mn(.158f,load*(1+.16f*crush))+heavy));
 for(int i=0;i<4;i++)d.crumple[i]=mn(1,d.crumple[i]+frame*mn(.289f,hit.crumpleAdd[i]*(1.05f+.13f*d.crumple[i])));
 // Feed a leak at the tank. Steering into a post at the opposite corner
 // should not mysteriously set the car on fire.
 if(Cars06::design(mesh)!=Cars06::Bicycle&&q.x<-.56f*t.l&&q.y<t.belt+.1f)d.fuel=mn(1,d.fuel+hit.fuelAdd*.62f);
 const bool shown=mapMode&&reinforced;const float show=shown?effort*1.72f:effort;const U tag=shown?U(Shown):0u;
 if(show<6.f||roof&&show<8.f){if(d.wear>=1)d.disabled=true;return;}
 float side=ab(q.z);
 bool frontal=!roof&&ab(q.x)>t.l-.51f&&q.y<=t.belt+.29f;
 float k=clamp((show-5)/27.f,0,shown?1.05f:1.48f);
 float depth=.10f+.63f*k,width=.132f+.59f*k,up=.09f+.375f*k;
 V lo,hi;V centre=q;
 if(roof){
  float band=clamp(span,.17f,1.69f);
  float start=clamp(lip-.051f,.40f,t.roof+.17f);
  float length=clamp(.26f+effort*.08f,.46f,3.25f);
  lo={q.x-(speed>0?length:.19f),start,q.z-band};
  hi={q.x+(speed>0?.19f:length),t.roof+.32f,q.z+band};
  if(span>t.w+.34f){lo.z=-t.w-.25f;hi.z=t.w+.25f;}
 }else{
  V radius=frontal?V{depth,up,width}:V{width,up,depth};
  if(frontal){
   centre.x+=(q.x>0?-1.f:1.f)*depth*.24f;
   // Do not carve through the opposite corner of a glancing blow.
   if(side>.53f*t.w)radius.z*=.68f;
  }else if(side>.72f*t.w)centre.z-=q.z>0?.14f*depth:-.14f*depth;
  lo=centre-radius;hi=centre+radius;
 }
 float initial=a.engine;
 slice(type,foot,f,speed,lo,hi,d.missing|tag);
 // A recessed inner bite and a narrow lip give the edge a stepped tear.
 // Quantised boxes in the journal reproduce the same cut on reload.
 if(!roof&&show>=14&&frontal){
  float s=q.x>0?1.f:-1.f;
  V c=centre-V{s*depth*.48f,up*.16f,0};
  V r={depth*.79f,up*.54f,width*.56f};
  slice(type,foot,f,speed,c-r,c+r,d.missing|0x1000000u|tag);
 }
 if(!roof&&!frontal&&show>=12.f&&side>.64f*t.w){
  // The flange around a side puncture peels vertically over a shorter
  // section, leaving a stepped edge and an exposed return on the inside.
  V r={width*.54f,up*1.38f,depth*.72f};
  slice(type,foot,f,speed,centre-r,centre+r,d.missing|0x1000000u|tag);
 }
 if(a.engine>initial){
  d.fuel=mn(1,d.fuel+(a.engine-initial)*.26f);
  bool coreHit=ab(q.z)<.59f&&q.y<t.belt&&q.x>t.screen-.12f;
  if(coreHit&&a.engine>.60f&&a.engineHits>=3&&effort>=11.f&&!d.exploded)
   Cars06::ignite(d.fire);
  if(a.engine>.94f)d.disabled=true;
 }
 // A single deep cut can consume the entire cast block. Later blows
 // against the crushed engine bay can still ignite the exposed fuel.
 if(Cars06::mersey(mesh)&&a.engine>.61f&&d.count>=4&&!d.exploded&&effort>15&&
    q.x>t.screen-.17f&&q.y<t.belt+.04f&&ab(q.z)<.54f&&d.wear>.29f)Cars06::ignite(d.fire);
 U lost=connections(type,d,q,effort,roof,direct);
 if(lost&(1u<<Floor|1u<<Engine))d.disabled=true;
 if(Cars06::bike(mesh)&&((d.missing|lost)&0x500000u))d.disabled=true;
 if(d.wear>=1||__builtin_popcount((d.missing|lost)>>20)>=3)d.disabled=true;
 if(lost){sever(type,foot,f,speed,lost);d.missing|=lost;}
}
static int parked(const Command& cmd,bool remember){
 int i=-100-cmd.id;
 if(i<Actors::nRoad||i>=Actors::nRoad+Actors::streetCars||cmd.strength<=0||len(cmd.p)>26)return 0;
 auto& a=Actors::states[i];auto& d=Actors::dents[i];U mesh=Actors::seeds[i].kind;
 if(remember){
  // Record local damage separately from the physical cuts. The original
  // pose may have changed during replay. Every cut stores its own pose.
  auto record=cmd;record.mode=cmd.mode==2?7:6;
  edits[numEdits++]=record;
  hit(d,mesh,a.p,a.dir,cmd.p,cmd.strength*(cmd.mode==2?6.35f:7.8f),cmd.mode!=2);
 }else{
  bool state=d.disabled;d.add(cmd.p,.36f);d.disabled=state;
 }
 if(Cars06::mersey(mesh)){
  // A driven car keeps its waiting time where a standing one slides sideways.
  if(mapMode&&a.committed)a.cruise=0;
  a.committed=false;a.speed*=.71f;
 }else a.speed=0;
 a.hold=Actors::clockTime+2.1f;a.brake=true;a.moving=ab(a.speed)>.04f;
 puff({a.p+a.dir*cmd.p.x+V{-a.dir.z*cmd.p.z,cmd.p.y,a.dir.x*cmd.p.z},.42f,plan(mesh).colour,4u});
 return 1;
}
}

