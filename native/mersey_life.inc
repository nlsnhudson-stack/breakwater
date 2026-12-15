namespace HavenLife {
static float cycle(float age,float period){return age-period*fl(age/period);}
static V track(int route,float t,float x){
 if(route<8){
  float s=cycle(t*24+route*1590+x,12720);
  if(s<3000)return {-1500+s,7.42f,-1680};
  if(s<6360)return {1500,7.42f,s-4680};
  if(s<9360)return {7860-s,7.42f,1680};
  return {-1500,7.42f,11040-s};
 }
 if(route==8){
  float q=cycle(t*.048f,16),step=fl(q),u=clamp((q-step-.18f)*1.22f,0,1);
  float f=step+u*u*(3-2*u);
  return {-300,-7.21f,48+480*(4-ab(f-8))+x*(q<8?1.f:-1.f)};
 }
 if(route==9){
  float s=cycle(t*21,4060),d=2030-ab(s-2030)+x*(s<2030?1.f:-1.f);
  return {-776,.30f+7.12f*clamp((d+24)/144,0,1),392-d};
 }
 float q=cycle(t*26,3000),d=1500-ab(q-1500)+x*(q<1500?1.f:-1.f);
 return {(route==10?-1.f:1.f)*(1525+d),7.42f,840};
}
static void transit(){
 using namespace Actors;float t=simTick/60.f;
 for(int i=0;i<12;i++){
  auto point=[i,t](float x){return merseyOrigin+track(i,t,x);};
  V p=point(0),v=p-camera.eye;float d=dot(v,v);
  if(d>1900*1900||!inView(v,29,d))continue;
  TrainClock clock={};clock.side=-1;
  if(i==8)clock.opening=clamp(1.f-ab(cycle(t*.048f,1)-.09f)*13,0,1);
  State a={};a.p=p;a.dir=norm(point(1)-p);
  trainCars({},{0,i==8?5u:6u,i==8?0x1a4386u:0x28524eu,U(53+i),0},a,d<260*260,clock,point);
  ++vehicles;
 }
 for(int j=0;j<32;j++){
  bool inland=j<8;float s=cycle(t*(inland?4:8)+j*(inland?486:769),inland?1944.f:9600.f);
  float dir=j&1?-1.f:1.f;
  V p=merseyOrigin+V{inland?dir*23:dir*(s-4800),-1.19f+.06f*sinf(t*1.3f+j),inland?2995+dir*(s*.5f-486):3570.f+(j%5)*121};
  float d=dot(p-camera.eye,p-camera.eye);
  if(d>3100*3100||!inView(p-camera.eye,56,d))continue;
  V f=inland?V{0,0,dir}:V{dir,0,0};
  State a={};a.p=p;a.dir=f;a.speed=inland?4:8;
  Model model={p,f,{-f.z,0,f.x},atan2f(-f.z,f.x)};
  Passage::draw(model,a,j,d);++vehicles;
 }
}
// Pedestrian paths follow the inland half of the pavement. Their phase is
// independent of visibility, including for opposing split-screen cameras.
static void pedestrians(){
 using namespace Actors;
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
