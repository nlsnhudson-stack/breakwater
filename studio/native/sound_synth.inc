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
static constexpr JetType jets[8]={{0},{123,22,.045f,.03f,.30f,620,0,.9f},{87,36,.04f,.07f,.32f,480,0,1.f},{},{},
 {165,24,.03f,.05f,.50f,430,.5f,1.25f},{108,31,.025f,.03f,.52f,360,.4f,1.15f},{48,24,.045f,.10f,.36f,300,0,.8f}};
struct Jet {
 Noise n,o;Svf ventR;Turn shaftA,shaftB,bladeA,bladeB;Svf roarL,roarR,core,whirl,layerL,layerR,vent,shellL,shellR,floorL,floorR;
 float n1,air,in,lvl,flut,note,wide;
 void fill(float* l,float* r,int type,float rpm,float speed,float inside,float gain,float pitch,int count){
  if(!note)note=1;const JetType& t=jets[type];if(!n.s){n.s=0x51f3a7c1u;o.s=0xa3c59ac3u;}
  // Nothing is set at a block edge: coefficients every 32 samples from smoothed controls.
  for(int at=0;at<count;at+=32){
   n1+=(rpm-n1)*(rpm>n1?.0009f:.0006f);air+=(clamp(speed/170,0,1.3f)-air)*.004f;in+=(inside-in)*.006f;lvl+=(gain-lvl)*.006f;
   float p=clamp(n1,0,1.1f),jet=p*p*p,q=air*air;
   note+=(pitch-note)*.02f;float hz=note*t.shaft*(.22f+.78f*p),bpf=mn(hz*t.blades,9000);
   float gr=gOf(t.roarHz*(.55f+.6f*p)),gc=gOf(170+190*p),gl=gOf(700+1500*air),gv=gOf(2600),gb=gOf(bpf);
   float open=1-in,gs=gOf(17000*open*open+1500),gf=gOf(48+42*in);
   float fan=t.fan*p*(.35f+.65f*open)*(open>.5f?1:.35f+1.3f*open),buzz=t.buzz*clamp((p-.72f)*4,0,1)*(1-.45f*in);
   float roar=t.roar*jet*(1-.62f*in),rumble=.16f*(.15f+p)*(1-.35f*in),skin=(.10f+.26f*in)*t.hull*q,duct=(.040f+.055f*q)*in;
   for(int i=at;i<at+32;i++){
    float a=n.pink(),b=o.pink(),m=.7f*(a+b),c=n.white(),e=o.white();
    roarL.run(a+.25f*b,gr,1.3f);roarR.run(b+.25f*a,gr,1.3f);core.run(m,gc,1.5f);
    layerL.run(a,gl,1.4f);layerR.run(b,gl,1.4f);vent.run(c,gv,1.8f);ventR.run(e,gv,1.8f);whirl.run(c,gb,.6f);
    float x1=.45f*roarL.lp+.8f*roarL.bp,x2=.45f*roarR.lp+.8f*roarR.bp;
    x1+=t.crackle*jet*mx(0,x1)*x1*3;x2+=t.crackle*jet*mx(0,x2)*x2*3;
    float s1=saw[0].at(shaftA.step(hz)),s2=saw[1].at(shaftB.step(hz*1.0031f));
    float f1=sine.at(bladeA.step(bpf)),f2=sine.at(bladeB.step(bpf*1.0031f));
    flut+=(c-flut)*.0008f;float am=1+flut*9;
    float mid=rumble*core.bp+.9f*fan*whirl.bp;
    wide+=(c-wide)*.35f;const float wing=.05f*in*q*(c-wide);float L=mid+wing+roar*x1+buzz*(s1+.35f*s2)+fan*am*(f1+.3f*f2)+skin*layerL.lp;
    float R=mid-wing+roar*x2+buzz*(s2+.35f*s1)+fan*am*(f2+.3f*f1)+skin*layerR.lp;
    shellL.run(L,gs,1.3f);shellR.run(R,gs,1.3f);
    float hL=shellL.lp+.22f*in*(L-shellL.lp),hR=shellR.lp+.22f*in*(R-shellR.lp);
    floorL.run(hL,gf,1.41f);floorR.run(hR,gf,1.41f);
    l[i]+=lvl*(floorL.hp+duct*(vent.bp+.5f*vent.hp));r[i]+=lvl*(floorR.hp+duct*(ventR.bp+.5f*ventR.hp)); // air from the vents comes from inside
   }}}
};
struct Blast {
 Noise n;Svf crack,body,tail,airA,floor;Turn sub;int t,wait;float near,amp,left,right,dist;
 void start(float d,float power,float pan){*this={};n.s=0x9e3779b9u^U(d*77+1);wait=int(SR*d/343);dist=d;near=1/(1+d/45);amp=power/(1+d*.012f);left=__builtin_sqrtf(.5f-.4f*pan);right=__builtin_sqrtf(.5f+.4f*pan);t=0;}
 static float env(float s,float up,float fall){return s<0?0:s<up?s/up:expo(-(s-up)/fall);}
 static float expo(float x){return x<-14?0:powf(2.7182818f,x);}
 bool fill(float* l,float* r,int count){
  float ga=gOf(mx(700,19000/(1+dist/70)));
  for(int at=0;at<count;at+=16){
   if(wait>=16){wait-=16;continue;}
   float s=t/SR;if(s>4.5f)return false;
   float eC=near*env(s,.0004f,.010f),eB=env(s,.003f,.16f),eS=env(s,.006f,.30f),eT=env(s-.03f,.09f,.75f)+.5f*env(s-.31f,.05f,.5f)+.35f*env(s-.62f,.08f,.8f);
   float gb=gOf(110+2600*expo(-s/.06f)),gt=gOf(120+500*expo(-s/.6f)),f=34+46*expo(-s/.08f);
   for(int i=at;i<at+16;i++,t++){
    float w=n.white(),p=n.pink();
    crack.run(w,.18f,1.2f);body.run(p,gb,1.1f);tail.run(p,gt,1.2f);
    float y=2.6f*eC*crack.hp+3.2f*eB*(.5f*body.lp+body.bp)+.75f*eS*sine.at(sub.step(f))+1.9f*eT*(.4f*tail.lp+tail.bp);
    y=y*1.5f;y=y/__builtin_sqrtf(1+.55f*y*y);
    floor.run(y,.00196f,1.41f);airA.run(floor.hp,ga,1.41f);l[i]+=amp*left*airA.lp;r[i]+=amp*right*airA.lp;
   }}
  return true;}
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
