// Poses. The hand views and the figures other players see share every part,
// and the same clocks: shots, reloads, swings and planting never disagree.
namespace ArsenalArt {
static float smooth01(float x){x=clamp(x,0,1);return x*x*(3-2*x);}
static float ramp(float t,float a,float b){return smooth01((t-a)/(b-a));}
static V mixed(V a,V b,float t){return a+(b-a)*t;}
struct Clock {float fire,pick,signal,swing;int shots;};
static Clock clockOf(int who){
 auto& s=Arsenal::seats[who];float t=simTick+Phys::blend-1;
 return {mx(0,t-s.fired),mx(0,t-s.picked),mx(0,t-s.signal),mx(0,t-s.swing),s.shots};
}
static Pose standing(V p,V z,V up,float k){z=norm(z);V x=norm(cross(up,z)),y=cross(z,x);return {p,x*k,y*k,z*k};}

static void showGun(int who,Pose g,const Clock& c,V left,V right){
 float k=c.fire<5?1-c.fire/5:0;
 put(gun,g);put(gunLid,g.move({-8.2f,2.8f,-13.5f+3.6f}));
 put(gunBolt,g.move({2.9f,5.6f,-5+7*k}));
 // Rounds climb out of the box and cross into the feed tray.
 float run=clamp(c.fire/4.5f,0,1);
 for(int i=0;i<9;i++){
  float t=(i+run)/9.f,a=t*2.05f;
  V p={-9.2f+7.2f*t+1.4f*sinf(a),3.1f+4.9f*sinf(a)*(1-.45f*t),-13.5f};
  Pose r=g.move(p).roll(.9f-1.5f*t);put(gunRound,r);put(gunLink,r);
 }
 if(c.fire<2.6f&&c.shots){
  const float f=1-c.fire/2.6f,s=c.shots*.618f;const V m=g.at({0,3.6f,-85.5f});
  flame(0,m,g.turn({0,0,-6}),.30f*(.75f+.5f*Arsenal::dice(U(c.shots),3)),1.5f*f,s);flame(1,g.at({0,3.6f,-82}),g.turn({0,0,-46.f-22.f*Arsenal::dice(U(c.shots),4)}),.085f,1.2f*f,s*3);
  for(int i=-1;i<=1;i+=2)flame(1,g.at({float(i),3.6f,-81}),g.turn({15.f*i,3.f,-9}),.04f,.9f*f,s*5+i*.3f);
 }
 if(const float hot=clamp((Arsenal::seats[who].heat-.45f)*1.7f,0,1);hot>0)flame(3,g.at({0,3.6f,-57}),g.turn({0,0,-24}),.02f,hot*1.1f,0);
 grip(who,1,g.move({0,-5.6f,1.9f}).pitch(-.24f),right);
 grip(who,-1,g.move({0,-9,-38}),left);
}
// The flash of a launch at one end of a tube and the longer one out of the other.
static void discharge(Pose g,float fire,V mouth,V tail,float size,float seed){
 if(fire>=9)return;const float f=1-fire/9,open=.55f+.45f*mn(1,fire/2.5f);
 flame(2,g.at(mouth),g.turn({0,0,-14}),.50f*size*open,1.35f*f*f,seed);flame(1,g.at(mouth),g.turn({0,0,-95.f*size*open}),.20f*size,1.2f*f,seed*3);
 flame(2,g.at(tail),g.turn({0,0,20}),.62f*size*open,1.4f*f,seed*5);flame(1,g.at(tail),g.turn({0,0,230.f*size*open}),.38f*size,1.5f*f,seed*7);
}
static void showFlak(int who,Pose g,const Clock& c,V left,V right){
 const float s=c.shots&1?1.f:-1.f;put(flakBody,g);
 for(int i=-1;i<=1;i+=2){
  // The barrel that fired runs back and is pushed home by its spring.
  const float t=i==s?c.fire:c.fire+9,k=c.shots?(t<2?t/2:t<13?(1-(t-2)/11)*(1-(t-2)/11):0):0;
  const Pose b=g.move({8.5f*i,4,-44+13*k});put(flakBarrel,b);
  if(i==s&&c.shots&&c.fire<3.6f){const float f=1-c.fire/3.6f,z=c.shots*.618f;
   flame(0,b.at({0,0,-90}),b.turn({0,0,-10}),.40f,1.5f*f,z);flame(1,b.at({0,0,-86}),b.turn({0,0,-95}),.11f,1.3f*f,z*3);
   for(int q=-1;q<=1;q+=2)flame(1,b.at({float(q)*2,0,-82}),b.turn({27.f*q,3,9}),.065f,1.1f*f,z*5+q*.3f);}
  if(const float hot=clamp((Arsenal::seats[who].heat-.5f)*1.6f,0,1);hot>0)flame(3,b.at({0,0,-42}),b.turn({0,0,-32}),.024f,hot,0);
 }
 grip(who,1,g.move({11.5f,-.4f,3.6f}).pitch(.06f),right);grip(who,-1,g.move({-11.5f,-.4f,3.6f}).pitch(.06f),left);
}
static void showGuide(int who,Pose g,const Clock& c,V left,V right){
 put(guide,g);const bool out=Arsenal::guiding(who);const float load=out?0:ramp(c.fire,30,84);
 sleeveTint=out||load<1?V{.9f,.22f,.05f}:V{.10f,.62f,.24f};put(guideScreen,g,.16f+(load<1&&!out?.05f*((simTick/6)&1):0));sleeveTint={.5f,1,.6f};put(guideReady,g,load>=1?1.5f:.25f);sleeveTint={-1,0,0};
 if(load>=1)put(seeker,g.move({0,11,-58}));
 if(out)discharge(g,float(simTick-Arsenal::guides[who].born)+Phys::blend,{0,11,-66},{0,11,54},1.1f,.37f);else if(c.shots&&c.fire<9)discharge(g,c.fire,{0,11,-66},{0,11,54},1.1f,.37f);
 grip(who,1,g.move({0,-5.4f,1.3f}).pitch(-.22f),right);grip(who,-1,g.move({-16.8f,.2f,-12.4f}),left);
}
static void showTube(int who,Pose g,const Clock& c,V left,V right,bool idle=true){
 if(c.shots)discharge(g,c.fire,{0,9,-59},{0,9,46},1,c.shots*.618f);
 put(tube,g);put(tubeTrigger,g.move({0,-1.4f,-4.6f+(c.fire<8?1:0)}));
 float load=ramp(c.fire,34,62);bool empty=c.fire<34;
 if(!empty)put(rocketNose,g.move({0,9,-73-62*(1-load)}));
 if(!empty&&load<1)put(rocketBody,g.move({0,9,-73-62*(1-load)}));
 bool lit=c.fire>=78;
 sleeveTint=lit?V{.10f,1,.16f}:V{1,.07f,.03f};put(ready,g.move({-13.5f,19.2f,-4.4f}),lit?1.9f:(simTick/8)&1?2.6f:.3f);(void)idle;sleeveTint={-1,0,0};
 Pose r=g.move({0,-6.4f,1.3f}).pitch(-.22f),l=g.move({0,-5.4f,-23.6f});
 // The free hand fetches the next rocket and pushes it home.
 float reach=ramp(c.fire,14,32)*(1-ramp(c.fire,62,76));
 if(reach>0){V to={-6.f,7,-66-62*(1-load)};l=g.move(mixed({0,-5.4f,-23.6f},to,reach)).roll(-1.1f*reach);}
 grip(who,1,r,right);grip(who,-1,l,left);
}
static constexpr V red={1,.05f,.025f};
static void showCharges(int who,Pose g,Pose h,const Clock& c,V left,V right){
 // The block goes forward onto the surface; another comes up from the bag.
 float push=ramp(c.fire,0,5),back=ramp(c.fire,8,20);
 Pose b=c.fire<8?g.move({-9*push,6*push,-22*push}):g.move({0,-34*(1-back),6*(1-back)});
 put(charge,b);sleeveTint=red;put(chargeLamp,b,.35f);sleeveTint={-1,0,0};
 grip(who,1,b.move({7.6f,-4.4f,.3f}).yaw(.18f).roll(-.12f),right);
 float press=c.signal<26?ramp(c.signal,3,7)*(1-ramp(c.signal,14,26)):0;
 float lift=c.signal<40?ramp(c.signal,0,5)*(1-ramp(c.signal,20,40)):0;
 Pose q=h.move({4*lift,7*lift,-3*lift}).pitch(.16f*lift);
 bool any=Arsenal::planted(who)>0;
 put(remote,q);put(remoteKey,q.move({0,7.3f-.75f*press,-.2f}));
 sleeveTint=red;put(remoteLamp,q,any||press>0?((simTick/14)&1||press>0?5.f:.6f):.12f);
 sleeveTint={-1,0,0};grip(who,-1,q.move({0,-3,.4f}).pitch(-.12f),left);
}
static void showSledge(int who,Pose g,V left,V right){
 put(sledge,g);
 grip(who,-1,g.move({0,-35,0}).yaw(.5f),left);
 grip(who,1,g.move({0,-14,0}).yaw(-.45f),right);
}
// Two points on the handle and the face direction describe the whole swing.
struct Grip {V base,along;};
static Grip swingAt(float t){
 static constexpr V baseIdle={.13f,-.37f,.36f},baseBack={.33f,-.22f,.27f},baseHit={.43f,-.29f,.58f},baseOut={.20f,-.38f,.50f};
 const V idle=norm(V{.42f,.80f,.42f}),back=norm(V{.62f,.70f,-.34f}),hit=norm(V{-.70f,.33f,.60f}),out=norm(V{-.86f,-.05f,.42f});
 if(t<6){float k=smooth01(t/6);return {mixed(baseIdle,baseBack,k),norm(mixed(idle,back,k))};}
 if(t<11){float k=(t-6)/5;k*=k;V m=norm(V{.30f,.86f,.42f});return {mixed(baseBack,baseHit,k),norm(k<.5f?mixed(back,m,k*2):mixed(m,hit,k*2-1))};}
 if(t<16){float k=smooth01((t-11)/5);return {mixed(baseHit,baseOut,k*.55f),norm(mixed(hit,out,k*.35f))};}
 float k=smooth01((t-16)/16);V b=mixed(baseHit,baseOut,.55f),a=norm(mixed(hit,out,.35f)),m=norm(V{.05f,.80f,.6f});
 return {mixed(b,baseIdle,k),norm(k<.5f?mixed(a,m,k*2):mixed(m,idle,k*2-1))};
}
// A heavy thing in the hands: it trails behind a quick turn, dips on landing,
// and is carried low and slanted at a run until it is used.
struct Carry {V dir,eye;float x,y,vx,vy,run,lift,lv;double at;};static Carry carried[2];
static Carry& carry(int who,V eye,V right,V up,V fwd,float since){
 auto& s=carried[who];const double t=1+(simTick-1+Phys::blend)/60.;const float dt=clamp(float(t-s.at),0,.05f);
 if(s.at==0||t<s.at||t-s.at>.4||len(eye-s.eye)>4){s={fwd,eye,0,0,0,0,0,0,0,t};return s;}
 if(dt<.0005f)return s;
 const V turn=fwd-s.dir,step=eye-s.eye;const float speed=len(V{step.x,0,step.z})/dt,fall=clamp(step.y/dt,-9,7);
 s.vx+=(-dot(turn,right)*26.f/mx(dt,.004f)*dt-s.x*150.f*dt-s.vx*17.f*dt);s.vy+=(-dot(turn,up)*22.f/mx(dt,.004f)*dt-s.y*150.f*dt-s.vy*17.f*dt);
 s.x=clamp(s.x+s.vx*dt,-.085f,.085f);s.y=clamp(s.y+s.vy*dt,-.06f,.06f);
 s.lv+=((-fall*.010f-s.lift)*170.f-s.lv*15.f)*dt;s.lift=clamp(s.lift+s.lv*dt,-.09f,.09f);
 const float want=speed>6.6f&&ab(fall)<3&&since>26?1.f:0.f;s.run+=(want-s.run)*(1-__builtin_expf(-9.f*dt));
 s.dir=fwd;s.eye=eye;s.at=t;return s;
}
static void held(int who,int tool,V eye,V right,V up,V fwd,float aspect,float tanHalfY,float stride,float move){
 build();inHand=true;lookingThrough=WeaponSettings::scope(who,tool);
 Clock c=clockOf(who);
 float narrow=clamp(aspect/1.6f,.52f,1),lens=clamp(tanHalfY/.615f,.35f,1.2f);
 float t=(simTick+Phys::blend)/60.f,sway=move*sinf(stride),bob=move*sinf(stride*2);
 float raise=1-ramp(c.pick,0,15);
 const Carry& w=carry(who,eye,right,up,fwd,mn(c.fire,c.swing));const float run=w.run;
 V lag={.010f*sway+w.x+.022f*run*sinf(stride),.009f*bob+.0028f*sinf(t*1.9f+who)-.30f*raise+w.y+w.lift-.035f*run+.012f*run*sinf(stride*2),0};
 auto at=[&](V p){return eye+(right*((p.x+lag.x)*narrow)+up*(p.y+lag.y))*lens+fwd*(p.z+lag.z);};
 V shoulder[2]={eye-right*.27f-up*.36f+fwd*.02f,eye+right*.27f-up*.36f+fwd*.02f};
 const float cm=.01f*(.55f+.45f*narrow);
 auto sight=[&](Pose g){
  const auto* d=WeaponSettings::find(tool);if(!d||aim06[who]<=0)return g;
  const float a=ramp(aim06[who],0,.96f);
  Pose target={eye,right*cm,up*cm,-fwd*cm};
  if(tool==Arsenal::Gun)target=target.pitch(-.0137f);
  target.o+=fwd*(tool==Arsenal::Gun?.095f:tool==Arsenal::Flak?.67f:.20f)-target.turn(d->sight);
  target.o-=fwd*(.014f*(1-ramp(c.fire,0,6)));
  return Pose{mixed(g.o,target.o,a),mixed(g.x,target.x,a),mixed(g.y,target.y,a),mixed(g.z,target.z,a)};
 };
 if(tool==Arsenal::Gun){
  float k=c.fire<5?(1-c.fire/5)*(1-c.fire/5)*1.35f:0,wild=sinf(c.shots*2.4f);const float climb=Arsenal::seats[who].heat*mx(0,1-c.fire/14);
  V p=at({.150f+.0035f*wild*k,-.205f+.006f*k+.006f*climb,.40f-.040f*k-.012f*climb});
  V aim=eye+fwd*9-p;Pose g=standing(p,-aim,up,cm).pitch(.022f*k+.014f*climb-.35f*raise-.24f*run+w.y*1.6f).yaw(.009f*wild*k+.46f*run-w.x*1.9f).roll(-.05f+.02f*sway+.012f*wild*k+.16f*run-w.x*1.4f);
  showGun(who,sight(g),c,shoulder[0],shoulder[1]);
 }else if(tool==Arsenal::Launcher){
  float kick=c.fire<20?(c.fire<2?c.fire/2:(1-(c.fire-2)/18)*(1-(c.fire-2)/18)):0,low=ramp(c.fire,14,30)*(1-ramp(c.fire,62,82));
  V p=at({.215f-.03f*low,-.285f+.030f*kick-.075f*low,.40f-.13f*kick});
  V aim=eye+fwd*9-p;Pose g=standing(p,-aim,up,cm).pitch(.17f*kick-.30f*low-.35f*raise-.12f*run+w.y*1.2f).yaw(.34f*low+.20f*run-w.x*1.5f).roll(.02f*sway-w.x*1.2f);
  showTube(who,sight(g),c,shoulder[0],shoulder[1]);
 }else if(tool==Arsenal::Flak){
  // Both hands on the spade grips, the barrels level under the ring.
  const float k=c.fire<9?(c.fire<1.5f?c.fire/1.5f:(1-(c.fire-1.5f)/7.5f)*(1-(c.fire-1.5f)/7.5f)):0,s=c.shots&1?1.f:-1.f;const bool shot=c.shots>0;
  V p=at({0,-.262f+(shot?.006f*k:0)-.05f*run,.47f-(shot?.035f*k:0)});V aim=eye+fwd*14-p-up*.0f;
  Pose g=standing(p,-aim,up,cm).pitch((shot?.020f*k:0)-.35f*raise-.14f*run+w.y*1.3f).yaw((shot?.008f*s*k:0)-w.x*1.5f).roll((shot?-.012f*s*k:0)+.012f*sway-w.x*1.3f);
  showFlak(who,sight(g),c,shoulder[0],shoulder[1]);
 }else if(tool==Arsenal::Guided){
  const float low=ramp(c.fire,10,30)*(1-ramp(c.fire,70,92));
  V p=at({.225f-.03f*low,-.33f-.08f*low,.40f});V aim=eye+fwd*9-p;
  Pose g=standing(p,-aim,up,cm).pitch(-.26f*low-.35f*raise-.12f*run+w.y*1.2f).yaw(.22f*low+.18f*run-w.x*1.5f).roll(.02f*sway-w.x*1.2f);
  showGuide(who,sight(g),c,shoulder[0],shoulder[1]);
 }else if(tool==Arsenal::Explosives){
  Pose base={at({.185f,-.225f,.53f}),right*cm,up*cm,-fwd*cm},other={at({-.205f,-.235f,.47f}),right*cm,up*cm,-fwd*cm};
  showCharges(who,base.yaw(-.42f).pitch(-.30f-.3f*raise).roll(-.10f+.03f*sway),other.yaw(.38f).pitch(-.16f-.3f*raise).roll(.14f+.03f*sway),c,shoulder[0],shoulder[1]);
 }else{
  Grip s=swingAt(c.fire<34?c.fire:100);
  V b=at(s.base),y=norm(right*s.along.x+up*s.along.y+fwd*s.along.z),f=norm(fwd-y*dot(fwd,y)),x=cross(y,-f);
  Pose g={b+y*(38*cm),x*cm,y*cm,-f*cm};
  showSledge(who,g.roll(.02f*sway),shoulder[0],shoulder[1]);
 }
 inHand=false;lookingThrough=false;
}
// Seen from outside: held at the chest, joined to the figure's own wrists.
static void other(int who,int tool,V feet,V right,V up,V forward){
 build();inHand=false;
 Clock c=clockOf(who);V centre=feet+right*.03f+up*1.305f+forward*.47f;
 Pose base={centre,right*.01f,up*.01f,-forward*.01f};
 V left=base.at({-17,-6.5f,8}),rightHand=base.at({17.5f,-9,13.3f});
 if(tool==Arsenal::Gun){float k=c.fire<5?1-c.fire/5:0;showGun(who,base.move({8,-2,4+2.5f*k}).yaw(.06f),c,left,rightHand);}
 else if(tool==Arsenal::Launcher){float k=c.fire<16?1-c.fire/16:0;showTube(who,base.move({15,8,10+5*k}).pitch(.05f*k),c,left,rightHand);}
 else if(tool==Arsenal::Flak)showFlak(who,base.move({0,-6,-6}),c,left,rightHand);
 else if(tool==Arsenal::Guided)showGuide(who,base.move({15,6,8}),c,left,rightHand);
 else if(tool==Arsenal::Explosives)showCharges(who,base.move({9,-4,0}).pitch(-.2f),base.move({-13,-3,2}),c,left,rightHand);
 else{
  Grip s=swingAt(c.fire<34?c.fire:100);
  V b=centre+right*(s.base.x*.9f)+up*(s.base.y*.7f)+forward*(s.base.z-.42f),y=norm(right*s.along.x+up*s.along.y+forward*s.along.z),f=norm(forward-y*dot(forward,y)),x=cross(y,-f);
  showSledge(who,{b+y*.38f,x*.01f,y*.01f,-f*.01f},left,rightHand);
 }
}
static void world(Camera cam,bool shadow){
 inHand=false;sleeveTint={-1,0,0};
 bool any=false;
 auto near=[&](V p,float far){V d=p-cam.eye;return dot(d,d)<far*far&&(shadow||dot(d,cam.dir)>-2);};
 for(auto& c:Arsenal::charges)if(c.live&&near(c.p,110)){
  if(!any){build();any=true;}
  Pose p=standing(c.p,c.n,Arsenal::facing(c),.01f);put(charge,p);
  if(!shadow){int beat=c.fuse?3:26;bool on=c.fuse?(simTick/beat)&1:((simTick-c.born)%52)<9;sleeveTint=red;put(chargeLamp,p,on?9.f:.25f);sleeveTint={-1,0,0};}
 }
 for(int i=0;i<Flight::totalPlanes();i++){
  auto& a=Flight::at(i);if(!a.exists||!near(a.p,60))continue;
  using namespace Flight::CabinKit06;
  for(int j=a.tears;j<Flight::skinSlots07;j++){
   Mark m;if(!read(a.hole[j],m)||m.kind!=7||!attached(a,m))continue;
   build();V n=m.face<6?normal(m.face):norm(m.p);auto q=a.orient();n=q.rotate(n);
   Pose p=standing(site(a,m)-n*.03f,-n,ab(dot(n,q.y))<.9f?q.y:q.z,.01f);put(charge,p);
   if(!shadow){sleeveTint=red;put(chargeLamp,p,(simTick%52)<9?9.f:.25f);sleeveTint={-1,0,0};}
  }
 }
 for(auto& d:Arsenal::darts)if(d.of&&simTick-d.born<=d.ticks){
  Flight::InPiece in(*d.of,d.part);build();const auto q=d.of->orient();const float age=simTick-d.born+Phys::blend;const V way=norm(q.rotate(d.to-d.from)),p=d.of->p+q.rotate(d.from+(d.to-d.from)*clamp((age-1)/mx(1,d.ticks),0,1))-way*.45f;
  if(!near(p,200))continue;Pose z=standing(p,-way,ab(way.y)<.95f?V{0,1,0}:V{1,0,0},.01f).roll(age*.21f);put(rocketNose,z);put(rocketBody,z);
  if(!shadow){const float l=.8f+.25f*sinf(age*2.9f);flame(1,z.at({0,0,58}),z.turn({0,0,150*l}),.15f,1.9f,age*.37f);flame(2,z.at({0,0,64}),{},.26f,1.1f,age*.61f);}
 }
 for(auto& r:Arsenal::rockets)if(r.live&&near(r.p,420)){
  build();float age=simTick-r.born+Phys::blend;
  V p=r.p-r.dir*(r.speed/60*(1-Phys::blend));Pose q=standing(p,-r.dir,ab(r.dir.y)<.95f?V{0,1,0}:V{1,0,0},.01f).roll(age*.21f);
  put(rocketNose,q);put(rocketBody,q);
  if(!shadow){const float l=.8f+.25f*sinf(age*2.9f);flame(1,q.at({0,0,58}),q.turn({0,0,150*l}),.15f,1.9f,age*.37f);flame(2,q.at({0,0,64}),{},.26f,1.1f,age*.61f);}
 }
 for(auto& g:Arsenal::guides)if(g.on&&!g.over&&near(g.p,900)){
  build();const V p=g.was+(g.p-g.was)*Phys::blend;const Pose q=standing(p+g.dir*.6f,-g.dir,g.up,.01f).roll(-g.roll);put(seeker,q);const float age=simTick-g.born+Phys::blend;
  if(!shadow){const float l=(g.boost?1.35f:g.brake?.55f:.9f)*(1+.12f*sinf(age*3.1f));flame(1,q.at({0,0,120}),q.turn({0,0,170*l}),.17f*l,1.8f,age*.37f);flame(2,q.at({0,0,146}),{},.19f*l,.8f,age*.61f);}
 }
 if(!shadow)for(auto& f:Arsenal::flaks)if(f.live&&near(f.p,1400)){
  const V p=f.was+(f.p-f.was)*Phys::blend;const float w=mx(.035f,.0016f*len(p-cam.eye));flame(1,p+f.dir*1.5f,f.dir*-9.f,w*2.2f,1.7f,f.born*.17f);flame(2,p,{},w*3.2f,1.5f,f.born*.31f);
 }
 if(!shadow)for(auto& b:Arsenal::backs)if(b.born&&simTick-b.born<14&&near(b.p,300)&&len(b.p-cam.eye)>1.4f){
  const float t=simTick-b.born+Phys::blend,f=1-t/15;flame(1,b.p,b.dir*(3.4f*b.size*(.5f+.5f*mn(1,t/4))),.55f*b.size,1.5f*f,b.born*.13f+t*.21f);flame(2,b.p+b.dir*.4f,{},.55f*b.size,1.2f*f,t*.3f);
 }
 if(!shadow)for(auto& s:Arsenal::shells)if(s.born&&simTick-s.born<90&&near(s.p,14)){
  build();const float z=.01f*(s.size>0?s.size:1);put(casing,Pose{s.p,{z,0,0},{0,z,0},{0,0,z}}.yaw(s.spin).pitch(s.spin*1.7f));
 }
 if(!shadow){
  static float covered=1;V n;float d=9;bool roof=ray(cam.eye,{0,1,0},d,n)!=-1;
  covered+=((roof?.42f:1.f)-covered)*.06f;openSky=covered;
 }
}
}
