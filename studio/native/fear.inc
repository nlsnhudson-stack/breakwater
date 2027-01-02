// What a fright leaves behind, and what people make of what they see. `dread` is how
// shaken somebody is, from 0 to 1, and it takes a minute or so to go. While it lasts
// nobody stands about as if nothing had happened: they shrink, shake, look where it
// came from and overhead, and hold on to something if there is something there. A hand
// is only ever put on a surface a ray has found. Part of namespace Crowd.
constexpr B Witnessed=9; // Soul::danger, besides the kinds of alarm: somebody came to harm in front of them
static bool steady(const Soul& s){return !s.unit&&!s.carried&&!s.saved&&!s.dead&&!s.task&&s.state!=Down&&s.state!=Fall&&s.state!=Rise&&s.state!=Crawl&&s.state!=Board&&s.state!=Attend;}
// A whole piece of a building has gone: everybody near enough to feel it knows.
static void shaken(V low,V high,bool collapse,int owner){
 const V mid=(low+high)*.5f;const float reach=collapse?30.f:11.f;
 for(int i=0;i<count;i++){Soul& s=souls[i];if(!steady(s))continue;const V q=Phys::least(high,Phys::most(low,s.p+V{0,1,0}));const float l=len(q-s.p);const bool same=s.post>=0&&int((places[s.post].address-1)>>16)==owner,floor_=!s.open&&ab(q.y-s.p.y-1)<2.6f&&l<(same?70:28); // everybody on that floor hears it go, and next door
  if(l>reach&&!floor_)continue;
  const float d=mx(F::ramp(reach,reach*.25f,l)*(collapse?1.f:.7f),floor_?.45f+.25f*F::ramp(40,8,l):0);if(d<=.1f)continue;s.dread=mx(s.dread,d);s.above=l<9&&q.y>s.p.y+1.2f;
  if((s.state==AtPost||s.state==Stroll||s.state==Gaze||s.state==Going)&&!s.alert&&!s.breach&&d>.3f){s.threat=mid;s.danger=Collapse;s.fear=mx(s.fear,.35f+.5f*d);s.threatUntil=simTick+60*25;s.alert=U(simTick)+3+U(26*rnd(s.seed+simTick));}}
}
// Somebody has been run over, shot or blown up. Those who saw it know it.
static void seeHarm(Soul& s){
 Soul* worst=nullptr;float most_=0;
 around(s.p,15,[&](Soul& o){if(&o==&s||o.state!=Down||simTick-o.since>110||o.key==s.sawKey||ab(o.p.y-s.p.y)>5)return;const float d=len(o.p-s.p),w=(o.dead||o.Soul::bleed>2?1.f:o.hurt?.72f:.42f)*(.35f+.65f*F::ramp(15,3,d));if(w>most_){most_=w;worst=&o;}});
 if(!worst||!seeEvent(s,worst->p+V{0,.35f,0}))return;
 s.sawKey=worst->key;s.dread=mx(s.dread,most_);s.heed=worst->p+V{0,.3f,0};s.heedFrom=simTick;s.heedUntil=simTick+300;
 if((s.state==Stroll||s.state==AtPost||s.state==Going)&&!s.alert&&most_>.3f){s.threat=worst->p;s.danger=Witnessed;s.fear=mx(s.fear,.3f);s.alert=U(simTick)+4+U(16*rnd(s.seed+simTick));}
}
// Having seen it: hands to the face, back a step or two, and no going on with their day yet.
static bool horrified(Soul& s){
 if(s.danger!=Witnessed||s.threatUntil>simTick)return false;
 const float d=len(s.p-s.threat);s.post=-1;s.pose=Stand;carry(s);s.since=simTick;
 if(d<4.5f&&s.seed%3){s.state=Flee;s.speed=1.9f+.8f*rnd(s.seed);s.until=simTick+50+s.seed%50;return true;}
 s.state=Gaze;s.until=simTick+60*(7+U(9*rnd(s.seed+simTick)));return true;
}
// ---- Something to hold ----------------------------------------------------------
static bool holdable(int row){if(row<0||row>=nbox||removed[row]||::Doors::owns(row)||Terrain::ignore(row))return false;const Box& b=boxes[row];return (b.flags&255u)!=8&&b.s.y>.3f;}
static bool armsReach(const Soul& s,V p,int arm){const V r={-s.f.z,0,s.f.x};const float k=s.look.tall;return len(p-(s.p+V{0,1.42f*k,0}+r*((arm?.172f:-.172f)*k)))<.53f*k;}
static void letGo(Soul& s){if(s.holdRow){s.holdRow=0;s.holdEnd=simTick;}}
// Feeling about for one costs a dozen rays, and a wrecked tower has hundreds of people in
// it. So only a few do it in any one tick, and whoever found nothing waits before another go.
static int holdLooks,braceLooks;
static void findHold(Soul& s){
 const float k=s.look.tall;static const float ways[]={1.25f,-1.25f,.7f,-.7f,1.75f,-1.75f,.15f};
 if(s.holdRow){const int row=s.holdRow-1;if(holdable(row)&&armsReach(s,s.hold,s.holdArm)&&dot(level(s.hold-s.p),s.f)>-.55f)return;letGo(s);return;}
 if(simTick-s.holdEnd<20||(s.holdMiss&&simTick-s.holdMiss<70+int(s.seed%40))||holdLooks<=0)return;
 holdLooks--;s.holdMiss=0;
 for(float a:ways){const int arm=a>0;if(s.armOff>>arm&1)continue;const V dir=aim(yawOf(s.f)-a);V n;float l=.66f*k;
  const V from=s.p+V{0,1.24f*k,0};const int row=ray(from,dir,l,n);
  if(holdable(row)&&ab(n.y)<.3f&&dot(n,dir)<-.3f){const V p=from+dir*l+n*.03f;if(!armsReach(s,p,arm))continue;s.hold=p;s.holdN=n;s.holdArm=B(arm);s.holdRow=row+1;s.holdFrom=simTick;return;}
  if(row!=-1)continue;
  // Nothing at the shoulder; a rail, a counter or a chair back at the hip will do.
  l=.60f*k;const V low=s.p+V{0,.80f*k,0};const int under_=ray(low,dir,l,n);if(!holdable(under_))continue;const Box& b=boxes[under_];const float top=b.p.y+b.s.y*.5f;if(top<s.p.y+.72f*k||top>s.p.y+1.16f*k)continue;
  V p=low+dir*(l+.03f);p.y=top+.03f;if(!armsReach(s,p,arm))continue;s.hold=p;s.holdN={0,1,0};s.holdArm=B(arm);s.holdRow=under_+1;s.holdFrom=simTick;return;
 }
 s.holdMiss=simTick;
}
// A wall a step or two away is worth going to. Says whether they are on their way.
static bool toHold(Soul& s){
 if(s.holdRow||s.dread<.45f||s.seed%5<2||simTick-s.since<24||simTick-s.since>240)return false;
 if((simTick+s.seed)%24==0&&flat2(s.brace)<.5f&&braceLooks>0){braceLooks--;float best=2.3f;for(int i=0;i<8;i++){const V dir=aim(i*.7853982f);V n;float l=best;const int row=ray(s.p+V{0,1.24f*s.look.tall,0},dir,l,n);if(holdable(row)&&ab(n.y)<.3f&&l<best&&l>.5f&&dot(dir,level(s.threat-s.p))<.5f){best=l;s.brace=dir;}}}
 if(flat2(s.brace)<.5f)return false;V n;float l=.42f;if((simTick+s.seed)%3==0&&ray(s.p+V{0,1.24f*s.look.tall,0},s.brace,l,n)!=-1){s.brace={};return false;}
 return steer(s,s.brace,.95f);
}
// ---- What they notice going about their day -------------------------------------
static V playerWas[2],playerV[2];
static void notice(Soul& s){
 float best=0;V at={};auto weigh=[&](V p,float w){const V d=p-s.p;const float l=len(d);if(l<.5f||l>12||dot(level(d),s.f)<-.15f)return;w*=F::ramp(13,3,l);if(w>best){best=w;at=p;}};
 around(s.p,10,[&](Soul& o){if(&o==&s||ab(o.p.y-s.p.y)>3)return;
  if(o.state==Down)weigh(o.p+V{0,.3f,0},1.f);else if(o.state==Flee||o.state==Startled||o.state==Cower)weigh(o.p+V{0,1.4f,0},.8f);else if(o.dread>.4f)weigh(o.p+V{0,1.4f,0},.55f);else if(o.unit)weigh(o.p+V{0,1.5f,0},.4f);
  else if(o.heedUntil>simTick&&!s.kin&&(s.seed^simTick/64)%3==0)weigh(o.heed,.45f);});
 for(int i=0;i<1+int(split);i++)if((i?guest:user).mode==1&&flat2(playerV[i])>3.6f*3.6f)weigh(eyeOf(i),.7f);
 if(best<.18f||obscured(s.p+V{0,1.55f*s.look.tall,0},at))return;s.heed=at;if(s.heedUntil<=simTick)s.heedFrom=simTick;s.heedUntil=simTick+50+s.seed%60;
}
// Round whoever is coming before they get there: where each will be nearest the other.
static void foresee(Soul& s,V f){
 const V r={-f.z,0,f.x};float aside=0,hold=1;
 auto other=[&](V p,V v,float wide){V d=p-s.p;if(ab(d.y)>1.2f)return;d.y=0;const float ahead=dot(d,f);if(ahead<-.1f||ahead>4.2f)return;const V rv=f*mx(.5f,s.pace)-v;const float q=flat2(rv);if(q<.04f)return;const float t=dot(d,rv)/q;if(t<0||t>3)return;
  const V miss=d-rv*t;const float side=dot(miss,r),m=__builtin_sqrtf(flat2(miss));if(m>wide)return;const float w=(1-t/3.4f)*(1-.6f*m/wide);aside+=(side>.08f?-1.f:side<-.08f?1.f:-1.f)*w;if(t<.8f&&m<.38f&&len(d)<1.1f)hold=mn(hold,.45f);};
 around(s.p+f*2.f,2.6f,[&](Soul& o){if(&o==&s||o.carried||(s.kin&&o.kin&&(s.key^o.key)==0x40000000u))return;other(o.p,o.f*o.pace,o.state==Down?.95f:.72f);});
 for(int i=0;i<1+int(split);i++)if((i?guest:user).mode==1)other({eyeOf(i).x,s.p.y,eyeOf(i).z},playerV[i],.85f);
 aside=clamp(aside*.8f,-.45f,.62f);
 if(ab(aside)>.08f){for(int n=0;n<2;n++){const V go=level(f*.7f+r*(aside>0?.7f:-.7f));float y;if(way(s.p,go,.62f,y)&&ab(y-s.p.y)<.07f)break;aside=n?0:-aside*.8f;if(n)hold=mn(hold,.6f);}}
 s.dodge+=(aside-s.dodge)*.45f;s.giving=hold;
}
// How fast somebody out walking goes just now.
static float strolling(Soul& s,V f){
 float v=s.speed*(1+.28f*s.dread)*(s.giving>0?s.giving:1.f);
 if(s.kin)if(Soul* m=partner(s);m&&m->state==Stroll&&m->back==s.back&&flat2(m->p-s.p)<144){const float lead=dot(s.p-m->p,f);v*=lead>0?F::ramp(3.2f,.3f,lead):1+.22f*F::ramp(-.3f,-1.5f,lead);}
 return v;
}
// Once a tick for everybody, after they have moved.
static void feelings(){
 holdLooks=Phys::pieces>20000?1:3;if(simTick%(Phys::pieces>20000?3u:1u)==0)braceLooks=1; // a ray costs more in a heap; a turn waits until somebody takes it
 for(int i=0;i<1+int(split);i++){const V e=eyeOf(i);V v=(e-playerWas[i])*60;v.y=0;if(flat2(v)>400)v={};playerV[i]=playerV[i]*.8f+v*.2f;playerWas[i]=e;
  // Barged by somebody at a run: they reel, and then they look to see who it was.
  if((i?guest:user).mode==1&&flat2(playerV[i])>3.2f*3.2f)around(V{e.x,e.y-1.6f,e.z},.8f,[&](Soul& s){if(!steady(s)||spared(s.look)||(s.state!=Stroll&&s.state!=Gaze&&s.state!=Going&&!(s.state==AtPost&&!seatPose(s.pose)))||simTick-s.reel<90||ab(s.p.y+1.6f-e.y)>.8f)return;
   const V out=level(s.p-V{e.x,s.p.y,e.z});float y;s.reel=simTick;s.barged=simTick;s.heed=e;s.heedFrom=simTick+24;s.heedUntil=simTick+170;if(way(s.p,out,.45f,y)){const V to=s.p+out*.34f;s.slip+=s.p-to;s.p={to.x,y,to.z};}});}
 for(int i=0;i<count;i++){Soul& s=souls[i];feelMotion(s);
  if(!steady(s)){letGo(s);continue;}
  if(s.state==Startled||s.state==Flee||s.state==Cower)s.dread=mx(s.dread,.95f*s.fear);
  const float least=s.breach&&!s.open?.45f:0;s.dread=mx(least*(s.dread>0),s.dread-s.dread*(1/(60*38.f))-.00002f);if(s.dread<.03f)s.dread=0;
  if(s.far||s.bleed){letGo(s);continue;}
  if((simTick+s.seed)%14==0&&s.state!=Flee)seeHarm(s);
  if((simTick+s.seed)%26==0&&(s.state==Stroll||s.state==AtPost))notice(s);
  const bool may=s.dread>.22f&&s.pace<.1f&&(s.state==Gaze||s.state==Startled||s.state==Cower||s.state==Flee||(s.state==AtPost&&!seatPose(s.pose)));
  if(!may)letGo(s);else if((simTick+s.seed)%8==0)findHold(s);
 }
}
// ---- How it looks ---------------------------------------------------------------
// Down and covered, for what goes over their heads.
static void duck(const Soul& s,F::Stance& k,float since){
 using namespace F;if(s.threat.y-s.p.y<5&&!s.above)return;const float w=ramp(0,.16f,since);Stance g=k;const float hip=.60f;leg(g,0,.20f,ankleHigh,hip,0);leg(g,1,-.10f,ankleHigh+.03f,hip,-.4f,.4f);g.sink=hipHigh-hip;g.lean=.52f;
 for(int i=0;i<2;i++){if(s.armOff>>i&1)continue;reach(g,i,{-.045f,1.800f,.085f},1.15f,.9f,.45f);g.splay[i]=.13f;g.out[i]=.24f;}g.nod=.30f;g.shrug[0]=g.shrug[1]=.24f;const float peek=ramp(.34f,.5f,since);g.nod-=.22f*peek;g.above=.8f*peek;k=mix(k,g,w);
}
static float heeding(const Soul& s){return F::ramp(0,13,float(simTick-s.heedFrom))*F::ramp(0,20,float(s.heedUntil-simTick));}
static void showFear(const Soul& s,F::Stance& k,float t,V p){
 using namespace F;if(!steady(s))return;
 if(s.heedUntil>simTick&&simTick>=s.heedFrom&&(s.state==Stroll||s.state==AtPost||s.state==Going)&&s.dread<.5f){const V e=s.heed-p-V{0,1.6f*s.look.tall,0};const float side=turnBy(s.f,e);lookTo(k,side,atan2f(e.y,__builtin_sqrtf(flat2(e))+.01f),heeding(s)*ramp(2.1f,1.5f,ab(side)));
  if(s.barged&&simTick-s.barged<170)feel(k,Cross,t,s.seed,heeding(s));}
 const float w=ramp(.10f,.55f,s.dread);if(w<=0||s.bleed)return;const float a=t+s.seed%53;
 if(s.state==Startled||s.state==Cower||(s.state==Flee&&s.pace>.1f))return; // held up on the way out is no time to fold your arms
 k.lean+=.020f*w*sinf(a*4.3f);for(auto& q:k.shrug)q+=w*(.11f+.03f*sinf(a*4.3f+.6f));
 // Quick looks about them: back at it, overhead, over a shoulder. Each is held, then left.
 const float beat_=a*(.75f+.35f*w),n=fl(beat_),u=ramp(0,.16f,beat_-n);auto look=[&](float m,float& side,float& up){const float h=rnd(U(int(m))*31u+s.seed);const V e=s.threat-p;if(h<.45f){side=clamp(turnBy(s.f,e),-1.2f,1.2f);up=clamp(atan2f(e.y-1.6f,__builtin_sqrtf(flat2(e))+.5f),-.5f,.7f);}else if(h<.68f&&(!s.open||s.above)){side=.5f*(h-.56f)*8;up=.65f;}else{side=(h<.84f?1.f:-1.f)*(.55f+.5f*rnd(U(int(m))+s.seed*7u));up=0;}};
 float s0,u0,s1,u1;look(n-1,s0,u0);look(n,s1,u1);lookTo(k,s0+(s1-s0)*u,u0+(u1-u0)*u,w*(s.pace>.1f?.75f:.95f));
 feel(k,s.danger==Witnessed&&s.dread<.7f?Shocked:Scared,t,s.seed,w);
 if(s.pace>.1f){k.lean+=.06f*w;if(!(s.look.kit&(bit(F::Shopping)|bit(F::Phone)))&&s.seed%3==0&&s.pace<2)for(int i=0;i<2;i++)reach(k,i,{.185f,1.235f+.01f*sinf(a*4.3f),i?-.060f:-.045f},.6f,.6f,.6f);return;}
 if(s.state==AtPost&&(seatPose(s.pose)||s.job!=F::Civilian))return;
 // Standing, but only just: the knees are loose and the shoulders up.
 Stance g=k;const float hip=hipHigh-.060f-.125f*w;leg(g,0,.10f,ankleHigh,hip,0);leg(g,1,-.07f,ankleHigh+.012f,hip,-.16f,.16f);g.sink=hipHigh-hip;g.lean+=.25f*w;for(auto& e:g.shrug)e+=.10f*w;for(int i=0;i<2;i++){g.splay[i]=.105f;g.out[i]=.26f;}
 const float q=.006f*sinf(a*27)+.004f*sinf(a*41);V to[2];float palm[2]={.5f,.5f};
 switch(s.seed%5){
 case 0:to[0]={.165f,1.475f+q,-.010f};to[1]={.170f,1.440f+q,.000f};break;                          // hands together under the chin
 case 1:to[0]=to[1]={.060f,1.690f+q,.140f};break;                                                   // head in their hands
 case 2:to[0]={.185f,1.545f+q,.030f};to[1]={.165f,1.220f+q,-.060f};break;                           // a hand over the mouth
 case 3:to[0]=to[1]={.300f,1.360f+q,.165f};palm[0]=palm[1]=1.1f;break;                             // both held out before them
 default:to[0]={.200f,1.400f+q,-.010f};to[1]={.205f,1.365f+q,.000f};break;}                        // hands to the chest
 if(!(s.look.kit&(bit(F::Shopping)|bit(MedBag))))for(int i=0;i<2;i++)if(!(s.armOff>>i&1))reach(g,i,to[i],.6f,palm[i],.45f);
 g.sway+=q*.6f;g.yaw=k.yaw;g.nod=k.nod+.14f;k=mix(k,g,w);
}
// The hand that has hold of something is put exactly there, whatever the rest of them does.
static void showHold(const Soul& s,F::Seen& q){
 const bool on=s.holdRow&&s.pace<.1f;const float w=on?F::ramp(0,15,float(simTick-s.holdFrom)):s.holdEnd?F::ramp(12,0,float(simTick-s.holdEnd)):0;if(w<=0||s.state==Down||s.state==Crawl||s.carried||s.unit||!armsReach(s,s.hold,s.holdArm))return;
 const int i=s.holdArm;q.wristGoal[i]=s.hold;q.surface[i]=s.holdN;q.holding[i]=w;q.planted|=1u<<i;q.stance.curl[i]=ab(s.holdN.y)>.5f?.9f:.12f;
}
