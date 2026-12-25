// How an aircraft goes into a building on a Studio map. The nose clears a
// tunnel as wide as the body for exactly as far as the aircraft flies in a
// tick, and the aircraft slows down by the weight of what it has to push along.
// So a heavy or a fast one goes furthest, and none is stopped dead by a wall.
// The wings saw a slit along their leading edges, bend back, and snap from the
// tip inwards. Below ploughing speed the ordinary contacts take over.
namespace Plough {
constexpr float tonne=1.f,slowest=9;
// Films take a liberty here and so does this. An aircraft with its speed up goes
// clean through an ordinary building, floors, rooms and all, and only one that is
// nearly solid holds it. The strength it has for that is used up on the way, so a
// second building along the street costs it what it really weighs.
static float tunnelMass,tunnelSize; // for the crash report
static float give(State& a,float v,float dense){
 const float quick=clamp((v/speed(a.model)-.2f)/.35f,0,1),solid=clamp((dense-.3f)/.5f,0,1),tired=clamp((a.bored-75-.5f*length(a.model))/70,0,1);
 return 1-quick*(1-solid)*(1-tired)*.84f;
}
static bool under(const State& a){return mapMode&&a.carrying==2;}
static float tip(int id){
 static float z[count];if(z[id]==0){auto& m=fleet[id];for(int i=0;i<m.n;i++)if(!m.samples[i].part)z[id]=mn(z[id],m.samples[i].p.z-m.samples[i].r*.4f);}
 return z[id];
}
// Fuel. Once in a crash, at the first wing to go, with a real blast behind it.
static void fuel(State& a,V at,V aim){
 if(a.budget<0||a.startSpeed<speed(a.model)*.3f)return;
 a.budget=-1;const float r=clamp(1.6f+span(a.model)*.072f,2.4f,6.2f);
 Arsenal::explode(at,-aim,r*1.12f,-1); // the same blast as any other, by its size
}
// What is left of the fuel. Fire rolls out of both wing roots for a second or
// two, then black smoke stands over the wreck for ten.
static void burn(const State& a){
 if(!mapMode||a.budget!=-1||!a.crashed||a.crashAge>640)return;
 const int t=a.crashAge;if(t>130&&(t%9||t>420+int(a.model)*20)&&t%23)return;if(t%3)return;
 using Phys::noise;auto q=a.orient();const float r=fleet[a.model].spec.radius,big=clamp(span(a.model)/45,.45f,1.25f);const U key=U(a.age)*131u+U(a.model);
 V p=a.p+q.rotate({(noise(key)-.5f)*r*5,r*.4f,noise(key+1)*length(a.model)*.45f});V away=q.z*(7+12*noise(key+2))+V{(noise(key+3)-.5f)*7,3+5*noise(key+4),(noise(key+5)-.5f)*7};
 if(t<130){const float hot=1-t/150.f;puff({p,mn(1,(.5f+.5f*hot)*big),0xff7a22,PuffVisualOnly|524288u|3u,away*(.6f+hot)});if(t%12==0)puff({p+q.z*r,.7f*big,0xffb45a,PuffVisualOnly|4u,away});}
 if(t%9==0||t%23==0)puff({p+V{0,r,0},mn(1,.95f*big),0x2b2825,PuffVisualOnly|1048576u|1u,{away.x*.3f,4.5f+3*noise(key+6),away.z*.3f}});
}
// Dust and splinters bursting from a wall that something goes through: thrown
// back out round the hole as it goes in, and on ahead of it as it comes out.
static void burst(V p,V way,V aim,float r,float v){
 using Phys::noise;const U key=Phys::mix(U(simTick)*31u+U(fl(p.x*7)));const V side=norm(cross(aim,V{0,1,0})),up=cross(side,aim);
 const float big=clamp(.35f+r*.20f,.4f,1.25f),fast=clamp(v*.22f,5,26);const int n=int(clamp(3+r*1.5f,4,9));
 for(int i=0;i<n;i++){
  const float t=6.2831853f*(i+noise(key+i))/n;const V out=side*cosf(t)+up*sinf(t);
  puff({p+out*(r*.8f),big*(.6f+.5f*noise(key+i*3+1)),0x958b7c,PuffVisualOnly|1048576u|3u,way*(fast*(.5f+.7f*noise(key+i*3+2)))+out*(fast*.38f)+V{0,.6f,0}});
 }
 for(int i=0;i<4;i++)puff({p+side*(r*(noise(key+40+i)*2-1)),clamp(.4f+.1f*r,.4f,.9f),i&1?0xaadceau:0xa79f92u,PuffVisualOnly|(i&1?5u:0u),way*(fast*.8f)+up*(3*noise(key+50+i))});
}
static bool nose(State& a,V before,V& next){
 float v=len(a.v);if(v<slowest||a.grounded)return false;
 auto q=a.orient();V aim=a.v/v;if(dot(aim,-q.z)<.8f)return false;
 const float r=fleet[a.model].spec.radius*1.1f+.2f,path=v/60;const int n=int(clamp(1+path/(r*.95f),1,5));
 V from=before+q.rotate({0,0,tip(a.model)+r*.95f+a.crush});float done=0;bool any=false;
 for(int i=0;i<n&&v>=slowest;i++){
  const float leg=v/60/n;done+=leg;V at=from+aim*(done+r*.2f);
  if(!Phys::Patch::occluded(at,a.crashed?r*.95f:r*.8f))continue;
  const bool enters=a.carrying!=2||a.age-a.lastContact>4;if(!a.crashed){crash(at,false,false);a.carrying=2;}
  ++a.cutCount;int got=execute({simTick,0,at,a.v,r,clamp(.25f+.5f*v/speed(a.model),.25f,.9f),0},true);
  if(!got||Phys::lastDamage.rows<=0)continue;
  if(enters)burst(at-aim*(r*1.2f),-aim,aim,r,v);
  any=true;a.impacts+=got;++a.perforations;a.lastContact=a.age;a.carrying=2;
  const float mass=massFor(0),cut=3.1416f*r*r*leg,kept=give(a,v,Phys::lastDamage.lostMass/mx(.1f,cut)),load=Phys::lastDamage.lostMass*tonne*kept,slower=v*mass/(mass+load);
  a.bored+=leg;tunnelMass+=Phys::lastDamage.lostMass;tunnelSize+=cut;
  v=__builtin_sqrtf(mx(0,slower*slower-kept*Phys::lastDamage.work*Materials::workPerVolume/mass));a.v=aim*v;
  if(a.age>=a.cooldown){a.cooldown=a.age+3;puff({at,clamp(.3f+r*.16f,.3f,1),0xa79f92,257,aim*(v*.3f)});puff({at-aim*r,.6f,0xf5ab54,PuffVisualOnly|4u,aim*(v*-.1f)});}
 }
 if(any||under(a))next=before+aim*done;
 // Out through the far side, with the fire behind it.
 if(!any&&under(a)&&a.age-a.lastContact==2)burst(from+aim*r,aim,aim,r,v);
 if(!any&&under(a)&&a.age-a.lastContact==3&&a.budget<0&&v>16)Arsenal::fireball(from-aim*r,-aim,r*1.5f);
 return any||under(a);
}
// The span of a wing that is still on, along its leading edge.
static bool edge(const State& a,int k,V& in,V& out,V& local){
 auto& m=fleet[a.model];float lo=1e9f,hi=-1;int i0=-1,i1=-1;
 for(int i=0;i<m.n;i++){auto& p=m.samples[i];if(p.part!=k||fragment(a,p)!=k)continue;const float x=ab(p.p.x);
  if(x<lo-.05f||(x<lo+.05f&&i0>=0&&p.p.z<m.samples[i0].p.z)){lo=x;i0=i;}if(x>hi+.05f||(x>hi-.05f&&i1>=0&&p.p.z<m.samples[i1].p.z)){hi=x;i1=i;}}
 if(i0<0||i1<0)return false;
 in=probeLocal(a,m.samples[i0]);out=probeLocal(a,m.samples[i1]);local=m.samples[i1].p;return true;
}
static void wing(State& a,int k,const Contact& h,V before,V next){
 auto& s=a.spar[k];if(a.piece[k].away||s.due||a.age<s.next||a.cutCount>=7)return;
 V in,out,local;if(!edge(a,k,in,out,local))return;
 auto q=a.orient();const float v=len(a.v);if(v<slowest)return;V aim=a.v/v,base=before+(next-before)*h.t;
 V p0=base+q.rotate(in),p1=base+q.rotate(out),middle=(p0+p1)*.5f+aim*.2f;
 const float r=clamp(.34f+span(a.model)*.0095f,.42f,.98f);
 ++a.cutCount;int turn=int(fl(atan2f(aim.x,-aim.z)*10.1859164f+.5f))&63;
 int got=execute({simTick,0,middle,(p1-p0)*60.f,r,clamp(.2f+.35f*v/speed(a.model),.2f,.7f),8+turn},true);
 float work=0,load=0;if(got){work=Phys::lastDamage.work;load=Phys::lastDamage.lostMass*tonne;a.impacts+=got;++a.perforations;a.lastContact=a.age;}
 // What it can take grows with the aircraft; the far end gives way first.
 const float mass=massFor(0),half=.5f*span(a.model),reach=s.reach/half,most=.16f*__builtin_sqrtf(dryMass[a.model])*(1.35f-.55f*reach);
 const float share=got?work/most:.5f;s.strain+=share;s.health=mx(.02f,s.health-.2f*mn(1,share));
 const float loss=mn(v*.09f,v*load/(mass+load)*.7f)*give(a,v,.3f);
 if(loss>0){a.v-=aim*loss;V arm=(p0+p1)*.5f-base;const float w=span(a.model),l=length(a.model);V spin=cross(arm,aim*-loss)/(.055f*l*l+.03f*w*w);if(a.crashed)a.omega=limit(a.omega+limit(spin,.12f),.7f);}
 auto& flex=a.wings[k-2];if(!flex.tick||a.age-flex.tick>4)flex.scar=h.local;flex.material=h.flags;flex.tick=a.age;flex.work+=work;
 flex.rate=limit(flex.rate+V{0,half*.12f,half*1.5f}*mn(1,share),half*2.3f);flex.depth=mn(1,flex.depth+.3f*share);++flex.patches;
 if(a.age%2==0){V site=p0+(p1-p0)*Phys::noise(U(a.age*7+k));puff({site,.42f,0xa79f92,257,aim*(v*.2f)});puff({h.point,.34f,0xf5ab54,PuffVisualOnly|4u,aim*(v*.1f)});}
 if(s.strain<1)return;
 fuel(a,p0-aim*(r*3),aim);
 s.station=reach>.8f?s.reach*.7f:reach>.42f?s.reach*.62f:0;s.due=a.age+2;s.next=a.age+3;Systems::ignite(a,k+2);
}
// The body scrapes along its tunnel. It loses skin, not its shape.
static void scrape(State& a,const Contact& h){
 a.v=a.v*.996f;a.lastContact=mx(a.lastContact,a.age-2);
 if(a.age<a.nextShear||a.tears>=3)return;
 const float r=fleet[a.model].spec.radius;V at=a.orient().inverse(h.point-a.p);if(ab(at.x)<r*.45f)at.x=(at.x<0?-1.f:1.f)*r*.9f;
 wound(at,V{.5f,.62f,1.f}*(r*.8f));a.nextShear=a.age+9;loosenSeat(at,a.v);
}
static bool step(V before,Attitude previous,V& next,Attitude after){
 auto& a=currentAir();if(!mapMode||!nose(a,before,next))return false;
 a.omega=a.omega*.93f;a.assist=0;
 Contact h[6]={};survey(h,0,before,previous,next,after,{});
 for(int k=0;k<6;k++){
  if(!h[k].found)continue;
  if(!k)scrape(a,h[k]);
  else if(Flight::wing(k))wing(a,k,h[k],before,next);
  else if(!a.piece[k].away&&!a.spar[k].due&&a.age>=a.spar[k].next){
   auto& s=a.spar[k];s.strain+=k==1?.2f:.45f;s.next=a.age+2;Systems::ignite(a,k);
   if(k>1&&a.cutCount<7){++a.cutCount;execute({simTick,0,h[k].point,a.v,mn(1.7f,h[k].r+.35f),.4f,0},true);}
   if(s.strain>1)s.due=a.age+1;
  }
 }
 return true;
}
}
