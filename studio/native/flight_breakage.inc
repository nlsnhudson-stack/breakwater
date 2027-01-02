static float massFor(int k){
 auto& a=currentAir();float total=dryMass[a.model];
 if(wing(k))return total*.092f*a.spar[k].area;
 if(k)return total*(k==1?.082f:.064f);
 float mass=total;
 for(auto& d:a.piece)if(d.away)mass-=d.mass;
 return mx(total*.34f,mass);
}
static bool pylons(int i){return i==2||i==3||i==4||i==6||i==7;}
// Release a bent section at its actual displaced centroid, tangent to the
// loaded spar. Its site velocity includes the elastic recoil. Account for
// the extra momentum of this section on the surviving body as well.
static void releaseFlex(int k,Debris& b){
 auto& a=currentAir();auto& flex=a.wings[k-2];
 auto q=a.orient();V p=b.pivot,g=wingGuide(a.model);
 V x=bentWing(a,k,p),arm=q.rotate(x);
 float shift=p.x<0?-.04f:.04f;
 V slope=(bentWing(a,k,p+V{shift,0,0})-x)/shift;
 float twist=flex.bend.x*clamp(p.x*p.x*g.x*g.x,0,1);
 b.p=a.p+arm;
 tumble(b.yaw,b.pitch,b.bank,q.rotate({-twist,-slope.z,slope.y}),1);
 V spin=a.crashed?a.omega:q.rotate({a.pitchRate,-a.yawRate,-a.rollRate});
 V spring=flexOffset(g,flex.rate,p);
 V shear=(flexOffset(g,flex.rate,p+V{shift,0,0})-spring)/shift;
 V relative=limit(cross(spin,arm)+q.rotate(spring),mx(2.5f,len(a.v)*.36f));
 b.v=a.v+relative;
 b.omega=limit(spin+q.rotate({-flex.rate.x,-shear.z,shear.y}),4.6f);
 a.v-=relative*(b.mass/massFor(0));
}
static void freed(int k,V pivot,float mass){
 auto& a=currentAir();auto& b=a.piece[k];
 b={};b.yaw=a.yaw;b.pitch=a.pitch;b.bank=a.bank;
 b.pivot=pivot;b.mass=mass;b.away=1;
 V arm=a.orient().rotate(pivot+podOffset(a,k));
 b.p=a.p+arm;
 b.v=a.v*((k==4||k==5)?.94f:.89f)+norm(arm)*mn(len(a.v)*.073f,3.8f)+cross(a.omega,arm);
 if(a.impactTick&&a.age-a.impactTick<17){
  float elapsed=float(a.age-a.impactTick),retain=clamp(.73f-.046f*elapsed,.11f,.73f);
  V escape=norm(b.p-a.impactSite+arm*.3f);
  b.v=a.v+(a.impactV-a.v)*retain+limit(cross(a.omega,arm),12)+escape*mn(4.2f,a.impactSpeed*.065f);
 }
 if(k>=4&&k<=5&&pylons(a.model)){
  auto q=a.orient();
  b.v+=q.rotate(flexOffset(wingGuide(a.model),a.wings[k-4].rate,pivot));
 }
 b.omega=limit(a.omega-cross(arm,a.v)*.007f,3.3f);
 if(wing(k))b.omega+=a.orient().z*((pivot.x<0?-1.f:1.f)*mn(2.8f,len(a.v)*.049f));
 ++a.breaks;
 puff({b.p,.46f,0xa0acb5,4});
}
#include "flight_sections.inc"
static void detach(int k){
 auto& a=currentAir();auto& m=fleet[a.model];
 if(k<1||k>5||a.piece[k].away||(k==5&&!a.model))return;
 auto& s=a.spar[k];
 V centre=m.joint[k].pivot;
 if(wing(k)){
  // The remaining inboard span may already be much shorter than the
  // authored wing. Its centre of mass has to move with the fracture.
  V sum={};int n=0;
  for(int i=0;i<m.n;i++){auto& b=m.samples[i];if(b.part==k&&fragment(a,b)==k){sum+=b.p;++n;}}
  if(n)centre=sum/float(n);
 }
 freed(k,centre,massFor(k));s.due=0;s.health=0;
 if(wing(k))releaseFlex(k,a.piece[k]);
 Audio::cue(Audio::Tear,a.piece[k].p,clamp(.26f+len(a.piece[k].v)*.008f,.28f,1));
 if(k==1&&a.crashed&&!a.snapped){
  // A failed tail mount during the initial pass takes the aft skin with it.
  a.snapped=1;
  a.seam=ownSeam[a.model]>0?ownSeam[a.model]:(a.model==1||a.model==5)?m.joint[4].pivot.z+.76f*grown:cabinEnd[a.model]+m.spec.radius*.14f;
 }
 if(wing(k)){
  s.area=s.moment=0;a.gearLost=1;a.gear=a.gearDown=0;
  if(pylons(a.model)&&!a.piece[k+2].away&&!a.spar[k+2].due)a.spar[k+2].due=a.age+2;
 }
 Sections::release(k);
 bool outboard=a.model==7&&((!a.piece[2].away&&a.spar[2].reach>23.9f*grown)||(!a.piece[3].away&&a.spar[3].reach>23.9f*grown));
 if((!a.model&&k==4)||(a.piece[4].away&&a.piece[5].away&&!outboard)||(Systems::thrust(a)<=0))a.engine=0;
}
static void divideWing(int k){
 auto& a=currentAir();auto& m=fleet[a.model];auto& s=a.spar[k];
 int index=k+4;while(index<wingEnd&&a.piece[index].away)index+=2;
 float x=s.station,half=.5f*span(a.model);
 if(index>=wingEnd||x<=m.spec.radius+.18f||s.reach-x<.1f){detach(k);return;}
 V sum={};int n=0;
 for(int i=0;i<m.n;i++){
  auto& p=m.samples[i];float q=ab(p.p.x);
  if(p.part==k&&q>=x&&q<=s.reach&&fragment(a,p)==k){sum+=p.p;++n;}
 }
 if(!n){detach(k);return;}
 float t=x/half,taperRatio=taper[a.model];
 float area=t*(1-taperRatio*t*.5f)/(1-taperRatio*.5f);
 float moment=t*t*(.5f-taperRatio*t/3)/(.5f-taperRatio/3);
 float side=k==2?-1.f:1.f;
 freed(index,sum/float(n),.092f*dryMass[a.model]*mx(.005f,s.area-area));
 auto& b=a.piece[index];b.lo=x;
 // Retain the entire winglet beyond the nominal spec span. Later
 // sections meet this first panel exactly at the previous cut station.
 b.hi=index==k+4?half*1.12f:s.reach;
 b.v=a.v*.88f+a.orient().rotate({side*2.1f,-1.56f,0});
 b.omega=a.orient().rotate({-.86f,side*.69f,-side*mn(2.67f,len(a.v)*.037f)});
 releaseFlex(k,b);
 Audio::cue(Audio::Tear,b.p,clamp(.18f+len(b.v)*.006f,.20f,1));
 a.wings[k-2].rate=a.wings[k-2].rate*.22f;
 s.area=area;s.moment=moment;s.reach=x;s.due=0;s.strain=0;s.station=0;s.next=a.age+7;s.health=mn(s.health,area);
 if(x<m.spec.track){a.gearLost=1;a.gear=a.gearDown=0;}
 if(pylons(a.model)&&x<=ab(m.joint[k+2].pivot.x))detach(k+2);
 if(Systems::thrust(a)<=0)a.engine=0;
 if(a.pilot)notice(k==2?"Port wing sheared":"Starboard wing sheared");
}
// There is room for so many holes. When it runs out, the two that lie closest
// become one that covers both, and there is room for the next.
// Torn metal and blasted metal look different: only a blast burns the paint. Which it
// was is kept in the last bits of the size, a hair's breadth, so saves stay as they were.
static void markTorn(Tear& t,bool torn){U x,y;memcpy(&x,&t.h.x,4);memcpy(&y,&t.h.y,4);x=(x&~15u)|(torn?10u:0u);y=(y&~15u)|(torn?5u:0u);memcpy(&t.h.x,&x,4);memcpy(&t.h.y,&y,4);}
static bool isTorn(const Tear& t){U x,y;memcpy(&x,&t.h.x,4);memcpy(&y,&t.h.y,4);return (x&15u)==10u&&(y&15u)==5u;}
static bool mergeHoles(State& a){
 int l=-1,r=-1;float least=1e9f;for(int i=0;i<a.tears;i++)for(int j=i+1;j<a.tears;j++){
  const auto& p=a.hole[i];const auto& q=a.hole[j];const V lo=Phys::least(p.p-p.h,q.p-q.h),hi=Phys::most(p.p+p.h,q.p+q.h),h=(hi-lo)*.5f;
  const float cost=h.y*h.z+h.x*h.z-(p.h.y*p.h.z+p.h.x*p.h.z+q.h.y*q.h.z+q.h.x*q.h.z)*.5f;if(cost<least)least=cost,l=i,r=j;}
 if(l<0)return false;auto& p=a.hole[l];const auto& q=a.hole[r];const V lo=Phys::least(p.p-p.h,q.p-q.h),hi=Phys::most(p.p+p.h,q.p+q.h);
 const bool torn=isTorn(p)&&isTorn(q);p={(lo+hi)*.5f,(hi-lo)*.56f};markTorn(p,torn);for(int k=r;k+1<a.tears;k++)a.hole[k]=a.hole[k+1];a.hole[--a.tears]={};return true;
}
static void wound(V centre,V half,bool torn=false){
 auto& a=currentAir();
 // Nothing is left there to make a hole in.
 if(mapMode)for(int i=0;i<a.tears;i++){const auto& h=a.hole[i];const V o=Phys::mag(centre-h.p);const V u{(o.x+half.x)/mx(.001f,h.h.x),(o.y+half.y)/mx(.001f,h.h.y),(o.z+half.z)/mx(.001f,h.h.z)};if(dot(u,u)<1)return;}
if(mapMode&&a.tears>=(scheduled07(a)?serviceSlots07:skinSlots07))mergeHoles(a);if(a.tears>=skinSlots07||(a.tears>=serviceSlots07&&scheduled07(a)))return;
 a.hole[a.tears]={centre,half};markTorn(a.hole[a.tears++],torn);a.nextShear=a.age+2;if(half.y>.3f&&(!torn||mn(half.x,half.z)>.3f))blastSeats(a,centre,half);
}
// Metal that has split, not been blown in: long and narrow, in the skin itself.
static void slit(V centre,V half){
 auto& a=currentAir();if(mapMode){const float s=CabinRush::skin(a.model,centre.z,atan2f(centre.y,centre.x)),l=__builtin_sqrtf(centre.x*centre.x+centre.y*centre.y);if(s>.3f&&l>.1f){centre.x*=s/l;centre.y*=s/l;}}
 wound(centre,half,true);
}
static void tear(int k,const Contact& h,V incoming){
 auto& a=currentAir();auto& m=fleet[a.model];auto& s=a.spar[k];
 float v=len(incoming),cruise=speed(a.model);
 if(k>=4&&v>9.5f)Systems::ignite(a,k);
 if(k&&k<4&&v>6)Systems::breakSurface(a,k,h.local,v/cruise);
 ++s.strikes;
 if(!a.crashed&&wing(k)){
  float scale=clamp((.53f*h.incoming+.47f*v)/cruise,.04f,1.45f);
  float load=scale*(.095f+1.45f*h.resistance);
  s.strain+=load;s.health=mx(.045f,s.health-mn(.065f,.064f*load));
  if(s.strain>=.59f&&!s.due){
   s.station=clamp(ab(h.local.x)-.46f*h.r,0,s.reach-mx(.18f,h.r*.62f));
   s.due=a.age+int(.999f+60*clamp(.043f/mx(scale,.5f),.025f,.07f));
  }
 }else{
  float force=clamp(v/cruise,.16f,1.36f);
  if(a.carrying&&k)force*=clamp(.24f+h.resistance*1.55f,.27f,1.03f);
  s.strain+=force*(.36f+.69f*h.resistance);
  s.health=mx(k>=4?mn(s.health,.045f):.045f,s.health-force*(k?.47f:.12f));
  if(!k&&a.age>=a.nextShear&&a.tears<4){
   float r=m.spec.radius;V q=a.orient().inverse(h.point-a.p);
   if(mapMode)slit(q,{.07f+.10f*r,.07f+.10f*r,(.3f+.42f*r)*clamp(force,.5f,1.2f)});
   else{
   V size=V{1.23f,1.29f,1.67f}*(.32f+r*.94f);
   if(!a.tears&&q.z<-.28f*length(a.model)){
    size.x*=1.6f;size.y*=1.4f;size.z*=1.44f;q.z+=r*.38f;
   }
   wound(q,size*.5f);}
   if(a.tears>1)loosenSeat(q,incoming);
  }
  if(k&&!s.due&&(s.strain>(wing(k)?1.17f:k==1?1.43f:.83f)||s.health<.38f)){
   s.due=a.age+int(1+60*(.062f+mn(.12f,.055f*ab(h.local.x)/m.spec.radius)));
  }
 }
 if(a.age>=a.cooldown){puff({h.point,.47f,0xf5ab54,4});a.cooldown=a.age+4;}
}
static void strain(float dt){
 auto& a=currentAir();auto& m=fleet[a.model];
 for(int k=2;k<=3;k++){
  auto& flex=a.wings[k-2];auto& s=a.spar[k];
  if(a.piece[k].away)continue;
  flex.prior=flex.bend;
  if(!s.due&&a.age-flex.tick>2&& !a.crashed)s.strain*=1-4.5f*dt;
  float spring=s.due?68.f:mapMode?wingSpring(a):245.f;
  V target=flex.set;
  target+=Systems::turnBend(a,k);
  flex.rate+=(target-flex.bend)*(spring*dt);
  flex.rate=flex.rate/(1+dt*(s.due?5.6f:mapMode?wingDamping(a):13.f));
  flex.bend=limit(flex.bend+flex.rate*dt,span(a.model)*(mapMode?.045f:.111f));
  flex.bend.x=clamp(flex.bend.x,-.32f,.32f);
  if(dot(flex.rate,flex.rate)+dot(flex.bend-target,flex.bend-target)<1.e-8f){
   flex.bend=target;flex.rate={};
  }
 }
 for(int k=1;k<=5;++k){
  auto& s=a.spar[k];if(!s.due||a.age<s.due||a.piece[k].away)continue;
  if(wing(k)&&s.station>0)divideWing(k);else detach(k);
 }
 if(!a.crashed)return;
 ++a.crashAge;Plough::burn(a);
 if((!mapMode&&a.budget<=0)||len(a.v)<.21f*speed(a.model)||a.age-a.lastContact>7)a.carrying=0;
 if(a.impactTick||a.crashAge<7||a.startSpeed<speed(a.model)*.59f||a.spar[0].strain<.51f)return;
 a.load=mx(a.load,clamp((a.startSpeed-len(a.v))/speed(a.model),0,1.33f));
 if(a.load<.53f)return;
 float r=m.spec.radius;
 if(!a.opened){
  a.opened=a.spar[2].strain+a.spar[4].strain>=a.spar[3].strain+a.spar[5].strain?-1:1;
  if(mapMode)slit({a.opened*r,r*.24f,entryZ[a.model]*.57f},{.5f*r,.72f*r,.10f+.07f*r});
  else wound({a.opened*r,r*.24f,entryZ[a.model]*.57f},V{.97f,1.35f,2.26f}*(r*.5f));
  loosenSeat({a.opened*r,r*.24f,entryZ[a.model]*.57f},a.orient().rotate({7.8f*a.opened,0,2.3f}));
  int motor=a.opened<0?4:5;
  if(a.model&&!a.piece[motor].away&&a.spar[motor].strain>.26f)a.spar[motor].due=a.age+9;
 }
 if(!a.piece[1].away&&a.load>.61f&&a.crashAge*dt>.34f+.18f/a.load){
  a.snapped=1;
  a.seam=ownSeam[a.model]>0?ownSeam[a.model]:(a.model==1||a.model==5)?m.joint[4].pivot.z+.76f*grown:cabinEnd[a.model]+r*.14f;
  V pivot={0,r*.38f,(m.joint[1].pivot.z+a.seam)*.5f};
  freed(1,pivot,massFor(1));a.spar[1].due=0;
  auto& d=a.piece[1];float side=float(a.opened);
  d.v=a.v*.89f+cross(a.omega,d.p-a.p)+a.orient().rotate({side*2.25f,-1.6f,2.2f})*a.load;
  d.omega=a.orient().rotate({.45f,.21f*side,.37f*side})*a.load;
  Sections::release(1);
 }
}
static void crash(V point,bool ground,bool severe){
 auto& a=currentAir();if(a.crashed)return;
 a.crashed=a.skid=1;a.engine=a.assist=a.gearDown=0;a.gear=a.throttle=0;
 a.pitchStick=a.bankStick=a.rudder=a.thrust=0;
 a.omega=a.orient().rotate({a.pitchRate,-a.yawRate,-a.rollRate});
 a.startSpeed=len(a.v);float ratio=a.startSpeed/speed(a.model);
 Audio::airImpact(point,clamp((severe?.64f:.33f)+ratio*.52f,.34f,1),a.v,ground?a.impactMat:0);
 a.carrying=!ground&&ratio>.62f;a.lastContact=a.age;
 a.budget=patchBudget[a.model]+int(.5f+mx(0,ratio-1)*32);
 puff({point,.98f,0x794e30,1});puff({point,.89f,0xff8132,4});
 if(ground&&severe){
  a.spar[0].strain=mx(.7f,a.spar[0].strain);
  detach(2);detach(3);detach(4);detach(5);
  if(a.startSpeed>58)a.spar[1].due=a.age+6;
 }
 if(a.pilot)notice("Airframe damaged    /    F to leave");
}
