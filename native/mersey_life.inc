namespace HavenLife {
static float cycle(float age,float period){return age-period*fl(age/period);}
#include "mersey_transit_ride.inc"
static void transit(){
 using namespace Actors;
 for(int i=0;i<Routes::trains;i++){
  auto run=service(i);
  auto point=[&](float x){return merseyOrigin+run.at(x);};
  V p=point(0),v=p-camera.eye;float d=dot(v,v);
  if(d>1900*1900||!inView(v,29,d))continue;
  TrainClock clock={};clock.side=Routes::side(i);
  clock.opening=run.open;clock.closed=doors(run);
  State a={};a.p=p;a.dir=norm(point(1)-p);
  U stripe=i==8?0x1a4386u:Routes::central(i)?0x8d2530u:0x28524eu;
  trainCars({},{0,i==8?5u:6u,stripe,U(53+i),0},a,d<260*260,clock,point);
  ++vehicles;
 }
 float t=simTick/60.f;
 for(int j=0;j<Routes::boats;j++){
  auto route=Routes::ship(j,t);
  V p=merseyOrigin+route.p,f=route.dir;
  float d=dot(p-camera.eye,p-camera.eye);
  if(d>3100*3100||!inView(p-camera.eye,56,d))continue;
  State a={};a.p=p;a.dir=f;
  Model model={p,f,{-f.z,0,f.x},atan2f(-f.z,f.x)};
  // Passage's default foam is at the Thames datum. Track the estuary
  // water level instead, with a shorter wake inside the launch pool.
  int vessel=Routes::vessel(j);
  Passage::draw(model,a,vessel,d);++vehicles;
  if(d>730*730)continue;
  auto id=Passage::boats[vessel].type;
  float half=Passage::length[id],beam=Passage::beam[id];
  model.p.y=-1.135f;
  for(int s=-1;s<=1;s+=2)for(int i=0;i<14;i++){
   float u=cycle(i/14.f+t*.55f,1),wave=sinf(u*29+s*1.53f+j)*.116f;
   model.part(-half*(.67f+u*(j<8?1.f:2.64f)),wave*.27f,beam*s*(.85f+u*1.5f)+wave,
       .134f*half,.018f,.12f+beam*.207f*(1-u),u>.6f?0x638f90:0xb6d5ce);
  }
 }
}
// Pedestrian paths follow the inland half of the pavement. Their phase is
// independent of visibility, including for opposing split-screen cameras.
static void pedestrians(){
 using namespace Actors;
 namespace Village=HighStreet::Haven::Villages;
 for(int i=0;i<Village::footCount;i++){
  if(len(Village::paths[i].p[0]-camera.eye)>290)continue;
  for(int j=0;j<4;j++){
   U seed=HighStreet::hash(13487*i+251*j);
   V p,f;float s=simTick*(.016f+.007f*Phys::noise(seed))+j*24+seed%13;
   if(!Village::pedestrian(i,s,(j%2-.5f)*.58f,p,f))continue;
   V v=p-camera.eye;float d=dot(v,v);
   if(d<.63f||d>129*129||!inView(v,2,d))continue;
   float y=floorY(p+V{0,.232f,0},.49f);if(y<p.y-.16f)continue;
   p.y=y;if(!StreetLife::clear(p))continue;
   State a={};a.p=p;a.moving=true;a.dir=f;a.stride=s*5.71f;
   Model m={p,f,{-f.z,0,f.x},atan2f(-f.z,f.x)};
   walkModel(m,{0,4,0,seed,0},a,d<68*68,seed%13);++people;
  }
 }
 namespace Borough=HighStreet::Haven::Parish;
 for(int i=0;i<Borough::peopleWays;i++){
  const auto& path=Borough::pavements[i];
  if(len(path.p-camera.eye)>146)continue;
  U s=HighStreet::hash(1331*i+821);
  float pos=cycle(simTick*(.015f+.009f*Phys::noise(s))+s%48,48);
  V p=path.p+path.d*(12-ab(pos-24)),v=p-camera.eye;
  float d=dot(v,v);if(d<.63f||d>129*129||!inView(v,2,d))continue;
  float surface=floorY(p+V{0,.24f,0},.43f);
  if(surface<p.y-.1f||!StreetLife::clear(p))continue;
  p.y=surface;
  V f=path.d*(pos<24?1.f:-1.f);
  State a={};a.p=p;a.dir=f;a.stride=pos*5.71f;a.moving=true;
  Model m={p,f,{-f.z,0,f.x},atan2f(-f.z,f.x)};
  walkModel(m,{0,4,0,s,0},a,d<68*68,s%13);++people;
 }
 for(int i=0;i<HighStreet::Haven::walkCount;i++){
  auto& line=HighStreet::Haven::walks[i];
  if(len(line.o-camera.eye)>245)continue;
  for(int j=0;j<9;j++){
   U seed=HighStreet::hash(3193*i+133*j);
   float at=cycle(simTick*(.015f+.009f*Phys::noise(seed))+seed%372,372);
   V p=line.at(93-ab(at-186),0,.25f*((j%4)-2)),v=p-camera.eye;
   if(len(v)>129||!inView(v,2,dot(v,v))||len(v)<.78f)continue;
   V f=V{float(line.dx),0,float(line.dz)}*(at>=186?-1.f:1.f);
   if(Phys::pieces&&(floorY(p+V{0,.15f,0},.49f)<p.y-.16f||!StreetLife::clear(p)))continue;
   State a={};a.p=p;a.moving=true;a.dir=f;a.stride=at*5.71f;
   Model m={p,f,{-f.z,0,f.x},atan2f(-f.z,f.x)};
   walkModel(m,{0,4,0,seed,0},a,len(v)<68,seed%13);++people;
  }
 }
}
static void draw(){if(merseyMode){transit();pedestrians();}}
}
