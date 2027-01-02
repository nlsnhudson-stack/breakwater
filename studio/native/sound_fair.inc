// What a theme park sounds like: a tune from each ride, played by an organ, a squeeze-box, a
// banjo or a box of lights, a band that marches, the hum of a motor, and people on the
// way down. The tunes are worked out note by note here; two are old ones nobody owns
// (Drunken Sailor and Oh! Susanna) and the rest were written for this. Part of World3.
struct Tone {signed char up;unsigned char long_;}; // half steps above the key, and how many sixteenths
struct Song {const Tone* tone;int tones;const signed char* chord;int bars,bar;float tempo,key;int voice;bool minor,drums;};
constexpr signed char Rest_=-99;
static constexpr Tone waltz_[]={{0,4},{4,4},{7,4},{12,8},{11,4},{9,8},{7,4},{4,12},{2,4},{5,4},{9,4},{14,8},{12,4},{11,8},{9,4},{7,12},{0,4},{4,4},{7,4},{12,8},{14,4},{16,8},{12,4},{9,12},{17,4},{16,4},{14,4},{12,4},{11,4},{9,4},{7,4},{5,4},{2,4},{0,12}};
static constexpr signed char waltzC[]={0,0,5,0,7,7,7,7,0,0,0,5,5,0,7,0};
static constexpr Tone shanty_[]={{7,2},{7,1},{7,1},{7,2},{7,2},{7,2},{0,2},{3,2},{7,2},{5,2},{5,1},{5,1},{5,2},{5,2},{5,2},{-2,2},{2,2},{5,2},{7,2},{7,1},{7,1},{7,2},{7,2},{7,2},{9,2},{10,2},{12,2},{10,2},{7,2},{5,2},{2,2},{0,4},{0,4},
 {7,4},{7,3},{7,1},{7,2},{0,2},{3,2},{7,2},{5,4},{5,3},{5,1},{5,2},{-2,2},{2,2},{5,2},{7,4},{7,3},{7,1},{7,2},{9,2},{10,2},{12,2},{10,2},{7,2},{5,2},{2,2},{0,4},{0,4}};
static constexpr signed char shantyC[]={0,0,-2,-2,0,0,-2,0,0,0,-2,-2,0,0,-2,0};
static constexpr Tone susanna_[]={{4,2},{7,2},{7,3},{9,1},{7,2},{4,2},{0,3},{2,1},{4,2},{4,2},{2,2},{0,2},{2,6},{0,1},{2,1},{4,2},{7,2},{7,3},{9,1},{7,2},{4,2},{0,3},{2,1},{4,2},{4,2},{2,2},{2,2},{0,8},
 {5,4},{5,4},{9,2},{9,4},{9,2},{7,2},{7,2},{4,2},{0,2},{2,6},{0,1},{2,1},{4,2},{7,2},{7,3},{9,1},{7,2},{4,2},{0,3},{2,1},{4,2},{4,2},{2,2},{2,2},{0,6},{0,1},{2,1}};
static constexpr signed char susannaC[]={0,0,0,7,0,0,7,0,5,5,0,7,0,0,7,0};
static constexpr Tone orbit_[]={{0,2},{7,2},{12,2},{7,2},{15,2},{12,2},{7,2},{3,2},{-4,2},{3,2},{8,2},{3,2},{12,2},{8,2},{3,2},{0,2},{3,2},{10,2},{15,2},{10,2},{19,2},{15,2},{10,2},{7,2},{-2,2},{5,2},{10,2},{5,2},{14,2},{10,2},{17,2},{14,2}};
static constexpr signed char orbitC[]={0,-4,3,-2};
static constexpr Tone polka_[]={{7,2},{12,2},{12,1},{14,1},{16,2},{12,2},{7,2},{4,4},{5,2},{9,2},{9,1},{11,1},{12,2},{9,2},{5,2},{9,4},{7,2},{11,2},{11,1},{12,1},{14,2},{11,2},{7,2},{11,4},{12,2},{16,2},{14,2},{11,2},{12,4},{Rest_,4},
 {16,2},{16,1},{14,1},{12,2},{9,2},{14,2},{14,1},{12,1},{11,2},{7,2},{12,2},{9,2},{5,2},{9,2},{7,4},{Rest_,4},{16,2},{16,1},{14,1},{12,2},{9,2},{14,2},{14,1},{12,1},{11,2},{7,2},{9,2},{11,2},{12,2},{14,2},{12,4},{Rest_,4}};
static constexpr signed char polkaC[]={0,0,5,5,7,7,0,0,5,7,5,0,5,7,7,0};
static constexpr Tone march_[]={{7,4},{7,2},{7,2},{12,4},{12,4},{16,4},{12,4},{7,8},{9,4},{9,2},{9,2},{12,4},{9,4},{7,12},{Rest_,4},{7,4},{7,2},{7,2},{12,4},{14,4},{16,4},{14,4},{12,4},{9,4},{7,4},{9,4},{11,4},{14,4},{12,12},{Rest_,4}};
static constexpr signed char marchC[]={0,0,5,0,0,5,7,0};
enum Voice_ {Organ_,Squeeze,Banjo,Lights,Brass};
#define TUNE(a,c,bar,tempo,key,voice,minor,drums) {a,int(sizeof a/sizeof *a),c,int(sizeof c),bar,tempo,key,voice,minor,drums}
static constexpr Song songs[]={TUNE(waltz_,waltzC,12,148,392.f,Organ_,false,false),TUNE(shanty_,shantyC,8,104,293.7f,Squeeze,true,false),TUNE(susanna_,susannaC,8,112,261.6f,Banjo,false,false),TUNE(orbit_,orbitC,16,118,220.f,Lights,true,false),TUNE(polka_,polkaC,8,126,349.2f,Organ_,false,false),TUNE(march_,marchC,16,112,233.1f,Brass,false,true)};
#undef TUNE
static float wave(float x){x-=float(int(x));const float y=x*2-1;return 4*y*(1-ab(y));}
// One note of it, `age` seconds in and `left` to go.
static float note(int v,float p,float age,float left){
 const float in=mn(1,age*(v==Banjo?900.f:v==Brass?40.f:90.f)),out=clamp(left*35,0,1);
 if(v==Banjo)return in*expf(-age*6.5f)*(wave(p)+.6f*wave(2*p)+.45f*wave(3*p)+.3f*wave(5*p));
 if(v==Brass)return in*out*(.7f*wave(p)+.55f*wave(2*p)+.42f*wave(3*p)+.28f*wave(4*p)+.18f*wave(5*p));
 if(v==Lights)return in*expf(-age*3.2f)*(wave(p)+.33f*wave(3*p)+.2f*wave(5*p));
 if(v==Squeeze)return in*out*(.55f*wave(p)+.45f*wave(1.006f*p)+.38f*wave(2*p)+.26f*wave(3*p));
 return in*out*(.7f*wave(p)+.45f*wave(2*p)+.22f*wave(3*p)+.22f*wave(4*p));
}
struct FairTune {
 Tune now;Far far;Noise n;float lvl,power,at,since,beatAt,p,bass,ch[3],bar;int k,beat,bars;
 void fill(const Tune& want,float* l,float* r){
  if(want.id!=now.id){if(lvl>.0012f&&now.id)now.gain=0;else{*this={};now=want;far.travel(want.dist);n.s=0x3571u+want.id*977u;power=want.power;
    // Already some way into it, never from the first note as somebody walks up.
    const Song& s=songs[now.song];for(int skip=int((want.id*7u+U(clockNow()))%U(s.tones));skip>0;--skip){bar+=s.tone[k].long_;if(++k>=s.tones)k=0;}bars=int(bar/s.bar);bar-=bars*s.bar;bars%=s.bars;}}else now=want;
  if(!now.id||(!now.gain&&lvl<.0002f)){lvl=0;return;}
  const Song& s=songs[now.song];static float x[N],y[N];constexpr float half=1.0594631f;auto raise=[&](int u){float f=1;for(;u>0;--u)f*=half;for(;u<0;++u)f/=half;return f;};
  for(int i=0;i<N;i++){
   hush(lvl,now.gain,.0005f);hush(power,now.power,.000022f);const float sixteenth=60.f/(s.tempo*4),dt=SEC*power; // the current goes, and it runs down
   at+=dt;if(at>=s.tone[k].long_*sixteenth){at-=s.tone[k].long_*sixteenth;if(++k>=s.tones)k=0;}
   beatAt+=dt;if(beatAt>=sixteenth*2){beatAt-=sixteenth*2;bar+=2;++beat;if(bar>=s.bar){bar-=s.bar;if(++bars>=s.bars)bars=0;beat=0;}}
   const auto& t=s.tone[k];const float long_=t.long_*sixteenth;if(!(i&31)||at<dt){tune_=t.up==Rest_?0:s.key*raise(t.up);root=s.key*.5f*raise(s.chord[bars]);}
   float v=0;if(tune_>0){p+=tune_*dt*(1+(s.voice==Organ_||s.voice==Brass?.004f*wave(since*5.5f):0));v=.50f*note(s.voice,p,at,long_-at);}since+=dt;
   // Um-pah: the root on the beat, the chord off it.
   const bool three=s.bar==12;const int q=beat;const float e=beatAt;const bool low=three?q==0:(q&3)==0,high=three?q==2||q==4:(q&3)==2,still=s.voice==Lights;
   bass+=root*(!three&&(q&7)==4?.75f:.5f)*dt;if(still){v+=.20f*(wave(bass)+.5f*wave(2*bass));}else if(low)v+=.42f*(wave(bass)+.35f*wave(2*bass))*mn(1,e*120)*clamp((sixteenth*2-e)*40,0,1);
   const float third=s.minor?1.18921f:1.25992f,rise[3]={1,(s.minor&&s.chord[bars]!=0)||(!s.minor)?1.25992f:third,1.49831f};for(int c=0;c<3;c++){ch[c]+=root*rise[c]*dt;if(high)v+=.13f*note(s.voice==Brass?int(Brass):s.voice==Banjo?int(Banjo):int(Organ_),ch[c],e,sixteenth*2-e);}
   if(s.drums){const float w=n.white();v+=w*.20f*expf(-e*(q&1?60.f:26.f))*((q&3)==2||q&1?1.f:.35f);if(low)v+=.55f*wave(e*62)*expf(-e*16);}
   x[i]=y[i]=lvl*.34f*v;if(p>4096)p-=4096;if(bass>4096)bass-=4096;for(float& c:ch)if(c>4096)c-=4096;if(since>4000)since-=4000;
  }
  far.add(x,y,l,r,now.pan,now.dist*.6f,N);
 }
 float tune_,root;static int clockNow(){return clockBlock;}
};
// The hum under a ride: gears, a belt, and the turning of it.
struct FairMotor {
 Tune now;Far far;Noise n;Svf belt,rub;float lvl,turn,p;
 void fill(const Tune& want,float* l,float* r){
  if(want.id!=now.id){if(lvl>.0012f&&now.id)now.gain=0;else{*this={};now=want;far.travel(want.dist);n.s=0x9371u+want.id*77u;turn=want.power;}}else now=want;
  if(!now.id||(!now.gain&&lvl<.0002f)){lvl=0;return;}static float x[N],y[N];const float hz=38+74*turn,g=gOf(hz*6),g2=gOf(1500);
  for(int i=0;i<N;i++){hush(lvl,now.gain,.0005f);hush(turn,now.power,.0001f);p+=hz*SEC;if(p>1024)p-=1024;const float w=n.pink();belt.run(w,g,.5f);rub.run(w,g2,1.1f);
   x[i]=y[i]=lvl*(.16f*wave(p)+.12f*wave(2*p)+.07f*wave(3.02f*p)+.05f*wave(7*p)*turn+.5f*belt.bp+.10f*rub.bp*turn*(.6f+.4f*wave(p*.11f)));}
  far.add(x,y,l,r,now.pan,now.dist,N);
 }
};
static FairTune fairTune[2];static FairMotor fairMotor;static Calling shrieker[2];
static void fairFill(const Scene& s,float* x,float* y){static float in1[N],in2[N];for(int k=0;k<2;k++){fairTune[k].fill(s.tunes[k],x,y);shrieker[k].fill(s.shriek[k],x,y,in1,in2);}fairMotor.fill(s.motor,x,y);}
