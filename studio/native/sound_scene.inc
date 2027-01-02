// What there is to hear on a Studio map, listed once a frame for the mixer:
// the nearest aircraft, traffic and trains, footsteps, the weather, birds, the
// sea, voices, and how large and hard the place is that the listener is in.
static bool Audio::Mixer::obstructed(V eye,V source){
 V path=source-eye,n;float d=len(path);
 if(d<2)return false;
 float limit=mn(90.f,d-.75f);
 return Live::ray(eye,path/d,limit,n)!=-1;
}
namespace Live {namespace SoundScene {
using Audio::Mixer::Scene;using Audio::Mixer::Audible;using namespace Audio::Mixer;
struct Due {int id,type;V p,v;float p1,p2,loud,reach;};
static Due list[400];static int due;
static float spots[16];static int turn;static float ceiling=99,walls[4]={60,60,60,60};
static V before;static float walked;static V footLast;static bool onFoot,leftFoot;static bool flew[2];static int beat;
struct Noted {int kind;V p;float gain,tone;};static Noted noted[24];static int notes;
static int kindOf(int m){return m<1?1:m>7?7:m;}
static float green,water,indoor,town,crowd,fright;
void tap(int kind,V p,float gain,float tone){if(notes<24)noted[notes++]={kind,p,gain,tone};}
static void offer(int id,int type,V p,V v,float p1,float p2,float loud,float reach){if(due<400)list[due++]={id,type,p,v,p1,p2,loud,reach};}
// The loudest few keep their places, so a voice never jumps from one to another.
template<int count> static void place(Audible (&held)[count],Camera cam,V moving,int first){
 for(int k=first;k<count;k++){
  int best=-1;float top=0;for(int j=0;j<due;j++){auto& a=list[j];if(!a.id)continue;const float d=len(a.p-cam.eye);if(d>a.reach)continue;float s=a.loud/(1+d*.06f);for(int q=first;q<count;q++)if(held[q].id==a.id)s*=1.35f;if(s>top){top=s;best=j;}}
  if(best<0)break;list[best].reach=-list[best].reach; // chosen
 }
 bool used[count]={};
 auto put=[&](Audible& h,const Due& a){
  const V to=a.p-cam.eye;const float d=mx(.5f,len(to)),reach=-a.reach;const float closing=dot(moving-a.v,to)/d,edge=clamp((reach-d)/(reach*.2f),0,1);
  h.aspect=clamp(dot(a.v,to)/(d*mx(len(a.v),1)),-1,1);
   h.id=a.id;h.type=a.type;h.p1=a.p1;h.p2=a.p2;h.inside=0;h.gain=a.loud*edge;
   h.dist=d;h.wall=d>3&&d<200&&obstructed(cam.eye,a.p);
   if(h.wall)h.gain*=.49f;
   h.pan=clamp(dot(to,cam.right)/d,-1,1)*clamp(d*.25f,0,1);h.pitch=clamp(343/(343-clamp(closing,-250,250)),.55f,1.8f);
 };
 for(int j=0;j<due;j++)if(list[j].reach<0)for(int q=first;q<count;q++)if(held[q].id==list[j].id&&!used[q]){used[q]=true;put(held[q],list[j]);list[j].id=0;break;}
 for(int j=0;j<due;j++)if(list[j].reach<0&&list[j].id)for(int q=first;q<count;q++)if(!used[q]){used[q]=true;put(held[q],list[j]);break;}
 for(int q=first;q<count;q++)if(!used[q])held[q].gain=0;
}
static int ground(V p,float down,float& y){
 int best=-1;y=-1000;query({p.x,p.y-down*.5f,p.z},{.02f,down*.5f,.02f},[&](int i){if(Terrain::ignore(i))return;auto& b=boxes[i];const float t=(b.flags&4096u)?World::topAt(i,p.x,p.z):b.p.y+b.s.y*.5f;if(t<=p.y&&t>y){y=t;best=i;}});return best;
}
static bool grassy(int i){const U c=boxes[i].rgb;const int r=c>>16&255,g=c>>8&255,b=c&255;return g>r*1.06f&&g>b*1.1f;}
static int footOn(V p){float y;const int i=ground(p+V{0,.4f,0},1.2f,y);if(i<0)return TapStone;
 const U mat=boxes[i].flags&255u;
 if(mat==2)return TapAsphalt;
 if(mat==8||((mat==0||mat==1)&&grassy(i)))return TapSoft;
 constexpr int by[]={TapStone,TapSoft,TapBrick,TapMetal,TapGlass,TapWood};return by[Phys::LandingSound::family(int(boxes[i].flags&255u))];}
static void survey(Camera cam){
 const V e=cam.eye;const int k=turn++&15;const float a=k*2.4f,far=k&1?26.f:70.f;float y;
 V q=e+V{cosf(a)*far,0,sinf(a)*far};q.y=mx(e.y,24.f);const int i=ground(q,mn(q.y+30,300.f),y);const float now=i<0||y<-3.6f?2.f:grassy(i)?1.f:0;spots[k]=now;
 int g=0,w=0;for(float s:spots){g+=s==1;w+=s==2;}green=g/16.f;water=w/16.f;
 V n;if(turn%4==0){float d=16;ceiling=ray(e,{0,1,0},d,n)!=-1?d:99;}else if(turn%4==2){const int s=turn/4&3;float d=45;const float b=.4f+s*1.5708f;walls[s]=ray(e,{cosf(b),0,sinf(b)},d,n)!=-1?d:60;}
}
// The frightened within thirty metres: each lets out one short gasp or cry and
// then nothing for a good while, and never more than three are heard at once.
struct Spoken {U key,at,rest;};static Spoken spoken[32];static int spokenN;static U callers[3],calledAt[3],lastCall,callGap,callId;
static void outcry(Camera cam,bool still,bool roofed){
 auto& s=requestedScene;const U now=U(simTick);const V e=cam.eye;auto r=[&](U k){return Phys::noise(callId*131u+now*17u+k);};
 auto put=[&](Call& c,const Crowd::Soul& a){const V to=a.p+V{0,1.5f*a.look.tall,0}-e;const float d=mx(.5f,len(to));c.pan=.85f*clamp(dot(to,cam.right)/d,-1,1)*clamp(d*.3f,0,1);c.dist=d;return .42f/(1+d*.16f)*clamp((36-d)*.12f,0,1);};
 auto at=[](int i)->const Crowd::Soul&{return i<Crowd::count?Crowd::souls[i]:Aboard::heard[i-Crowd::count];};static float shade[3];int free=-1;
 for(int k=0;k<3;k++){auto& c=s.calls[k];if(!callers[k]){free=k;continue;}const Crowd::Soul* a=nullptr;for(int i=0;i<Crowd::count+Aboard::heardN;i++)if(at(i).key==callers[k]){a=&at(i);break;}
  if(!a||still||a->state==Crowd::Down||now-calledAt[k]>115){c.gain=0;callers[k]=0;continue;}c.gain=shade[k]*put(c,*a);}
 if(still||free<0||now-lastCall<callGap)return;
 int best=-1;float top=0;for(int i=0;i<Crowd::count+Aboard::heardN;i++){auto& a=at(i);if(a.state!=Crowd::Startled&&a.state!=Crowd::Flee)continue;const V to=a.p-e;const float d=len(to);if(d>30||ab(to.y)>7)continue;
  bool quiet=false;for(auto& q:spoken)quiet|=q.key==a.key&&now-q.at<q.rest;if(quiet)continue;const float w=r(U(i)*7u+3)/(1+d*.05f)*(a.state==Crowd::Startled?1.6f:1.f);if(w>top){top=w;best=i;}}
 if(best<0)return;auto& a=at(best);const U age=now-a.since;lastCall=now;callGap=(opt("--voices")?22u:59u)+U(75*r(1))+mn(140u,age/4);spoken[spokenN++&31]={a.key,now,480+U(420*r(2))};
 if(a.seed%3==0||r(4)<mn(.6f,age*.0012f))return; // plenty say nothing at all
 auto& c=s.calls[free];const bool child=a.look.tall<.86f,woman=a.look.woman>.5f;const float d=len(a.p-e),own=Phys::noise(a.seed+77),x=r(5);
 // Words only from grown people a little way off; children and those close by are heard to breathe.
 const bool speech=opt("--voices"),word=speech&&!child&&d>5&&x<.42f;
 // Close people gasp. Further away a fleeing adult may give a short
 // involuntary voiced catch, with its pitch and position tied to that person.
 int phrase=(!child&&d>3&&age<230&&x>.33f)?2:int(x>.63f);
 if(word)phrase=3+int(r(6)*2.99f);
 else if(speech)phrase=a.state==Crowd::Startled?(x>.7f?2:0):age>150||x>.75f?1:x>.6f?0:2;
 c={++callId,Phys::mix(a.seed+callId*977u),phrase,0,0,d,(child?300.f:woman?232.f:148.f)*(.88f+.28f*own),child?1.28f:woman?1.10f+.09f*own:.96f+.09f*own,.55f+.35f*r(7),.90f+.25f*r(8),roofed&&!a.open&&ab(a.p.y+1.6f-e.y)<3};
 V n;const V to=a.p+V{0,1.5f,0}-e;float reach=len(to)-.6f;shade[free]=(!c.within&&!a.open?.45f:1.f)*(reach>1&&ray(e,to/len(to),reach,n)!=-1?.4f:1.f);
 callers[free]=a.key;calledAt[free]=now;c.gain=shade[free]*put(c,a);
}
#include "park_sound.inc"
static void gather(Camera cam,float dt){
 auto& s=requestedScene;due=0;const V e=cam.eye;dt=clamp(dt,.001f,.1f);V moving=(e-before)/dt;if(len(moving)>700)moving={};before=e;const bool still=pause;
 // Read existing responders without mutating their tasks or dispatch state.
 s.saw=s.ladder=s.police=s.rotor=s.rotorHit={};s.rotorSpeed=0;
 auto locate=[&](Location& out,U id,V p,float gain,float radius,float speed=1.f){
  V delta=p-e;float d=mx(.5f,len(delta));if(d>=radius)return;
  float level=gain*clamp((radius-d)/12.f,0,1)/(1+.074f*d);
  if(level<=out.gain)return;
  bool blocked=obstructed(e,p);
  if(blocked){level*=.48f;if(level<=out.gain)return;}
  out={id?id:1u,level,clamp(dot(cam.right,delta)/d,-1,1),d,speed,blocked};
 };
 // Track the strongest motor separately from its launch and detonation.
 s.rocket={};
 if(!still){
  auto motor=[&](U id,V p,V dir,float speed,float thrust){
   V path=p-e;float d=len(path);
   if(d>195)return;
   float radial=dot(dir*speed-moving,path)/mx(1,d);
   float pitch=clamp((.78f+.31f*thrust)*343.f/(343.f+clamp(radial,-110,195)),.62f,1.48f);
   locate(s.rocket,id,p,.23f+.48f*thrust,195,pitch);
  };
  for(auto& g:Arsenal::guides)if(g.on&&!g.over)
   motor(1+U(&g-Arsenal::guides),g.p,g.dir,g.speed,g.boost?1.f:g.brake?.23f:.59f);
  for(auto& r:Arsenal::rockets)if(r.live)
   motor(3+U(&r-Arsenal::rockets),r.p,r.dir,r.speed,r.guided?.97f:.74f);
 }
 if(!still)for(int j=0;j<Crowd::count;j++){
  auto& a=Crowd::souls[j];if(!a.unit||a.state==Crowd::Down)continue;
  V mouth=a.p+V{0,1.45f,0};
  if(npcVoices&&a.job==Figures::Police){
   if(a.pose==Crowd::Point&&a.patient)locate(s.police,a.key,mouth,.98f,41);
   else if(a.pose==Crowd::Hold||a.pose==Crowd::Guard)locate(s.police,a.key,mouth,.68f,29);
  }else if(a.task==Emergency::Raise)locate(s.ladder,a.since,mouth,.79f,42);
  else if(a.task==Emergency::Sawing&&simTick-a.since>50)locate(s.saw,a.since,mouth,.56f,85);
 }

 // Keep the strongest aircraft. Reports come from changes in the damage
 // counters, never from a voice becoming audible when walking towards it.
 struct Seen {U key,hit,tick;int damage;};
 static Seen seen[3];
 for(int i=0;i<3;i++){
  const auto& craft=News::craft[i];auto& last=seen[i];
  if(!craft.phase){last={};continue;}
  int damage=craft.hitsTail+craft.hitsEngine+int(!craft.pilot)+int(!craft.rotor);
  if(last.key!=craft.seed)last={craft.seed,0,0,damage};
  if(damage>last.damage&&!still){
   last.hit=(simTick<<3)+2*i+1;last.tick=simTick;
  }
  last.damage=damage;
  if(still)continue;
  if(last.hit&&simTick-last.tick<12)locate(s.rotorHit,last.hit,craft.p,1.7f,245);
  if(!craft.rotor||craft.turned<=0)continue;
  V path=craft.p-e;
  float closing=dot(moving-craft.v,path)/mx(1,len(path));
  float pitch=343/(343-clamp(closing,-72,72));
  locate(s.rotor,2*i+1,craft.p,2.13f,495,pitch);
  if(s.rotor.id==U(2*i+1))s.rotorSpeed=clamp(craft.turned/41.f,0,1.1f);
 }
 // Aircraft. Whatever the player sits in has the first voice to itself.
 auto* own=Flight::aboard(0);if(!own)own=Flight::aboard(1);
 if(own){const V heard=Flight::sound();const bool in=ab(heard.z)<.78f;const int kind=own->model<1?1:own->model>7?7:own->model;s.jets[0]={1+int(own==&Flight::second),kind,own->rpm,len(own->v),in?1.f:0.f,still?0.f:(in?1.f:.72f)*(kind==5?.5f:kind==6?.85f:1.f),0,in?0.f:12.f,1};
  auto& jet=s.jets[0];jet.gear=own->gear;
  V local=own->orient().inverse(own->v);
  jet.slip=clamp((local.x+.3f*local.y)/24,-1,1);
  if(!in){
   V delta=own->p-e;
   jet.aspect=clamp(dot(delta,own->v)/(mx(1,len(delta))*mx(1,len(own->v))),-1,1);
   jet.pan=.65f*clamp(dot(delta,cam.right)/mx(1,len(delta)),-1,1);
  }}else s.jets[0].gain=0;
 for(int k=0;k<2;k++){auto& a=k?Flight::second:Flight::plane;if(!a.exists||&a==own||a.crashed||a.rpm<.03f)continue;offer(1+k,kindOf(a.model),a.p,a.v,a.rpm,len(a.v),1.1f/(1+len(a.p-e)*.010f),3500);}
 for(U i=0;i<World::air.jets&&i<4;i++){auto& a=Flight::Airline::live.jets[i];if(!a.exists)continue;const float v=len(a.v),climb=a.v.y;offer(10+int(i),kindOf(a.model),a.p,a.v,v<.3f?.20f:a.p.y>12?(climb>1?.92f:.52f):v>25&&climb>-1?.95f:.32f,v,1.1f/(1+len(a.p-e)*.010f),3500);}
 place(s.jets,cam,moving,1);due=0;
 // Traffic and trains.
 for(int j=0;j<Actors::streetCars;j++){auto& a=Actors::states[Actors::nRoad+j];if(a.hidden||!a.committed||Actors::seeds[Actors::nRoad+j].kind<0)continue;bool rail=false;for(int k=0;k<Rail::count&&!rail;k++)for(U i=0;i<World::trains[k].cars;i++)rail|=Rail::slots[k][i]==j;if(rail)continue;const float d=len(a.p-e);if(d>150)continue;const float l=Actors::halfLength(Actors::seeds[Actors::nRoad+j].kind);
  offer(100+j,l>3.1f,a.p,a.dir*(a.speed*a.sign),a.speed,clamp(.2f+(a.cruise-a.speed)*.12f,.12f,.8f)*(a.speed>.4f||a.cruise>1?1:.3f),(l>3.1f?1.2f:.8f)/(1+d*.085f+d*d*.0007f),150);}
 Emergency::sirens();
 place(s.cars,cam,moving,0);due=0;
 for(int k=0;k<Rail::count;k++){float best=1e9f;V p={},v={};float speed=0;for(U i=0;i<World::trains[k].cars;i++){auto& a=Actors::states[Actors::nRoad+Rail::slots[k][i]];if(!a.committed)continue;const float d=len(a.p-e);if(d<best){best=d;p=a.p;v=a.dir;}}
  auto& lead=Actors::states[Actors::nRoad+Rail::slots[k][0]];speed=ab(lead.speed);if(best<260)offer(1000+k,0,p,v*speed,speed,0,1.15f/(1+best*.05f+best*best*.0003f)*(p.y<e.y-5||p.y>e.y+7?.25f:1.f),260);}
 parkTrains(e);place(s.trains,cam,moving,0);parkSound(cam,still);
 // The place.
 survey(cam);const bool cabin=own&&ab(Flight::sound().z)<.78f,car=user.mode==2&&requestedDrive.state.inside;const bool roofed=ceiling<15;
 indoor+=((roofed?1.f:0.f)-indoor)*mn(1,dt*5);float room=0,close=0;for(float w:walls){room+=mn(w,40)*.25f;close+=w<28;}
 if(cabin){s.size=.16f;s.decay=.16f;s.wet=.20f;s.muffle=.86f;}else if(car){s.size=.13f;s.decay=.12f;s.wet=.10f;s.muffle=.55f;}
 else if(roofed){s.size=clamp((room+ceiling)/26,.16f,1);s.decay=.25f+1.9f*s.size*s.size;s.wet=.34f;s.muffle=clamp(.80f-room*.011f,.25f,.8f);}else{s.size=1;s.decay=.7f+.1f*close;s.wet=.014f+.078f*close;s.muffle=0;}
 // Two-way travel to the nearest facade on each side.
 s.wallL=s.wallR=60;
 for(int j=0;j<4;j++){
  float az=.4f+j*1.5708f;
  float& side=dot(cam.right,V{cosf(az),0,sinf(az)})<0?s.wallL:s.wallR;
  side=mn(side,walls[j]);
 }
 if(car||cabin)s.wallL=s.wallR=60;
 // What the place is made of.
 int people=0,scared=0;for(int k=0;k<Crowd::count;k++){auto& a=Crowd::souls[k];const float d=len(a.p-e);if(d<26&&ab(a.p.y-e.y)<5&&a.state!=Crowd::Down)++people;if(d<75&&(a.state==Crowd::Flee||a.state==Crowd::Startled||a.state==Crowd::Fall))++scared;}
 const float ease=mn(1,dt*1.2f),high=mx(0,e.y-6),low=1/(1+high*.03f);const float day=Render::daylight;const float drizzle=Render::weather==2?1.f:0.f;
 crowd+=(clamp(people/22.f,0,1)-crowd)*ease;fright+=(clamp(scared/14.f,0,1)-fright)*mn(1,dt*2.5f);int ways=0;for(int k=0;k<StreetLife::towns;k++)for(int j=0;j<StreetLife::town[k].n;j++){const V d=StreetLife::town[k].r[j].a-e;ways+=d.x*d.x+d.z*d.z<130*130;}town+=(clamp(ways/70.f,0,1)-town)*ease;
 const float fall=user.mode==1&&!user.grounded?clamp((ab(user.vy)-7)*.035f,0,1.5f):0;const bool out=!cabin&&!car;
 s.city=(.13f+.64f*town)/(1+high*.012f)*(.5f+.5f*day);s.leaves=green*low*(out?1.f:.5f);s.sea=clamp(water*1.6f,0,1)*low*low;s.wind=(.10f+.28f*water+.10f*green+clamp(high*.004f,0,.8f))*(own?.0f:1.f)+fall;
 s.rain=drizzle*(roofed||cabin||car?0.f:1.f);s.roof=drizzle*(roofed?clamp(1.1f-ceiling*.05f,.2f,.8f):car?.7f:0.f);s.birds=clamp(green*1.5f,0,1)*low*mx(.0f,day>.35f?1.f:.22f);s.gulls=clamp(water*1.8f,0,1)*(day>.3f)/(1+high*.012f);s.night=1-day;
 // The nearest strong flame gets a continuous, positioned crackle.
 s.flame=s.firePan=0;
 s.roomTone=roofed&&out?indoor:0;
 if(!still&&Fire06::enabled)for(int i=0;i<Fire06::nCells;i++){
  auto& cell=Fire06::cells[i];if(cell.row<0||cell.row>=nbox||removed[cell.row])continue;
  V path=boxes[cell.row].p-e;float d=mx(.5f,len(path));
  float level=cell.heat*clamp((55-d)*.08f,0,1)/(1+.13f*d);
  if(level>s.flame){s.flame=level;s.firePan=clamp(dot(path,cam.right)/d,-1,1);}
 }
 // Keep panic effects on wildlife independent of vocal playback.
 const bool talk=npcVoices&&opt("--voices");s.murmur=npcVoices&&out?crowd*(1-.85f*fright):0;s.panic=npcVoices&&out?fright*mn(1,.23f+crowd)*(talk?1.f:.32f):0;
 s.birds*=1-.97f*fright;s.gulls*=1-.86f*fright;
 if(npcVoices&&(talk||out))outcry(cam,still,roofed);else for(auto& c:s.calls)c.gain=0;
 if(still){s.murmur=s.panic=s.birds=s.gulls=0;for(auto& a:s.cars)a.gain=0;for(auto& a:s.trains)a.gain=0;for(auto& a:s.jets)a.gain=0;}
 // Feet: the player's by distance walked, everybody else's by their stride.
 auto say=[&](int kind,V p,float gain,float tone){if(s.tapN>=12)return;const V to=p-e;const float d=mx(.4f,len(to));s.taps[s.tapN++]={kind,gain/(1+d*.22f+d*d*.004f),clamp(dot(to,cam.right)/d,-1,1)*clamp(d*.3f,0,1),tone};};
 const bool walking=!still&&!Horse::riding(0)&&!Park::riding(0)&&user.mode==1&&user.grounded&&!own;
 if(walking&&onFoot){
  V delta=user.eye-footLast;delta.y=0;
  float dist=len(delta),pace=dist/dt;
  if(dist>1.5f)walked=0;
  else if(dist>.0001f){
   walked+=dist;
   float stride=clamp(.55f+.086f*pace,.58f,1.16f);
   if(walked>=stride){
    walked-=stride;leftFoot=!leftFoot;
    V foot=user.eye-V{0,1.68f,0}+cam.right*(leftFoot?-.17f:.17f);
    int surface=footOn(foot);
    if(drizzle&&!roofed&&(surface==TapStone||surface==TapAsphalt))surface=TapWater;
    say(surface,foot,clamp(.31f+.049f*pace,.32f,.68f),.89f+.13f*roll01()+.025f*pace);
   }
  }
 }else walked=0;
 onFoot=walking;footLast=user.eye;
 if(!still)for(int k=0;k<Crowd::count;k++){auto& a=Crowd::souls[k];if(a.pace<.4f)continue;const U n=U(a.stride*.31831f);if(n==a.trod)continue;a.trod=n;const float d=len(a.p-e);if(d<13&&s.tapN<9)say(a.open||d<5?(d<7?footOn(a.p):int(TapStone)):int(TapStone),a.p,a.pace>2.4f?.32f:.14f,.88f+.23f*Phys::noise(a.seed)+.07f*Phys::noise(a.seed+n));}
 for(int k=0;k<2;k++){auto& a=k?Flight::second:Flight::plane;const bool up=a.exists&&!a.grounded;if(flew[k]&&!up&&a.exists&&!a.crashed&&len(a.v)>18){tap(TapTyre,a.p,1.4f,.8f);tap(TapHinge,a.p,.8f,.7f);}flew[k]=up;}
 for(int k=0;k<notes;k++)if(len(noted[k].p-e)<60)say(noted[k].kind,noted[k].p,noted[k].gain,noted[k].tone);notes=0;
 const float loud=Quality::picks.sound*.1f;s.volume=loud*loud*1.25f;
}
}}
