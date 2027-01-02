// Everything heard on the British map, mixed on the sound worker. The game
// thread sends a short list of what is about; this turns it into sound.
#include "sound_synth.inc"
extern "C" float expf(float);
struct Audible {int id,type;float p1,p2,inside,gain,pan,dist,pitch,gear,slip,aspect;bool wall;};
struct Tap {int kind;float gain,pan,tone;};
struct Call {U id,seed;int kind;float gain,pan,dist,hz,size,push,slow;bool within;}; // one short cry from one person
enum TapKind {TapStone,TapSoft,TapWood,TapMetal,TapWater,TapLatch,TapHinge,TapTyre,TapBrick,TapGlass,TapAsphalt,TapHoof,TapHoofSoft,tapKinds};
struct Location {U id;float gain,pan,dist,rate;bool wall;};
struct Tune {U id;int song;float gain,pan,dist,power;}; // a ride or a band playing, or a motor running
struct Scene {
 Tune tunes[2],motor;Call shriek[2];
 Location saw,ladder,police,rotor,rotorHit,rocket;
 float rotorSpeed;
 Audible jets[4],cars[8],trains[2];Tap taps[12];int tapN;Call calls[3];
 float city,leaves,sea,wind,rain,roof,birds,gulls,murmur,panic,night; // how much of each is about
 float size,decay,wet,muffle,volume,wallL,wallR,flame,firePan,roomTone;                                  // the place, and what stands between
};
static Scene requestedScene,scene;
static constexpr bool npcVoices=false; // Includes the crowd bed, calls and PA commands.
namespace World3 {
using namespace Synth;
static float hush(float& v,float to,float k){v+=(to-v)*k;return v;}
static void pans(float pan,float& a,float& b){a=__builtin_sqrtf(.5f-.42f*pan);b=__builtin_sqrtf(.5f+.42f*pan);}
struct Far { // distance takes the treble first
 Svf a,b;float left=.7f,right=.7f;
 int arrival;
 void travel(float d){arrival=int(SR*clamp(d,0,3500)/343);}
 void add(const float* x,const float* y,float* l,float* r,float pan,float dist,int count){
  if(arrival>=count){arrival-=count;return;}
  const float g=gOf(mx(800,18500/(1+dist/68)));float p,q;pans(pan,p,q);const float dl=(p-left)/count,dr=(q-right)/count;
  for(int i=arrival;i<count;i++){a.run(x[i],g,1.41f);b.run(y[i],g,1.41f);left+=dl;right+=dr;l[i]+=1.41f*left*a.lp;r[i]+=1.41f*right*b.lp;}arrival=0;
 }
};
struct JetVoice {
 Jet jet;Far far;Audible now;
 BedAudio::Layer approachBand,climbBand,turbine,cabin,duct,slip,gearRush,engineBed;
 void fill(const Audible& want,float* l,float* r){
  if(want.id!=now.id){if(jet.lvl>.0015f&&now.id){now.gain=0;}else{*this={};now=want;far.travel(want.dist);}}else now=want;
  if(!now.id||(!now.gain&&jet.lvl<.0002f)){jet.lvl=0;return;}
  static float x[N],y[N];memset(x,0,sizeof x);memset(y,0,sizeof y);jet.fill(x,y,now.type,now.p1,now.p2,now.inside,now.gain,now.pitch,N,now.id,now.gear,now.slip,now.aspect);
  float p=clamp(jet.n1,0,1.1f),q=jet.air*jet.air,level=jet.lvl,in=jet.in;
  for(int i=0;i<N;i++){x[i]*=.19f;y[i]*=.19f;}
  int bank=now.type==5?BedAudio::FighterLow:BedAudio::JetLow;
  float rev=clamp(1.28f*p-.23f+.09f*(jet.load-p),0,1);
  float a=mn(1,rev*2),b=mx(0,rev*2-1);
  // A fighter canopy passes more turbine detail than an airliner shell.
  const bool fighter=now.type==5,widebody=now.type==7;
  float isolation=fighter?.61f:widebody?.84f:.76f;
  float thrust=level*(.18f+.52f*p*p)*(1-isolation*in)*(1+.28f*jet.aspect);
  float pitch=jet.note*(now.type==7?.86f:1.f);
  engineBed.fill(x,y,BedAudio::JetBed,level*(.08f+.24f*p)*(1-.46f*in)*(fighter?.54f:1.f),pitch*(.73f+.33f*p),.46f);
  approachBand.fill(x,y,bank,thrust*__builtin_sqrtf(1-a),pitch*(.79f+.54f*p),.27f);
  climbBand.fill(x,y,bank+1,thrust*__builtin_sqrtf(a-b),pitch*(.69f+.49f*p),.26f);
  turbine.fill(x,y,bank+2,thrust*__builtin_sqrtf(b),pitch*(.62f+.41f*p),.23f);
  if(now.id<=2){
   cabin.fill(x,y,BedAudio::Cab,level*in*(.36f*p+.13f*q)*(fighter?.46f:1.f),(widebody?.61f:fighter?.96f:.74f)+.28f*p,widebody?.74f:.45f);
   duct.fill(x,y,BedAudio::CabinDetail,level*in*(.11f*p+.21f*q)*(fighter?1.35f:widebody?.71f:1.f),(fighter?1.07f:widebody?.69f:.83f)+.20f*p+.08f*q,.68f);
   float flutter=clamp(1+jet.gust*5,.64f,1.42f);
   slip.fill(x,y,BedAudio::Slip,level*q*flutter*(.29f-.18f*in),.63f+.39f*jet.air,.71f,jet.side*.63f);
   gearRush.fill(x,y,BedAudio::Gust,level*q*jet.gear*.19f,.84f+.74f*jet.air,.64f);
  }
  far.add(x,y,l,r,now.pan,now.dist+(now.wall?420:0),N);
 }
};
// The two tones of a siren, one long and one quick, from a small horn on a roof.
struct Siren {
 BedAudio::Loop wail,yelp;float lvl,quick,rate;
 void fill(float* x,float* y,float gain,float fast,float pitch,float size){
  if(!rate)rate=pitch*size;
  for(int i=0;i<N;i++){
   hush(rate,pitch*size,.001f);hush(quick,fast,.00048f);hush(lvl,gain,.0004f);
   float a=wail.next(BedAudio::Wail,rate),b=yelp.next(BedAudio::Yelp,rate);
   float signal=1.48f*lvl*(a+(b-a)*quick);
   x[i]+=signal;y[i]+=signal;
  }
 }
};
struct Traffic {
 BedAudio::Engine drive;BedAudio::Loop contact;Siren siren;float driveLevel,rpmNow;Far far;Noise n;Svf tread,hiss;Audible now;float roll;
 void fill(const Audible& want,float* l,float* r){
  if(want.id!=now.id){if((driveLevel>.0015f||siren.lvl>.0015f)&&now.id)now.gain=0;else{*this={};now=want;far.travel(want.dist);contact.pos=BedAudio::startFrame(BedAudio::TreadDetail);drive.mid.pos=BedAudio::startFrame(want.type==1?BedAudio::Diesel:BedAudio::Drive);rpmNow=900;}}else now=want;
  if(!now.id||(!now.gain&&driveLevel<.0002f&&siren.lvl<.0002f)){driveLevel=siren.lvl=0;return;}
  static float x[N],y[N];memset(x,0,sizeof x);memset(y,0,sizeof y);
  if(now.type==2){siren.fill(x,y,now.gain*.30f,now.p1,now.pitch,now.p2);far.add(x,y,l,r,now.pan,now.dist*.65f+(now.wall?420:0),N);return;}
  const bool heavy=now.type;const float v=now.p1,top=heavy?6.f:8.5f;float gear=v;while(gear>top*1.3f)gear-=top*.8f; // up through the box
  const float rpm=(heavy?620.f:880.f)+gear/top*(heavy?1050.f:1900.f);
  float target=now.gain*(heavy?.23f:.103f);
  const float g=gOf(760+v*24),h=gOf(2900),loud=now.gain*mn(1,v*v*.0045f);if(!n.s)n.s=0x1d872b41u^U(now.id)*7919;
  for(int i=0;i<N;i++){hush(roll,loud,.0008f);hush(rpmNow,rpm*now.pitch,.00038f);hush(driveLevel,target,.00034f);tread.run(n.pink(),g,1.2f);hiss.run(n.white(),h,1.1f);const float s=roll*(.19f*tread.bp+.013f*hiss.bp+.103f*contact.next(BedAudio::TreadDetail,clamp(.57f+v*.022f,.57f,1.38f)))+driveLevel*1.87f*
    drive.next(heavy?BedAudio::TruckLow:BedAudio::Idle,clamp((rpmNow-650)/(heavy?1450.f:2650.f),0,1),now.p2);
    x[i]=y[i]=s;}
  far.add(x,y,l,r,now.pan,now.dist*.8f+(now.wall?420:0),N);
 }
};
struct Train {
 BedAudio::Loop track,bridge;
 Noise n;Svf roll,sing,body;Far far;Audible now;float lvl,way,speed,knock,screech,joint;int beat;
 void fill(const Audible& want,float* l,float* r){
  if(want.id!=now.id){if(lvl>.0015f&&now.id)now.gain=0;else{*this={};now=want;far.travel(want.dist);}}else now=want;
  if(!now.id||(!now.gain&&lvl<.0002f)){lvl=0;return;}if(!n.s)n.s=0x6b43a9b5u;
  static float x[N],y[N];const float slowing=speed-now.p1;const float brake=clamp(slowing*6,0,1)*clamp((9-now.p1)*.3f,0,1)*(now.p1>.4f);
  for(int at=0;at<N;at+=32){
   hush(speed,now.p1,.02f);const float v=speed,g=gOf((260+v*17)*now.pitch),k=gOf(1150+v*30),b=gOf(92);const float loud=mn(1.1f,.10f+v*.045f);
   for(int i=at;i<at+32;i++){
    hush(lvl,now.gain,.0004f);way+=v*SEC;constexpr float joints[]={0,2.6f,13.4f,16.f,18.3f}; // wheel sets over the rail joints
    if(way>=joints[beat+1>4?4:beat+1]||way>=18.3f){knock=v>1?mn(1,.35f+v*.03f):0;if(++beat>3){beat=0;way=0;}}
    knock*=.9991f;hush(joint,knock,.033f);const float w=n.pink(),e=n.white();roll.run(w,g,1.f);sing.run(e,k,.35f);body.run(w*joint*joint*1.65f,b,.5f);
    hush(screech,brake,.0002f);
    float rate=clamp(.38f+.032f*v,.36f,1.55f)*now.pitch;
    float rail=.35f*track.next(BedAudio::Rail,rate)+.21f*bridge.next(BedAudio::RailBody,.64f+.39f*rate);
    const float s=lvl*(clamp(v*.12f,0,1)*rail+loud*(.32f*roll.bp+(.031f+.08f*screech)*sing.bp)
      +1.09f*body.bp+.032f*joint*roll.hp+.059f*joint*sing.bp);
    x[i]=y[i]=s;}
  }
  far.add(x,y,l,r,now.pan,now.dist*.7f,N);
 }
};
// A shoe, a latch, a tyre: two quick knocks shaped by what was struck.
struct Knock {
 int stepId,t;Tap tap;float p,q,ring[3][2];bool on;
 void start(const Tap& v){*this={};tap=v;
  int base=v.kind==TapSoft||v.kind==TapHoofSoft?BedAudio::Grass0:v.kind==TapWood?BedAudio::Deck0:
   v.kind==TapMetal?BedAudio::Steel0:v.kind==TapWater?BedAudio::Wet0:
   v.kind==TapBrick?BedAudio::Tile0:v.kind==TapAsphalt?BedAudio::Road0:
   v.kind==TapGlass?BedAudio::Chip0:BedAudio::Pave0;
  if(v.kind==TapLatch)stepId=BedAudio::choose(BedAudio::Latch0);
  else if(v.kind==TapHinge)stepId=BedAudio::choose(BedAudio::Creak0);
  else if(v.kind==TapTyre)stepId=BedAudio::choose(BedAudio::Body0);
  else stepId=BedAudio::choose(base,6);
  tap.gain*=.938f+.124f*roll();tap.tone*=.97f+.06f*roll();
  pans(v.pan,p,q);
  // A hoof: the hollow clop of horn and iron on something hard, or a dull thud on turf,
  // over the scuff of the ground itself played low. Three notes that die at once.
  if(v.kind>=TapHoof){const bool soft=v.kind==TapHoofSoft;const float hz[2][3]={{590,1130,2350},{72,118,205}},loud[2][3]={{.30f,.17f,.05f},{.55f,.26f,.07f}};
   for(int i=0;i<3;i++){ring[i][0]=6.2831853f*hz[soft][i]*tap.tone*(.97f+.06f*roll())/SR;ring[i][1]=loud[soft][i]*(.85f+.3f*roll());}tap.tone*=soft?.62f:.70f;}
  tap.gain*=(v.kind<=TapWater||v.kind>=TapBrick)?1.11f:.87f;
  on=true;
 }
 // Play through the recorded decay even on low-pitched hinges and steps.
 void fill(float* l,float* r){
  float step=(2.f/3)*tap.tone;
  for(int i=0;i<N;i++,t++){
   float pos=t*step;
   if(pos>=BedAudio::entries[stepId].frames){on=false;break;}
   float y=1.41f*tap.gain*BedAudio::read(stepId,pos);
   if(tap.kind>=TapHoof){const bool soft=tap.kind==TapHoofSoft;const float s=float(t)/SR;y*=soft?.8f:.55f;if(s<.16f){const float in=mn(1,s*(soft?420.f:2600.f));for(int k=0;k<3;k++)y+=.62f*tap.gain*in*ring[k][1]*sinf(ring[k][0]*t)*expf(-s*(soft?34.f+16*k:58.f+46*k));}}
   l[i]+=p*y;r[i]+=q*y;
  }
 }
};
// A call belongs to one person. Retain its key after it finishes, so a
// snapshot left in the queue cannot start the same word a second time.
struct Calling {
 int cry,wait;float cursor,lvl;Far far;Call now;bool on;
 void fill(const Call& want,float* outL,float* outR,float* inL,float* inR){
  if(want.id!=now.id&&want.gain>0&&!on){
   *this={};now=want;on=true;
   cry=BedAudio::choose(now.kind>=2?BedAudio::Cry0:BedAudio::Gasp0);
   wait=int(now.dist*SR/343);
  }else if(want.id==now.id)now=want;
  else if(on)now.gain=0;
  if(!on)return;
  static float x[N];
  for(int i=0;i<N;i++){
   if(wait>0){--wait;x[i]=0;continue;}
   hush(lvl,now.gain*(now.kind>=2?1.27f:.63f),.002f);
   if(cursor>=BedAudio::entries[cry].frames){x[i]=0;on=false;continue;}
   x[i]=lvl*BedAudio::read(cry,cursor);
   cursor+=(2.f/3)*clamp(now.slow,.92f,1.08f);
  }
  far.add(x,x,now.within?inL:outL,now.within?inR:outR,now.pan,now.dist*2,N);
 }
};
struct Echo { // a voice in a street comes back off the fronts opposite
 float held[4096];Svf a,b;int at;float much;
 void fill(float* l,float* r,float wet){const float g=gOf(2300);for(int i=0;i<N;i++){hush(much,mn(.34f,wet*2.4f),.0002f);held[at&4095]=l[i]+r[i];a.run(held[(at-1390)&4095],g,1.41f);b.run(held[(at-2570)&4095],g,1.41f);++at;l[i]+=much*(.62f*a.lp+.18f*b.lp);r[i]+=much*(.12f*a.lp+.48f*b.lp);}}
};
struct Air { // wind, leaves, sea, rain and the hum of a town
 BedAudio::Layer birds,gulls,crowd,breeze,trees,coast,street,rain,roof,room,fire;
 void interior(float* l,float* r,const Scene& s){
  room.fill(l,r,BedAudio::Hum,.045f*s.roomTone,.94f,.36f);
  roof.fill(l,r,BedAudio::Roof,.18f*s.roof,.91f,.78f);
 }
 Noise a,b;Svf windL,windR,leafL,leafR,humL,humR,washL,washR,seaL,seaR,rainL,rainR,dropA,dropB,roofL,roofR;
 float gust,gustB,wave,waveB,w,le,ci,se,ra,ro,drop,dropPan,dropHz;
 void fill(float* l,float* r,const Scene& s){
  if(!a.s){a.s=0x7f4a7c15u;b.s=0x94d049bbu;dropHz=3000;}
  for(int at=0;at<N;at+=32){
   gust+=(a.white()-gust)*.0011f;gustB+=(b.white()-gustB)*.0016f;const float g=clamp(1+gust*26,.35f,1.9f),h=clamp(1+gustB*22,.4f,1.8f);
   wave+=32*SEC*(.8f+.2f*g)/7.3f;wave-=int(wave);waveB+=32*SEC*(.82f+.18f*h)/9.7f;waveB-=int(waveB);
   auto swell=[](float p){return p<.38f?p*p*6.9f:powf(2.718f,-(p-.38f)*5.2f);};const float sa=.22f+swell(wave),sb=.22f+swell(waveB);
   const float kw=gOf(210+230*g*(.6f+s.wind)),kl=gOf(2900+900*g),kh=gOf(118),kv=gOf(620),ks=gOf(420+1500*sa),kt=gOf(420+1500*sb),kr=gOf(4200),ko=gOf(820),kd=gOf(dropHz);
   for(int i=at;i<at+32;i++){
    const float x=a.pink(),y=b.pink(),u=a.white(),v=b.white();hush(w,s.wind,.00005f);hush(le,s.leaves,.00005f);hush(ci,s.city,.00005f);hush(se,s.sea,.00005f);hush(ra,s.rain,.00008f);hush(ro,s.roof,.00008f);
    windL.run(x,kw,1.1f);windR.run(y,kw,1.1f);leafL.run(u,kl,1.5f);leafR.run(v,kl,1.5f);humL.run(x,kh,1.f);humR.run(y,kh,1.f);washL.run(x,kv,1.6f);washR.run(y,kv,1.6f);seaL.run(x,ks,1.2f);seaR.run(y,kt,1.2f);
    float L=.23f*w*g*windL.bp+.021f*le*g*leafL.bp+ci*(.050f*humL.bp+.026f*washL.bp)+.19f*se*sa*(.5f*seaL.lp+.6f*seaL.bp),R=.23f*w*h*windR.bp+.021f*le*h*leafR.bp+ci*(.050f*humR.bp+.026f*washR.bp)+.19f*se*sb*(.5f*seaR.lp+.6f*seaR.bp);
    if(ra+ro>.001f){rainL.run(u,kr,1.3f);rainR.run(v,kr,1.3f);roofL.run(x,ko,1.1f);roofR.run(y,ko,1.1f);if(a.white()>.9993f){drop=.55f+.45f*b.white();dropPan=b.white();}drop*=.990f;dropA.run(u*drop,kd,.3f);dropB.run(v*drop,kd,.3f);
     L+=ra*.031f*rainL.bp+ro*.17f*roofL.bp+(ra+ro)*.10f*(1-dropPan)*dropA.bp;R+=ra*.031f*rainR.bp+ro*.17f*roofR.bp+(ra+ro)*.10f*(1+dropPan)*dropB.bp;}
    l[i]+=.32f*L;r[i]+=.32f*R;}
   if(drop<.02f)dropHz=1500+2600*(.5f+.5f*a.white());
  }
  float strength=clamp(1+gust*7,.62f,1.55f);
  birds.fill(l,r,BedAudio::Bird,.064f*s.birds*(1-.79f*s.night)*(1-.74f*s.rain),.93f,.69f);
  gulls.fill(l,r,BedAudio::Gull,.067f*s.gulls*(1-.56f*s.night),.98f,.66f);
  if(npcVoices)crowd.fill(l,r,BedAudio::Chatter,.099f*s.murmur*(1-.85f*s.panic),.98f,.72f);
  breeze.fill(l,r,BedAudio::Gust,.13f*w*strength,.68f+.49f*w,.73f);
  trees.fill(l,r,BedAudio::Leaf,.126f*le*strength,.84f+.25f*w,.79f);
  coast.fill(l,r,BedAudio::Surf,.17f*se,.9f+.12f*w,.62f);
  street.fill(l,r,BedAudio::Town,.079f*ci,.98f,.54f);
  rain.fill(l,r,BedAudio::Rain,.168f*ra+.054f*ro,.96f,.81f);
  fire.fill(l,r,BedAudio::Flame,s.flame*.89f,.88f+.13f*s.flame,.21f,s.firePan);
 }
};
// Read both old and new taps during a block to avoid jumping a delay head.
struct FacadePair {
 float history[16384],gain[2],low[2];int delay[2];U head;
 void add(float* l,float* r){
  float ranges[]={scene.wallL,scene.wallR};
  int next[2];float target[2];
  for(int j=0;j<2;j++){
   float d=ranges[j];next[j]=int(clamp(d*2*SR/343,144,16000));
   target[j]=d>0&&d<45?.24f/(1+d*.083f):0;
  }
  for(int i=0;i<N;i++,head++){
   history[head&16383]=.5f*(l[i]+r[i]);
   float u=float(i+1)/N;
   for(int j=0;j<2;j++){
    float a=history[(head-delay[j])&16383],b=history[(head-next[j])&16383];
    float bounce=hush(low[j],a+(b-a)*u,.43f)*hush(gain[j],target[j],.001f);
    (j?r:l)[i]+=bounce;
   }
  }
  delay[0]=next[0];delay[1]=next[1];
 }
};
static FacadePair facades;
// Broad, bounded tone correction before the linked lookahead limiter.
// Keep the sub bass and top octave close to unity. Corners at 170,
// 520, 1650 and 7400 Hz at 48 kHz. No gain pumping between hits.
struct Clarity {
 float bass,body,mid,edge;
 float process(float x){
  float box=hush(body,x,.0658f)-hush(bass,x,.022f);
  float detail=hush(edge,x,.6204f)-hush(mid,x,.1943f);
  return x-.36f*box+.47f*detail;
 }
};
static Clarity eqL,eqR;
#include "sound_response.inc"
static JetVoice jets[4];static Traffic cars[8];static Train trains[2];static Knock knocks[14];static Blast blasts[6];static bool blastOn[6];static Calling callers[3];static Echo echo;static Air air;static Hall hall;static Limiter limiter;static Svf muffL,muffR,floorL,floorR;
static float duck,muffle,level=1,rumbleGain;static Svf rumble;static Noise quake;static int blastCount;static V lastBlast;static int lastBlastAt;static int clockBlock;
#include "sound_fair.inc"
static void silence(){
 for(auto& x:fairTune)x={};fairMotor={};for(auto& x:shrieker)x={};
 response={};memset(BedAudio::previous,0,sizeof BedAudio::previous);
 BedAudio::layerSeed=0x94d1253u;
 for(auto& x:jets)x={};for(auto& x:cars)x={};for(auto& x:trains)x={};for(auto& x:knocks)x={};for(bool& x:blastOn)x=false;for(auto& x:callers)x={};memset((void*)&echo,0,sizeof echo);memset((void*)&hall,0,sizeof hall);scene={};duck=0;blastCount=0;memset(&facades,0,sizeof facades);air={};limiter={};eqL=eqR={};muffle=rumbleGain=0;
 muffL=muffR=floorL=floorR=rumble={};quake={};
}
static void boom(V at,float power,bool blocked=false){
 V d=at-view.eye;const float far=len(d);if(far>4200)return;if(blastCount&&clockBlock-lastBlastAt<9&&len(at-lastBlast)<5)return;lastBlastAt=clockBlock;lastBlast=at;
 int k=0;for(int i=0;i<6;i++){if(!blastOn[i]){k=i;break;}if(blasts[i].t>blasts[k].t)k=i;}
 blasts[k].start(at,far,power,blocked);blastOn[k]=true;++blastCount;
}
static void take(const Scene& s){
 scene=s;for(int i=0;i<s.tapN;i++){auto& t=s.taps[i];int k=0;for(int j=0;j<14;j++){if(!knocks[j].on){k=j;break;}if(knocks[j].t>knocks[k].t)k=j;}knocks[k].start(t);}
}
static void mix(int16_t* target);
}
