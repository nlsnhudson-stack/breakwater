// Things that happen near the player now and then: a shop is robbed and an officer
// runs the thief down, a stolen car comes through with the police behind it, somebody is
// taken ill in the street, somebody performs on a busy pavement, two cars bump. One at a
// time, never while something worse is going on, and each is only a few people or cars
// that were about already doing something else. Cars and crews are emergency.inc's.
namespace Events {
using namespace Crowd;namespace E=Emergency;namespace T=WorldTraffic;
enum Kind:B {None,Robbery,Illness,Chase,Performer,Bump,kinds};enum Role:B {Thief=80,Officer,Star};
static B now_;static U since_,next_;static U star,cop;static V scene;static int tried,staged[kinds],caught,away_,bumped,floored;static B wanted;
static void reset(){now_=None;since_=0;next_=simTick+60*70;star=cop=0;wanted=None;tried=0;memset(staged,0,sizeof staged);caught=away_=bumped=floored=0;T::dozing=T::unseen=-1;}
static Soul* find(U key){return E::find(key);}
static bool calm(){for(auto& q:incidents)if(q.score>0)return false;for(auto& c:E::calls)if(c.on)return false;return true;}
static bool plain(const Soul& s){return !s.unit&&!s.kin&&!s.resident&&!s.dead&&!s.hurt&&!s.bleed&&!s.carried&&!spared(s.look)&&s.job!=F::Child&&!s.alert;}
static void free_(Soul& s){s.part=0;s.held=0;s.pose=Stand;carry(s);s.threat=s.p-s.f*40;s.open=outdoors(s.p);toStreet(s);}
// The end of a stretch of pavement to run or walk to.
static bool pavement(V from,V shun,float least,float most_,V& to){float best=-1e9f;bool any=false;for(int k=0;k<StreetLife::towns;k++)for(int j=0;j<StreetLife::town[k].n;j++){auto& r=StreetLife::town[k].r[j];for(int e=0;e<2;e++){const V a=e?r.b:r.a;const float d=len(a-from);if(d<least||d>most_||ab(a.y-from.y)>6)continue;const float w=mn(60.f,len(a-shun))+18*rnd(r.seed+simTick+U(e))+14*dot(level(a-from),level(from-shun));if(w>best){best=w;to=a;any=true;}}}return any;}
static void look_(V p,float r,V at,int most_){int n=0;around(p,r,[&](Soul& s){if(n>=most_||!plain(s)||(s.state!=Stroll&&!(s.state==Gaze&&!s.watch))||s.part||!seeEvent(s,at))return;if(s.state==Stroll)rememberTrip(s);s.state=Gaze;s.threat=at;s.post=-1;s.since=simTick;s.until=simTick+60*(4+U(8*rnd(s.seed+simTick)));const float q=rnd(s.seed+simTick/300);s.pose=q<.3f?Point:q<.6f?Film:Stand;carry(s);++n;});}
// ---- A shop is robbed ---------------------------------------------------------------
static bool robbery(){
 const V eye=eyeOf(0);int best=-1;float most_=1e9f;
 near(eye,75,[&](int i){auto& a=places[i];if(!a.room||a.unsafe||a.pose!=Serve||a.wear!=F::Shop||ab(a.p.y+1.6f-eye.y)>3)return;const float d=len(a.p-eye);if(d<16)return;const float w=ab(d-32)+12*rnd(a.key+simTick);if(w<most_){most_=w;best=i;}});
 if(best<0)return false;auto& a=places[best];V p=a.p+aim(a.dir*(6.2831853f/256))*1.5f;p.y=under(p,.7f);if(p.y<-900||!body(p)||(seen(p)&&!obscured(eye,p+V{0,1.4f,0})))return false;
 V to;if(!pavement(p,a.p,18,60,to)||count>most-4)return false;
 // An officer on the beat, or one from round the corner.
 Soul* o=nullptr;float near_=95*95;for(int i=0;i<count;i++){auto& s=souls[i];if(s.job!=F::Police||s.state!=Stroll||!plain(s))continue;const float d=flat2(s.p-p);if(d<near_&&d>12*12){near_=d;o=&s;}}
 V from={};if(!o){float w=1e9f;for(int k=0;k<StreetLife::towns;k++)for(int j=0;j<StreetLife::town[k].n;j++){auto& r=StreetLife::town[k].r[j];const float d=len(r.a-p);if(d<26||d>85||seen(r.a)||away(r.a)<25||d>=w)continue;V q=r.a;q.y=under(q,.6f);if(q.y<-900||!body(q))continue;w=d;from=q;}if(w>1e8f)return false;
  o=born(from,level(p-from),(Phys::mix(U(simTick)*3u+1u)&0x1fffffffu)|0x20000000u,F::Police);if(!o)return false;}
 cop=o->key;const int mate=int(o-souls);
 Soul* s=born(p,level(to-p),(Phys::mix(U(simTick)*5u+7u)&0x1fffffffu)|0x20000000u,F::Civilian);if(!s)return false;auto& c=souls[mate];
 star=s->key;s->state=c.state=Board;s->part=Thief;c.part=Officer;s->post=c.post=-1;s->pose=c.pose=Stand;carry(c);carry(*s);s->look.kit&=~(F::bit(F::Shopping)|F::bit(F::Rucksack));s->look.kit|=F::bit(F::Bag);s->since=c.since=simTick;s->goal=to;s->held=c.held=0;s->speed=4.5f;c.speed=5.1f;c.goal=p;c.kin=s->kin=0;s->trail=c.trail=0;
 Paths::want(*s,to);Paths::want(c,p);scene=p;scare(p,9,Vehicle);s->alert=c.alert=0;return true;
}
static void run_(Soul& s,V to,float speed){const V d=to-s.p;if(s.ask&&!s.trail&&flat2(d)>9){s.pace=mx(0,s.pace-.1f);footing(s);return;}steer(s,Paths::along(s,to),speed,&to);footing(s);}
static void act(Soul& s){
 s.alert=0;if(now_!=Robbery||(s.key!=star&&s.key!=cop)){if(away(s.p)>25&&!seen(s.p))s.part=99;else free_(s);return;}
 const bool thief=s.part==Thief;Soul* o=find(thief?cop:star);const U t=simTick-s.since;
 if(o&&o->state!=Board&&!o->hurt&&!o->bleed&&!o->dead&&(o->state==Startled||o->state==Flee||o->state==Cower||o->state==Gaze)){s.pace=mx(0,s.pace-.05f);footing(s);return;} // step() calls them back
 if(!o||o->state!=Board){if(isTest)logline("EVENT chase over: %s left, other %s state %d alert %d unit %d",thief?"thief":"officer",o?"there":"gone",o?o->state:-1,o?int(o->alert):0,o?o->unit:0);if(thief){s.look.kit&=~F::bit(F::Bag);}else if(!o&&!caught)++away_;free_(s);now_=None;return;}
 const V d=o->p-s.p;const float l=__builtin_sqrtf(flat2(d));
 if(thief){
  if(s.held==0){ // running, and round another corner whenever there is one
   V e=s.goal-s.p;e.y=0;if(flat2(e)<2.2f*2.2f||(s.stuck&&simTick%90==0)){V to;if(pavement(s.p,o->p,20,70,to)){s.goal=to;s.trail=0;s.askedAt=0;Paths::want(s,to);}}
   run_(s,s.goal,mx(3.3f,4.6f-.0009f*t));if(simTick%50==0)look_(s.p,11,s.p+V{0,1,0},2);
   if(t>60*55&&!seen(s.p)&&away(s.p)>30){s.part=99;++away_;}return;}
  if(s.held==1){s.pace=mx(0,s.pace-.14f);s.f=level(s.f+(level(d)-s.f)*.10f);footing(s);return;} // hands up
  // Walked off, the officer at their shoulder.
  if(s.held==2){V e=s.goal-s.p;e.y=0;if(flat2(e)<2){V to;if(pavement(s.p,eyeOf(0),14,60,to)){s.goal=to;s.trail=0;s.askedAt=0;Paths::want(s,to);}}run_(s,s.goal,1.15f);if(away(s.p)>35&&!seen(s.p)){s.part=o->part=99;}}
  return;}
 if(s.held==0){V to=o->p;if(l>7){if(simTick%40==0&&!s.ask){s.trail=0;s.askedAt=0;Paths::want(s,to);}run_(s,to,s.speed);}else{steer(s,level(d),mn(s.speed,1.2f+2.2f*l),&to);footing(s);}
  if(l<1.25f&&ab(d.y)<1){o->held=1;s.held=1;s.since=simTick;o->trail=0;s.trail=0;++caught;look_(s.p,16,o->p+V{0,1,0},6);}
  if(t>60*60){++away_;free_(s);}return;}
 if(s.held==1){s.pace=mx(0,s.pace-.14f);s.f=level(s.f+(level(d)-s.f)*.12f);if(s.pose!=Point){s.pose=Point;carry(s);}footing(s);if(t>60*5){s.pose=Stand;carry(s);s.held=2;o->held=2;V to;if(pavement(o->p,eyeOf(0),14,60,to)){o->goal=to;Paths::want(*o,to);}}return;}
 {const V r={-o->f.z,0,o->f.x};V at=o->p-o->f*.35f+r*.62f;V e=at-s.p;e.y=0;if(flat2(e)>.02f){steer(s,level(e),mn(1.9f,.3f+1.8f*len(e)),&at);}else{s.pace=mx(0,s.pace-.05f);s.f=level(s.f+(o->f-s.f)*.1f);}footing(s);}
}
// What the hands do meanwhile.
static void pose(const Soul& s,F::Stance& k,float t){
 const bool up=(s.part==Thief&&s.state==Board&&s.held==1)||(s.unit&&s.part==E::Suspect&&s.beat<2),behind=(s.part==Thief&&s.state==Board&&s.held==2)||(s.unit&&s.part==E::Suspect&&s.beat>=2);
 if(up){for(int j=0;j<2;j++)F::reach(k,j,{.10f+.006f*sinf(t*11+j),1.68f,.26f},1.2f,1.4f,.05f);k.nod=.05f;F::feel(k,F::Scared,t,s.seed,.7f);}
 if(behind){for(int j=0;j<2;j++)F::reach(k,j,{-.135f,.985f,.045f},.45f,-.6f,.8f);k.nod=.28f;k.lean+=.05f;F::feel(k,F::Cross,t,s.seed,.6f);}
}
// ---- Somebody is taken ill ------------------------------------------------------------
static bool illness(){
 Soul* s=nullptr;float best=1e9f;for(int i=0;i<count;i++){auto& q=souls[i];if(!plain(q)||q.state!=Stroll||q.job!=F::Civilian||!q.open)continue;const float d=away(q.p);if(d<14||d>48||!seen(q.p))continue;const float w=ab(d-24)+8*rnd(q.seed);if(w<best){best=w;s=&q;}}if(!s)return false;
 star=s->key;scene=s->p;throwDown(*s,s->f*.35f,0);s->hurt=1;s->until=simTick+60*600;for(auto& q:incidents)if(q.score<=0)q={};reported(s->p,1);for(auto& q:incidents)if(q.score>0&&len(q.p-s->p)<1)q.kind=1;look_(s->p,12,s->p,5);return true;
}
// ---- A stolen car ---------------------------------------------------------------------
static bool chase(){
 const V eye=eyeOf(0);V at={};float best=1e9f;if(!T::vast()||T::paused)return false;
 for(U i=0;i<World::head.lanes;i++){auto& l=World::lanes[i];if(l.junction>=0||l.length<45||l.speed<7)continue;const V a=streetOrigin+World::points[l.first];if(flat2(a-eye)>(l.length+90)*(l.length+90))continue;for(float t=30;t<l.length-8;t+=6){const V q=T::spotAt(int(i),t);const float d=len(q-eye);if(d<18||d>75||ab(q.y-eye.y)>7)continue;const float w=ab(d-34)+(seen(q)?0:25)+10*rnd(i+simTick);if(w<best){best=w;at=q;}}}
 if(best>1e8f)return false;reported(at,1);for(auto& q:incidents)if(q.score>0&&len(q.p-at)<1)q.kind=2;scene=at;return true;
}
// ---- One car runs into the back of another -------------------------------------------------
static bool bump(){
 if(!T::vast()||T::paused)return false;const V eye=eyeOf(0);float best=1e9f;int from=-1,to=-1;
 auto fit=[&](int j){auto& a=Actors::states[Actors::nRoad+j];return !a.hidden&&a.committed&&!T::onRails(Actors::nRoad+j)&&!E::T::unitIn(j)&&a.light<World::head.lanes;};
 if(isTest&&simTick%300==0){int n=0,on=0,p=0,u=0,quick=0,slow=0;for(int j=0;j<Cars06::merseySlots;j++){auto& a=Actors::states[Actors::nRoad+j];if(a.hidden||len(a.p-eye)>70)continue;++n;on+=a.committed;p+=a.parked;u+=a.committed&&E::T::unitIn(j)!=nullptr;if(!fit(j))continue;quick+=a.speed>4;slow+=a.speed<2.5f;}logline("EVENT bump: near %d moving %d parked %d units %d quick %d slow %d",n,on,p,u,quick,slow);}
 for(int j=0;j<Cars06::merseySlots;j++){if(!fit(j))continue;auto& a=Actors::states[Actors::nRoad+j];const float d=len(a.p-eye);if(d<14||d>70||a.speed<4)continue;
  for(int k=0;k<Cars06::merseySlots;k++){if(k==j||!fit(k))continue;auto& b=Actors::states[Actors::nRoad+k];if(b.light!=a.light||b.speed>.6f)continue;const float g=b.t-a.t;if(g<9||g>30)continue;
   bool between=false;for(int m=0;m<Cars06::merseySlots;m++){auto& c=Actors::states[Actors::nRoad+m];between|=m!=j&&m!=k&&!c.hidden&&c.light==a.light&&c.t>a.t&&c.t<b.t;}
   const float w=ab(d-30)+(seen(a.p)?0:20);if(!between&&w<best){best=w;from=j;to=k;}}}
 if(from<0)return false;T::dozing=from;T::unseen=to;scene=Actors::states[Actors::nRoad+to].p;return true;
}
static void closing(){
 if(T::dozing<0){if(simTick-since_>60*25)now_=None;return;}
 const int i=Actors::nRoad+T::dozing,j=Actors::nRoad+T::unseen;auto& a=Actors::states[i];auto& b=Actors::states[j];
 if(isTest&&simTick%60==0)logline("EVENT closing: %.1fs gap %.1f speeds %.1f %.1f lanes %d %d held %d committed %d%d why %d %d %.1f me %d them %d",(simTick-since_)/60.f,dot(b.p-a.p,a.dir),a.speed,b.speed,int(a.light),int(b.light),int(a.hold>Actors::clockTime),a.committed,b.committed,T::why[T::dozing].cause,T::why[T::dozing].other,T::why[T::dozing].gap,T::dozing,T::unseen);
 if(simTick-since_>60*12||a.hidden||b.hidden||!a.committed||!b.committed){T::dozing=T::unseen=-1;now_=None;return;}
 const V d=b.p-a.p;const float l=dot(d,a.dir)-Actors::halfLength(Actors::seeds[i].kind)-Actors::halfLength(Actors::seeds[j].kind);if(l>.16f)return;
 const float v=a.speed-b.speed;T::dozing=T::unseen=-1;if(v<1.5f){now_=None;return;}
 const V way=a.dir;scene=a.p+way*Actors::halfLength(Actors::seeds[i].kind);if(!replay&&numEdits<maxEdits()-12){execute({simTick,-100-i,Actors::localHit(i,scene+V{0,.6f,0}),-way,clamp(.15f*v,.6f,2.f),0,2},true);}
 shunted(j,i,way,v*1.1f);Road::bump(a,way*(v*.22f),.05f);++bumped;look_(scene,16,scene+V{0,1,0},6);
}
// ---- Somebody performs, and people stop for a while -------------------------------------
static bool performer(){
 const V eye=eyeOf(0);V p={},f={};float best=1e9f;for(int k=0;k<StreetLife::towns;k++)for(int j=0;j<StreetLife::town[k].n;j++){auto& r=StreetLife::town[k].r[j];if(r.role<22)continue;for(float t=.2f;t<.9f;t+=.2f){const V q=r.a+(r.b-r.a)*t;const float d=len(q-eye);if(d<38||d>105||seen(q)&&d<80)continue;const float w=ab(d-50)-r.role*.4f;if(w>=best)continue;const V side={-r.f.z,0,r.f.x};
  for(int e=-1;e<2;e+=2){V z=q+side*(e*1.5f);z.y=under(z,.6f);if(z.y<-900||ab(z.y-q.y)>.08f||!body(z)||!body(z+side*(e*.5f))||!body(z+r.f*.8f)||!body(z-r.f*.8f))continue;best=w;p=z;f=side*float(-e);break;}}}
 if(best>1e8f)return false;Soul* s=born(p,f,(Phys::mix(U(simTick)*11u+3u)&0x1fffffffu)|0x20000000u,F::Singer);if(!s)return false;star=s->key;scene=p;s->part=Star;s->state=AtPost;s->pose=Dance;s->go=f;s->open=1;s->until=0xffffffffu;s->look.kit&=~(F::bit(F::Shopping)|F::bit(F::Bag));return true;
}
static void audience(Soul& s){
 if(simTick%30)return;int n=0;around(s.p,7,[&](Soul& q){n+=q.part==Star&&&q!=&s;});if(n>=9)return;
 around(s.p,8,[&](Soul& q){if(n>=9||!plain(q)||q.state!=Stroll||q.part||rnd(q.seed+simTick/240)>.34f)return;const float a=(rnd(q.seed+3)-.5f)*2.5f,r=2.5f+1.5f*rnd(q.seed+9);const V g=aim(yawOf(s.go)+a);V to=s.p+g*r;to.y=under(to,.6f);if(to.y<-900||ab(to.y-s.p.y)>.08f||!body(to))return;bool tight=false;for(int i=0;i<count;i++)tight|=souls+i!=&q&&flat2(souls[i].p-to)<.6f*.6f;if(tight)return;rememberTrip(q);q.state=Board;q.part=Star;q.helped=-1;q.goal=to;q.since=simTick;q.until=simTick+60*(14+U(26*rnd(q.seed+simTick)));q.post=-1;q.pose=Stand;carry(q);++n;});
}
static void watch(Soul& s){
 Soul* o=find(star);if(now_!=Performer||!o||simTick>s.until){s.fear=0;free_(s);return;}
 V d=s.goal-s.p;d.y=0;if(flat2(d)>.3f*.3f&&simTick-s.since<60*9){steer(s,level(d),mn(1.2f,.3f+1.5f*len(d)),&s.goal);footing(s);return;}
 s.pace=mx(0,s.pace-.06f);s.f=level(s.f+(level(o->p-s.p)-s.f)*.08f);const B want=s.seed%4==0?Film:s.seed%4==1?Chat:Look;if(s.pose!=want){s.pose=want;carry(s);}footing(s);
}
static void board(Soul& s){if(s.part==Star){watch(s);return;}act(s);}
// ---- Which, and when -------------------------------------------------------------------
static bool start(B k){const bool ok=k==Robbery?robbery():k==Illness?illness():k==Chase?chase():k==Performer?performer():k==Bump?bump():false;if(ok){now_=k;since_=simTick;++staged[k];if(isTest)logline("EVENT %d at %.0f %.1f %.0f, %.0f m away",k,scene.x-streetOrigin.x,scene.y,scene.z-streetOrigin.z,len(scene-eyeOf(0)));}return ok;}
static void step(){
 if(!mapMode||replay)return;if(!next_)reset();
 if(now_==Performer){Soul* s=find(star);if(!s||s->state!=AtPost||away(s->p)>150){if(s&&s->state==AtPost)s->part=99;now_=None;}else if(simTick-since_>60*130&&!seen(s->p)){s->part=99;now_=None;}else audience(*s);}
 // Neither is put off by what frightens everyone else.
 if(now_==Robbery)for(int n=0;n<2;n++){const U k=n?cop:star;Soul* s=find(k);if(!s||s->dead||s->hurt||s->bleed){if(s)++floored;now_=None;break;}if(s->state==Startled||s->state==Flee||s->state==Cower||s->state==Gaze){s->state=Board;s->part=k==star?Thief:Officer;s->pose=Stand;carry(*s);s->fear=0;s->alert=0;}}
 if(now_==Bump)closing();
 if((now_==Illness||now_==Chase)&&simTick-since_>60*20&&calm())now_=None;
 if(wanted){if(now_==None&&start(wanted))wanted=None;return;}
 if(now_!=None){next_=simTick+60*(50+U(70*rnd(U(simTick))));return;}
 if(U(simTick)<next_)return;next_=simTick+60*3;
 if((user.mode!=1&&user.mode!=2)||(user.mode==2&&ab(user.v)>14)||split||count>most-8||!calm()||Flight::aboard(0))return;
 // Somebody performing is the commonest; the rest take turns.
 static constexpr B turns[]={Performer,Robbery,Illness,Performer,Chase,Bump,Robbery,Performer,Illness,Bump,Chase};start(turns[U(tried++)%sizeof turns]);
}
}
