// Post-integration aircraft contacts. Everything is in metres and seconds.
// The caller owns pair cooldowns. Detect both sides from the same completed
// tick before binding either aircraft for damage and scene changes.
struct PairContact {
 V point,normal; // normal points from B towards A
 float time,closing,impulse;
 int partA,partB,bodyA,bodyB;
};
static PairContact lastPair;
namespace AirPair {
constexpr float dt=1.f/60.f;
static float* const tyre=tyreSize;
struct Bounds {
 V lo,hi;
 void begin(){lo={1.e8f,1.e8f,1.e8f};hi=-lo;}
 void add(V p,V h){lo=Phys::least(lo,p-h);hi=Phys::most(hi,p+h);}
 bool meets(const Bounds& b)const{
  return lo.x<=b.hi.x&&lo.y<=b.hi.y&&lo.z<=b.hi.z&&hi.x>=b.lo.x&&hi.y>=b.lo.y&&hi.z>=b.lo.z;
 }
};
static V cube(float f){return {f,f,f};}
static Bounds envelope(const State& a,V previous){
 Bounds box;box.begin();
 // The previous orientation is deliberately not needed in this bound.
 float r=.61f*mx(length(a.model),span(a.model))+fleet[a.model].spec.height;
 box.add((previous+a.p)*.5f,Phys::mag(previous-a.p)*.5f+cube(r));
 if(a.breaks)for(auto& b:a.piece)if(b.away)
  box.add(b.p,cube(2*r)+Phys::mag(b.v)*dt);
 for(int i=0;i<a.looseCount;i++){
  auto& b=a.fittings[i].body;if(b.away==3)continue;
  box.add(b.p,cube(.34f)+Phys::mag(b.v)*dt);
 }
 return box;
}
static Debris& looseBody(State& a,int index){
 return index<fragmentCount?a.piece[index]:a.fittings[index-fragmentCount].body;
}
struct Ball {
 V from,path,local;
 Bounds box;
 float r;
 int part,body;
};
struct Set {
 // 768 authored/densified stations, up to nine landing gear samples
 // per leg, and ten independent cabin objects. Eight consecutive
 // stations share an envelope, keeping remote wing pairs very cheap.
 Ball samples[832];Bounds bounds[104];int n;
 void add(V start,V finish,V local,float radius,int part,int body){
  Ball& s=samples[n];
  s.from=start;s.path=finish-start;s.local=local;s.r=radius;s.part=part;s.body=body;
  s.box.lo=Phys::least(start,finish)-cube(radius);
  s.box.hi=Phys::most(start,finish)+cube(radius);
  auto& block=bounds[n>>3];
  if(!(n&7))block=s.box;
  else{block.lo=Phys::least(block.lo,s.box.lo);block.hi=Phys::most(block.hi,s.box.hi);}
  ++n;
 }
 void detached(const Debris& b,V local,float radius,int k,int body){
  V arm=b.orient().rotate(local-b.pivot),end=b.p+arm;
  // Detached components have their own centre of mass and spin.
  V previous=end-(b.v+cross(b.omega,arm))*dt;
  add(previous,end,local,radius,k,body);
 }
 void build(const State& a,V previous,const Attitude& old){
  n=0;auto& m=fleet[a.model];auto q=a.orient();
  for(int j=0;j<m.n;j++){
   auto& p=m.samples[j];
   if(cutOut(a,p))continue;
   int body=fragment(a,p);
   float r=a.snapped&&p.part==1?p.r*.31f:p.r;
   if(a.piece[body].away){
    detached(a.piece[body],p.p,r,p.part,body);
    continue;
   }
   if(wing(p.part)&&ab(p.p.x)>a.spar[p.part].reach+.001f)continue;
   V local=probeLocal(a,p),from=local;
   if(wing(p.part))
    from=p.p+flexOffset(wingGuide(a.model),a.wings[p.part-2].prior,p.p);
   add(previous+old.rotate(from),a.p+q.rotate(local),local,r,p.part,0);
  }
  // Match the animated landing gear's rotation around each authored
  // hinge. Retracted, broken and already detached mounts have no legs.
  if(!a.gearLost&&a.gear>.015f){
   float angle=1.49f*(1-a.gear),c=cosf(angle),sn=sinf(angle);
   for(U i=0;i<m.spec.joints;i++){
    auto& joint=m.joint[i];if(joint.role!=1||a.piece[joint.parent].away)continue;
    V root=joint.pivot;int part=root.x<-.01f?7:root.x>.01f?8:6;
    float radius=tyre[a.model]*(part==6?.79f:1.f);
    float leg=mx(0,m.spec.height+root.y-radius);
    V axle={0,-leg*c,-leg*sn};
    int steps=int(clamp(1+leg/(radius*1.15f),1,9));
    for(int j=1;j<=steps;j++){
     V p=root+axle*(float(j)/steps);
     add(previous+old.rotate(p),a.p+q.rotate(p),p,j==steps?radius:.6f*radius,part,0);
    }
   }
  }
  for(int i=0;i<a.looseCount;i++){
   const auto& b=a.fittings[i].body;if(b.away==3)continue;
   detached(b,b.pivot,.328f,9,fragmentCount+i);
  }
 }
};
struct Strike {
 const Ball* a;const Ball* b;
 V n,p,relative;
 float time,closing,depth;
};
static void test(const Ball& a,const Ball& b,Strike& best){
 // Solve relative sphere motion over t=[0,1]. The stable near-root form
 // handles high speed crossings and grazing contacts without cancellation.
 V p=a.from-b.from,d=a.path-b.path;
 float r=a.r+b.r,dd=dot(d,d),c=dot(p,p)-r*r,pd=dot(p,d);
 if(dd<1.e-11f||pd>=0)return;
 float t=0;
 if(c>0){
  float disc=pd*pd-dd*c;if(disc<=0)return;
  t=c/(__builtin_sqrtf(disc)-pd);
  if(t>1||(best.a&&t>best.time+.00001f))return;
 }
 V diff=p+d*t;
 float distance=len(diff);
 V normal=distance>.00001f?diff/distance:-norm(d);
 float closing=-dot(normal,d)/dt;
 if(closing<.095f)return;
 if(best.a&&t>best.time-.00001f&&closing<=best.closing)return;
 V contact=(a.from+a.path*t-normal*a.r+b.from+b.path*t+normal*b.r)*.5f;
 best={&a,&b,normal,contact,d/dt,t,closing,mx(0,r-distance)};
}
static Strike earliest(Set& a,Set& b){
 Strike hit={};
 for(int i=0;i<a.n;i+=8)for(int j=0;j<b.n;j+=8){
  if(!a.bounds[i>>3].meets(b.bounds[j>>3]))continue;
  for(int x=i;x<i+8&&x<a.n;x++){
   const auto& probe=a.samples[x];if(!probe.box.meets(b.bounds[j>>3]))continue;
   for(int y=j;y<j+8&&y<b.n;y++)if(probe.box.meets(b.samples[y].box))test(probe,b.samples[y],hit);
  }
 }
 return hit;
}
struct ContactBody {
 float mass,inertia,compliance;
 V arm;
};
static ContactBody properties(State& a,const Ball& s,V n){
 if(s.body){
  auto& b=looseBody(a,s.body);
  float m=s.body>=fragmentCount?.075f:mx(.016f,b.mass);
  V arm=b.orient().rotate(s.local-b.pivot)-n*s.r;
  return {m,m*mx(.24f,.47f*dot(arm,arm)),0,arm};
 }
 float mass;
 {Bind scope(a);mass=massFor(0);}
 float x=span(a.model),z=length(a.model);
 V arm=a.orient().rotate(s.local)-n*s.r;
 // A wheel, pylon or outer spar yields before the full vehicle receives
 // a nose-on impulse. Compliance is a contribution to inverse mass.
 float compliance=s.part>=6?12.f:wing(s.part)?3.4f:s.part>=4?2.8f:s.part==1?1.35f:0;
 return {mass,mass*(.052f*z*z+.019f*x*x),compliance,arm};
}
static float responseAlong(const ContactBody& body,V n){
 V torque=cross(body.arm,n);
 return (1+body.compliance)/body.mass+dot(torque,torque)/body.inertia;
}
static void apply(State& state,const Ball& s,const ContactBody& body,V impulse,V n,V relative,
                  float closing,float correction,float resistance=Materials::get(Materials::Steel).resistance,float striker=1e9f){
 V dw=cross(body.arm,impulse)/body.inertia;
 V dv=impulse/body.mass;
 if(s.body){
  auto& b=looseBody(state,s.body);
  b.away=1;b.quiet=0;b.p+=n*correction;
  b.v+=dv;b.omega=limit(b.omega+dw,4.7f);
  ++state.impacts;
  return;
 }
 Bind scope(state);
 auto& a=currentAir();auto q=a.orient();
 // A car gives way long before an aircraft does. It leaves a gash, it does not
 // take the nose off, and the wheels knock it aside until the speed is high.
 const bool light=mapMode&&!a.crashed&&striker<.3f*body.mass;
 const float legs=light?clamp(78*__builtin_sqrtf(body.mass/9.6f),78,115):6.f;
 ++a.impacts;a.assist=0;a.p+=n*correction;
 V before=a.v;int k=s.part;
 U prior=0;
 for(int i=1;i<fragmentCount;i++)if(a.piece[i].away)prior|=1u<<i;
 float cruise=speed(a.model),kick=len(dv);
 V at=a.p+body.arm;
 if(k>=6){
  if(closing>legs||(!light&&kick>1.2f)){
   a.gearLost=1;a.gearDown=0;a.gear=0;
   puff({at,.42f,0x8d8f97,4});
   Audio::cue(Audio::Tear,at,.46f);
   if(a.pilot)notice("Landing gear damaged");
   if(a.grounded)crash(at,true,false);
  }
 }else if(closing>3.5f||kick>2){
  // Use the measured normal and impact station on *this* aircraft.
  // A pilot can retain control after a tip graze or one lost engine.
  bool hard=!k&&(kick>mx(6.f,cruise*.154f)||(!light&&closing>29&&kick>5));
  if(hard&&!a.crashed){crash(at,false,false);a.carrying=0;}
  Contact hit={};hit.point=at;hit.sample=a.p+q.rotate(s.local);
  hit.normal=n;hit.local=s.local;hit.r=s.r;hit.relative=relative;
  hit.incoming=closing;hit.resistance=resistance;hit.flags=4;hit.found=true;
  // Limit the structural work a very light loose fitting can perform.
  float severity=mn(len(relative),mx(kick*7.5f,closing*mn(1.f,kick*.45f)));
  hit.incoming=mn(hit.incoming,severity);
  if(light&&!k&&!hard){
   if(severity>16&&a.age>=a.nextShear&&a.tears<3){const float r=fleet[a.model].spec.radius;wound(s.local,V{.5f,.42f,.8f}*(clamp(severity/60,.3f,.9f)*(.5f+.35f*r)));}
  }else if(severity>3.5f){
   auto& spar=a.spar[k];const int due=spar.due;
   tear(k,hit,norm(relative)*(light?severity*.45f:severity));
   // Several touches of one car never add up to a whole wing, only to its tip.
   if(light&&wing(k)&&!due&&(!spar.due||ab(s.local.x)<.6f*spar.reach)){spar.due=0;spar.station=0;spar.strain=mn(spar.strain,.55f);}
  }
  if(k&&!light&&a.spar[k].due&&closing>.62f*cruise){
   if(wing(k)&&a.spar[k].station>0)divideWing(k);else detach(k);
  }
  if(hard&&kick>.62f*cruise){
   // A severe fuselage deceleration pulls the nearest engine off its
   // mount. Keep its pre-impact travel while the cabin changes velocity.
   int engine=(!a.model||s.local.x<=0)?4:5;
   if(!a.piece[engine].away)detach(engine);
   if(a.model&&!a.piece[engine==4?5:4].away&&kick>.92f*cruise)
    a.spar[engine==4?5:4].due=a.age+4;
  }
 }
 // Account for the momentum of every part that actually separated on
 // this contact. A detached tip carries some of the transferred impulse.
 V recoil=impulse;
 float retained=body.mass;
 for(int i=1;i<fragmentCount;i++)if(!(prior&(1u<<i))&&a.piece[i].away){
  auto& b=a.piece[i];
  if(i==k||(wing(k)&&i>=6&&(i&1)==(k&1))){
   V kickPart=limit(impulse*(.28f/mx(.015f,b.mass)),closing*.68f);
   b.v+=kickPart;
   V arm=at-b.p;
   b.omega=limit(b.omega+cross(arm,kickPart)/mx(2,dot(arm,arm)),4.3f);
  }
  recoil+=(before-b.v)*b.mass;retained-=b.mass;
 }
 a.v=before+recoil/mx(retained,body.mass*.34f);
 if(a.crashed)a.omega=limit(a.omega+dw,3.1f);
 else{
  V local=q.inverse(dw);
  a.pitchRate=clamp(a.pitchRate+local.x,-2.4f,2.4f);
  a.yawRate=clamp(a.yawRate-local.y,-2.4f,2.4f);
  a.rollRate=clamp(a.rollRate-local.z,-2.85f,2.85f);
 }
}
} // namespace AirPair

bool pairContact(State& a,State& b,V priorA,Attitude oldA,V priorB,Attitude oldB){
 using namespace AirPair;
 lastPair={};
 if(&a==&b||!a.exists||!b.exists)return false;
 if(!envelope(a,priorA).meets(envelope(b,priorB)))return false;
 // Simulation thread only. Reuse preallocated sweeps between candidate
 // pairs. No worker writes to scene state or per-aircraft bind scopes.
 static Set first,second;
 first.build(a,priorA,oldA);second.build(b,priorB,oldB);
 Strike h=earliest(first,second);if(!h.a)return false;
 auto ma=properties(a,*h.a,h.n),mb=properties(b,*h.b,-h.n);
 float invA=responseAlong(ma,h.n),invB=responseAlong(mb,h.n);
 float normal=1.105f*h.closing/(invA+invB);
 V tangent=h.relative+h.n*h.closing;
 float drag=mn(normal*.18f,len(tangent)*.29f/(invA+invB));
 V impulse=h.n*normal-norm(tangent)*drag;
 // Project the remaining inward part of this tick onto the contact
 // normal. Leave the tangential motion intact on a glancing pass.
 float into=mn(9.f,h.closing*(1-h.time)*AirPair::dt+mn(h.depth,.35f));
 float adjustA=into*mb.mass/(ma.mass+mb.mass);
 lastPair={h.p,h.n,h.time,h.closing,normal,h.a->part,h.b->part,h.a->body,h.b->body};
 apply(a,*h.a,ma,impulse,h.n,h.relative,h.closing,adjustA);
 apply(b,*h.b,mb,-impulse,-h.n,-h.relative,h.closing,into-adjustA);
 if(h.closing>4&&!replay){
  puff({h.p,clamp(.15f+h.closing*.006f,.16f,1),0xd6bba0,4});
  if(h.closing>13)Audio::cue(Audio::Tear,h.p,clamp(normal*.008f,.18f,1));
 }
 return true;
}
