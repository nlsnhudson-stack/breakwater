// The voices of the British map, all worked out as they play: jets, explosions,
// motors, rooms and a limiter. Nothing here is a recording, nothing can alias,
// and nothing is ever set in one jump, so there is nothing to click.
namespace Synth {
constexpr float SR=48000,PI=3.14159265f;
static float gOf(float hz){return tanf(PI*clamp(hz,10,20000)/SR);}
struct Svf {float s1,s2,lp,bp,hp;
 void run(float x,float g,float k){hp=(x-(k+g)*s1-s2)/(1+g*(g+k));float v=g*hp;bp=v+s1;s1=bp+v;v=g*bp;lp=v+s2;s2=lp+v;}};
struct Noise {U s;float a,b,c;
 float white(){s^=s<<13;s^=s>>17;s^=s<<5;return float(s>>8)*(1.f/8388608.f)-1;}
 float pink(){float w=white();a=.99765f*a+w*.0990460f;b=.963f*b+w*.2965164f;c=.57f*c+w*1.0526913f;return .22f*(a+b+c+w*.1848f);}};
// One period, only the harmonics asked for, so it cannot alias while harmonic*hz<24000.
struct Table {float w[2049];
 void add(int h,float amp,float ph){for(int i=0;i<2049;i++)w[i]+=amp*sinf(6.2831853f*(float((h*i)&2047)/2048+ph));}
 void level(float rms){double e=0;for(int i=0;i<2048;i++)e+=w[i]*w[i];float g=rms/__builtin_sqrtf(float(e/2048)+1e-12f);for(float&x:w)x*=g;}
 float at(float p)const{float x=p*2048;int i=int(x);return w[i]+(x-i)*(w[i+1]-w[i]);}};
struct Turn {float p;float step(float hz){p+=hz/SR;p-=int(p);return p;}};
static Table sine,saw[3],crank4[2],voice,horn;
static Noise build={0x7135a9u};
static void prepare(){
 sine.add(1,1,0);
 for(int h=1;h<13;h++)horn.add(h,(h==2||h==3?1.15f:1.f)/(1+.32f*h),h*.17f);horn.level(.33f);
 for(auto& t:saw){for(int h=3;h<27;h++)t.add(h,(.35f+.65f*ab(build.white()))/(1+.07f*h),build.white());t.level(.33f);}
 for(int h=1;h<36;h++)voice.add(h,1.f/(1+h*.55f),build.white()*.1f);voice.level(.33f);
 // Four strokes per two turns, never quite equal; [0] shut throttle, [1] open.
 for(int k=0;k<2;k++){for(int h=1;h<49;h++){float roll=k?1/(1+h*h*.0016f):1/(1+h*h*.011f);crank4[k].add(h,(h%4?.10f:1.f)*roll,h*.02f+.08f*build.white());}crank4[k].level(.33f);}
}
struct JetType {float shaft,blades,fan,buzz,roar,roarHz,crackle,hull;};
//               N1 rev/s blades fan  buzz roar  Hz crackle cabin noise
static constexpr JetType jets[8]={{0},{123,22,.045f,.03f,.30f,620,0,.9f},{87,36,.04f,.07f,.32f,480,0,1.f},
 {73,30,.043f,.08f,.38f,415,.05f,1.14f},{68,26,.04f,.09f,.41f,385,.12f,1.2f},
 {165,24,.03f,.05f,.50f,430,.5f,1.25f},{108,31,.025f,.03f,.52f,360,.4f,1.15f},{48,24,.045f,.10f,.36f,300,0,.8f}};
struct Jet {
 Noise n,o;Svf ventR;Turn shaftA,shaftB,bladeA,bladeB;Svf roarL,roarR,core,whirl,layerL,layerR,vent,shellL,shellR,floorL,floorR;
 float n1,air,in,lvl,flut,note;
 Noise weather;Svf buffet,frame,edgeL,edgeR,gearBay,combustor;
 Turn compressor,spool,caseA,caseB;
 float gust,eddy,load,gear,side,aspect,beating;
 Turn shaftOrder,auxFan;Svf bypass;
 void fill(float* l,float* r,int type,float rpm,float speed,float inside,float gain,float pitch,int count,int id,float gearGoal,float slip,float facing){
  if(!note)note=1;const JetType& t=jets[type];if(!n.s){n.s=(0x51f3a7c1u^U(id)*2654435761u)|1u;
   o.s=(0xa3c59ac3u^U(id)*7919u)|1u;weather.s=n.s^0x88448220u;
   caseB.p=(id%13)*.071f;in=inside;air=clamp(speed/170,0,1.3f);n1=load=rpm;}
  // Nothing is set at a block edge: coefficients every 32 samples from smoothed controls.
  for(int at=0;at<count;at+=32){
   n1+=(rpm-n1)*(rpm>n1?.0038f:.0027f);air+=(clamp(speed/170,0,1.3f)-air)*.004f;in+=(inside-in)*.006f;lvl+=(gain-lvl)*.006f;
   float p=clamp(n1,0,1.1f),jet=p*p*p,q=air*air;
   load+=(rpm-load)*.009f;side+=(slip-side)*.013f;gear+=(gearGoal-gear)*.009f;
   aspect+=(facing-aspect)*.01f;
   gust+=(weather.white()-gust)*.0014f;eddy+=(weather.white()-eddy)*.009f;
   beating+=(weather.white()-beating)*.0007f;
   float gusts=clamp(1+gust*6+eddy*1.3f,.55f,1.6f);
   float order=type==5?3:type==6?4:type==7?5:2;
   float gfan=gOf(note*(type==5?1780:type==7?370:680)*(.38f+.68f*p));
   float wash=q*gusts*(1+.45f*ab(side));
   float gfuselage=gOf(72+47*air+32*gear),gframe=gOf(type==7?49:type==5?133:86);
   float gedge=gOf(1240+air*2100+430*side),ggear=gOf(300+350*air),gfire=gOf(72+73*load);
   note+=(pitch-note)*.02f;float hz=note*t.shaft*(.22f+.78f*p),bpf=mn(hz*t.blades,9000);
   float gr=gOf(t.roarHz*(.55f+.6f*p)),gc=gOf(170+190*p),gl=gOf(700+1500*air),gv=gOf(2600),gb=gOf(bpf);
   float open=1-in,gs=gOf(15700*open*open+2300),gf=gOf(38+11*in);
   float fan=t.fan*p*(.23f+.58f*open)*(1-.52f*aspect);
   float buzz=t.buzz*clamp((p-.48f)*2,0,1)*(1-.45f*in);
   float spread=type==5?0:clamp(.003f+.049f*beating,.0005f,.006f);
   float hot=note*(320+load*(type==5?1580:840));
   float whistleGain=(.007f+.014f*load)*(1-.55f*in)*(1-.4f*aspect);
   float thrust=(.13f+.24f*jet)*(1+.44f*aspect);
   float roar=t.roar*jet*(1-.60f*in)*(1+.53f*aspect),rumble=.18f*(.15f+p);
   float skin=(.076f+.057f*in)*t.hull*wash,duct=(.015f+.011f*q)*in;
   for(int i=at;i<at+32;i++){
    float a=n.pink(),b=o.pink(),m=.7f*(a+b),c=n.white(),e=o.white();
    roarL.run(a+.25f*b,gr,1.3f);roarR.run(b+.25f*a,gr,1.3f);core.run(m,gc,1.5f);
    layerL.run(a,gl,1.4f);layerR.run(b,gl,1.4f);vent.run(c,gv,1.8f);ventR.run(e,gv,1.8f);whirl.run(c,gb,.6f);
    float x1=.45f*roarL.lp+.8f*roarL.bp,x2=.45f*roarR.lp+.8f*roarR.bp;
    x1+=t.crackle*jet*mx(0,x1)*x1*3;x2+=t.crackle*jet*mx(0,x2)*x2*3;
    float s1=saw[0].at(shaftA.step(hz)),s2=saw[1].at(shaftB.step(hz*(1+spread)));
    float f1=sine.at(bladeA.step(bpf)),f2=sine.at(bladeB.step(bpf*(1+spread)));
    flut+=(c-flut)*.0008f;float am=1+flut*9;
    // Exhaust pulses, shaft orders conducted through the mounts, and
    // compressor whine have distinct response times and directionality.
    float phase=caseA.step(hz),twin=caseB.step(hz*(1+spread));
    float shafts=sine.at(phase)+(type==5?0:.72f*sine.at(twin));
    float turbine=sine.at(compressor.step(hot))+.37f*sine.at(spool.step(hot*1.973f));
    combustor.run(m*(1+.15f*shafts),gfire,.91f);
    float mid=rumble*core.bp+.8f*fan*whirl.bp+thrust*p*combustor.bp
              +p*(.017f+.015f*in)*shafts+whistleGain*load*turbine;
    // The gearbox order moves with shaft speed, the bypass duct
    // resonance stays broad. The fighter canopy transmits more whine.
    float gearbox=sine.at(shaftOrder.step(order*hz*(1+.006f*eddy)));
    float beat=sine.at(auxFan.step((order+1)*hz*(1+spread)));
    bypass.run(m*(1+.28f*gearbox),gfan,.53f);
    mid+=p*((type==5?.038f:.014f)*gearbox+.009f*beat
         +(type==7?.15f:type==5?.085f:.11f)*bypass.bp);
    float windL=0,windR=0;
    if(id<=2){
     buffet.run(m,gfuselage,.89f);frame.run(m,gframe,.43f);
     gearBay.run(a-b,ggear,.78f);
     edgeL.run(c,gedge,.92f);edgeR.run(e,gedge,.92f);
     float buff=wash*((type==5?.115f:.157f)*buffet.bp+in*(type==7?.137f:.058f)*frame.bp+gear*.17f*gearBay.bp);
     float slipstream=wash*(.069f-(type==5?.018f:.044f)*in);
     windL=buff+slipstream*(1-.52f*side)*edgeL.bp;
     windR=buff+slipstream*(1+.52f*side)*edgeR.bp;
    }
    float L=mid+windL+roar*x1+buzz*(s1+.35f*s2)+fan*am*(f1+.3f*f2)+skin*layerL.lp;
    float R=mid+windR+roar*x2+buzz*(s2+.35f*s1)+fan*am*(f2+.3f*f1)+skin*layerR.lp;
    shellL.run(L,gs,1.3f);shellR.run(R,gs,1.3f);
    float hL=shellL.lp+.29f*in*(L-shellL.lp),hR=shellR.lp+.29f*in*(R-shellR.lp);
    floorL.run(hL,gf,1.41f);floorR.run(hR,gf,1.41f);
    l[i]+=lvl*(floorL.hp+duct*(vent.bp+.5f*vent.hp));r[i]+=lvl*(floorR.hp+duct*(ventR.bp+.5f*ventR.hp)); // air from the vents comes from inside
   }}}
};
struct Blast {
 V origin;Svf airA;Turn sub;float scatterL,scatterR;
 int t,wait,clip;float power,rate,left,right,loud;bool blocked;
 void start(V pos,float d,float strength,bool wall){
  *this={};origin=pos;blocked=wall;wait=int(SR*d/343);power=strength;
  clip=BedAudio::choose(BedAudio::Blast0);
  rate=clamp(1.16f-.23f*power+.10f*(roll()-.5f),.67f,1.22f)*(2.f/3);
  power*=.95f+.1f*roll();
 }
 bool fill(float* l,float* r,int count){
  if(wait>=count){wait-=count;return true;}
  V delta=origin-view.eye;float d=mx(.5f,len(delta));
  float pan=clamp(dot(delta,view.right)/d,-1,1);
  float a=__builtin_sqrtf(.5f-.42f*pan),b=__builtin_sqrtf(.5f+.42f*pan);
  float gain=(blocked?.78f:1.46f)*power/(1+.006f*d);
  if(!t){left=a;right=b;loud=gain;}
  const float ga=gOf(blocked?970:mx(520,18500/(1+d/65)));
  // As the wave travels, the high crack falls away faster than the low report.
  // Read two late arrivals from the same bank, without allocating delay buffers.
  float range=clamp(d/280,0,1);
  float spread=(blocked?.048f:.105f)*(.6f+.4f*power);
  float lagL=(.074f+.095f*range+.018f*pan)*SR;
  float lagR=(.112f+.145f*range-.018f*pan)*SR;
  float tone=blocked?.084f:.32f-.21f*range;
  // One pressure front with a short, size-dependent bass component.
  for(int i=wait;i<count;i++,t++){
   float u=t/SR;
   if(t*rate>=BedAudio::entries[clip].frames)return false;
   float body=0;
   if(u<.68f){
    float tail=1-u/.68f;
    body=.22f*mn(1,u*160)*tail*tail*tail*sine.at(sub.step(58-21*power+43*tail*tail*tail));
   }
   float direct=BedAudio::read(clip,t*rate);
   airA.run(direct+body*.64f,ga,1.41f);
   scatterL+=tone*((t>lagL?BedAudio::read(clip,(t-lagL)*rate):0)-scatterL);
   scatterR+=tone*((t>lagR?BedAudio::read(clip,(t-lagR)*rate):0)-scatterR);
   left+=(a-left)*.003f;right+=(b-right)*.003f;loud+=(gain-loud)*.002f;
   l[i]+=loud*left*(airA.lp+spread*scatterL);r[i]+=loud*right*(airA.lp+spread*scatterR);
  }
  wait=0;return true;}
};
struct Motor {
 Noise n;Turn cyc;Svf pipe,intake,out;float rpm,load,lvl;
 void fill(float* l,float* r,float wantRpm,float throttle,float gain,float pipeHz,int count){
  if(!n.s)n.s=0x3c6ef372u;
  for(int at=0;at<count;at+=16){
   rpm+=(wantRpm-rpm)*.006f;load+=(throttle-load)*.01f;lvl+=(gain-lvl)*.005f;
   float cycle=rpm/120,gp=gOf(pipeHz),gi=gOf(500+rpm*.22f),go=gOf(900+rpm*.55f+2600*load);
   for(int i=at;i<at+16;i++){
    float p=cyc.step(cycle*(1+.004f*n.white())),a=crank4[0].at(p),b=crank4[1].at(p),e=a+(b-a)*load;
    float w=n.pink();pipe.run(e+.25f*w*mx(0,e),gp,.5f);intake.run(w*(.4f+mx(0,b)),gi,.9f);
    out.run(e*(.45f+.4f*load)+.5f*pipe.bp+intake.bp*(.10f+.5f*load),go,1.1f);
    float y=lvl*out.lp;l[i]+=y;r[i]+=y;
   }}}
};
// Eight lines, lossless mix, treble dies first. size .15 cabin, .4 room, 1 hangar, street slap 1.
struct Hall {
 static constexpr int len[8]={1433,1601,1867,2053,2251,2399,2617,2879};
 float d[8][2880],lp[8];int p[8];float mix;
 void add(const float* sl,const float* sr,float* l,float* r,float size,float rt,float damp,float wet,int count){
  int n[8];float g[8];for(int k=0;k<8;k++){n[k]=mx(32,int(len[k]*size));g[k]=powf(.001f,n[k]/(SR*rt));if(p[k]>=n[k])p[k]=0;}
  for(int i=0;i<count;i++){float v[8],s=0;
   for(int k=0;k<8;k++){lp[k]+=(d[k][p[k]]-lp[k])*damp;v[k]=lp[k]*g[k];s+=v[k];}
   s*=.25f; // Householder
   for(int k=0;k<8;k++){d[k][p[k]]=v[k]-s+((k&1)?sr[i]:sl[i])*(k&2?-.35f:.35f);if(++p[k]>=n[k])p[k]=0;}
   mix+=(wet-mix)*.0004f;l[i]+=mix*(v[0]-v[2]+v[4]-v[6]);r[i]+=mix*(v[1]-v[3]+v[5]-v[7]);}}
};
// 96 samples (2 ms) late. No sample can pass the ceiling and nothing below it is touched.
struct Limiter {
 float dl[128],dr[128],need[8],avg[6],held,g;U at;
 void chunk(float* l,float* r){ // 16 frames
  if(!held){held=g=1;for(float&x:need)x=1;for(float&x:avg)x=1;}
  constexpr float C=.89f;float pk=0;for(int i=0;i<16;i++)pk=mx(pk,mx(ab(l[i]),ab(r[i])));
  need[at&7]=pk>C?C/pk:1;float m=1;for(U k=0;k<7;k++)m=mn(m,need[(at-k)&7]);
  held=m<held?m:held+(m-held)*.0028f;avg[at%6]=held;float t=0;for(float x:avg)t+=x*(1.f/6);
  U in=(at&7)*16,out=((at-6)&7)*16;float s=(t-g)/16;
  for(int i=0;i<16;i++){float a=l[i],b=r[i];g+=s;l[i]=g*dl[out+i];r[i]=g*dr[out+i];dl[in+i]=a;dr[in+i]=b;}
  g=t;++at;}
};
}
