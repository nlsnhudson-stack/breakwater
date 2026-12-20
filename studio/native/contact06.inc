// Contact between a still-flying wing and a structure. Mode 4 records
// the *remaining* segment in this tick, in the moving member's frame.
// The edit is committed first. Loose chips, removed surfaces and stale
// intersections cannot charge a second time for the same volume.
static float wingLoad(float work,float volume,float radius,float speedRatio,float facing){
 if(work<=0||volume<=0)return 0;
 float hardness=clamp(work/volume,.04f,4.f);
 float burden=work/(.016f+radius*radius*.47f);
 // Thin glass breaks cheaply. Thick ribs and multiple layers resist even
 // on a shallow scrape, but a nearly stationary press cannot rip a spar.
 return mn(1.82f,__builtin_sqrtf(burden)*(.16f+.53f*__builtin_sqrtf(hardness)))*
        clamp(speedRatio,.025f,1.7f)*(.58f+.42f*facing);
}
static void stressWing(State& a,int k,const Contact& h,V kick,float load,float work,float distance){
 auto& s=a.spar[k];auto& flex=a.wings[k-2];
 ++s.strikes;
 float half=.5f*span(a.model),x=ab(h.local.x),station=clamp(x/half,.12f,1);
 float bendLoad=load*(.6f+.4f*station);
 float old=s.strain;
 s.strain+=bendLoad;
 s.health=mx(.008f,s.health-mn(.11f,.061f*bendLoad));
 V guide=wingGuide(a.model);
 V push=a.orient().inverse(norm(kick));
 float arm=(h.local.z-guide.y-guide.z*x)/mx(.45f,fleet[a.model].spec.radius);
 float twist=clamp(arm*push.y-push.z*h.local.y/mx(.8f,half*.09f),-1.f,1.f);
 // Inboard compliance is small. A jammed tip stores elastic energy in
 // vertical bend, sweep and twist. Over-yield deformation is permanent.
 V effort={twist*2.4f,push.y*half*1.56f,push.z*half*1.85f};
 flex.rate=limit(flex.rate+effort*bendLoad,half*2.32f);
 flex.rate.x=clamp(flex.rate.x,-4.1f,4.1f);
 float plastic=clamp(s.strain-.25f,0,1)*mn(1,bendLoad);
 flex.set=limit(flex.set+effort*(plastic*.035f),half*.14f);
 flex.set.x=clamp(flex.set.x,-.13f,.13f);
 if(!flex.tick||load>.11f||a.age-flex.tick>4){flex.scar=h.local;flex.material=h.flags;}
 flex.tick=a.age;flex.work+=work;flex.travel+=distance;
 flex.depth=mn(1,flex.depth+.37f*bendLoad);
 if(work>0)++flex.patches;
 float threshold=.72f+.24f*s.health;
 if(s.strain>=threshold){
  float inboard=h.r*(.49f+.85f*mn(1.5f,load));
  float at=clamp(x-inboard,0,s.reach-mx(.24f,h.r*.88f));
  if(!s.due||bendLoad>.24f)s.station=s.due?mn(s.station,at):at;
  if(!s.due){
   // The crack starts at the loaded station. The subsequent ticks still
   // sweep the bending panel until the remaining ligament fails.
   s.due=a.age+int(clamp(3.1f+3.f/(s.strain+.35f),3,6));
  }else if(s.strain>2*threshold&&s.due>a.age+2)s.due=a.age+2;
 }
 if(old<.28f&&s.strain>=.28f)
  Audio::cue(Audio::Bend,h.point,clamp(.21f+s.strain*.47f,.22f,.83f));
 if(a.age>=a.cooldown&&load>.035f){
  puff({h.point,clamp(.15f+load*.64f,.18f,.85f),0xd5b177,4,h.relative});
  Audio::cue(Audio::Scrape,h.point,clamp(load*.71f,.12f,.81f));
  a.cooldown=a.age+4;
 }
}
static void wingImpulse(State& a,const Contact& h,V& next,V delta){
 // Drag applied at the struck station, never a prescribed lateral pull.
 // A starboard snag yaws right through its lever arm. Equal opposing
 // hits cancel, and the normal reaction can push away from the wall.
 auto q=a.orient();
 V arm=h.point-(a.p+(next-a.p)*h.t),torque=q.inverse(cross(arm,delta));
 float w=span(a.model),l=length(a.model);
 float ix=.071f*l*l,iz=.027f*w*w;
 V spin=limit({torque.x/ix,torque.y/(ix+iz),torque.z/iz},.31f);
 a.pitchRate=clamp(a.pitchRate+spin.x,-1.9f,1.9f);
 a.yawRate=clamp(a.yawRate-spin.y,-1.72f,1.72f);
 a.rollRate=clamp(a.rollRate-spin.z,-2.43f,2.43f);
 a.v+=delta;next+=delta*((1-h.t)/60.f);
 a.assist=0;
}
static bool wingTrack(const Contact& h,int k,V& next){
 auto& a=currentAir();
 float v=len(h.relative),cruise=speed(a.model);
 if(v<.02f||a.piece[k].away||a.cutCount>=4)return false;
 float ratio=v/cruise,facing=clamp(h.incoming/v,0,1);
 float strength=Phys::hardness06(h.row);
 // A shallow pass has to actually overlap or travel inwards. Keep the
 // radius close to skin thickness rather than opening a fuselage hole.
 float embed=clamp((h.depth+h.incoming*(1-h.t)/60.f)/mx(.07f,h.r),0,1);
 Materials::Strike strike(mx(.01f,massFor(k)),h.incoming+v*mn(.29f,.12f+embed*.18f));
 float power=clamp(__builtin_sqrtf(strike.energy/(35.f+90.f*strength)),0,1.24f);
 float radius=clamp((.051f+h.r*(.27f+.82f*power))*(.69f+.31f*embed),.092f,.55f);
 float shear=strike.speed;
 bool firm=Phys::Patch::immune(h.row)||shear<1.6f||strike.energy<Materials::perforation(radius,clamp(h.thickness,.04f,3.2f),strength);
 V point=h.point-h.normal*mn(.15f*radius,h.thickness*.25f);
 V path=limit(h.relative*((1-h.t)/60.f),8.f);
 float work=0,volume=0;
 if(!firm){
  ++a.cutCount;
  int n=execute({simTick,0,point+path*.5f,path*60.f,radius,clamp(.085f+power*.64f,.09f,1),4},true);
  if(!n||Phys::lastDamage.work<=0)return false;
  work=Phys::lastDamage.work;volume=Phys::lastDamage.lostVolume;
  a.impacts+=n;++a.perforations;
 }
 float load=firm?clamp(shear/cruise,0,1.4f)*mn(1.7f,.52f+strength):
   wingLoad(work,volume,radius,ratio,facing);
 V delta;
 if(firm){
  float vn=mn(h.incoming,mx(0,-dot(a.v,h.normal)));
  float yield=clamp(v/(.51f*cruise),0,1);
  // The compliant end initially takes the load. A slow, embedded wing
  // braces the airframe and loses only its inward component.
  delta=h.normal*(vn*(.94f-.84f*yield));
  V tangent=h.relative+h.normal*h.incoming;
  delta-=norm(tangent)*mn(len(tangent)*.34f,vn*.22f+h.depth*.73f);
  next+=h.normal*(mn(.15f,h.depth*.55f)*(1-yield));
 }else{
  float inertia=clamp(__builtin_sqrtf(34.f/massFor(0)),.62f,2.1f);
  float loss=mn(.074f*v,load*inertia*(.43f+.016f*v));
  delta=norm(h.normal*(.15f+.30f*facing)-norm(h.relative))*loss;
 }
 if(dot(delta,a.v)>0)delta-=norm(a.v)*dot(delta,norm(a.v));
 wingImpulse(a,h,next,delta);
 stressWing(a,k,h,delta,load,work,work>0?len(path):0);
 if(isTest&&opt("--wing06"))logline("WING t=%d wing=%d row=%d mat=%u contact=%.3f,%.3f,%.3f incoming=%.3f path=%.4f r=%.3f volume=%.6f work=%.6f load=%.5f yaw=%.5f strain=%.4f due=%d",
  a.age,k,h.row,h.flags,h.point.x,h.point.y,h.point.z,h.incoming,len(path),radius,volume,work,load,a.yawRate,a.spar[k].strain,a.spar[k].due);
 return work>0;
}
