// Convert fill fractions to cubic metres before transferring water or
// computing moments. Cut placement and room capacity share the stations.
constexpr float volume[]={5.7f,7.6f,38,55,49,104,10800,6750,42};
constexpr float density=1.025f;
static float capacity(U type,int i){
 const auto& h=holds[type];
 return volume[type]*.5f*(endX(type,i)-startX(type,i))/(h.bow-h.aft);
}
static float contents(const Damage& d,U type){
 float sum=0;
 for(int i=0;i<bays(type);i++)sum+=capacity(type,i)*d.water[i];
 return sum;
}
static float flood(const Damage& d,U type){return clamp(contents(d,type)/volume[type],0,1);}
static float tonnes(const Damage& d,U type){return contents(d,type)*density;}
// Effective waterplane area per class, from the floodable plan and its
// sealed shoulders. Open launches carry less reserve than twin pontoons.
// These are game tuning factors, not real vessel stability specifications.
static float planeArea(U type){
 constexpr float section[]={.86f,.92f,.78f,.94f,.97f,1.03f,1.1f,1.04f,.98f};
 return volume[type]*section[type]/(holds[type].roof-holds[type].floor);
}
static float reserve(const Damage& d,U type){
 if(sunk(d)||parted(d))return 0;
 return clamp(1-contents(d,type)/(planeArea(type)*deck[type]),0,1);
}
// Exchange m³ through a real passage. Equal fractions in two pitched
// rooms can put the surfaces at different heights. Cap the transfer at
// the sill and the common free surface to avoid one-frame flow reversal.
static void transfer(Damage& d,U type,const Skin& m,const Frame& f,float dt){
 for(int j=0;j<m.paths;j++){
  const auto& link=m.path[j];auto& hole=link.hole;
  int a=firstBay(link.wall,type),b=nextBay(link.wall,type);
  if(d.water[a]+d.water[b]<=0)continue;
  auto ga=room(d,type,a).sounding(f),gb=room(d,type,b).sounding(f);
  float ya=ga.level(d.water[a]),yb=gb.level(d.water[b]);
  if(ya<yb){int i=a;a=b;b=i;auto g=ga;ga=gb;gb=g;float y=ya;ya=yb;yb=y;}
  float sill=f.at(hole.sill).y;
  if(ya<=sill||ya-yb<.0001f||d.water[b]>=1)continue;
  float ca=capacity(type,a),cb=capacity(type,b);
  float available=ca*(d.water[a]-ga.fraction(sill));
  float move=mn(available,mn(cb*(1-d.water[b]),dt*discharge(hole,f,ya,yb)));
  if(move<=0)continue;
  auto overshoots=[&](float x){
   return ga.level(d.water[a]-x/ca)<gb.level(d.water[b]+x/cb);
  };
  if(overshoots(move)){
   float l=0,r=move;
   for(int k=0;k<12;k++){float x=(l+r)*.5f;if(overshoots(x))r=x;else l=x;}
   move=l;
  }
  d.water[a]=mx(0,d.water[a]-move/ca);d.water[b]=mn(1,d.water[b]+move/cb);
 }
}
// The visible fracture and the pressure apertures share a jagged seam.
static V fault(U type,int wall,float t){
 auto& h=holds[type];int i=firstBay(wall,type);
 bool centre=longitudinal(wall);
 float middle=.5f*(startX(type,i)+endX(type,i));
 float span=centre?endX(type,i)-startX(type,i):h.outer-h.inner;
 float side=(starboard(i)?1.f:-1.f)*.5f*(h.outer+h.inner);
 float along=(t-3)*mn(.58f,span*.097f);
 float meander=.21f*sinf(3.4f*t+wall)+.067f*sinf(t*7.43f);
 float y=h.floor+(h.roof-h.floor)*(.27f+.034f*t+meander*.12f);
 return {centre?middle+along:endX(type,i),y,centre?0:side+along};
}
static void pressure(Damage& d,int vessel,const Frame& f,const Skin& m,U type,float dt=1.f/30){
 if(d.count>=maxCuts)return;
 auto& h=holds[type];float height=h.roof-h.floor;
 float y[6];
 for(int i=0;i<bays(type);i++)y[i]=room(d,type,i).level(f,d.water[i]);
 for(int wall=0;wall<walls(type);wall++){
  bool centre=longitudinal(wall);
  if(centre&&h.inner>0)continue;
  int a=firstBay(wall,type),b=nextBay(wall,type);
  if(mx(d.water[a],d.water[b])<.26f||d.crack[wall]>=7)continue;
  float breadth=centre?endX(type,a)-startX(type,a):h.outer-h.inner;
  float area=breadth*height;
  V base=fault(type,wall,3);base.y=h.floor;
  float net=0;
  for(int n=-1;n<=1;n++){
   V strip=base;
   (centre?strip.x:strip.z)+=n*breadth/3;
   float floor=f.at(strip).y;
   auto load=[&](int k){
    if(d.water[k]<=0)return 0.f;
    float head=mx(0,y[k]-floor),wet=mn(height,head/mx(.02f,f.c*f.a));
    return wet*(head-.5f*wet*f.c*f.a);
   };
   net+=ab(load(a)-load(b));
  }
  // Integrate the difference between both sides. Only overload can
  // puncture a wall. Equalising the levels stops further progression.
  float loss=clamp(m.missing[wall]/area,0,1);
  float rating=mx(1.38f,.5f*height*(centre?.59f:.72f));
  float stress=net/(3*height*rating*(1-.8f*loss));
  float& crack=d.crack[wall];
  if(stress<1){
   crack=mx(crack,clamp((stress-.46f)*1.8f,0,.96f));continue;
  }
  int k=int(crack);
  float growth=dt*clamp(.23f+(stress-1)*1.35f,.23f,2.3f);
  if(crack+growth<k+1){crack+=growth;continue;}
  crack=float(k+1);
  constexpr int order[]={3,2,4,1,5,0,6};
  V p=fault(type,wall,float(order[k]));
  float r=mn(.178f,.086f+.112f*(stress-1)+.012f*(k%3));
  if(solid(d,vessel,p)&&hit(d,vessel,f.at(p),r))return;
 }
}
// Exchange only at the stair lip. A sealed room above the hold can be
// below sea level without feeding water down its stairs.
static void stairFlow(Damage& d,int v,Cabin::Water& w,float sea,float dt,Cabin::Load& load){
 U type=MarineKit::craft(v).type;
 if(!large(type)||!d.count||parted(d))return;
 auto& layout=Cabin::plan(v);Frame f(d);
 auto& panels=skin(d,v);
 for(int n=0;n<6+panels.hatches;n++){
  const Breach* hole=n>=6?&panels.hatch[n-6]:nullptr;
  int i=hole?hole->cell:n;
  V hatch=hole?hole->sill:stairHatch(v,i);
  int j=layout.find(hatch);
  if(j>=0&&!w.fill[j]&&d.water[i]<.5f)continue;
  float sill=f.at(hatch).y;
  auto gauge=room(d,type,i).sounding(f);
  float below=mx(sill,gauge.level(d.water[i])),above=sea;
  float cap=capacity(type,i);
  if(j>=0)above=layout.rooms[j].level(f,w.fill[j]);
  above=mx(sill,above);
  if(ab(above-below)<.001f)continue;
  float head=ab(above-below);
  float area=hole?hole->width*mn(hole->height,head):stairWidth(v,i)*mn(1.6f,head);
  float flow=.60f*area*__builtin_sqrtf(19.62f*head)*dt;
  float vol=above>below?mn(flow,cap*mx(0,gauge.fraction(above)-d.water[i])):
                         -mn(flow,cap*mx(0,d.water[i]-gauge.fraction(above)));
  if(j>=0){
   auto& r=layout.rooms[j];float size=Cabin::size(r);
   float limit=(w.fill[j]-r.sounding(f).fraction(below))*size;
   vol=clamp(vol,mn(0,limit),mx(0,limit));
   w.fill[j]=clamp(w.fill[j]-vol/size,0,1);
   V mid=(r.lo+r.hi)*.5f;
   load.volume-=vol;load.roll-=vol*mid.z;load.pitch+=vol*mid.x;
  }
  d.water[i]=clamp(d.water[i]+vol/cap,0,1);
 }
}
// Balance added weight and its two moments against the buoyancy of the
// waterplane. Its second moments provide the restoring arms for list and
// trim. A broad beam resists rolling while a long hull resists pitching.
static void settle(Damage& d,U type,float h,float inertia,float half,float beam,Cabin::Load cabins){
 const auto& box=holds[type];
 float area=planeArea(type),load=contents(d,type)+cabins.volume,rise=load/area;
 float roll=cabins.roll,pitch=cabins.pitch,loose=0;
 float cx=.5f*(box.bow+box.aft);
 for(int i=0;i<bays(type);i++){
  float q=d.water[i],v=capacity(type,i)*q;
  float x=.5f*(startX(type,i)+endX(type,i))-cx;
  float z=(starboard(i)?1.f:-1.f)*.5f*(box.outer+box.inner);
  roll+=v*z;pitch-=v*x;
  loose+=capacity(type,i)*(4*q*(1-q));
 }
 // Free surfaces in partly filled spaces reduce transverse stability.
 float stability=1-.21f*loose/volume[type];
 // The separated floats of a clipper support the load farther
 // outboard. Integrate z² over [inner,beam] instead of across the gap.
 float rollArm=beam*beam+beam*box.inner+box.inner*box.inner;
 float wantList=clamp(roll*3/(area*rollArm*stability),-.98f,.98f);
 float wantTrim=clamp(pitch*3/(area*half*half),-.45f,.45f);
 auto damp=[&](float& value,float& speed,float goal,float frequency){
  float w=frequency/inertia;
  speed+=h*(w*w*(goal-value)-1.65f*w*speed);value+=speed*h;
 };
 damp(d.list,d.rollRate,wantList,2.35f);
 damp(d.trim,d.trimRate,wantTrim,1.93f);
 // Added displacement grows with draft until all sealed freeboard is
 // under water. Once exhausted, excess tonnes accelerate the hull down
 // against drag. A balanced hull has no residual downward acceleration.
 if(rise<=deck[type]||d.depth<deck[type]){
  damp(d.depth,d.down,rise,2.48f);
 }else{
  float excess=(load-area*deck[type])*density;
  float gravity=9.81f*excess/(Helm::hulls[type].tonnes+load*density);
  d.down+=h*(gravity-.175f*d.down*ab(d.down));
  // Cinematic foundering: a liner settles over minutes, it does not
  // drop out from under a player standing in a cabin.
  float sinkCap=large(type)?.85f:2.2f;
  d.down=clamp(d.down,-sinkCap,sinkCap);
  d.depth+=d.down*h;
 }
 d.depth=mx(0,d.depth);
}
static void step(Damage& d,int vessel,float dt,Cabin::Load cabins={},bool wreck=false){
 if(!d.count||(sunk(d)&&!wreck)||dt<=0)return;
 if(wreck&&parted(d)){
  // The fractured ends remain open after they stop moving.
  for(float& q:d.water)q=mn(1,q+dt*.08f);
  return;
 }
 auto& m=skin(d,vessel);
 U type=MarineKit::craft(vessel).type;
 if(!cabins.volume&&!m.leaks&&m.n&&!parted(d)&&!contents(d,type))return;
 float beam=MarineKit::beam[type],half=MarineKit::length[type];
 float inertia=__builtin_sqrtf(MarineKit::mass[type]);
 if(!m.n){
  if(wreck)return;
  // No surviving hull is available to displace water.
  d.engine=1;d.depth+=dt;
  for(float& q:d.water)q=1;
  if(d.depth>2.3f)d.gone=1;
  return;
 }
 while(dt>0){
  float h=mn(dt,1.f/30);dt-=h;
  if(parted(d)){
   plunge(d,type,h*.46f,half,beam);
   if(sunk(d))return;
   continue;
  }
  float total=0,wetSpan=0,flow[6]={},level[6],balance[6];Frame frame(d);
  for(int i=0;i<bays(type);i++){
   auto gauge=room(d,type,i).sounding(frame);
   level[i]=gauge.level(d.water[i]);balance[i]=gauge.fraction(0);
  }
  // Only the submerged part of an actual shell aperture admits water.
  // A high hole stays dry until the local waterline reaches its sill.
  for(int j=0;j<m.leaks;j++){
   const auto& hole=m.leak[j];
   int cell=hole.cell;
   float wet=clamp(-frame.at(hole.sill).y/mx(.01f,frame.c*frame.a),0,hole.height);
   wetSpan+=hole.width*mn(1,wet/.35f);
   flow[cell]+=discharge(hole,frame,0,level[cell]);
  }
  for(float x:flow)total+=ab(x);
  if(total==0&&!contents(d,type)&&!cabins.volume)return;
  // Restrict peak discharge through vents and obstructions. The pressure
  // integral still determines the flow of a small or shallow opening.
  float rate=large(type)?mn(.021f,.00085f+.00128f*wetSpan):
    mn(.42f,.126f+.0146f*wetSpan)/(.54f+.86f*inertia);
  float scale=mn(1,volume[type]*rate/mx(.0001f,total));
  for(int i=0;i<bays(type);i++){
   float change=h*flow[i]*scale/capacity(type,i),diff=balance[i]-d.water[i];
   d.water[i]+=clamp(change,mn(0,diff),mx(0,diff));
  }
  transfer(d,type,m,frame,h);
  pressure(d,vessel,frame,m,type,h);
  if(wreck)continue;
  settle(d,type,h,inertia,half,beam,cabins);
  if(large(type))bend(d,m,h,half,beam,flood(d,type));
  float high=MarineKit::height[type]+beam*ab(sinf(d.list))+half*ab(sinf(d.trim));
  if(d.depth>high+.65f){d.gone=1;d.engine=1;return;}
 }
}
