// Included inside Audio::Mixer. Each hull has its own firing phase, water
// filters and random stream. No other bus draws from these generators.
struct Harbour {
 struct Mode {
  float low,band;
  float excite(float x,float k,float loss){
   band+=k*(x-low-loss*band);low+=k*band;
   return band;
  }
 };
 struct Water {
  float slow,foam,spray,crest,hiss;
  int delay;
  float lap(float x,float wake,float size,float chance){
   // A bow wave breaks in short packets. Spray dies before the lower
   // pressure wave and the two sides meet the crest at different times.
   if(--delay<=0){
    delay=int((.13f+.32f*size+chance*.67f)*RATE/(1+.79f*wake));
    crest=.34f+.66f*chance;
   }
   crest*=.99991f;
   float surge=approach(hiss,crest,crest>hiss?.0015f:.00023f);
   float body=approach(foam,x,.041f)-approach(slow,x,.006f);
   float air=approach(spray,x,.39f)-foam;
   return (body*(.053f+.55f*wake)*(.61f+.8f*surge)
          +air*(.004f+.094f*wake)*(.16f+surge*surge));
  }
 };
 struct Voice {
  BedAudio::Engine diesel;BedAudio::Loop propLoop,wakeL,wakeR;
  BoatSound last;
  Water port,starboard;
  Mode exhaust,mount,screw,pipe,keel,plate,seam,reverse,shaftCase;
  float bubbleAir,cavitation,astern,shaftLoad;
  Osc fire,shaft,ring,glug,aux,blade;Mode washMode;
  U seed;
  int bubble,flex;
  float pitch,load,flow,leak,submerge,master,left,right,muffleL,muffleR,width;
  float variance,hunt,water,jet,vent,pressure,bend,stress,rattle,joint;
  float white(){
   seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;
   return float(seed>>8)*(1.f/8388608.f)-1.f;
  }
  float distance(const BoatSound& q)const{
   if(!q.gain)return 0;
   if(!last.gain)return 2.4f;
   if(q.identity&&last.identity)return q.identity==last.identity?0:6;
   return ab(q.pan-last.pan)+3*ab(q.tonnes-last.tonnes)/(q.tonnes+last.tonnes);
  }
  void fill(float* l,float* r,BoatSound q,U key){
   bool live=q.gain>0;
   if(!live&&master<.00002f){if(last.gain)*this={};return;}
   if(live)last=q;
   else q=last;
   float root=__builtin_sqrtf(q.tonnes),size=root/(root+11);
   float speed=ab(q.speed),demand=ab(q.drive);
   float wake=clamp(speed/(16.f-8.f*size),0,1);
   float submerged=clamp((q.flood-.41f)*1.79f,0,1);
   float leftGoal=__builtin_sqrtf(1-.92f*q.pan);
   float rightGoal=__builtin_sqrtf(1+.92f*q.pan);
   // A propeller takes the engine load before the hull gathers speed.
   // Heavy diesels turn more slowly and take longer to spin up.
   float rpm=(.67f*demand+.33f*wake)*(q.drive<0?.83f:1.f);
   float target=34.f-19.f*size+(169.f-144.f*size)*rpm;
   float spool=.00016f/(1+3.5f*size);
   float spread=clamp(q.gain*1.5f,0,1);
   if(!seed)seed=key;
   if(!master){pitch=target;left=leftGoal;right=rightGoal;width=spread;}
   for(int i=0;i<N;i++){
    float x=white(),y=white(),z=white(),both=(x+y)*.5f;
    float gain=approach(master,live?q.gain:0,live?.00054f:.00024f);
    approach(left,leftGoal,.00047f);approach(right,rightGoal,.00047f);
    float pedal=approach(load,demand,.00032f);
    float speedWash=approach(flow,wake,.00017f);
    float rush=approach(leak,q.ingress,.00028f);
    float sink=approach(submerge,submerged,.00019f);
    // Unequal cylinders and small irregularities in the governor. Use a
    // short exhaust burst to excite the hull between combustion strokes.
    float jitter=clamp(approach(variance,z,.0025f)*.48f,-.04f,.04f);
    float wander=clamp(approach(hunt,y,.00012f)*1.86f,-.032f,.032f);
    float hz=approach(pitch,target,spool)*(1+jitter+wander);
    float stroke=fire.step(hz),turn=shaft.step(hz*.5f),order=ring.step(hz*2.f);
    float push=mx(0,stroke)*(.86f+.29f*turn);
    float burn=exhaust.excite(z*(.17f+push),.051f-.025f*size,.35f);
    float seat=mount.excite(.34f*z+push,.023f-.014f*size,.59f);
    float prop=screw.excite(both*(.74f+.21f*turn),.014f-.007f*size,.48f);
    // Upper orders from the second bank let a large hull carry on
    // smaller speakers even when its shaft is turning below 25 Hz.
    float pair=aux.step(hz*3.015f);
    float motor=(.43f*stroke+.25f*turn+(.17f+.15f*size)*order+.26f*size*pair+.44f*seat+2.7f*burn)
       *(.019f+.058f*pedal+.015f*speedWash);
    float passage=blade.step(hz*(.64f+.27f*size));
    float wakeBody=washMode.excite(both*(1+.62f*passage),.031f-.018f*size,.64f);
    motor+=prop*(.13f*pedal+.16f*speedWash)+wakeBody*.17f*speedWash;
    motor+=.018f*passage*speedWash*pedal;
    // Reversing under way loads the shaft before the wake can reverse.
    // Cavitation is strongest when the prop is turning faster than the
    // vessel is moving. A dry idle has neither hiss nor reversing whine.
    float backing=approach(astern,q.drive<0?pedal:0,.00023f);
    float churn=approach(cavitation,mx(0,pedal-speedWash*.76f)+backing*speedWash,.00034f);
    float cav=reverse.excite(x*(1+.46f*turn),.084f+.00032f*hz,.19f);
    float gravel=approach(bubbleAir,y,.29f)-approach(shaftLoad,y,.021f);
    float shaftNoise=shaftCase.excite(z*(.74f+.26f*turn),.018f-.008f*size,.36f);
    motor+=.066f*backing*cav+churn*(.013f*gravel+.084f*shaftNoise);
    if(mapMode){
     float rev=clamp(.14f-.13f*size+.82f*pedal,0,1);
     motor=.10f*motor+(.14f+.22f*pedal)*diesel.next(BedAudio::TruckLow,rev,pedal)
        +(.09f+.16f*pedal)*propLoop.next(BedAudio::Prop,.72f+.54f*rev);
    }
    motor*=1-clamp(sink*3.65f,0,1);
    float wash=speedWash*(1-.81f*sink);
    float a=port.lap(x,wash,size,.5f+.5f*z);
    float b=starboard.lap(y,wash,size,.5f-.5f*x);
    if(mapMode){
     float pitch=.79f+.36f*wash;
     if(!wakeR.pos)wakeR.pos=BedAudio::entries[BedAudio::Wake].frames*.47f;
     a=.32f*a+(.038f+.31f*wash)*wakeL.next(BedAudio::Wake,pitch);
     b=.32f*b+(.038f+.31f*wash)*wakeR.next(BedAudio::Wake,pitch*1.013f);
    }
    float damage=0;
    if(rush+sink>.0001f){
     // Water streaming through a small breach hisses. Larger openings
     // admit short trains of bubbles, then air vents as the hull dives.
     float spray=approach(jet,z,.32f)-approach(water,z,.049f);
     float surge=pipe.excite(x,.031f+.014f*rush,.37f);
     if(--bubble<=0){
      bubble=int((.036f+.14f*(1+y))/(.52f+rush+.8f*sink)*RATE);
      pressure=(256.f+137.f*x)*(1-.47f*sink);vent=1;glug.phase=0;
     }
     vent*=.99914f;
     float bubbles=glug.step(pressure*(1.42f-.42f*vent))*vent;
     damage=(.16f*spray+.33f*surge)*rush+.057f*bubbles*(rush+sink);
     // Intermittent plating strain falls in pitch as reserve buoyancy
     // disappears. A broad band of displaced water continues below it.
     if(--flex<=0){
      flex=int((.62f+.49f*(z+1))*RATE);bend=1;
     }
     bend*=.999923f;
     float strain=approach(stress,bend,.0008f);
     float flexion=(1+.12f*strain-.22f*sink)*(1-.45f*size);
     float creak=plate.excite(y,.037f*flexion,.027f);
     float rumble=keel.excite(both,.012f*flexion,.16f);
     float groan=approach(rattle,z,.0045f);
     if(x>.9993f&&strain>.21f)joint=strain;
     joint*=.99922f;
     float tear=seam.excite(z*joint,.127f*flexion,.066f);
     damage+=sink*(.28f*creak*strain+.13f*tear+.67f*rumble+.63f*groan+.32f*surge);
    }
    // Keep machinery localised. A distant wake is narrower, with the
    // highest spray frequencies absorbed before they reach the listener.
    float near=approach(width,spread,.00032f);
    float centre=motor+damage+.5f*(a+b)*(1-near);
    float k=.092f+.61f*near;
    l[i]+=gain*left*approach(muffleL,centre+a*near,k);
    r[i]+=gain*right*approach(muffleR,centre+b*near,k);
   }
  }
 };
 Voice voice[2];
 void fill(float* l,float* r){
  // Keep phases attached to passing boats when their loudness order
  // changes. If updates stop entirely, fade out the last snapshot.
  if(boats.boat[0].gain&&++boatAge>18)boats={};
  auto& v=boats.boat;
  int a=voice[0].distance(v[0])+voice[1].distance(v[1])>
        voice[0].distance(v[1])+voice[1].distance(v[0]);
  voice[0].fill(l,r,v[a],0xe358ef71u);
  voice[1].fill(l,r,v[1-a],0x62174c3du);
 }
};
static Harbour harbour;
