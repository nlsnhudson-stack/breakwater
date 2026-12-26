// The anti-aircraft gun: two barrels, one after the other, throwing shells that
// burst on whatever they meet, or in the air as they pass close to an aircraft.
struct FlakShell {V p,was,dir;float speed;int born,owner;const Flight::State* skip;bool live;};
static FlakShell flaks[40];
constexpr float flakSpeed=430;
// How far the nearest part of an aircraft's body is from a point.
static float hullGap(Flight::State& a,V p,V& at){
 float best=1e9f;Flight::Bind use(a);auto& m=Flight::fleet[a.model];
 for(int j=0;j<m.n;j++){auto& b=m.samples[j];if(Flight::cutOut(a,b)||a.piece[Flight::fragment(a,b)].away)continue;const V q=Flight::probeWorld(b);const float d=len(q-p)-b.r;if(d<best){best=d;at=q;}}
 return best;
}
static void flakBurst(V p,V dir,bool air,int owner){
 // A hard white flash, a ball of fire no bigger than a car, and a black puff that hangs there.
 for(int i=0;i<2;i++)puff({p,.34f+.12f*i,0x2c2622,PuffVisualOnly|1048576u|2u,dir*(air?14.f:-2.f)+V{0,1.5f*i,0}});
 puff({p,air?.9f:.4f,0xffb45a,PuffVisualOnly|PuffSpark|4u,air?dir*18.f:dir*-6.f});
 puff({p,air?.42f:.26f,0x26231f,PuffVisualOnly|1048576u|1u,dir*(air?9.f:-1.f)+V{0,.6f,0}});
 Render::GPU::glare(p,1.5f,(simTick-1+Phys::blend)/60.f);
 Audio::cue(Audio::Burst,p,air?.8f:.6f);jolt(p,1.6f,.4f);(void)owner;
}
static void flakFire(int who,const Camera& cam,const Flight::State* skip){
 auto& s=seats[who];++s.shots;s.heat=mn(1,s.heat+.06f);
 int slot=0;for(int i=0;i<40;i++)if(!flaks[i].live){slot=i;break;}else if(flaks[i].born<flaks[slot].born)slot=i;
 const float side=s.shots&1?.10f:-.10f,a=6.2831853f*dice(U(s.shots),U(simTick)),b=.0015f+.004f*s.heat;
 const V dir=norm(cam.dir+cam.right*(cosf(a)*b)+cam.up*(sinf(a)*b)),from=muzzle(cam,1.6f,side,.19f);
 Meet m=trace(cam.eye,dir,900,skip);const V to=m.dist<2.5f?cam.eye:from;
 flaks[slot]={to,to,m.dist<2.5f?dir:norm(m.p-from),flakSpeed,simTick,who,skip,true};
 const V out=norm(cam.right*(side>0?1.f:-1.f)+cam.up*.4f);
 shells[shellAt]={cam.eye+cam.dir*.5f+cam.right*side-cam.up*.2f,out*(1.9f+.6f*dice(U(s.shots),5)),dice(U(s.shots),8)*6,floorY(cam.eye,2.6f)+.03f,simTick,2.4f};shellAt=(shellAt+1)%36;
 Render::GPU::glare(from+dir*.4f,.75f,(simTick-1+Phys::blend)/60.f,1);
 puff({from+dir*.3f,.10f,0x8d877e,PuffVisualOnly|257u,dir*7.f});
 Audio::cue(Audio::FlakShot,from,.95f);jolt(cam.eye,1,.34f);Crowd::shot(from,m.p);
}
static void flakStep(){
 for(auto& f:flaks)if(f.live){
  const int age=simTick-f.born;const float go=f.speed/60;f.was=f.p;
  // Fused by nearness: it goes off beside an aircraft rather than sailing past.
  bool done=false;
  for(int i=0;i<Flight::totalPlanes()&&!done;i++){
   auto& a=Flight::at(i);if(!a.exists||&a==f.skip||a.grounded)continue;
   const V d=a.p-f.p;const float along=clamp(dot(d,f.dir),0,go),reach=Flight::length(a.model)*.75f+5;const V near=f.p+f.dir*along;
   if(len(a.p-near)>reach)continue;V at;const float gap=hullGap(a,near,at);if(gap>3.2f)continue;
   const V hit=near+(at-near)*.55f;execute({simTick,-7,hit,f.dir,mx(2.1f,gap*.6f+1.6f)},true);
   flakBurst(near,f.dir,true,f.owner);f.live=false;done=true;
  }
  if(done)continue;
  Meet m=trace(f.p,f.dir,go+.05f,age<30?f.skip:nullptr);
  if(m.row!=-1){
   f.live=false;const V at=m.p-f.dir*.1f;
   if(m.row<=-100||m.row==-4)strike(m,.95f,.6f,1,.75f);else execute({simTick,0,m.p+f.dir*.25f,f.dir,.86f,.66f,2},true);
   if(m.row<=-100&&!Marine::tagged(m.row)){auto& a=Actors::states[-100-m.row];if(a.parked){Road::giveVelocity(a,Road::parkedVelocity(a)+norm(V{f.dir.x,.001f,f.dir.z})*1.6f);a.moving=true;}}
   Crowd::blast(at,1.1f);flakBurst(at,f.dir,false,f.owner);continue;
  }
  f.p+=f.dir*go;
  if(age>150){f.live=false;flakBurst(f.p,f.dir*.2f,true,f.owner);}
 }
}
// The aircraft nearest the sights, and where to aim so that shell and aircraft meet.
static bool flakLead(int who,const Camera& c,V& at,V& target){
 float best=.90f;bool found=false;
 for(int i=0;i<Flight::totalPlanes();i++){
  auto& a=Flight::at(i);if(!a.exists||a.crashed||a.grounded||&a==Flight::aboard(who))continue;
  const V d=a.p-c.eye;const float l=len(d);if(l>1300||l<8)continue;const float q=dot(d,c.dir)/l;if(q<best)continue;
  best=q;found=true;target=a.p;float t=l/flakSpeed;for(int k=0;k<3;k++)t=len(a.p+a.v*t-c.eye)/flakSpeed;at=a.p+a.v*t;
 }
 return found;
}
