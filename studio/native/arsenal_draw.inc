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
 if(c.fire<2.2f&&c.shots){put(gunFlash[c.shots%3],g.move({0,3.6f,-86}).roll(c.shots*1.7f).size(1.25f-.2f*c.fire),6.5f);}
 grip(who,1,g.move({0,-5.6f,1.9f}).pitch(-.24f),right);
 grip(who,-1,g.move({0,-9,-38}),left);
}
static void showTube(int who,Pose g,const Clock& c,V left,V right,bool idle=true){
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
static void held(int who,int tool,V eye,V right,V up,V fwd,float aspect,float tanHalfY,float stride,float move){
 build();inHand=true;
 Clock c=clockOf(who);
 float narrow=clamp(aspect/1.6f,.52f,1),lens=clamp(tanHalfY/.615f,.35f,1.2f);
 float t=(simTick+Phys::blend)/60.f,sway=move*sinf(stride),bob=move*sinf(stride*2);
 float raise=1-ramp(c.pick,0,15);
 V lag={.010f*sway,.009f*bob+.0028f*sinf(t*1.9f+who)-.30f*raise,0};
 auto at=[&](V p){return eye+(right*((p.x+lag.x)*narrow)+up*(p.y+lag.y))*lens+fwd*(p.z+lag.z);};
 V shoulder[2]={eye-right*.27f-up*.36f+fwd*.02f,eye+right*.27f-up*.36f+fwd*.02f};
 const float cm=.01f*(.55f+.45f*narrow);
 if(tool==Arsenal::Gun){
  float k=c.fire<5?1-c.fire/5:0,wild=sinf(c.shots*2.4f);
  V p=at({.150f+.002f*wild*k,-.205f+.004f*k,.40f-.030f*k});
  V aim=eye+fwd*9-p;Pose g=standing(p,-aim,up,cm).pitch(.012f*k-.35f*raise).yaw(.006f*wild*k).roll(-.05f+.02f*sway);
  showGun(who,g,c,shoulder[0],shoulder[1]);
 }else if(tool==Arsenal::Launcher){
  float kick=c.fire<16?(1-c.fire/16)*(1-c.fire/16):0,low=ramp(c.fire,14,30)*(1-ramp(c.fire,62,82));
  V p=at({.215f-.03f*low,-.285f+.012f*kick-.075f*low,.40f-.085f*kick});
  V aim=eye+fwd*9-p;Pose g=standing(p,-aim,up,cm).pitch(.10f*kick-.30f*low-.35f*raise).yaw(.34f*low).roll(.02f*sway);
  showTube(who,g,c,shoulder[0],shoulder[1]);
 }else if(tool==Arsenal::Explosives){
  Pose base={at({.185f,-.225f,.53f}),right*cm,up*cm,-fwd*cm},other={at({-.205f,-.235f,.47f}),right*cm,up*cm,-fwd*cm};
  showCharges(who,base.yaw(-.42f).pitch(-.30f-.3f*raise).roll(-.10f+.03f*sway),other.yaw(.38f).pitch(-.16f-.3f*raise).roll(.14f+.03f*sway),c,shoulder[0],shoulder[1]);
 }else{
  Grip s=swingAt(c.fire<34?c.fire:100);
  V b=at(s.base),y=norm(right*s.along.x+up*s.along.y+fwd*s.along.z),f=norm(fwd-y*dot(fwd,y)),x=cross(y,-f);
  Pose g={b+y*(38*cm),x*cm,y*cm,-f*cm};
  showSledge(who,g.roll(.02f*sway),shoulder[0],shoulder[1]);
 }
 inHand=false;
}
// Seen from outside: held at the chest, joined to the figure's own wrists.
static void other(int who,int tool,V feet,V right,V up,V forward){
 build();inHand=false;
 Clock c=clockOf(who);V centre=feet+right*.03f+up*1.305f+forward*.47f;
 Pose base={centre,right*.01f,up*.01f,-forward*.01f};
 V left=base.at({-17,-6.5f,8}),rightHand=base.at({17.5f,-9,13.3f});
 if(tool==Arsenal::Gun){float k=c.fire<5?1-c.fire/5:0;showGun(who,base.move({8,-2,4+2.5f*k}).yaw(.06f),c,left,rightHand);}
 else if(tool==Arsenal::Launcher){float k=c.fire<16?1-c.fire/16:0;showTube(who,base.move({15,8,10+5*k}).pitch(.05f*k),c,left,rightHand);}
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
 for(auto& r:Arsenal::rockets)if(r.live&&near(r.p,420)){
  build();float age=simTick-r.born+Phys::blend;
  V p=r.p-r.dir*(r.speed/60*(1-Phys::blend));Pose q=standing(p,-r.dir,ab(r.dir.y)<.95f?V{0,1,0}:V{1,0,0},.01f).roll(age*.21f);
  put(rocketNose,q);put(rocketBody,q);
  if(!shadow){float l=.8f+.3f*sinf(age*2.9f);put(rocketFlame,{q.at({0,0,62*(1-l)}),q.x,q.y,q.z*l},7);}
 }
 if(!shadow)for(auto& s:Arsenal::shells)if(s.born&&simTick-s.born<90&&near(s.p,14)){
  build();put(casing,Pose{s.p,{.01f,0,0},{0,.01f,0},{0,0,.01f}}.yaw(s.spin).pitch(s.spin*1.7f));
 }
 if(!shadow){
  static float covered=1;V n;float d=9;bool roof=ray(cam.eye,{0,1,0},d,n)!=-1;
  covered+=((roof?.42f:1.f)-covered)*.06f;openSky=covered;
 }
}
}
