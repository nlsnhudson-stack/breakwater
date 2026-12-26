// Everything heard on the British map, mixed on the sound worker. The game
// thread sends a short list of what is about; this turns it into sound.
#include "sound_synth.inc"
struct Audible {int id,type;float p1,p2,inside,gain,pan,dist,pitch,gear,slip,aspect;};
struct Tap {int kind;float gain,pan,tone;};
struct Call {U id,seed;int kind;float gain,pan,dist,hz,size,push,slow;bool within;}; // one short cry from one person
enum TapKind {TapStone,TapSoft,TapWood,TapMetal,TapWater,TapLatch,TapHinge,TapTyre,TapBrick,TapGlass,TapAsphalt,tapKinds};
struct Scene {
 Audible jets[4],cars[8],trains[2];Tap taps[12];int tapN;Call calls[3];
 float city,leaves,sea,wind,rain,roof,birds,gulls,murmur,panic,night; // how much of each is about
 float size,decay,wet,muffle,volume,wallL,wallR,flame,firePan,roomTone;                                  // the place, and what stands between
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
 BedAudio::Layer turbine,cabin,slip,gearRush;
 void fill(const Audible& want,float* l,float* r){
  if(want.id!=now.id){if(jet.lvl>.0015f&&now.id){now.gain=0;}else{jet={};now=want;}}else now=want;
  if(!now.id||(!now.gain&&jet.lvl<.0002f)){jet.lvl=0;return;}
  static float x[N],y[N];memset(x,0,sizeof x);memset(y,0,sizeof y);jet.fill(x,y,now.type,now.p1,now.p2,now.inside,now.gain,now.pitch,N,now.id,now.gear,now.slip,now.aspect);
  float p=clamp(jet.n1,0,1.1f),q=jet.air*jet.air,level=jet.lvl,in=jet.in;
  for(int i=0;i<N;i++){x[i]*=.63f;y[i]*=.63f;}
  turbine.fill(x,y,BedAudio::Turbine,level*p*p*(.52f-.38f*in)*(1+.33f*jet.aspect),
    (.54f+.55f*p)*jet.note*(now.type==5?1.17f:now.type==7?.83f:1),.23f);
  if(now.id<=2){
   cabin.fill(x,y,BedAudio::Cab,level*in*(.29f*p+.15f*q),.74f+.28f*p,.52f);
   float flutter=clamp(1+jet.gust*5,.64f,1.42f);
   slip.fill(x,y,BedAudio::Slip,level*q*flutter*(.29f-.18f*in),.63f+.39f*jet.air,.71f,jet.side*.63f);
   gearRush.fill(x,y,BedAudio::Gust,level*q*jet.gear*.19f,.84f+.74f*jet.air,.64f);
  }
  far.add(x,y,l,r,now.pan,now.dist,N);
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
 BedAudio::Loop drive;Siren siren;Motor motor;Far far;Noise n;Svf tread,hiss;Audible now;float roll;
 void fill(const Audible& want,float* l,float* r){
  if(want.id!=now.id){if((motor.lvl>.0015f||siren.lvl>.0015f)&&now.id)now.gain=0;else{*this={};now=want;drive.pos=float((U(want.id)*7919u)%101003);motor.rpm=900;motor.n.s=U(want.id)*2654435761u|1u;motor.cyc.p=(want.id%31)/31.f;}}else now=want;
  if(!now.id||(!now.gain&&motor.lvl<.0002f&&siren.lvl<.0002f)){motor.lvl=siren.lvl=0;return;}
  static float x[N],y[N];memset(x,0,sizeof x);memset(y,0,sizeof y);
  if(now.type==2){siren.fill(x,y,now.gain*.30f,now.p1,now.pitch,now.p2);far.add(x,y,l,r,now.pan,now.dist*.35f,N);return;}
  const bool heavy=now.type;const float v=now.p1,top=heavy?6.f:8.5f;float gear=v;while(gear>top*1.3f)gear-=top*.8f; // up through the box
  const float rpm=(heavy?620.f:880.f)+gear/top*(heavy?1050.f:1900.f);motor.fill(x,y,rpm*now.pitch,now.p2,now.gain*(heavy?.23f:.103f),heavy?84.f:140.f+(now.id%7)*9,N);
  const float g=gOf(760+v*24),h=gOf(2900),loud=now.gain*mn(1,v*v*.0045f);if(!n.s)n.s=0x1d872b41u^U(now.id)*7919;
  for(int i=0;i<N;i++){hush(roll,loud,.0008f);tread.run(n.pink(),g,1.2f);hiss.run(n.white(),h,1.1f);const float s=roll*(.31f*tread.bp+.03f*hiss.bp)+motor.lvl*.61f*
    drive.next(heavy?BedAudio::Diesel:BedAudio::Drive,.57f+motor.rpm*.00023f);x[i]+=s;y[i]+=s;}
  far.add(x,y,l,r,now.pan,now.dist*.6f,N);
 }
};
struct Train {
 BedAudio::Loop track;
 Noise n;Svf roll,sing,body;Turn whine,whineB,squealA;Far far;Audible now;float lvl,way,speed,knock,screech,joint;int beat;
 void fill(const Audible& want,float* l,float* r){
  if(want.id!=now.id){if(lvl>.0015f&&now.id)now.gain=0;else{*this={};now=want;}}else now=want;
  if(!now.id||(!now.gain&&lvl<.0002f)){lvl=0;return;}if(!n.s)n.s=0x6b43a9b5u;
  static float x[N],y[N];const float slowing=speed-now.p1;const float brake=clamp(slowing*6,0,1)*clamp((9-now.p1)*.3f,0,1)*(now.p1>.4f);
  for(int at=0;at<N;at+=32){
   hush(speed,now.p1,.02f);const float v=speed,g=gOf((260+v*17)*now.pitch),k=gOf(1150+v*30),b=gOf(92);const float hz=(70+v*31)*now.pitch,loud=mn(1.1f,.10f+v*.045f);
   for(int i=at;i<at+32;i++){
    hush(lvl,now.gain,.0004f);way+=v*SEC;constexpr float joints[]={0,2.6f,13.4f,16.f,18.3f}; // wheel sets over the rail joints
    if(way>=joints[beat+1>4?4:beat+1]||way>=18.3f){knock=v>1?mn(1,.35f+v*.03f):0;if(++beat>3){beat=0;way=0;}}
    knock*=.9991f;hush(joint,knock,.033f);const float w=n.pink(),e=n.white();roll.run(w,g,1.f);sing.run(e,k,.35f);body.run(w*joint*joint*1.65f,b,.5f);
    const float power=clamp(v*.2f,0,1)*clamp((30-v)*.06f,.25f,1);const float tone=.030f*power*(sine.at(whine.step(hz))+.5f*sine.at(whineB.step(hz*2.02f)));
    hush(screech,brake,.0002f);const float cry=screech*.016f*sine.at(squealA.step(2320+260*sing.bp*4));
    const float s=lvl*(.34f*clamp(v*.12f,0,1)*track.next(BedAudio::Rail,clamp(.38f+.032f*v,.36f,1.55f)*now.pitch)+loud*(.52f*roll.bp+.055f*sing.bp)+1.09f*body.bp+.032f*joint*roll.hp+.059f*joint*sing.bp+tone+cry);x[i]=y[i]=s;}
  }
  far.add(x,y,l,r,now.pan,now.dist*.7f,N);
 }
};
// A shoe, a latch, a tyre: two quick knocks shaped by what was struck.
struct Knock {
 Noise n;Svf a,b,sole,grain;Turn low;int stepId;int t;Tap tap;float p,q,heelTime,soleLevel;bool on;
 void start(const Tap& v,U seed){*this={};tap=v;n.s=seed|1u;
  int base=v.kind==TapSoft?BedAudio::Grass0:v.kind==TapWood?BedAudio::Deck0:
   v.kind==TapMetal?BedAudio::Steel0:v.kind==TapWater?BedAudio::Wet0:BedAudio::Pave0;
  static int previous[tapKinds];
  int variant=int((seed>>9)%6);if(variant==previous[v.kind])variant=(variant+1)%6;
  previous[v.kind]=variant;stepId=base+variant;
  heelTime=.086f+.022f*n.white();soleLevel=.85f+.25f*n.white();pans(v.pan,p,q);on=true;}
 static float puffed(float s,float up,float fall){return s<0?0:s<up?s/up:powf(2.718f,-(s-up)/fall);}
 void fill(float* l,float* r){
  if(tap.kind<=TapWater||tap.kind>=TapBrick){
   // Heel, transfer of weight, sole dragging away. Surface ringing is
   // excited twice, while grit and grass continue to move underfoot.
   struct Surface {float body,damp,texture,scuff,grit,heel;};
   constexpr Surface surfaces[]={
    {420,.48f,3200,.23f,.17f,.42f},{185,1.35f,2400,.73f,.34f,.19f},
    {247,.16f,1350,.21f,.03f,.48f},{347,.098f,4100,.16f,.1f,.55f},
    {525,.55f,5300,.94f,.67f,.12f},{},{},{},
    {615,.46f,2100,.41f,.41f,.35f},{2180,.085f,6500,.35f,.64f,.26f},
    {350,.67f,2400,.32f,.26f,.41f}};
   auto& v=surfaces[tap.kind];float tone=tap.tone;
   float g=gOf(v.body*tone),h=gOf(v.texture*tone),j=gOf(130*tone),k=gOf(v.texture*.64f);
   for(int at=0;at<N;at+=16){
    float s=t/SR;if(s>.45f){on=false;return;}
    float hit=puffed(s,.002f,.014f),toe=puffed(s-heelTime/tone,.006f,.026f);
    float press=puffed(s,.006f,.033f),rub=soleLevel*puffed(s-.021f,heelTime/tone,.036f);
    for(int i=at;i<at+16;i++,t++){
     float w=n.white(),bump=hit+.74f*soleLevel*toe,chip=n.white();
     a.run(w*bump,g,v.damp);sole.run(w*press,j,.77f);
     b.run(w*(.29f*hit+v.scuff*rub),h,1.21f);
     grain.run(chip>.986f?w*rub:0,k,.16f);
     float y=tap.gain*(1.36f*a.bp*__builtin_sqrtf(v.damp)+.52f*b.bp+
       v.grit*1.7f*grain.bp+v.heel*(2*sole.bp+.62f*press*sine.at(low.step((82+65*hit)*tone))));
     float pos=t*(2.f/3)*tone;
     float shoe=pos<BedAudio::entries[stepId].frames?BedAudio::read(stepId,pos):0;
     y=y*(tap.kind==TapGlass?.69f:.36f)+tap.gain*shoe*(tap.kind==TapGlass?.32f:.81f);
     l[i]+=1.41f*p*y;r[i]+=1.41f*q*y;
    }
   }
   return;
  }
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
  if(note>=notes){if(roll01()>chance*.0042f)return false;phrase(gull,night);}
  float p,q;pans(pan,p,q);
  for(int i=0;i<N;i++){t+=SEC;if(t>length+wait){if(++note>=notes)return true;next();}if(t>length)continue;
   const float u=t/length,e=sinf(3.1416f*u)*(kind==4?1:mn(1,u*6));float hz=from+(to-from)*u;
   if(kind==1||kind==2)hz*=1+.026f*sinf(31*u)+.052f*u*(1-u);if(kind==5)hz=from+(to-from)*sinf(3.1416f*u);if(kind==0)hz*=1+.018f*sinf(t*170);
   const float f=a.step(hz);const float s=level*loud*e*(kind==5?.5f*voice.at(f)+.5f*sine.at(f):kind==3||kind==4?sine.at(f):sine.at(f)*(1+.3f*sine.at(f)));l[i]+=1.41f*p*s;r[i]+=1.41f*q*s;}
  return true;
 }
};
// A person's voice: a pulse of air at every opening of the throat, never two
// quite alike, with breath over it, through five resonances that move from one
// vowel to the next.
struct Mouth {float f1,f2,f3,voice,breath,lasts;}; // lasts 0 ends the word
struct Throat {
 Noise n;Svf f[5],air,top;float ph,open,wander,shake,hold,tilt,voiced,breathy,now[3];
 // hz: pitch, size: 1 for a man, more for shorter throats, push: how hard, 0 to 1.
 void fill(float* out,const Mouth& m,float hz,float size,float push,int count){
  const float to[]={m.f1,m.f2,m.f3};for(int k=0;k<3;k++){if(!now[k])now[k]=to[k];hush(now[k],to[k],.055f);}
  const float hzs[]={now[0]*size*(1+.10f*push),now[1]*size,now[2]*size,3450*size,4400*size},wide[]={110+90*push+420*mx(0,breathy-voiced),120,190,290,380};float g[5],k[5];
  for(int j=0;j<5;j++){g[j]=gOf(mn(hzs[j],15000));k[j]=wide[j]*size/hzs[j]+.012f;}
  const float quotient=.70f-.18f*push,soft=.11f+.42f*push,ga=gOf(4700*size),gt=gOf(2300);wander+=(n.white()-wander)*.035f;
  for(int i=0;i<count;i++){
   const float step=hz*(1+shake+.10f*wander)/SR;ph+=step;if(ph>=1){ph-=1;shake=.016f*n.white();hold=1+.09f*n.white();open=quotient*(1+.03f*n.white());}
   const float q=open>0?open:quotient,u=ph/q;float s=u<1?u*(2-3*u):0,d=(ph-q)/step;if(d>=-1&&d<0)s+=.5f*(1+d)*(1+d);else if(d>=0&&d<1)s-=.5f*(1-d)*(1-d);
   hush(voiced,m.voice,.0035f);hush(breathy,m.breath,.0030f);hush(tilt,s*hold,soft);
   const float w=n.white(),flow=u<1?1.f:.45f;float x=voiced*tilt+(breathy*(1-.55f*voiced*(1-flow))+.035f*voiced*flow)*w*.42f;air.run(w,ga,1.7f);
   for(int j=0;j<5;j++){f[j].run(x,g[j],k[j]);x=f[j].lp+(j>1?.5f*f[j].bp:0);}
   top.run(x,gt,1.2f);out[i]=.34f*(x+(.5f+2.2f*push)*top.bp+(.8f+2.4f*push)*top.hp)+.24f*breathy*air.bp;}
 }
};
// What frightened people nearby let out: mostly breath, now and then a word.
struct Calling {
 Throat throat;Far far;Svf chest,mouth;float breath;Call now;float t,word,lvl,start,up,fall,crest;int part;bool on;
 static constexpr int words=6;
 static const Mouth* script(int k){
  static const Mouth said[words][8]={
   {{560,1650,2600,0,.10f,.05f},{640,1750,2650,0,.55f,.13f},{720,1850,2750,0,1.f,.10f},{600,1500,2500,0,.0f,.10f},{560,1350,2450,0,.45f,.16f}},          // a sharp breath in, and out
   {{620,1500,2500,0,.7f,.11f},{500,1450,2450,0,.05f,.15f},{640,1500,2500,0,.6f,.12f},{500,1450,2450,0,.05f,.17f},{620,1450,2450,0,.5f,.14f}},              // out of breath
   {{600,1700,2600,0,.5f,.07f},{700,1800,2700,0,1.f,.09f},{560,1300,2500,.0f,.05f,.05f},{640,1150,2450,.70f,.12f,.10f},{520,1100,2400,.22f,.30f,.09f}},      // a gasp that catches
   {{560,1750,2500,0,.75f,.05f},{560,1800,2500,1.f,.07f,.15f},{420,2050,2600,.75f,.06f,.09f},{360,2150,2700,.2f,.2f,.06f}},                                // hey
   {{560,900,2450,.1f,.45f,.035f},{610,940,2450,1.f,.16f,.15f},{430,850,2350,.6f,.14f,.10f},{380,850,2300,.15f,.15f,.05f}},                               // oh
   {{700,1300,2500,0,.55f,.04f},{760,1280,2550,1.f,.10f,.11f},{620,1350,2500,.45f,.20f,.10f}}};                                                       // ah
  return said[k];
 }
 static float even(int k){static constexpr float by[words]={1.25f,1.45f,1.25f,.68f,.75f,.80f};return by[k];} // no word louder than another
 void begin(const Call& c){*this={};now=c;now.gain=c.gain;throat.n.s=c.seed*2654435761u|1u;on=true;for(int k=0;k<8&&script(c.kind)[k].lasts>0;k++)word+=script(c.kind)[k].lasts;word*=c.slow;
  auto u=[&]{return .5f+.5f*throat.n.white();};u();u();up=.18f+.22f*u();fall=.34f+.30f*u();crest=2.6f+2.6f*u();}
 void fill(const Call& want,float* outL,float* outR,float* inL,float* inR){
  if(want.id!=now.id&&want.gain>0&&!on)begin(want);else if(want.id==now.id){now.gain=want.gain;now.pan=want.pan;now.dist=want.dist;}else if(on)now.gain=0;
  if(!on)return;static float x[N];float *l=now.within?inL:outL,*r=now.within?inR:outR;const Mouth* m=script(now.kind);
  for(int at=0;at<N;at+=32){
   Mouth a={m[0].f1,m[0].f2,m[0].f3,0,0,0};if(part<8&&m[part].lasts>0)a=m[part];else {a=m[part>0?part-1:0];a.voice=a.breath=0;}
   const float u=mn(1,t/word),rise=mn(1,u*crest),bend=rise*(2-rise)*up-u*u*fall; // up quickly, then away
   const float push=now.push*(.55f+.45f*(1-u));
   if(now.kind<2){
    // Unvoiced air, with broad moving bands instead of pitched vowels.
    float g=gOf((730+500*rise)*now.size),h=gOf((1950+1050*(1-u))*now.size);
    for(int i=0;i<32;i++){
     float v=throat.n.white();
     chest.run(v,g,1.1f);mouth.run(v,h,1.45f);
     hush(breath,a.breath,breath<a.breath?.0014f:.0007f);
     x[at+i]=breath*(.26f*chest.bp+.10f*mouth.bp+.008f*v);
    }
   }else throat.fill(x+at,a,now.hz*(.88f+bend),now.size,push,32);
   t+=32*SEC;start+=32*SEC;if(part<8&&m[part].lasts>0&&start>=m[part].lasts*now.slow){start=0;++part;}}
  const float loud=now.gain*even(now.kind)/(.45f+.55f*now.size*now.size);for(int i=0;i<N;i++){hush(lvl,loud,.002f);x[i]*=lvl;}
  far.add(x,x,l,r,now.pan,now.dist*3.5f,N);if(t>word+.12f||(!now.gain&&lvl<.0002f&&t>.05f))on=false;
 }
};
// A street full of people too far off to make out. Frightened, they lose their
// voices and only the breath and bustle of it is left.
struct Talker {
 Throat throat;Noise n;Svf dull;Mouth m;float base,size,pitch,t,length,gap,pan,env,far,ease;int left;
 void say(){
  auto u=[&]{return .5f+.5f*n.white();};t=0;length=.09f+.13f*u();gap=u()<.13f?.35f+1.2f*u():.015f+.05f*u();
  if(--left<0){left=5+int(u()*14);const bool low=u()<.5f;base=(low?104:182)*(.88f+.28f*u());size=low?1.f:1.15f;pan=u()*1.7f-.85f;far=.35f+.65f*u();gap+=.4f+1.5f*u();}
  m={300+380*u(),850+1250*u(),2350+350*u(),1,.18f,0};pitch=base*(.93f+.20f*u());
 }
 void fill(float* l,float* r,float talk,float panic,U seed){
  if(!n.s){n.s=seed*2654435761u|1u;throat.n.s=seed*7919u|1u;say();}if(talk+panic<.0005f&&env<.0003f)return;float p,q,x[32];pans(pan,p,q);const float g=gOf(1150);
  for(int at=0;at<N;at+=32){hush(ease,panic/(talk+panic+.0001f),.004f);t+=32*SEC*(1+.35f*ease);if(t>length+gap)say();const float u=t/length,to=u<1?(talk+panic)*far*sinf(3.1416f*u):0;
   Mouth now=m;now.voice=1-.74f*ease;now.breath=.18f+.38f*ease;
   if(ease>.6f){now.f1=630;now.f2=1280;now.f3=2750;}throat.fill(x,now,pitch*(1.05f+.69f*ease-(.12f+.28f*ease)*mn(1,u)),size,.12f,32);
   for(int i=0;i<32;i++){hush(env,to,.003f);dull.run(x[i],g,1.3f);const float y=env*dull.lp*(1-.44f*ease);l[at+i]+=1.41f*p*y;r[at+i]+=1.41f*q*y;}}
 }
};
struct Echo { // a voice in a street comes back off the fronts opposite
 float held[4096];Svf a,b;int at;float much;
 void fill(float* l,float* r,float wet){const float g=gOf(2300);for(int i=0;i<N;i++){hush(much,mn(.34f,wet*2.4f),.0002f);held[at&4095]=l[i]+r[i];a.run(held[(at-1390)&4095],g,1.41f);b.run(held[(at-2570)&4095],g,1.41f);++at;l[i]+=much*(.62f*a.lp+.18f*b.lp);r[i]+=much*(.12f*a.lp+.48f*b.lp);}}
};
struct Air { // wind, leaves, sea, rain and the hum of a town
 BedAudio::Layer breeze,trees,coast,street,rain,roof,room,fire;
 void interior(float* l,float* r,const Scene& s){
  room.fill(l,r,BedAudio::Hum,.045f*s.roomTone,.94f,.36f);
  roof.fill(l,r,BedAudio::Roof,.26f*s.roof,.91f,.78f);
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
     L+=ra*.050f*rainL.bp+ro*.17f*roofL.bp+(ra+ro)*.10f*(1-dropPan)*dropA.bp;R+=ra*.050f*rainR.bp+ro*.17f*roofR.bp+(ra+ro)*.10f*(1+dropPan)*dropB.bp;}
    l[i]+=.49f*L;r[i]+=.49f*R;}
   if(drop<.02f)dropHz=1500+2600*(.5f+.5f*a.white());
  }
  float strength=clamp(1+gust*7,.62f,1.55f);
  breeze.fill(l,r,BedAudio::Gust,.18f*w*strength,.68f+.49f*w,.73f);
  trees.fill(l,r,BedAudio::Leaf,.19f*le*strength,.84f+.25f*w,.79f);
  coast.fill(l,r,BedAudio::Surf,.17f*se,.9f+.12f*w,.62f);
  street.fill(l,r,BedAudio::Town,.079f*ci,.98f,.54f);
  rain.fill(l,r,BedAudio::Rain,.125f*ra+.054f*ro,.96f,.81f);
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
static JetVoice jets[4];static Traffic cars[8];static Train trains[2];static Knock knocks[14];static Blast blasts[6];static bool blastOn[6];static Singer singers[4];static Talker talkers[7];static Calling callers[3];static Echo echo;static Air air;static Hall hall;static Limiter limiter;static Svf muffL,muffR,floorL,floorR;
static float duck,muffle,level=1,rumbleGain;static Svf rumble;static Noise quake;static bool ready;static int blastCount;static V lastBlast;static int lastBlastAt;static int clockBlock;
static void silence(){
 BedAudio::layerSeed=0x94d1253u;
 for(auto& x:jets)x={};for(auto& x:cars)x={};for(auto& x:trains)x={};for(auto& x:knocks)x={};for(bool& x:blastOn)x=false;for(auto& x:singers)x={};for(auto& x:talkers)x={};for(auto& x:callers)x={};memset((void*)&echo,0,sizeof echo);memset((void*)&hall,0,sizeof hall);scene={};duck=0;blastCount=0;memset(&facades,0,sizeof facades);air={};limiter={};muffle=rumbleGain=0;
 muffL=muffR=floorL=floorR=rumble={};quake={};
}
static void boom(V at,float power,bool blocked=false){
 V d=at-view.eye;const float far=len(d);if(far>4200)return;if(blastCount&&clockBlock-lastBlastAt<9&&len(at-lastBlast)<5)return;lastBlastAt=clockBlock;lastBlast=at;
 int k=0;for(int i=0;i<6;i++){if(!blastOn[i]){k=i;break;}if(blasts[i].t>blasts[k].t)k=i;}
 blasts[k].start(at,far,power,blocked);blastOn[k]=true;++blastCount;
}
static void take(const Scene& s){
 scene=s;for(int i=0;i<s.tapN;i++){auto& t=s.taps[i];int k=0;for(int j=0;j<14;j++){if(!knocks[j].on){k=j;break;}if(knocks[j].t>knocks[k].t)k=j;}knocks[k].start(t,rng+i*977u);roll();}
}
static void mix(int16_t* target);
}
