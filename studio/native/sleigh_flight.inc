// Airborne holiday traffic. Simulation runs on fixed ticks, independent of
// which camera can see the team. Geometry and contacts share the same frame.
namespace Sleigh {
using Flight::Attitude;
struct State {
 V p,v,omega,previousPlane;
 Attitude previousAttitude;
 float yaw,pitch,bank,phase,health;
 int age,ready,crashed,grounded,contacts,planeContacts,worldContacts;
 int priorAge,priorModel,cooldown,cutNext,rest,disturbed;
 Attitude orient()const{return Flight::basis(yaw,pitch,bank);}
};
State live,saved;
// Preserve the saved primary trace. The other sweep needs one transient
// sample and falls back to the current velocity on a spawn or disk load.
struct ExtraTrace {V p;Attitude q;int age,model,cooldown;};
static ExtraTrace extra;
static int striker=-1;
struct Hull {V p,h;};
constexpr Hull hull[]={
 {{0,-.02f,0},{1.38f,.71f,2.38f}},
 {{-.98f,-.94f,0},{.14f,.21f,2.52f}},{{.98f,-.94f,0},{.14f,.21f,2.52f}},
 {{0,1.02f,-.85f},{.65f,.87f,.59f}},{{0,.87f,.96f},{1.11f,.69f,1.03f}},
 {{-1.15f,.14f,-4.8f},{.47f,.68f,1.02f}},{{1.15f,.14f,-4.8f},{.47f,.68f,1.02f}},
 {{-1.15f,.14f,-7.4f},{.47f,.68f,1.02f}},{{1.15f,.14f,-7.4f},{.47f,.68f,1.02f}},
 {{-1.15f,.81f,-5.62f},{.31f,.53f,.44f}},{{1.15f,.81f,-5.62f},{.31f,.53f,.44f}},
 {{-1.15f,.81f,-8.22f},{.31f,.53f,.44f}},{{1.15f,.81f,-8.22f},{.31f,.53f,.44f}}
};
static V route(int age){
 constexpr int period=16120;
 float t=float(age%period)*(6.28318530718f/period);
 if(merseyMode)return merseyOrigin+V{820*sinf(t),211+31*sinf(3*t),715+1750*cosf(t)};
 // Climb over the tall riverside district on the western leg.
 float west=mx(0,-sinf(t));
 return {493+515*(1-cosf(t)),70+209*west*west*west*west+64*(1-cosf(t))+15*(1-cosf(3*t))-6*sinf(2*t),1420+1240*sinf(t)};
}
static void facePath(){
 auto& s=live;V forward=norm(s.v);
 s.yaw=atan2f(forward.x,-forward.z);
 s.pitch=atan2f(forward.y,__builtin_sqrtf(forward.x*forward.x+forward.z*forward.z));
 float turn=6.28318530718f*(s.age%16120)/16120.f;
 s.bank=-.16f+.115f*cosf(2*turn)+clamp(s.omega.z*.22f,-.56f,.56f);
}
void reset(){
 extra={};extra.age=-1;striker=-1;
 live={};live.ready=1;live.p=route(0);live.v=(route(1)-live.p)*60;
 live.health=1;live.priorAge=-1;facePath();
}
void remember(){saved=live;}
void restore(){live=saved;extra={};extra.age=-1;striker=-1;}
bool write(H f){return put(f,&live,sizeof live);}
bool read(H f){
 State s;if(!get(f,&s,sizeof s)||s.ready!=1||U(s.crashed)>1||U(s.grounded)>1||
    U(s.age)>6048010||!(s.health>=0&&s.health<=1&&len(s.p)<18000&&len(s.v)<800&&len(s.omega)<50&&
    ab(s.phase)<100&&ab(s.pitch)<5&&ab(s.bank)<10&&ab(s.yaw)<1e6f))return false;
 saved=s;return true;
}
bool ray(V o,V d,float& distance,V& n){
 auto& s=live;if(!s.ready||len(o-s.p)>distance+10)return false;
 auto q=s.orient();V a=q.inverse(o-s.p),b=q.inverse(d);bool hit=false;
 for(auto& shape:hull){
  V normal;
  if(rayBox(a,b,shape.p,shape.h,distance,normal)){n=q.rotate(normal);hit=true;}
 }
 return hit;
}
bool overlap(V p,V half){
 auto& s=live;if(!s.ready||!Phys::together(p-s.p,half+V{10,10,10}))return false;
 auto q=s.orient();Phys::Basis r{q.x,q.y,q.z};
 for(auto& shape:hull){
  V n;float d;
  if(Phys::intersect(s.p+q.rotate(shape.p)-p,r,shape.h,Phys::flat,half,n,d)&&d>.001f)return true;
 }
 return false;
}
float floor(V p,float depth){
 if(!live.ready||ab(p.x-live.p.x)>10||ab(p.z-live.p.z)>10)return -1000;
 p.y+=.001f;float dist=depth+.0011f;V n;
 return ray(p,{0,-1,0},dist,n)&&dist>.00001f?p.y-dist:-1000;
}
static bool worldEdit;
static void damage(V point,V impulse,float force){
 auto& s=live;
 ++s.contacts;s.rest=s.grounded=0;s.disturbed=1;
 s.health=mx(0,s.health-force);
 s.v=Flight::limit(s.v+impulse,143.f);
 s.omega=Flight::limit(s.omega+cross(point-s.p,impulse)*.037f,3.8f);
 if((s.health<.32f||merseyMode)&&!s.crashed){
  s.crashed=1;s.omega+=s.orient().rotate({-.62f,.21f,.43f});
  if(!replay)Audio::cue(Audio::Tear,point,.88f);
  if(!replay)puff({point,.54f,0xd8a853,4});
 }
 if(!replay)puff({point,clamp(force,.1f,.62f),0xad3731,6});
}
int hit(V world,V dir,float strength){
 auto& s=live;if(worldEdit||!s.ready||strength<=0||len(world-s.p)>strength+10)return 0;
 V local=s.orient().inverse(world-s.p);float near=1.e9f;
 for(auto& h:hull)near=mn(near,Phys::dist2(local,h.p,h.h));
 if(near>strength*strength)return 0;
 float force=strength*clamp(1-__builtin_sqrtf(near)/strength,.07f,1);
 V heading=norm(dir);if(dot(heading,heading)<.1f)heading=norm(s.p-world+V{0,.15f,0});
 damage(world,heading*mn(44.f,3.7f*force),.185f*force);
 return 1;
}
// Transform both endpoints into the sleigh frame. This catches a fast stern
// or wing crossing even when neither final pose overlaps the other's hull.
static void aircraft(V start,const Attitude& prior,int slot){
 auto& a=Flight::at(slot);auto& s=live;
 auto& age=slot?extra.age:s.priorAge;auto& model=slot?extra.model:s.priorModel;
 auto& position=slot?extra.p:s.previousPlane;auto& pose=slot?extra.q:s.previousAttitude;
 auto& cooldown=slot?extra.cooldown:s.cooldown;
 if(!a.exists){age=-1;cooldown=0;return;}
 bool same=a.age>0&&age==a.age-1&&model==a.model;
 if(!same)cooldown=0;
 V origin=same?position:a.p-a.v*(1.f/60);
 auto before=same?pose:a.orient(),after=a.orient();
 position=a.p;pose=after;age=a.age;model=a.model;
 if(cooldown>s.age||len(a.p-s.p)>13+.65f*mx(Flight::span(a.model),Flight::length(a.model))+len(a.p-origin)+len(s.p-start))return;
 auto q=s.orient();auto& m=Flight::fleet[a.model];
 Flight::Contact h={};int part=-1;
 for(int i=0;i<m.n;i++){
  auto& p=m.samples[i];
  if(a.piece[Flight::fragment(a,p)].away||Flight::cutOut(a,p))continue;
  V local=Flight::probeLocal(a,p),last=local;
  if(Flight::wing(p.part))
   last=p.p+Flight::flexOffset(Flight::wingGuide(a.model),a.wings[p.part-2].prior,p.p);
  V x=prior.inverse(origin+before.rotate(last)-start);
  V y=q.inverse(a.p+after.rotate(local)-s.p);
  V ext=V{p.r,p.r,p.r}+Phys::mag(y-x)*.5f,centre=(x+y)*.5f;
  if(!Phys::together(centre+V{0,0,3},ext+V{1.7f,2.2f,6}))continue;
  Flight::Sweep sweep{x,y-x,centre,ext,p.p,p.r};
  for(auto& box:hull){
   if(!Phys::together(box.p-centre,ext+box.h))continue;
   float oldT=h.t,oldSpeed=h.incoming;bool found=h.found;
   Flight::testBox(h,sweep,-1,box.p,box.h,Phys::flat,{},4,0);
   if(h.found&&(!found||oldT!=h.t||oldSpeed!=h.incoming))part=p.part;
  }
 }
 if(part<0||h.incoming<.6f)return;
 h.point=s.p+q.rotate(h.point);h.normal=q.rotate(h.normal);
 h.relative=q.rotate(h.relative);h.sample=s.p+q.rotate(h.sample);
 Flight::Bind use(a);
 float flightMass=Flight::massFor(0),sledMass=2.45f;
 float impulse=mn(95.f,1.11f*h.incoming*flightMass/(flightMass+sledMass));
 // A leading-edge scrape can snag a runner even when the measured
 // normal speed is modest. Limit sliding work by the normal reaction
 // and apply the same tangential impulse to both physical bodies.
 V tangent=h.relative+h.normal*h.incoming;
 float snag=Flight::wing(part)?mn(1.36f*impulse,.46f*len(tangent)):0.f;
 V kick=-h.normal*impulse+norm(tangent)*snag;
 V reaction=-kick*(sledMass/flightMass);
 float severity=__builtin_sqrtf(h.incoming*h.incoming+snag*snag);
 damage(h.point,kick,clamp(severity/49.f,.035f,1));
 if(isTest&&opt("--holiday")&&!s.crashed)
  logline("SLEIGH glancing part=%d inward=%.3f rel=%.3f snag=%.3f health=%.4f",part,h.incoming,len(h.relative),snag,s.health);
 ++s.planeContacts;cooldown=s.age+9;if(striker<0)striker=slot;
 a.v+=reaction;a.assist=0;++a.impacts;
 if(h.incoming>6){
  if(!part&&h.incoming>43&&!a.crashed){
   Flight::crash(h.point,false,false);
   // A moving mid-air strike has no anchored wall to tunnel through.
   a.carrying=0;
  }
  Flight::tear(part,h,h.relative);
  if(a.crashed)a.omega=Flight::limit(a.omega+cross(h.point-a.p,reaction)*.016f,2.3f);
  else {a.rollRate+=clamp(-h.local.x*.008f*len(reaction),-.65f,.65f);a.pitchRate+=reaction.y*.017f;}
 }
}
static void integrate(float dt){
 auto& s=live;int prev=s.age++;
 if(s.grounded)return;
 if(!s.crashed){
  s.phase+=dt*7.4f;if(s.phase>6.28318531f)s.phase-=6.28318531f;
  V target=route(s.age),expected=(target-route(prev))/dt;
  if(!s.disturbed){s.p=target;s.v=expected;}
  else{
   V correction=Flight::limit((target-s.p)*.89f+(expected-s.v)*1.82f,12);
   s.v+=correction*dt;s.p+=s.v*dt;
   s.omega=s.omega/(1+2.1f*dt);
  }
  facePath();
 }else{
  s.v.y-=9.81f*dt;s.v=s.v/(1+.0034f*dt*len(s.v));
  s.omega=s.omega/(1+.42f*dt);
  Flight::tumble(s.yaw,s.pitch,s.bank,s.omega,dt);
  s.p+=s.v*dt;
 }
}
void replayStep(){if(live.ready)integrate(1.f/60.f);}
static void city(V before,Attitude prior){
 auto& s=live;auto q=s.orient();
 // Only a deflected or falling sled can leave the surveyed clear circuit.
 // Sweep the runners, shoulders and traces against static and moving blocks.
 constexpr V stations[]={{-.98f,-.67f,-1.85f},{.98f,-.67f,-1.85f},{-.98f,-.67f,1.85f},{.98f,-.67f,1.85f},
  {0,0,-1.79f},{0,0,1.79f},{0,.4f,0},{-1.15f,.1f,-4.8f},{1.15f,.1f,-4.8f},{-1.15f,.1f,-7.6f},{1.15f,.1f,-7.6f}};
 Flight::Sweep probes[11];V low={1e7f,1e7f,1e7f},high=-low;
 float bottom=1e6f;V foot={};
 for(int j=0;j<11;j++){
  V local=stations[j],start=before+prior.rotate(local),end=s.p+q.rotate(local);
  float r=j<4?.48f:j<7?.78f:.56f;
  V centre=(start+end)*.5f,h=Phys::mag(end-start)*.5f+V{r,r,r};
  probes[j]={start,end-start,centre,h,local,r};
  low=Phys::least(low,centre-h);high=Phys::most(high,centre+h);
  if(end.y-r<bottom){bottom=end.y-r;foot=end;}
 }
 // Add the true lowest corner of each oriented shape for terrain
 // support. A sideways or inverted sled must settle on its upper frame.
 if(bottom<5){
  V down=q.inverse({0,-1,0});
  for(auto& b:hull){
   V local=b.p+V{down.x<0?-b.h.x:b.h.x,down.y<0?-b.h.y:b.h.y,down.z<0?-b.h.z:b.h.z};
   V contact=s.p+q.rotate(local);
   if(contact.y<bottom){bottom=contact.y;foot=contact;}
  }
 }
 Flight::Contact h={};
 Flight::scanPart(h,probes,11,low,high);
 if(bottom<=.32f){
  float y=mx(-4,Flight::runway({foot.x,1.2f,foot.z},8));
  if(bottom<y){
   h.point={foot.x,y,foot.z};h.normal={0,1,0};h.depth=y-bottom;
   h.incoming=mx(0,-s.v.y);h.flags=4096;h.t=1;h.found=true;
  }
 }
 if(!h.found){s.rest=s.grounded=0;return;}
 V n=h.normal;float speed=len(s.v),incoming=mx(0,-dot(s.v,n));
 if(incoming>2){
  ++s.worldContacts;
  if(!s.crashed)damage(h.point,{},clamp(incoming/34.f,.09f,1));
  if(incoming>10)Audio::cue(Audio::CarCrash,h.point,clamp(incoming/40,.28f,1));
  if(incoming>6)puff({h.point,.42f,0x804336,6});
 }
 if(incoming>14&&s.age>=s.cutNext&&!(h.flags&4096)){
  worldEdit=true;
  int changed=execute({simTick,0,h.point,s.v,clamp(.046f*incoming,.66f,2.62f),clamp(.018f*incoming,.22f,1),0},true);
  worldEdit=false;
  if(changed){
   s.v=s.v*clamp(.85f-h.resistance*.18f,.43f,.84f);
   s.omega=Flight::limit(s.omega+cross(h.point-s.p,n)*.21f,3.8f);
   s.cutNext=s.age+3;return;
  }
 }
 float inward=mn(0,dot(s.p-before,n));
 s.p+=n*(mn(h.depth,.62f)-inward*(1-h.t));
 s.v+=n*(incoming*(incoming>4?1.16f:1));
 s.omega=Flight::limit(s.omega+cross(h.point-s.p,n)*mn(.026f*incoming,.45f),3.8f);
 if(n.y>.56f){
  s.v=s.v*(speed>5?.92f:.78f);s.omega=s.omega*.78f;
  if(speed<.67f&&len(s.omega)<.15f&&s.crashed){
   if(++s.rest>=10){s.v=s.omega={};s.grounded=1;}
  }else s.rest=0;
 }
}
void step(float dt){
 auto& s=live;if(!s.ready||dt<=0)return;
 V before=s.p;auto q=s.orient();
 if(s.grounded&&s.age%18==0)s.grounded=0;
 integrate(dt);
 striker=-1;
 aircraft(before,q,0);aircraft(before,q,1);
 if((s.disturbed||s.crashed)&&!s.grounded)city(before,q);
}
// Called after the escort's swept hull actually touches a surviving wing.
// Feed the regular spar failure queue. The cut is made at the measured
// station so a tip strike does not discard the intact inboard span.
void clipWing(int k,V at,V velocity){
 auto& a=Flight::currentAir();if(!a.exists||!Flight::wing(k)||a.piece[k].away)return;
 auto& spar=a.spar[k];if(spar.due)return;
 auto frame=a.orient();V local=frame.inverse(at-a.p);
 float side=k==2?-1.f:1.f;
 if(local.x*side<0||ab(local.x)>spar.reach+1.3f)return;
 V relative=velocity-a.v;
 float closing=len(relative);
 if(closing<.1f)return;
 V impulse=Flight::limit(relative*.16f,6.8f);
 // A snagged outer panel is also loaded by the remaining airflow.
 float load=mx(closing,len(a.v)*.63f);
 Flight::Contact h={};
 h.point=at;h.local=local;h.r=.55f;h.incoming=closing;
 h.resistance=1.12f;h.found=true;
 Flight::tear(k,h,norm(relative)*load);
 if(!spar.due&&spar.strain>.28f&&load>16){
  spar.station=clamp(ab(local.x)-.25f,0,spar.reach-.19f);spar.due=a.age+4;
 }
 ++a.impacts;a.assist=0;a.v+=impulse;
 a.rollRate+=clamp(-side*dot(impulse,frame.y)*.12f,-.63f,.63f);
 a.yawRate+=clamp(dot(impulse,frame.x)*.04f,-.3f,.3f);
 if(!replay)puff({at,.48f,0xe7c66b,4});
}
void headOn(int model){
 reset();int old=Flight::startMode;Flight::startMode=0;Flight::launch(0,model);Flight::startMode=old;
 auto& a=Flight::forSeat(0);a.p={493,70,1495};user.eye=a.p;
}
Camera chase(bool front){
 auto& s=live;
 auto q=s.crashed?Flight::basis(s.yaw,0,0):s.orient();
 V focus=s.p+q.rotate({0,.36f,s.crashed?0.f:-2.85f});
 V offset=front?V{7.25f,3.32f,-10.7f}:V{-6.2f,3.36f,10.5f};
 V eye=focus+q.rotate(offset);
 eye.y=mx(eye.y,Flight::bed(eye+V{0,1,0},6)+.32f);
 Camera out=look(eye,focus);out.tanHalfY=.52f;return out;
}
}
