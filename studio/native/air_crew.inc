// The two at the front. Whenever no player has hold of a plane that is in the
// air, they fly it with the same stick, throttle and brakes as anybody else, so
// what is broken stays broken for them too. A sound one is held level and kept
// over the map. A damaged one, or one nobody is left in, is taken to the runway,
// and if it will not get that far they look for a field. Included in Flight.
static float hullLeft(const State&);
namespace Crew {
enum Aim:int {Cruise,Round,Final,Field,Down,Aside,Done};
struct Duty {const State* of;int age,aim,tried,best,since;float heading,height,sinking,wanted,trim;V start,way;bool back,strip;int wild;};
static Duty duties[32];static int dutyAt;
static bool off; // for the checks that need a plane to come down
static bool able(const State& a){
 return mapMode&&!off&&a.exists&&!a.pilot&&!a.crashed&&!a.snapped&&!a.park&&!single[a.model]&&fore[a.model].n&&ab(fleet[a.model].spec.eye.x)>.2f&&Aboard::ableToFly(a)>0;
}
static Duty* dutyOf(const State& a){for(auto& d:duties)if(d.of==&a)return &d;return nullptr;}
static void relieve(const State& a){if(auto* d=dutyOf(a))*d={};}
static bool hurt(const State& a){
 return a.tears>0||a.breaks||a.gearLost||a.spar[1].health<.9f||a.spar[2].health<.93f||a.spar[3].health<.93f||(a.engine&&Systems::thrust(a)<.9f);
}
static float turnTo(float want,float yaw){const float d=want-yaw;return atan2f(sinf(d),cosf(d));}
static float headingOf(V d){return atan2f(d.x,-d.z);}
static float groundAt(float x,float z){float top=-1000;query({x,200,z},{.05f,210,.05f},[&](int r){const auto& b=boxes[r];if(!(b.flags&4096u)||Terrain::ignore(r)||ab(x-b.p.x)>b.s.x*.5f||ab(z-b.p.z)>b.s.z*.5f)return;top=mx(top,World::topAt(r,x,z));});return Terrain::floor({x,410,z},420,top);}
static bool anyoneIn(const State& a){return a.walkers[0].inside||a.walkers[1].inside;}
static void tell(const State& a,const char* what){if(anyoneIn(a))notice(what);}
// Too far gone to go looking for the airport: she fights the stick, or the hull is letting go.
static bool failing(const State& a,const Duty& d){return ab(d.trim)>.62f||hullLeft(a)<.5f||mn(a.spar[2].health,a.spar[3].health)<.6f||Systems::thrust(a)<.3f;}
static float slowest(const State& a){const float loss=2-a.spar[2].health-a.spar[3].health;return speed(a.model)*(a.model==6?.36f:.44f)/__builtin_sqrtf(mx(.35f,1-.5f*loss));}
// Anything solid standing on the ground there, trees and traffic aside.
static bool blocked(V mid,V half){bool hit=false;query(mid,half,[&](int r){if(hit||Terrain::ignore(r)||(boxes[r].flags&4096u))return;const auto& b=boxes[r];hit=b.p.y+.5f*b.s.y>mid.y-half.y&&b.p.y-.5f*b.s.y<mid.y+half.y;});return hit;}
// One stretch of country a tick, out in front and to either side. Nought is perfect.
static int roughness(const State& a,V start,V way,float ground){
 const float half=span(a.model)*.5f+2;int bad=0;float last=ground;const V across{-way.z,0,way.x};
 for(int k=0;k<=12;k++){
  const V p=start+way*(k*32.f);const float g=groundAt(p.x,p.z);if(g<-2)return 99;if(g>.28f||g<-.6f)bad+=k<8?6:2;if(ab(g-last)>.5f)++bad;last=g;
  if(World::wet&&World::depthAt(p)>0&&g<-.9f)return 99;
  if(ab(groundAt(p.x+across.x*6,p.z+across.z*6)-g)>1.2f)++bad;
  const V reach=Phys::mag(way)*16.f+Phys::mag(across)*half;if(blocked({p.x,g+9,p.z},{reach.x,8,reach.z}))bad+=k<8?4:2;
 }
 return bad;
}
// How far it is to a road: where there is one near, help can get to them.
static float toRoad(V p){float best=1e9f;for(U i=0;i<World::head.lanes;i++){const auto& l=World::lanes[i];if(l.length<26)continue;const V a=streetOrigin+World::points[l.first],b=streetOrigin+World::points[l.first+l.count-1],e=b-a;const float t=clamp(((p.x-a.x)*e.x+(p.z-a.z)*e.z)/mx(1.f,e.x*e.x+e.z*e.z),0,1);const float x=p.x-a.x-e.x*t,z=p.z-a.z-e.z*t;best=mn(best,x*x+z*z);}return __builtin_sqrtf(best);}
static void search(const State& a,Duty& d){
 constexpr float turns[]={0,.3f,-.3f,.65f,-.65f,1.05f,-1.05f,1.5f,-1.5f};const int n=d.tried++%45;const V f=forward(a.yaw);
 const float h=mx(20,a.p.y-groundAt(a.p.x,a.p.z)),reach=clamp(h*(6.5f-mn(4.f,d.sinking*.35f)),260,2600),yaw=a.yaw+turns[n%9];const V way=forward(yaw),start=a.p+f*mn(160.f,reach*.2f)+way*(reach*(.45f+.16f*(n/9)));
 const V c=start-streetOrigin-World::middle;if(mx(ab(c.x),ab(c.z))>World::reach-250)return;
 const float g=groundAt(start.x,start.z);if(g<-2)return;const int bad=roughness(a,start,way,g)*10+int(ab(turns[n%9])*6)+int(clamp((toRoad(start+way*350.f)-160)*.06f,0,60));
 if(!d.strip||bad<d.best){d.strip=true;d.best=bad;d.start={start.x,g,start.z};d.way=way;}
}
static void runwayLine(Duty& d){d.start={streetOrigin.x+World::air.x-World::air.half+90,.1f,Apron::centreZ()};d.way={1,0,0};}
static Duty& take(State& a){
 if(auto* old=dutyOf(a))if(a.age>=old->age&&a.age-old->age<8)return *old;
 Duty* d=dutyOf(a);if(!d){d=&duties[dutyAt];dutyAt=(dutyAt+1)%32;}
 *d={};d->of=&a;d->age=a.age;d->heading=a.yaw;d->height=clamp(a.p.y,320,1050);d->aim=a.grounded?int(Down):int(Cruise);
 if(a.grounded){d->start=a.p;d->way=forward(a.yaw);}
 if(!a.grounded)tell(a,"The crew has the controls    /    V or Triangle in the cockpit to take them back");
 return *d;
}
static void hold(State& a,Duty& d,float bankTo,float climb,float pace,float dt,float nose=.3f){
 const float v=mx(12,len(a.v)),cruise=speed(a.model),engines=a.engine?Systems::thrust(a):0;
 d.wanted=climb;
 // All the power there is and still too slow: only the height can buy speed back. Nose up would stall it.
 if(nose>.2f&&a.throttle>.94f&&v<pace*.97f)climb=mn(climb,mx(climb-(pace*.97f-v)*.9f,-11));
 // A wing or an engine short, it needs some stick held against it all the time.
 const float off=bankTo-a.bank;d.trim=clamp(d.trim+clamp(off,-.15f,.15f)*dt*1.4f,-.85f,.85f);
 a.bankStick=clamp(off*2.1f-a.rollRate*.55f+d.trim,-1,1);a.rudder=clamp(a.rudder-a.yawRate*dt*2.2f,-1,1);
 const float up=clamp((climb+a.sink)/v,-.45f,.34f),pitchTo=clamp(atan2f(up,__builtin_sqrtf(1-up*up)),-.4f,nose);
 a.pitchStick=clamp((pitchTo-a.pitch)*3.4f-a.pitchRate*.6f+.05f*ab(a.bank),-1,1);
 const float gives=(.09f+.91f*engines)*(1-a.gear*.116f),need=(pace/cruise+(8.7f*sinf(a.pitch)+3*(2-a.spar[2].health-a.spar[3].health))/(.428f*response[a.model]*cruise))/mx(.1f,gives);
 const float throttleTo=clamp((need-.16f)*(6/7.f)+(pace-v)*.02f,0,1);a.thrust=clamp((throttleTo-a.throttle)*9,-1,1);a.braking=v>pace+14;
}
// Down a line: over its start at nothing, and rising behind it.
static void follow(State& a,Duty& d,float slope,float dt){
 const V r=a.p-d.start,across{-d.way.z,0,d.way.x};const float before=-dot(r,d.way),off=dot(r,across),h=a.p.y-fleet[a.model].spec.height-d.start.y,v=len(a.v);
 const float turn=turnTo(headingOf(d.way)-clamp(off*.0042f,-.85f,.85f),a.yaw),most=h<30?.12f:.42f;
 const float line=mx(0,before)*slope;float climb=-v*slope+(line-h)*.32f;if(before>line/mx(.01f,slope)+1)climb=0;climb=clamp(climb,-11,5);
 const float g=groundAt(a.p.x,a.p.z),above=a.p.y-fleet[a.model].spec.height-mx(g,-3.9f);if(before<260||above<16)climb=mx(climb,-mx(.9f,above*.30f));
 if(before>300&&above<30&&d.sinking<2)climb=mx(climb,2);
 // One that sinks more than it is asked to is held off harder, and carries more speed to do it with.
 const float wanted=climb,low=clamp((45-above)/25,0,1);if(a.v.y<climb+.4f)climb+=mn(d.sinking,9)*low;
 const float pace=slowest(a)*(h<14?1.f:before>1500?1.35f:1.1f)+mn(d.sinking*6.f,18)*(above>2);hold(a,d,clamp(turn*1.5f,-most,most),climb,pace,dt,above<14?.125f:.3f); // not so far up that the tail is firstd.wanted=wanted;
 if(h<14)a.braking=0;if(!a.gearLost)a.gearDown=before<1700||h<110;
}
static void roll(State& a,Duty& d,float dt){
 (void)dt;const float v=len(a.v);a.pitchStick=a.bankStick=0;a.thrust=-1;a.braking=1;const V across{-d.way.z,0,d.way.x};
 float off=dot(a.p-d.start,across);const bool strip=Apron::protects(a.p)&&ab(d.way.x)>.99f;
 if(strip&&d.aim==Down&&v<13){
  // Off the runway on the side away from the terminal, where nothing stands.
  const float half=span(a.model)*.5f+3,z=Apron::centreZ();const V box{a.p.x+75,0,z-68};const float g=groundAt(box.x,box.z);
  if(!blocked({box.x,g+3.2f,z-45},{80,2.4f,24})&&!blocked({box.x,g+5.5f,z-68},{80,1.9f,half}))d.aim=Aside;
  else if(a.p.x<streetOrigin.x+World::air.x+World::air.half-170){a.braking=0;a.thrust=clamp((11-v)*.4f,-1,1);}
 }
 if(d.aim==Aside){off=a.p.z-(Apron::centreZ()-68);if(off>5||ab(turnTo(headingOf(d.way),a.yaw))>.12f){a.braking=v>9;a.thrust=clamp((8-v)*.4f-a.throttle*.3f,-1,1);}}
 a.rudder=clamp(turnTo(headingOf(d.way)-clamp(off*(d.aim==Aside?.03f:.012f),-.7f,.7f),a.yaw)*2.2f,-1,1);
 if(a.throttle>.16f)a.thrust=mn(a.thrust,0);
 if(v<.15f&&a.braking){if(d.aim!=Done)tell(a,hurt(a)?"The crew has brought it down":"Landed");d.aim=Done;a.engine=0;a.throttle=0;a.thrust=0;a.rudder=0;if(hurt(a))a.door=1;} // everybody off, down the steps
}
static void fly(State& a,float dt){
 if(!able(a)||(a.grounded&&!dutyOf(a))){if(!a.exists||a.pilot||a.crashed)relieve(a);return;}
 Duty& d=take(a);d.age=a.age;++d.since;a.assist=0;
 if(a.grounded){if(d.aim<Down){d.aim=Down;d.since=0;if(!(ab(d.way.x)>.5f||ab(d.way.z)>.5f)){d.start=a.p;d.way=forward(a.yaw);}}roll(a,d,dt);return;}
 if(d.aim>=Down){
  // A bounce is still a landing: wings level, power off, and let it settle again.
  const float up=a.p.y-fleet[a.model].spec.height-mx(groundAt(a.p.x,a.p.z),-4);
  if(up<9){hold(a,d,0,-mx(.9f,up*.35f),len(a.v),dt,.11f);a.thrust=-1;a.braking=0;return;}
  d.aim=Round;d.since=0;}
 const bool bad=hurt(a);if(!a.engine&&Systems::thrust(a)>.05f)a.engine=1;
 const float ground=groundAt(a.p.x,a.p.z),h=a.p.y-fleet[a.model].spec.height-mx(ground,-4),v=len(a.v),cruise=speed(a.model);
 const bool strip=World::air.half>0;
 if(d.aim==Cruise&&(bad||!anyoneIn(a))){d.aim=strip?int(Round):int(Field);d.since=0;if(bad)tell(a,strip?"Mayday    /    The crew is making for the airport":"Mayday    /    The crew is looking for somewhere to land");}
 const float steep=bad?.34f:.42f,gentle=bad?.62f:.78f;
 if(d.aim==Cruise){
  const V c=a.p-streetOrigin-World::middle;const float out=mx(ab(c.x),ab(c.z));if(out>World::reach*.86f)d.back=true;if(out<World::reach*.45f)d.back=false;
  if(d.back)d.heading=headingOf(-c);
  hold(a,d,clamp(turnTo(d.heading,a.yaw)*1.2f,-.32f,.32f),clamp((d.height-a.p.y)*.09f,-7,9),cruise*gentle,dt);if(h>60)a.gearDown=0;return;
 }
 // Sinking when it ought to climb: how long is left, and is that long enough?
 d.sinking+=(mx(0,d.wanted-a.v.y-1)-d.sinking)*dt*.4f;
 if(d.aim==Round||d.aim==Final){
  runwayLine(d);const V r=a.p-d.start;const float before=-r.x,off=r.z,left=h/mx(.5f,-a.v.y),far=d.aim==Final?mx(0,before):len(V{before-3300,0,off})+3300;
  if(d.since>120&&(Systems::thrust(a)<.12f||(d.sinking>2.5f&&left*v<far))&&!(before>0&&before<h*9&&ab(off)<before*.3f)){d.aim=Field;d.since=0;d.strip=false;d.tried=0;tell(a,"We cannot make the airport    /    Brace for a field");}
 }
 if(d.aim==Round){
  // Getting away from them, and the airport still a long way off: down while there is a choice.
  const V gone=a.p-d.start;const float far=__builtin_sqrtf(gone.x*gone.x+gone.z*gone.z);d.wild=d.since>120&&far>mx(2500,h*9)&&failing(a,d)?d.wild+1:0;
  if(d.wild>90){d.aim=Field;d.since=0;d.strip=false;d.tried=0;tell(a,"We are losing her    /    Brace    /    Putting down in a field");}
 }
 if(d.aim==Round){
  const V r=a.p-d.start;const float before=-r.x,off=r.z;
  V to{d.start.x-3900,0,d.start.z+(off<0?-900.f:900.f)};const V gap=to-a.p;const float away_=__builtin_sqrtf(gap.x*gap.x+gap.z*gap.z);
  if(away_<520||(before>2500&&before<5200&&ab(off)<mn(1100.f,before*.4f)&&ab(turnTo(1.5707963f,a.yaw))<1.1f)){d.aim=Final;d.since=0;}
  else{hold(a,d,clamp(turnTo(headingOf(gap),a.yaw)*1.2f,-steep,steep),clamp((330-h)*.1f,-7,8),mx(slowest(a)*1.3f,cruise*(bad?.55f:.62f)),dt);if(h>60&&!a.gearLost)a.gearDown=0;return;}
 }
 if(d.aim==Final){
  const V r=a.p-d.start;const float before=-r.x;
  // Too high or too far to one side to put it down: round again, if it will climb.
  if(before<350&&before>-400&&h>14&&(ab(r.z)>26||h>mx(0,before)*.085f+42)&&Systems::thrust(a)>.4f&&d.sinking<2.5f){d.aim=Round;d.since=0;return;}
  if(before<-World::air.half*1.1f&&Systems::thrust(a)>.4f){d.aim=Round;d.since=0;return;}
  follow(a,d,.075f,dt);return;
 }
 if(!d.strip||(h>70&&d.tried<90))search(a,d);
 if(!d.strip){
  // Nowhere yet. Turn for the middle of the map if it is running out, and never fly it
  // into the floor still looking: what lies ahead will have to do.
  const V c=a.p-streetOrigin-World::middle;const bool out=mx(ab(c.x),ab(c.z))>World::reach*.78f;const float bankTo=out?clamp(turnTo(headingOf(-c),a.yaw)*1.2f,-steep,steep):0;
  if(h>110&&h>-a.v.y*11){hold(a,d,bankTo,out&&h<700?-1.5f:-4,mn(slowest(a)*1.15f+d.sinking*2.5f,mx(cruise*.75f,slowest(a)*1.15f)),dt);return;}
  const V f=forward(a.yaw),to=a.p+f*mx(240,h*7);d.strip=true;d.best=999;d.start={to.x,mx(groundAt(to.x,to.z),-3.9f),to.z};d.way=f;
 }
 const float before=-dot(a.p-d.start,d.way);if(before<-420&&h>60){d.strip=false;d.tried=0;return;}
 follow(a,d,clamp(h/mx(120,before),.05f,.2f),dt);
}
static bool flying(const State& a){return able(a)&&!a.grounded&&dutyOf(a);}
}
