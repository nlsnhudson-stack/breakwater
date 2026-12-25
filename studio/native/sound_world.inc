// Everything heard on the British map, mixed on the sound worker. The game
// thread sends a short list of what is about; this turns it into sound.
#include "sound_synth.inc"
struct Audible {int id,type;float p1,p2,inside,gain,pan,dist,pitch;};
struct Tap {int kind;float gain,pan,tone;};
enum TapKind {TapStone,TapSoft,TapWood,TapMetal,TapWater,TapLatch,TapHinge,TapTyre,tapKinds};
struct Scene {
 Audible jets[4],cars[8],trains[2];Tap taps[12];int tapN;
 float city,leaves,sea,wind,rain,roof,birds,gulls,murmur,panic,night; // how much of each is about
 float size,decay,wet,muffle,volume;                                  // the place, and what stands between
};
static Scene requestedScene,scene;
namespace World3 {
using namespace Synth;
static float hush(float& v,float to,float k){v+=(to-v)*k;return v;}
static void pans(float pan,float& a,float& b){a=__builtin_sqrtf(.5f-.42f*pan);b=__builtin_sqrtf(.5f+.42f*pan);}
struct Far { // distance takes the treble first
 Svf a,b;float left=.7f,right=.7f;
 void add(const float* x,const float* y,float* l,float* r,float pan,float dist,int count){
  const float g=gOf(mx(650,18000/(1+dist/80)));float p,q;pans(pan,p,q);const float dl=(p-left)/count,dr=(q-right)/count;
  for(int i=0;i<count;i++){a.run(x[i],g,1.41f);b.run(y[i],g,1.41f);left+=dl;right+=dr;l[i]+=1.41f*left*a.lp;r[i]+=1.41f*right*b.lp;}
 }
};
struct JetVoice {
 Jet jet;Far far;Audible now;
 void fill(const Audible& want,float* l,float* r){
  if(want.id!=now.id){if(jet.lvl>.0015f&&now.id){now.gain=0;}else{jet={};now=want;}}else now=want;
  if(!now.id||(!now.gain&&jet.lvl<.0002f)){jet.lvl=0;return;}
  static float x[N],y[N];memset(x,0,sizeof x);memset(y,0,sizeof y);jet.fill(x,y,now.type,now.p1,now.p2,now.inside,now.gain,now.pitch,N);far.add(x,y,l,r,now.pan,now.dist,N);
 }
};
struct Traffic {
 Motor motor;Far far;Noise n;Svf tread,hiss;Audible now;float roll;
 void fill(const Audible& want,float* l,float* r){
  if(want.id!=now.id){if(motor.lvl>.0015f&&now.id)now.gain=0;else{*this={};now=want;motor.rpm=900;}}else now=want;
  if(!now.id||(!now.gain&&motor.lvl<.0002f)){motor.lvl=0;return;}
  static float x[N],y[N];memset(x,0,sizeof x);memset(y,0,sizeof y);
  const bool heavy=now.type;const float v=now.p1,top=heavy?6.f:8.5f;float gear=v;while(gear>top*1.3f)gear-=top*.8f; // up through the box
  const float rpm=(heavy?620.f:880.f)+gear/top*(heavy?1050.f:1900.f);motor.fill(x,y,rpm*now.pitch,now.p2,now.gain*(heavy?.34f:.17f),heavy?84.f:140.f+(now.id%7)*9,N);
  const float g=gOf(760+v*24),h=gOf(2900),loud=now.gain*mn(1,v*v*.0045f);if(!n.s)n.s=0x1d872b41u^U(now.id)*7919;
  for(int i=0;i<N;i++){hush(roll,loud,.0008f);tread.run(n.pink(),g,1.2f);hiss.run(n.white(),h,1.1f);const float s=roll*(.62f*tread.bp+.045f*hiss.bp);x[i]+=s;y[i]+=s;}
  far.add(x,y,l,r,now.pan,now.dist*.6f,N);
 }
};
struct Train {
 Noise n;Svf roll,sing,body;Turn whine,whineB,squealA;Far far;Audible now;float lvl,way,speed,knock,screech;int beat;
 void fill(const Audible& want,float* l,float* r){
  if(want.id!=now.id){if(lvl>.0015f&&now.id)now.gain=0;else{*this={};now=want;}}else now=want;
  if(!now.id||(!now.gain&&lvl<.0002f)){lvl=0;return;}if(!n.s)n.s=0x6b43a9b5u;
  static float x[N],y[N];const float slowing=speed-now.p1;const float brake=clamp(slowing*6,0,1)*clamp((9-now.p1)*.3f,0,1)*(now.p1>.4f);
  for(int at=0;at<N;at+=32){
   hush(speed,now.p1,.02f);const float v=speed,g=gOf((260+v*17)*now.pitch),k=gOf(1150+v*30),b=gOf(92);const float hz=(70+v*31)*now.pitch,loud=mn(1.1f,.10f+v*.045f);
   for(int i=at;i<at+32;i++){
    hush(lvl,now.gain,.0004f);way+=v*SEC;constexpr float joints[]={0,2.6f,13.4f,16.f,18.3f}; // wheel sets over the rail joints
    if(way>=joints[beat+1>4?4:beat+1]||way>=18.3f){knock=v>1?mn(1,.35f+v*.03f):0;if(++beat>3){beat=0;way=0;}}
    knock*=.9985f;const float w=n.pink(),e=n.white();roll.run(w,g,1.f);sing.run(e,k,.35f);body.run(w*knock*knock*3.2f,b,.5f);
    const float power=clamp(v*.2f,0,1)*clamp((30-v)*.06f,.25f,1);const float tone=.030f*power*(sine.at(whine.step(hz))+.5f*sine.at(whineB.step(hz*2.02f)));
    hush(screech,brake,.0002f);const float cry=screech*.016f*sine.at(squealA.step(2320+260*sing.bp*4));
    const float s=lvl*(loud*(.62f*roll.bp+.055f*sing.bp)+.9f*body.bp+.10f*knock*roll.hp*.4f+tone+cry);x[i]=y[i]=s;}
  }
  far.add(x,y,l,r,now.pan,now.dist*.7f,N);
 }
};
// A shoe, a latch, a tyre: two quick knocks shaped by what was struck.
struct Knock {
 Noise n;Svf a,b;Turn low;int t;Tap tap;float p,q;bool on;
 void start(const Tap& v,U seed){*this={};tap=v;n.s=seed|1u;pans(v.pan,p,q);on=true;}
 static float puffed(float s,float up,float fall){return s<0?0:s<up?s/up:powf(2.718f,-(s-up)/fall);}
 void fill(float* l,float* r){
  struct Skin {float hz,k,fall,second,thud,click,snap;};
  static constexpr Skin skins[tapKinds]={{1650,.9f,.016f,.62f,.20f,.55f,.055f},{520,1.3f,.045f,.8f,.12f,.10f,.07f},{390,.45f,.030f,.55f,.42f,.22f,.06f},{1050,.16f,.050f,.5f,.16f,.5f,.05f},
   {900,1.f,.085f,.9f,.16f,.35f,.10f},{1900,.3f,.012f,.9f,.22f,.8f,.07f},{640,.10f,.11f,0,0,.02f,.2f},{1350,.10f,.16f,.7f,.3f,.2f,.09f}};
  auto& k=skins[tap.kind];const float ga=gOf(k.hz*tap.tone),gb=gOf(4800);
  for(int at=0;at<N;at+=16){const float s=t/SR;if(s>.6f){on=false;return;}
   const float e=puffed(s,.0012f,k.fall)+k.second*puffed(s-k.snap,.002f,k.fall*.8f),d=puffed(s,.002f,.030f);
   for(int i=at;i<at+16;i++,t++){const float w=n.white();a.run(w,ga,k.k);b.run(w,gb,1);const float y=tap.gain*(e*(a.bp*__builtin_sqrtf(k.k)*.9f+k.click*.22f*b.bp)+d*k.thud*sine.at(low.step(92*tap.tone)));l[i]+=1.41f*p*y;r[i]+=1.41f*q*y;}}
 }
};
// Blackbird, sparrow, great tit, wood pigeon, owl and gull.
struct Singer {
 Turn a;int kind,note,notes;float wait,t,from,to,length,pan,loud;
 void phrase(bool gull,bool night){
  kind=gull?5:night?4:int(roll01()*4);note=0;static constexpr int many[]={6,3,8,5,2,5};notes=many[kind]+int(roll01()*3);pan=roll01()*2-1;loud=.35f+.65f*roll01();next();
 }
 static float roll01(){return .5f+.5f*build.white();}
 void next(){
  t=0;const float x=roll01(),y=roll01();
  switch(kind){case 0:from=1700+1500*x;to=from*(.8f+.45f*y);length=.09f+.17f*y;wait=.05f+.09f*x;break;case 1:from=4300+700*x;to=3300;length=.055f;wait=.13f+.2f*y;break;
  case 2:from=to=note&1?3350:4450;length=.10f;wait=.055f;break;case 3:from=505;to=note%5==1?560:470;length=note%5==1?.42f:.22f;wait=.13f;break;case 4:from=390;to=note?345:400;length=note?1.1f:.32f;wait=.35f;break;
  default:from=850+250*x;to=1250-420*(note&1);length=.20f+.18f*y;wait=.11f;}
 }
 bool fill(float* l,float* r,float level,bool gull,bool night,float chance){
  if(note>=notes){if(roll01()>chance*.01f)return false;phrase(gull,night);}
  float p,q;pans(pan,p,q);
  for(int i=0;i<N;i++){t+=SEC;if(t>length+wait){if(++note>=notes)return true;next();}if(t>length)continue;
   const float u=t/length,e=sinf(3.1416f*u)*(kind==4?1:mn(1,u*6));float hz=from+(to-from)*u;if(kind==5)hz=from+(to-from)*sinf(3.1416f*u);if(kind==0)hz*=1+.018f*sinf(t*170);
   const float f=a.step(hz);const float s=level*loud*e*(kind==5?.5f*voice.at(f)+.5f*sine.at(f):kind==3||kind==4?sine.at(f):sine.at(f)*(1+.3f*sine.at(f)));l[i]+=1.41f*p*s;r[i]+=1.41f*q*s;}
  return true;
 }
};
// Somebody talking too far off to make out, or crying out.
struct Talker {
 Noise n;Turn f;Svf one,two;float base,pitch,t,length,gap,f1,f2,a1,a2,pan,env,far;int left;bool cry;
 void say(bool shout){
  auto u=[&]{return .5f+.5f*n.white();};cry=shout;t=0;length=shout?.55f+.8f*u():.09f+.16f*u();gap=shout?.5f+2.5f*u():u()<.12f?.4f+1.3f*u():.02f+.05f*u();
  a1=shout?850+250*u():300+500*u();a2=shout?1500+600*u():850+1350*u();if(--left<0||shout){left=6+int(u()*18);base=(u()<.5f?108:196)*(.88f+.3f*u());pan=u()*1.7f-.85f;far=.35f+.65f*u();}pitch=shout?base*(base>160?3.1f:4.2f):base*(.92f+.24f*u());
 }
 void fill(float* l,float* r,float talk,float panic,U seed){
  if(!n.s){n.s=seed*2654435761u|1u;say(false);}if(talk+panic<.0005f&&env<.0005f)return;float p,q;pans(pan,p,q);
  for(int at=0;at<N;at+=32){hush(f1,a1,.10f);hush(f2,a2,.10f);const float g1=gOf(f1),g2=gOf(f2);
   for(int i=at;i<at+32;i++){t+=SEC;if(t>length+gap)say(panic>.02f&&n.white()>.2f-panic);const float u=t/length,to=u<1?(cry?panic*2.4f:talk)*far*sinf(3.1416f*mn(1,u))*(cry?1:.7f+.3f*sinf(u*9)):0;hush(env,to,.004f);
    const float hz=cry?pitch*(1.12f-.42f*u)*(1+.03f*sinf(t*38)):pitch*(1.05f-.13f*u);const float s=voice.at(f.step(hz))+n.white()*(cry?.22f:.07f);one.run(s,g1,.24f);two.run(s,g2,.24f);
    const float y=env*(.30f*one.bp+.17f*two.bp);l[i]+=1.41f*p*y;r[i]+=1.41f*q*y;}}
 }
};
struct Air { // wind, leaves, sea, rain and the hum of a town
 Noise a,b;Svf windL,windR,leafL,leafR,humL,humR,washL,washR,seaL,seaR,rainL,rainR,dropA,dropB,roofL,roofR;
 float gust,gustB,wave,waveB,w,le,ci,se,ra,ro,drop,dropPan,dropHz;
 void fill(float* l,float* r,const Scene& s){
  if(!a.s){a.s=0x7f4a7c15u;b.s=0x94d049bbu;dropHz=3000;}
  for(int at=0;at<N;at+=32){
   gust+=(a.white()-gust)*.0011f;gustB+=(b.white()-gustB)*.0016f;const float g=clamp(1+gust*26,.35f,1.9f),h=clamp(1+gustB*22,.4f,1.8f);
   wave+=32*SEC/7.3f;wave-=int(wave);waveB+=32*SEC/9.7f;waveB-=int(waveB);
   auto swell=[](float p){return p<.38f?p*p*6.9f:powf(2.718f,-(p-.38f)*5.2f);};const float sa=.22f+swell(wave),sb=.22f+swell(waveB);
   const float kw=gOf(210+230*g*(.6f+s.wind)),kl=gOf(2900+900*g),kh=gOf(118),kv=gOf(620),ks=gOf(420+1500*sa),kt=gOf(420+1500*sb),kr=gOf(4200),ko=gOf(820),kd=gOf(dropHz);
   for(int i=at;i<at+32;i++){
    const float x=a.pink(),y=b.pink(),u=a.white(),v=b.white();hush(w,s.wind,.00005f);hush(le,s.leaves,.00005f);hush(ci,s.city,.00005f);hush(se,s.sea,.00005f);hush(ra,s.rain,.00008f);hush(ro,s.roof,.00008f);
    windL.run(x,kw,1.1f);windR.run(y,kw,1.1f);leafL.run(u,kl,1.5f);leafR.run(v,kl,1.5f);humL.run(x,kh,1.f);humR.run(y,kh,1.f);washL.run(x,kv,1.6f);washR.run(y,kv,1.6f);seaL.run(x,ks,1.2f);seaR.run(y,kt,1.2f);
    float L=.34f*w*g*windL.bp+.021f*le*g*leafL.bp+ci*(.085f*humL.lp+.030f*washL.bp)+.30f*se*sa*seaL.lp,R=.34f*w*h*windR.bp+.021f*le*h*leafR.bp+ci*(.085f*humR.lp+.030f*washR.bp)+.30f*se*sb*seaR.lp;
    if(ra+ro>.001f){rainL.run(u,kr,1.3f);rainR.run(v,kr,1.3f);roofL.run(x,ko,1.1f);roofR.run(y,ko,1.1f);if(a.white()>.9987f){drop=1;dropPan=b.white();}drop*=.990f;dropA.run(u*drop,kd,.3f);dropB.run(v*drop,kd,.3f);
     L+=ra*.050f*rainL.bp+ro*.17f*roofL.bp+(ra+ro)*.10f*(1-dropPan)*dropA.bp;R+=ra*.050f*rainR.bp+ro*.17f*roofR.bp+(ra+ro)*.10f*(1+dropPan)*dropB.bp;}
    l[i]+=L;r[i]+=R;}
   if(drop<.02f)dropHz=1500+2600*(.5f+.5f*a.white());
  }
 }
};
static JetVoice jets[4];static Traffic cars[8];static Train trains[2];static Knock knocks[14];static Blast blasts[6];static bool blastOn[6];static Singer singers[4];static Talker talkers[7];static Air air;static Hall hall;static Limiter limiter;static Motor own;static Svf ownL,ownR,muffL,muffR;
static float duck,muffle,level=1,rumbleGain;static Svf rumble;static Noise quake;static bool ready;static int blastCount;static V lastBlast;static int lastBlastAt;static int clockBlock;
static void silence(){
 for(auto& x:jets)x={};for(auto& x:cars)x={};for(auto& x:trains)x={};for(auto& x:knocks)x={};for(bool& x:blastOn)x=false;for(auto& x:singers)x={};for(auto& x:talkers)x={};memset((void*)&hall,0,sizeof hall);own={};scene={};duck=0;
}
static void boom(V at,float power){
 V d=at-view.eye;const float far=len(d);if(far>4200)return;if(clockBlock-lastBlastAt<9&&len(at-lastBlast)<5)return;lastBlastAt=clockBlock;lastBlast=at;
 int k=0;for(int i=0;i<6;i++){if(!blastOn[i]){k=i;break;}if(blasts[i].t>blasts[k].t)k=i;}
 blasts[k].start(far,power,far>.5f?clamp(dot(d,view.right)/far,-1,1):0);blastOn[k]=true;++blastCount;
}
static void take(const Scene& s){
 scene=s;for(int i=0;i<s.tapN;i++){auto& t=s.taps[i];int k=0;for(int j=0;j<14;j++){if(!knocks[j].on){k=j;break;}if(knocks[j].t>knocks[k].t)k=j;}knocks[k].start(t,rng+i*977u);roll();}
}
static void mix(int16_t* target){
 if(!ready){ready=true;prepare();}++clockBlock;
 static float l[N],r[N],x[N],y[N],m[N],q[N];for(auto* b:{l,r,x,y,m,q})memset(b,0,sizeof l);
 for(int& c:cooldown)if(c>0)--c;
 StreetImpact::step();receive();
 // What is struck.
 Rubble::run(l,r);StreetImpact::friction.fill(l,r);
 for(int k=0;k<6;k++)if(blastOn[k])blastOn[k]=blasts[k].fill(l,r,N);
 for(auto& k:knocks)if(k.on)k.fill(l,r);
 hall.add(l,r,l,r,clamp(scene.size,.12f,1),mx(.12f,scene.decay),.55f,scene.wet,N);
 cabinWind.fill(l,r);
 // What goes on outside, behind whatever stands in between.
 for(int k=0;k<8;k++)cars[k].fill(scene.cars[k],x,y);for(int k=0;k<2;k++)trains[k].fill(scene.trains[k],x,y);
 for(int k=1;k<4;k++)jets[k].fill(scene.jets[k],x,y);
 const float indoors=clamp(scene.muffle,0,1),bird=1-indoors;
 for(int k=0;k<4;k++){const bool gull=scene.gulls>scene.birds?k<3:k==3&&scene.gulls>.1f;singers[k].fill(x,y,.055f*(gull?scene.gulls:scene.birds),gull,scene.night>.5f,(gull?scene.gulls:scene.birds)*(scene.night>.5f?.2f:1)*(1-scene.rain*.8f));}
 for(int k=0;k<7;k++)talkers[k].fill(indoors>.3f?m:x,indoors>.3f?q:y,.13f*scene.murmur,.20f*scene.panic,U(k+3));
 air.fill(x,y,scene);
 for(int at=0;at<N;at+=32){hush(muffle,indoors,.03f);const float g=gOf(17000*(1-muffle)*(1-muffle)+620),v=1-.55f*muffle;for(int i=at;i<at+32;i++){muffL.run(x[i],g,1.41f);muffR.run(y[i],g,1.41f);m[i]+=v*muffL.lp;q[i]+=v*muffR.lp;}}
 (void)bird;
 // What the player is in.
 jets[0].fill(scene.jets[0],m,q);
 const bool on=road.life>0;memset(x,0,sizeof x);memset(y,0,sizeof y);drivetrain.fill(x,y);
 {const float mass=__builtin_sqrtf(mx(.5f,road.mass));own.fill(x,y,mx(620,drivetrain.note*30),drivetrain.load,on&&!road.state.disabled?.21f:0,clamp(210-70*mass,70,190),N);
  const float g=gOf(road.state.inside?1250.f:15000.f);for(int i=0;i<N;i++){ownL.run(x[i],g,1.3f);ownR.run(y[i],g,1.3f);const float k=road.state.inside?.2f:0;m[i]+=ownL.lp+k*(x[i]-ownL.lp);q[i]+=ownR.lp+k*(y[i]-ownR.lp);}}
 harbour.fill(m,q);
 // The ground itself, under a building coming down.
 const float shake=activity*nearby;nearby=nearby>1.e-6f?nearby*.987f:0;if(!quake.s)quake.s=0x2545f491u;
 for(int i=0;i<N;i++){hush(rumbleGain,shake,shake>rumbleGain?.0004f:.00005f);if(rumbleGain>.0005f){rumble.run(quake.pink(),.0052f,.9f);const float s=rumbleGain*1.5f*rumble.bp;m[i]+=s;q[i]+=s;}}
 for(int i=0;i<N;i++){
  const float e=mx(ab(l[i]),ab(r[i]));duck+=(e-duck)*(e>duck?.0042f:.00005f);const float k=1/(1+3*mn(1.5f,duck));hush(level,scene.volume,.0006f);
  l[i]=level*(l[i]+k*m[i]);r[i]=level*(r[i]+k*q[i]);
 }
 for(int at=0;at<N;at+=16)limiter.chunk(l+at,r+at);
 for(int i=0;i<N;i++){target[2*i]=int16_t(32000*clamp(l[i],-1,1));target[2*i+1]=int16_t(32000*clamp(r[i],-1,1));}
}
}
