// The weapons of Studio maps: a machine gun, a rocket launcher, explosives
// that are planted one after another and set off together, and a sledgehammer.
// Every hit goes through the shared journal, so saves and replays keep working.
// Tool slots reuse four existing numbers. Aircraft cabins already know them.
Camera guestView();
namespace Flight {void reloadRails();}
namespace Crowd {static bool intercept(V,V,V&);}
namespace Arsenal {
enum {Sledge=0,Launcher=2,Flak=3,Guided=4,Explosives=7,Gun=15};
constexpr int kinds=6,order[kinds]={Gun,Flak,Launcher,Guided,Explosives,Sledge};
static const char* titles[kinds]={"Machine gun","Anti-aircraft gun","Rocket launcher","Guided missile","Explosives","Sledgehammer"};
static const char* hints[kinds]={"Hold to fire","Hold to fire    /    Shells burst beside aircraft","Fires a rocket    /    Reloads by itself","Fire, steer it, and fire again to set it off","Plant as many as you like, then detonate","Up close    /    Hold to keep swinging"};
constexpr U colours[kinds]={0xffc247,0xf4e06a,0xff6a3d,0xff4f7b,0x9fd356,0x6fc3ff};
constexpr int wait[kinds]={5,9,84,100,15,34};
static int index(int tool){for(int i=0;i<kinds;i++)if(order[i]==tool)return i;return 0;}
static int next(int tool,int step){return order[(index(tool)+step+kinds)%kinds];}
// Inside an aircraft's cabin the two new ones work as the two they are like.
static int cabinTool(int tool){return tool==Flak?Gun:tool==Guided?Launcher:tool;}
static int& held(int who){return who?Toy::guestSelected:Toy::selected;}

struct Seat {int fired,used,shots,swing,picked,signal;float heat;bool struck;};
static Seat seats[2];
struct Rocket {V p,dir;float speed;int born,owner;const Flight::State* skip;bool live,guided;int target;V aim;};
static void steer(Rocket& r);
static Rocket rockets[12];
// One fired inside an aircraft flies in the aircraft, not in the town.
struct Dart {const Flight::State* of;V from,to;int born,ticks,part;};static Dart darts[4];static int dartAt;
struct Charge {
 enum Base {World,Vehicle,Boat,Aircraft,Falling};
 V p,n,up,a,b;float drop;int base,id,born,fuse,owner;bool live;
};
constexpr int most=80;
static Charge charges[most];
struct Tracer {V a,b;int born;};static Tracer tracers[24];static int tracerAt;
struct Shell {V p,v;float spin,floor;int born;float size;};static Shell shells[36];static int shellAt;
struct Blast {V p;float r;int born;};static Blast blasts[12];static int blastAt;
static float shake[2],punch[2];

static float dice(U a,U b){U h=a*2654435761u^b*2246822519u;h^=h>>15;h*=3266489917u;h^=h>>13;return float(h>>8)*(1.f/16777216.f);}
static V hazeAt;static int hazeTo;static float hazePower;
static void dropAll();
static void clear(){
 Phys::rushing=Phys::slammed=0;hazeTo=0;
 memset(rockets,0,sizeof rockets);dropAll();memset(charges,0,sizeof charges);
 memset(tracers,0,sizeof tracers);memset(shells,0,sizeof shells);memset(blasts,0,sizeof blasts);
 for(auto& s:seats){s={};s.fired=s.used=s.swing=s.picked=s.signal=-10000;s.struck=true;}
 shake[0]=shake[1]=0;tracerAt=shellAt=blastAt=0;if(mapMode){Crowd::clearAll();Flight::dropPieces();memset(darts,0,sizeof darts);}
}
static void start(){
 for(int i=0;i<kinds;i++){Toy::names[order[i]]=titles[i];Toy::palette[order[i]]=colours[i];}
 Toy::selected=Toy::guestSelected=Gun;clear();
}
static bool guiding(int who);static void fireball(V p,V dir,float r);static void explode(V p,V dir,float r,int owner);
static bool ready(int who){
 if(guiding(who))return false;auto& s=seats[who];return simTick-s.fired>=wait[index(held(who))]&&simTick-s.picked>=8;
}
static void motion(int who){if(ready(who))seats[who].fired=simTick;}
// Inside an aircraft the cabin's own cuts do the damage.
static bool trigger(int who){return simTick-seats[who].fired<2&&seats[who].used<seats[who].fired;}
static void spent(int who){
 auto& s=seats[who];s.used=simTick;V p=(who?guest:user).eye;int k=held(who);
 if(k==Gun||k==Flak){punch[who]=mn(1.4f,punch[who]*.6f+.5f);++s.shots;s.heat=mn(1,s.heat+.085f);Audio::cue(k==Flak?Audio::FlakShot:Audio::GunShot,p,.82f);}
 else if(k==Sledge)Audio::cue(Audio::HammerHit,p,.7f);else if(k==Explosives)Audio::cue(Audio::ChargeSet,p,.7f);
}
static void pick(int who,int tool){
 if(guiding(who))return;
 if(held(who)!=tool)seats[who].picked=simTick;
 held(who)=tool;seats[who].fired=simTick-1000;seats[who].struck=true;notice(titles[index(tool)]);
}
static int planted(int who){int n=0;for(auto& c:charges)n+=c.live&&c.owner==who&&!c.fuse;return n;}

// What a line meets first. The shared aim is put back afterwards.
struct Meet {int row,source;V p,n,dir;float dist;};
static Meet trace(V from,V dir,float limit,const Flight::State* skip=nullptr){
 Meet m={-1,-1,{},{},dir,limit};
 m.row=ray(from,dir,m.dist,m.n,skip);
 int car=Actors::trafficRay(from,dir,m.dist,m.n);if(car>=0)m.row=-100-car;
 int boat=Marine::trace(from,dir,m.dist,m.n);if(boat>=0)m.row=Marine::tag(boat);
 m.p=from+dir*m.dist;m.source=m.row==-2?Phys::raySource:m.row;
 return m;
}
static U stuff(const Meet& m){return m.source>=0?boxes[m.source].flags&255:m.row<=-100||m.row==-4?4:m.row==-3?1:0;}
static U paint(const Meet& m){return m.source>=0?boxes[m.source].rgb:m.row<=-100?0x8d949b:m.row==-3?0x6b5a43:0x9a9690;}
// One struck place, whatever it belongs to. Radius is in metres of the hole.
static bool strike(const Meet& m,float hole,float energy,int mode,float dent){
 if(m.row==-1)return false;
 if(Marine::tagged(m.row)){Marine::hit(m.row,m.p,hole);return true;}
 if(m.row==-4||m.row==-6)return execute({simTick,m.row==-4?-7:-6,m.p,m.dir,hole},true)>0;
 if(m.row<=-100)return execute({simTick,m.row,Actors::localHit(-100-m.row,m.p),m.dir,dent},true)>0;
 float r=hole/Phys::biteReach(int(stuff(m)));
 return execute({simTick,0,m.p+m.dir*(hole*.33f),m.dir,r,energy,mode},true)>0;
}
static void jolt(V p,float r,float amount){
 for(int i=0;i<1+int(split);i++){float d=len((i?guest:user).eye-p);shake[i]=mx(shake[i],amount*clamp(1-(d-r)/(r*7.f),0,1));}
}
static void fireball(V p,V dir,float r){
 // White core, rolling fire, soil and dust.
 puff({p,1.f,0xffb45a,PuffVisualOnly|(mapMode?PuffSpark:0u)|4u,{0,3,0}});
 if(mapMode)puff({p+V{0,.2f*r,0},clamp(r*.3f,.6f,1.f),0xffb45a,PuffVisualOnly|PuffSpark|4u,V{0,9,0}-dir*6.f});
 if(!mapMode)puff({p,1.f,0xff7a22,PuffVisualOnly|524288u|3u,V{0,2.4f,0}-dir*1.5f});
 for(int i=0;i<(mapMode?0:6);i++){
  // Fire runs back out along the surface and curls up at its edge.
  float a=i*1.0472f+dice(U(simTick),U(i+31));V side=norm(cross(ab(dir.y)<.9f?V{0,1,0}:V{1,0,0},dir)),over=cross(dir,side);
  V out=norm(side*cosf(a)+over*sinf(a)-dir*.45f+V{0,.35f,0});
  puff({p+out*(r*(.18f+.14f*dice(U(i),U(simTick)))),1.f,0xff7a22,PuffVisualOnly|524288u|3u,out*(r*(2.1f+1.3f*dice(U(simTick),U(i))))});
 }
 for(int i=0;i<(mapMode?0:5);i++){
  float a=i*1.2566f+dice(U(simTick),U(i));V out={cosf(a),.35f+.5f*dice(U(i),U(simTick)),sinf(a)};
  puff({p+out*(r*.22f),.78f,i&1?0x4a4541u:0x8b8177u,PuffVisualOnly|(i&1?257u:7u),out*(5.f+4.f*dice(U(simTick),U(i+9)))});
 }
 if(!mapMode)puff({p+V{0,r*.3f,0},.9f,0x3a3633,PuffVisualOnly|524288u|257u,{0,2.2f,0}});
 if(mapMode){
  auto die=[&](int i,int k){return dice(U(i*7+k),U(simTick+k*13));};
  for(int i=0;i<3;i++)puff({p+V{(die(i,1)-.5f)*r*.35f,r*(.10f+.13f*i),(die(i,2)-.5f)*r*.35f}-dir*(r*.12f),.34f+.205f*r,0x2c2622,PuffVisualOnly|1048576u|2u,V{0,r*(.35f+.3f*i),0}-dir*(r*.5f)});
  for(int i=0;i<6;i++){const float a=i*1.0472f+die(i,3);V out=norm(V{cosf(a),.18f+.7f*die(i,4),sinf(a)}-dir*.4f);puff({p+out*(r*.2f),.22f+.125f*r,0x332b25,PuffVisualOnly|1048576u|2u,out*(r*(1.7f+1.5f*die(i,5)))});}
  for(int i=0;i<7;i++){const float a=i*.8976f+die(i,6)*.8f;V out=norm(V{cosf(a),.45f+1.1f*die(i,7),sinf(a)}-dir*.5f);puff({p+out*(r*.15f),.20f+.07f*r*die(i,8),0x4b443d,PuffVisualOnly|1048576u|4u,out*(7.f+r*2.2f*(.5f+die(i,9)))});}
  // The flash on the street, a skirt of dust along the ground, and a column.
  Render::GPU::glare(p-dir*.5f+V{0,.5f,0},r,(simTick-1+Phys::blend)/60.f);
  for(int i=0;i<6;i++){float a=i*1.0472f+2*dice(U(simTick),U(i+61));puff({p+V{cosf(a)*r*.3f,.2f,sinf(a)*r*.3f},.20f+.045f*r,0x8a8072,PuffVisualOnly|1048576u|3u,V{cosf(a),.02f,sinf(a)}*(r*(3.0f+1.8f*dice(U(i),U(simTick+3))))});}
  for(int i=0;i<4;i++)puff({p+V{(dice(U(i),U(simTick+5))-.5f)*r*.5f,.4f+i*r*.24f,(dice(U(i+4),U(simTick+5))-.5f)*r*.5f},.16f+.085f*r+.04f*i,0x4a443e,PuffVisualOnly|1048576u|1u,{0,r*(.35f+.5f*i),0}});
 }
 if(mapMode)Audio::cue(Audio::BigBlast,p,clamp(.36f+.19f*r,.38f,1.f));
 else {Audio::cue(Audio::Burst,p,1);Audio::cue(Audio::BigBlast,p,1);}
 jolt(p,r,1);
}
static void explode(V p,V dir,float r,int owner){
 blasts[blastAt]={p,r,simTick};blastAt=(blastAt+1)%12;
 Phys::Structure::scorch(p,r);
 execute({simTick,0,p,dir,r,.92f,2},true);
 Marine::blast(p,r);Crowd::blast(p,r);
 if(owner>=0)execute({simTick,-7,p,dir,r*.82f},true); // an aircraft that blows up has its own damage already
 for(int i=Actors::nRoad;i<Actors::nRoad+Actors::streetCars;i++){
  auto& a=Actors::states[i];if(a.hidden)continue;
  V d=a.p+V{0,.7f,0}-p;float size=Actors::halfLength(Actors::seeds[i].kind),gap=len(d)-size*.6f;
  if(gap>r*1.5f)continue;
  float force=clamp(1.15f-gap/(r*1.5f),.12f,1);
  V q=Actors::localHit(i,p);float w=Actors::halfWidth(Actors::seeds[i].kind);
  q={clamp(q.x,-size,size),clamp(q.y,.25f,1.5f),clamp(q.z,-w,w)};
  execute({simTick,-100-i,q,norm(V{d.x,0,d.z}),r*.42f*force,0,2},true);
  // Close to a big charge the shell folds in and the tank goes a moment later.
  if(mapMode&&!replay&&owner>=0&&r>2&&force>.62f&&Cars06::mersey(Actors::seeds[i].kind)&&Cars06::model(Actors::seeds[i].kind)<Cars06::railModel){
   auto& hurt=Actors::dents[i];if(!hurt.exploded){CarCuts::buckle(Actors::seeds[i].kind,a.p,a.dir,.55f*force);hurt.wear=mx(hurt.wear,.8f);hurt.fuel=mx(hurt.fuel,.6f);hurt.fire=mx(hurt.fire,.86f+.05f*force);hurt.disabled=true;}
  }
  if(a.parked&&!replay){
   V away=norm(V{d.x,0,d.z});float heavy=clamp(4.4f/mx(1,size*w),.25f,1.3f);
   Road::giveVelocity(a,Road::parkedVelocity(a)+away*(9.5f*force*heavy));
   a.dwell+=(dice(U(i),U(simTick))-.5f)*3.2f*force*heavy;a.moving=true;
  }
 }
 for(auto& c:charges)if(c.live&&!c.fuse&&len(c.p-p)<r*1.15f)c.fuse=simTick+3+int(3*dice(U(c.born),7));
 fireball(p,dir,r);
}

static V muzzle(const Camera& c,float out,float side,float down){return c.eye+c.dir*out+c.right*side-c.up*down;}
static void shoot(int who,const Camera& cam,const Flight::State* skip){
 auto& s=seats[who];++s.shots;
 float spread=(.0016f+.0125f*s.heat*s.heat)*(1-.55f*aim06[who]),a=6.2831853f*dice(U(s.shots),U(simTick)),b=spread*__builtin_sqrtf(dice(U(simTick),U(s.shots+77)));
 s.heat=mn(1,s.heat+.085f);
 V dir=norm(cam.dir+cam.right*(cosf(a)*b)+cam.up*(sinf(a)*b));
 Meet m=trace(cam.eye,dir,420,skip);
 V from=muzzle(cam,.95f,.17f,.13f);
 const bool person=Crowd::intercept(cam.eye,m.p,m.p);
 tracers[tracerAt]={from,m.p,simTick};tracerAt=(tracerAt+1)%24;
 V side=norm(cam.right+cam.up*.45f+cam.dir*(-.12f+.2f*dice(U(s.shots),3)));
 shells[shellAt]={cam.eye+cam.dir*.42f+cam.right*.23f-cam.up*.15f,side*(2.1f+.9f*dice(U(s.shots),5)),dice(U(s.shots),8)*6,floorY(cam.eye,2.6f)+.02f,simTick};shellAt=(shellAt+1)%36;
 Audio::cue(Audio::GunShot,from,.82f);
 Render::GPU::glare(from+dir*.3f,.42f,(simTick-1+Phys::blend)/60.f,1);punch[who]=mn(1.4f,punch[who]*.6f+.5f);jolt(cam.eye,1,.13f);
 if(person||m.row==-1)return;
 U mat=stuff(m);
 // A round chips stone, bores timber and shatters a pane.
 // An aircraft it only dents.
 if(mapMode&&m.row==-4){if(!News::shot(m.p,dir))Flight::dentAt(m.p,dir);}else strike(m,mat==5?.34f:mat==6?.15f:mat==4?.09f:.17f,.24f,1,.085f);
 bool metal=mat==4;
 if(m.row!=-13)puff({m.p+m.n*.03f,metal?.16f:.06f,metal?0xffc861u:paint(m),PuffVisualOnly|(metal?4u|PuffSpark:mat),m.n*(metal?5.f:3.4f)+dir*-1.2f});
}
// What leaves a tube when it is fired: a ball of fire at the mouth and sparks,
// a jet out of the back three times as strong, and the dust it lifts behind.
struct Back {V p,dir;int born;float size;};static Back backs[4];static int backAt;
static void blow(int who,const Camera& cam,V from,V dir,float size){
 (void)who;const V tail=muzzle(cam,-.55f,.2f,.03f);backs[backAt]={tail,-cam.dir,simTick,size};backAt=(backAt+1)%4;
 Render::GPU::glare(from+dir*.5f,1.5f*size,(simTick-1+Phys::blend)/60.f,2);
 puff({from+dir*.3f,.5f,0xffb45a,PuffVisualOnly|PuffSpark|4u,dir*22.f});puff({tail,.7f,0xffb45a,PuffVisualOnly|PuffSpark|4u,cam.dir*-26.f});
 for(int i=0;i<3;i++)puff({from+dir*(.5f+.7f*i),.16f+.05f*i,0xb6b0a6,PuffVisualOnly|257u,dir*(12.f-3.f*i)+V{0,.5f,0}});
 for(int i=0;i<4;i++)puff({tail-cam.dir*(.4f+.8f*i),(.18f+.07f*i)*size,0x9c958a,PuffVisualOnly|1048576u|3u,cam.dir*(-15.f+2.f*i)+V{0,.7f,0}});
 V n;float d=4.5f;const V down=norm(-cam.dir*1.f+V{0,-1,0});if(ray(tail,down,d,n)!=-1)for(int i=0;i<4;i++){const float a=i*1.5708f+dice(U(simTick),U(i));puff({tail+down*(d-.15f),.24f*size,0x968a78,PuffVisualOnly|1048576u|3u,V{cosf(a)*6.f,.05f,sinf(a)*6.f}-V{cam.dir.x,0,cam.dir.z}*5.f});}
}
static void launch(int who,const Camera& cam,const Flight::State* skip,bool homing=false){
 int slot=0;for(int i=0;i<12;i++)if(!rockets[i].live){slot=i;break;}else if(rockets[i].born<rockets[slot].born)slot=i;
 Meet m=trace(cam.eye,cam.dir,420,skip);
 V from=muzzle(cam,.8f,.15f,.09f);if(m.dist<2.2f)from=cam.eye;
 V dir=m.dist<2.2f?cam.dir:norm(m.p-from);
 rockets[slot]={from+dir*mn(.75f,mx(0,m.dist-2)),dir,34,simTick,who,skip,true,homing,-1,m.p};
 // Back blast out of the venturi, flash and smoke at the mouth.
 blow(who,cam,from,dir,1);
 Audio::cue(Audio::RocketFire,from,1);jolt(cam.eye,1,.62f);
}
static V level(V n){V v=V{0,1,0}-n*n.y;if(len(v)<.2f)v=ab(n.x)<.9f?V{1,0,0}-n*n.x:V{0,0,1}-n*n.z;return norm(v);}
static bool plant(int who,const Camera& cam,const Flight::State* skip){
 Meet m=trace(cam.eye,cam.dir,4.4f,skip);
 if(m.row==-1){notice("Too far away    /    Step up to a surface");return false;}
 if(m.row==-13){notice("Aim at a surface or a vehicle");return false;}
 Charge* c=nullptr;for(auto& q:charges)if(!q.live){c=&q;break;}
 if(!c){notice("Every charge is in place    /    Detonate them first");return false;}
 V n=norm(m.n);if(dot(n,cam.dir)>0)n=-n;
 // On a floor or roof the block faces the way the player is looking.
 V up=level(n);if(ab(n.y)>.8f){V f=cam.dir-n*dot(cam.dir,n);if(len(f)>.1f)up=norm(f);}
 *c={m.p+n*.026f,n,up,{},{},0,Charge::World,m.source,simTick,0,who,true};
 if(m.row==-2||m.row==-6||m.source<0&&m.row!=-3)c->base=Charge::Falling;
 if(m.row<=-20){
  if(Marine::tagged(m.row)){
   auto& b=Marine::fleet.boats[Marine::slot(m.row)];c->base=Charge::Boat;c->id=Marine::slot(m.row);
   c->a=Marine::Hull::local(b.damage,Marine::relative(b,c->p-b.m.p));c->b=Marine::relative(b,n);c->up=Marine::relative(b,up);
  }else{
   auto& a=Actors::states[-100-m.row];V r={-a.dir.z,0,a.dir.x};c->base=Charge::Vehicle;c->id=-100-m.row;
   V d=c->p-a.p;c->a={dot(d,a.dir),d.y,dot(d,r)};c->b={dot(n,a.dir),n.y,dot(n,r)};c->up={dot(up,a.dir),up.y,dot(up,r)};
  }
 }else if(m.row==-4){
  int best=-1;float gap=1e9f;
  for(int i=0;i<Flight::totalPlanes();i++){auto& a=Flight::at(i);if(a.exists&&len(a.p-c->p)-Flight::length(a.model)<gap){gap=len(a.p-c->p)-Flight::length(a.model);best=i;}}
  if(best>=0){auto q=Flight::at(best).orient();c->base=Charge::Aircraft;c->id=best;c->a=q.inverse(c->p-Flight::at(best).p);c->b=q.inverse(n);c->up=q.inverse(up);}
 }
 Audio::cue(Audio::ChargeSet,c->p,.7f);
 char line[90];int count=planted(who);
 sprintf(line,"%d charge%s planted    /    G or L2 to detonate",count,count==1?"":"s");notice(line);
 return true;
}
static bool detonate(int who){
 if(replay)return false;
 int n=0;
 for(;;){
  // Oldest first, so a line of charges runs in the order it was laid.
  Charge* c=nullptr;for(auto& q:charges)if(q.live&&q.owner==who&&!q.fuse&&(!c||q.born<c->born))c=&q;
  if(!c)break;c->fuse=simTick+16+7*n++;
 }
 if(!n)return false;
 seats[who].signal=simTick;Audio::cue(Audio::ChargeSet,(who?guest:user).eye,1);
 char line[60];sprintf(line,"%d charge%s detonated",n,n==1?"":"s");notice(line);
 return true;
}
static void swing(int who){auto& s=seats[who];s.swing=simTick;s.struck=false;Audio::cue(Audio::HammerSwing,(who?guest:user).eye,.6f);}
static void land(int who){
 auto& s=seats[who];s.struck=true;Crowd::swing((who?guest:user).eye,forward((who?guest:user).yaw));
 if(Flight::aboard(who)&&!Flight::aboard(who)->walkers[who].inside)return;
 Camera cam=who?guestView():getCamera();V eye=(who?guest:user).eye;
 Meet m=trace(cam.eye,cam.dir,2.9f+len(cam.eye-eye));
 if(m.row==-1)return;
 U mat=stuff(m);
 float hole=mat==5?.95f:mat==6||mat==7?.62f:mat==3?.52f:mat==0?.44f:mat==4?.30f:mat==1||mat==2?.26f:.5f;
 strike(m,hole,.62f,1,.52f);
 if(m.row<=-100&&!Marine::tagged(m.row)){
  auto& a=Actors::states[-100-m.row];
  if(a.parked){float w=Actors::halfLength(Actors::seeds[-100-m.row].kind);Road::giveVelocity(a,Road::parkedVelocity(a)+norm(V{cam.dir.x,0,cam.dir.z})*(2.6f/mx(1,w*.5f)));a.moving=true;}
  Audio::cue(Audio::CarCrash,m.p,.5f);
 }
 if(m.row!=-13)for(int i=0;i<2;i++)puff({m.p+m.n*.05f,.3f,mat==4?0xffc861u:paint(m),PuffVisualOnly|mat,m.n*(3.f+i*2.f)+V{0,.8f,0}});
 Audio::Mixer::send(Audio::HammerHit,m.p,mat==4?.7f:.95f,{},int(mat));jolt(eye,1,.34f);
}
static void cabinRocket(const Flight::State& a,int who,V from,V to,int ticks){
 darts[dartAt]={&a,from,to,simTick,ticks,Flight::pieceNow};dartAt=(dartAt+1)&3;const auto q=a.orient();const V p=a.p+q.rotate(from),d=norm(q.rotate(to-from));
 Render::GPU::glare(p+d*.4f,1.1f,(simTick-1+Phys::blend)/60.f,2);
 for(int i=0;i<3;i++)puff({p+d*(.3f+.6f*i),.12f+.05f*i,0xb6b0a6,PuffVisualOnly|257u,a.v+d*(8.f-2.f*i)});
 for(int i=0;i<3;i++)puff({p-d*(.9f+.8f*i),.16f+.06f*i,0x9c958a,PuffVisualOnly|1048576u|3u,a.v-d*(9.f-2.f*i)});
 jolt((who?guest:user).eye,1,.62f);
}
static void cabinBlast(const Flight::State& a,V at,V out){
 Render::GPU::glare(at-out*.4f,2.4f,(simTick-1+Phys::blend)/60.f);
 for(int i=0;i<2;i++)puff({at+out*(.4f*i),.9f,0xffb45a,PuffVisualOnly|PuffSpark|4u,a.v+out*(12.f-16.f*i)+V{0,2,0}});
 for(int i=0;i<4;i++){const float t=i*1.5708f+6.2831853f*dice(U(simTick),U(i));V s=norm(cross(out,ab(out.y)<.9f?V{0,1,0}:V{1,0,0})),u=cross(out,s);const V d=norm(s*cosf(t)+u*sinf(t)+out*.8f);puff({at+d*.3f,.34f+.12f*dice(U(i),U(simTick)),0x332b25,PuffVisualOnly|1048576u|2u,a.v+d*(5.f+3.f*dice(U(simTick),U(i+5)))});}
 Audio::cue(Audio::Burst,at,1);jolt(at,2.4f,1);
}
#include "guided.inc"
#include "flak.inc"
static void dropAll(){memset(guides,0,sizeof guides);memset(flaks,0,sizeof flaks);memset(backs,0,sizeof backs);punch[0]=punch[1]=0;}
static bool use(User* who,const Camera* source){
 int seat=who?1:0;auto& s=seats[seat];if(guiding(seat))return true;
 if(s.used==simTick)return true;
 if(s.fired!=simTick){if(!ready(seat))return true;s.fired=simTick;}
 s.used=simTick;
 Camera cam=source?*source:who?guestView():getCamera();
 // The muzzle belongs at the shoulder even when the view is behind.
 if(!source&&!Flight::aboard(seat)&&!Marine::active()&&len(cam.eye-(who?*who:user).eye)>.4f){V eye=(who?*who:user).eye,p=trace(cam.eye,cam.dir,420).p;if(dot(p-eye,cam.dir)>.4f){cam=look(eye,p);}}
 auto* craft=Flight::aboard(seat);
 switch(held(seat)){
  case Gun:shoot(seat,cam,craft);break;
  case Launcher:launch(seat,cam,craft);break;
  case Flak:flakFire(seat,cam,craft);break;
  case Guided:if(canGuide(seat)){blow(seat,cam,muzzle(cam,.9f,.18f,.05f),cam.dir,1.1f);Audio::cue(Audio::RocketFire,cam.eye,1);jolt(cam.eye,1,.5f);guideAway(seat,cam);}else launch(seat,cam,craft,true);break;
  case Explosives:if(!plant(seat,cam,craft))s.fired=simTick-1000;break;
  default:swing(seat);
 }
 return true;
}
static void follow(Charge& c){
 if(c.base==Charge::Vehicle){
  auto& a=Actors::states[c.id];if(a.hidden){c.base=Charge::Falling;return;}
  V r={-a.dir.z,0,a.dir.x};c.p=a.p+a.dir*c.a.x+V{0,c.a.y,0}+r*c.a.z;c.n=a.dir*c.b.x+V{0,c.b.y,0}+r*c.b.z;
 }else if(c.base==Charge::Boat){
  auto& b=Marine::fleet.boats[c.id];c.p=Marine::at(b,c.a);c.n=norm(Marine::xyz(b,c.b));
 }else if(c.base==Charge::Aircraft){
  auto& a=Flight::at(c.id);if(!a.exists){c.live=false;return;}
  auto q=a.orient();c.p=a.p+q.rotate(c.a);c.n=q.rotate(c.b);
 }else if(c.base==Charge::World){
  if(c.id>=0&&removed[c.id]){
   // A neighbouring piece may still hold it. Otherwise it comes away.
   V n;float d=.16f;if(ray(c.p+c.n*.05f,-c.n,d,n)==-1){c.base=Charge::Falling;c.drop=0;}
   else c.id=-1;
  }else if(c.id<0&&(simTick+c.born)%6==0){V n;float d=.2f;if(ray(c.p+c.n*.05f,-c.n,d,n)==-1){c.base=Charge::Falling;c.drop=0;}}
 }else{
  c.drop=mn(24,c.drop+.27f);float d=c.drop/60+.05f;V n;
  if(ray(c.p+V{0,.05f,0},{0,-1,0},d,n)!=-1){c.p.y+=.05f-d+.026f;if(ab(c.n.y)<.7f){c.up=norm(V{c.n.x,0,c.n.z}+V{.001f,0,0});c.n={0,1,0};}c.drop=0;}
  else c.p.y-=c.drop/60;
  if(c.p.y<-60)c.live=false;
 }
}
static V facing(const Charge& c){
 if(c.base==Charge::Vehicle){auto& a=Actors::states[c.id];V r={-a.dir.z,0,a.dir.x};return a.dir*c.up.x+V{0,c.up.y,0}+r*c.up.z;}
 if(c.base==Charge::Boat)return norm(Marine::xyz(Marine::fleet.boats[c.id],c.up));
 if(c.base==Charge::Aircraft)return Flight::at(c.id).orient().rotate(c.up);
 return c.up;
}
// What a falling building does to the air. The floors below it are squeezed, so
// dust bursts from the front just ahead of it; what lands drives a cloud along
// the ground whichever way the streets are open; and a thin haze lies low for a
// few seconds after.
static void airs(){
 if(!mapMode||replay)return;
 auto die=[](int k){return Phys::noise(U(simTick)*131u+U(k)*17u);};
 if(Phys::rushing>0&&simTick%16>7){
  const float power=Phys::rushing;const V p=Phys::rushAt;Phys::rushing=0;
  for(int k=0;k<(power>1.5f?4:2);k++){
   const float a=6.2832f*die(k);const V out={cosf(a),0,sinf(a)},from=p+out*36.f-V{0,2.5f+5.f*die(k+9),0};
   if(from.y<2)continue;const Meet m=trace(from,-out,35.f);if(m.row<0||m.dist<.5f||m.n.y>.5f)continue;
   puff({m.p+m.n*.5f,clamp(.30f+.22f*power,.35f,.85f),0x9d9385,PuffVisualOnly|1048576u|3u,m.n*(6.f+5.f*die(k+20))+out*2.f});
   if(k<2)puff({m.p+m.n*.3f,.5f,0xaadcea,PuffVisualOnly|5u,m.n*(8.f+4.f*die(k+30))+V{0,1.5f,0}});
  }
 }
 if(Phys::slammed>0&&simTick%20>14){
  const float power=Phys::slammed;const V p=Phys::slamAt+V{0,3.f,0};Phys::slammed=0;
  float run[2]={18,18};V way[2]={};
  for(int k=0;k<8;k++){const float a=.7854f*(k+die(3));const V d={cosf(a),0,sinf(a)};const Meet m=trace(p,d,80.f);
   if(m.dist>run[0]){run[1]=run[0];way[1]=way[0];run[0]=m.dist;way[0]=d;}else if(m.dist>run[1]){run[1]=m.dist;way[1]=d;}}
  for(int k=0;k<2;k++)if(dot(way[k],way[k])>.5f)puff({p-V{0,2.f,0}+way[k]*mn(16.f,run[k]*.3f),clamp(.55f*power,.7f,1.7f),0x8f8677,PuffVisualOnly|1048576u|3u,way[k]*(8.f+7.f*die(k+40))});
  hazeAt=Phys::slamAt;hazePower=power;hazeTo=simTick+60*7;
 }
 if(simTick<hazeTo&&simTick%36==0){
  const float a=6.2832f*die(50),r=8.f+26.f*die(51);
  puff({hazeAt+V{cosf(a)*r,.5f+2.5f*die(52),sinf(a)*r},.6f+.3f*hazePower,0xa59c8e,PuffVisualOnly|1048576u|3u,{1.5f-3.f*die(53),.05f,1.5f-3.f*die(54)}});
 }
}
static void step(){
 airs();
 for(int i=0;i<2;i++){
  auto& s=seats[i];s.heat=mx(0,s.heat-.016f);shake[i]*=.90f;punch[i]*=.80f;
  if(!s.struck&&simTick-s.swing>=11)land(i);
 }
 if(replay)return;
 for(auto& r:rockets)if(r.live){
  float age=float(simTick-r.born);
  if(r.guided){r.speed=mn(340,r.speed+3.4f);if(age>10)steer(r);}
  else{r.speed=mn(98,r.speed+1.7f);r.dir=norm(r.dir+V{0,-.00035f,0});}
  float go=r.speed/60;Meet m=trace(r.p,r.dir,go+.05f,age<45?r.skip:nullptr);
  if(m.row!=-1||age>300||r.p.y<-20){
   r.live=false;V at=m.row!=-1?m.p+r.dir*.28f:r.p;
   explode(at,r.dir,r.guided?5.2f:3.5f,r.owner);continue;
  }
  r.p+=r.dir*go;
  if(r.guided)for(int k=0;k<2;k++)puff({r.p-r.dir*(1.2f+go*.5f*k),.34f+.1f*dice(U(simTick+k),U(r.born)),0xd3d0ca,PuffVisualOnly|257u,r.dir*(-3.f)+V{0,.3f,0}});
  else if(int(age)%2==0)puff({r.p-r.dir*.7f,.17f+.05f*dice(U(simTick),U(r.born)),0xb7b2aa,PuffVisualOnly|257u,r.dir*(-2.5f)+V{0,.4f,0}});
 }
 Flight::reloadRails();for(int i=0;i<2;i++)guideStep(i);flakStep();
 for(auto& c:charges)if(c.live){
  follow(c);if(!c.live)continue;
  if(c.fuse&&simTick>=c.fuse){c.live=false;explode(c.p+c.n*.05f,-c.n,3.1f,c.owner);}
 }
 for(auto& s:shells)if(s.born&&simTick-s.born<90){
  s.v.y-=9.8f/60;s.p+=s.v*(1.f/60);s.spin+=.31f*mn(1,len(s.v));
  if(s.p.y<s.floor){s.p.y=s.floor;s.v={s.v.x*.45f,ab(s.v.y)>.8f?-s.v.y*.36f:0,s.v.z*.45f};}
 }
}
static Camera shaken(Camera c,int who){
 {const float up=punch[who]*.0055f;if(up>.0002f){c.dir=norm(c.dir+c.up*up);c.up=norm(c.up-c.dir*dot(c.up,c.dir));}}
 float k=shake[who];if(k<.004f)return c;
 float t=float(simTick)+Phys::blend;k*=.021f;
 V d=norm(c.dir+c.right*(k*sinf(t*1.93f))+c.up*(k*sinf(t*2.71f+1)));
 V r=norm(c.right-d*dot(c.right,d)+c.up*(k*.8f*sinf(t*2.2f+2)));r=norm(r-d*dot(r,d));
 c.dir=d;c.right=r;c.up=cross(r,d);return c;
}
// Streaks of light and glowing motors go through the ordinary box stream.
static void draw(){
 for(auto& t:tracers)if(t.born&&simTick-t.born<9){
  V d=t.b-t.a;float l=len(d);if(l<1)continue;d=d*(1/l);
  float age=simTick-t.born+Phys::blend,head=mn(l,6+age*7.5f),tail=mx(0,head-5.5f);
  if(tail>=l-.1f)continue;
  float w=clamp(.0011f*len(t.a+d*head-::camera.eye),.006f,.03f);
  Flight::CrashFX::strut(t.a+d*tail,t.a+d*head,w,0xffd27a,Flight::CrashFX::hot);
 }
}
}
