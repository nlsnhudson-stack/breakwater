// Everyday movement measured: stops, turns and crowding on ordinary pavements, and what
// people do after a wall goes, somebody is run over or a plane goes low overhead.
// --map --map-manner, with --manner-shots for pictures of each.
namespace MannerQA {
using namespace BellQA;namespace C=Live::Crowd;namespace F_=Figures;
static float acosf_(float c){return atan2f(__builtin_sqrtf(mx(0,1-c*c)),c);}
static int bad;static void test(bool ok,const char* name){logline("MANNER %s %s",ok?"PASS":"FAIL",name);bad+=!ok;}
static V ground(V p){p.y=groundY(p+V{0,1,0},4);return p;}
static void run(){
 mapStart();bad=0;char line[200];const bool shots=opt("--manner-shots");
 static U key[C::most];static float pace[C::most];static V face[C::most];
 const V spots[]={{2641,1.7f,-2580},{-262,1.7f,58},{-126,1.7f,30},{3431,1.7f,850}};
 double steps=0;int ticks=0,walks=0,hard=0,snaps=0,close=0;float worst=0,turn=0;
 for(auto& q:spots){
  clearWorld();visitStreet();consume();user.mode=0;user.eye=streetOrigin+q;user.eye.y=groundY(user.eye+V{0,6,0},14)+1.7f;camera=look(user.eye,user.eye+V{10,-1,10});C::clearAll();const V eye=user.eye;
  memset(key,0,sizeof key);for(int k=0;k<1500;k++){
   user.eye=eye;const double was=C::spent;tick();eventCount=0;if(k<200)continue;steps+=C::spent-was;++ticks;
   for(int i=0;i<C::count;i++){auto& s=C::souls[i];const bool calm=!s.far&&(s.state==C::Stroll||s.state==C::Gaze)&&!s.unit;
    if(calm&&key[i]==s.key){++walks;const float drop=pace[i]-s.pace,a=acosf_(dot(face[i],s.f));if(drop>.12f)++hard;worst=mx(worst,drop*60);if(a>.105f)++snaps;turn=mx(turn,a);
     if(k%10==0&&s.state==C::Stroll)for(int j=0;j<i;j++){auto& o=C::souls[j];if(o.state==C::Stroll&&!(s.kin&&o.kin)&&ab(s.p.y-o.p.y)<1&&C::flat2(s.p-o.p)<.44f*.44f)++close;}}
    key[i]=calm?s.key:0;pace[i]=s.pace;face[i]=s.f;}}
 }
 logline("MANNER street: %d walking ticks, %d stops harder than 7 m/s2 (worst %.0f), %d turns over 6 degrees a tick (worst %.0f), %d too close, people %.2f ms a tick",walks,hard,worst,snaps,turn*57.3f,close,steps/ticks);
 test(hard*2000<walks,"people slow down before they stop");test(snaps*2000<walks,"nobody spins round in a tick");
 // Open, level ground with nothing parked on it.
 V road=streetOrigin+V{-232,.3f,59};{clearWorld();visitStreet();consume();user.mode=0;user.eye=road+V{0,3,0};for(int k=0;k<8;k++)tick();bool found=false;for(int ring=3;ring<22&&!found;ring++)for(int a=0;a<16&&!found;a++){V p=road+V{cosf(a*.3927f),0,sinf(a*.3927f)}*(ring*5.f);p.y=groundY(p+V{0,4,0},8);if(p.y<-900||overlap(p+V{0,1.4f,2.2f},{5.5f,1.25f,5.5f}))continue;bool flat=true;for(int k=0;k<8;k++){const V q=p+V{cosf(k*.785f),0,sinf(k*.785f)}*4.5f;flat=flat&&ab(groundY(q+V{0,1,0},2)-p.y)<.12f;}for(int j=0;j<Actors::nRoad+Actors::streetCars&&flat;j++)if(!Actors::states[j].hidden&&C::flat2(Actors::states[j].p-p)<12*12)flat=false;if(flat){road=p;found=true;}}logline("MANNER stage %d at %.0f %.0f",int(found),road.x-streetOrigin.x,road.z-streetOrigin.z);}
 auto set=[&]{clearWorld();visitStreet();consume();user.mode=0;user.eye=road+V{-6,3,5};C::clearAll();C::fresh=0;for(int j=0;j<Actors::nRoad+Actors::streetCars;j++)Actors::states[j].hidden=true;};
 auto go=[&](int n){for(int k=0;k<n;k++){++simTick;Actors::clockTime+=1.f/60;C::hashed=false;C::looks=44;Live::Dolls::step();for(int i=0;i<C::count;i++)C::live(C::souls[i]);C::Paths::run();C::feelings();eventCount=0;}};
 auto shot=[&](const char* n,V from,V to,float wide=.42f){if(!shots)return;Camera v=look(from,to);v.tanHalfY=wide;camera=v;Phys::blend=1;for(int k=0;k<2;k++){C::draw();F_::count=F_::limpN=0;}BellQA::frame(v,n);};
 // A row of people sees one of them killed.
 set();for(int i=0;i<6;i++){auto* s=C::born(ground(road+V{i*1.1f-2.7f,0,-1.5f}),V{0,0,1},101u+i*17,F_::Civilian);s->state=C::Gaze;s->pose=C::Stand;s->until=simTick+9000;s->threat=road+V{0,0,6};}
 {auto* v=C::born(ground(road+V{0,0,2.2f}),V{1,0,0},777,F_::Civilian);go(30);shot("manner-before",road+V{0,1.6f,5.6f},road+V{0,.9f,-1.5f});C::throwDown(*v,V{5,2,0},9);v->dead=v->hurt=1;}
 go(45);int moved=0,felt=0;for(int i=0;i<6;i++){felt+=C::souls[i].dread>.3f;}shot("manner-saw-1",road+V{0,1.6f,5.6f},road+V{0,.9f,-1.5f});go(150);shot("manner-saw-2",road+V{0,1.6f,5.6f},road+V{0,.9f,-2.f});
 sprintf(line,"%d of 6 are shaken by a death in front of them",felt);test(felt>=5,line);(void)moved;
 // Frightened people beside a wall: every hand that holds is on something.
 int held=0,air=0,tried=0;V wallAt{},wallN{};for(int i=streetFirst;i<streetEnd&&tried<14;i+=7){const Box b=boxes[i];if(b.s.y<2.4f||mx(b.s.x,b.s.z)<3||b.p.y-b.s.y*.5f>1.2f||len(b.p-road)>240)continue;
  const V n=b.s.x>b.s.z?V{0,0,1}:V{1,0,0};V p=b.p+n*((b.s.x>b.s.z?b.s.z:b.s.x)*.5f+.42f);p.y=groundY({p.x,b.p.y-b.s.y*.5f+1.f,p.z},2.5f);if(p.y<-900||!C::body(p+V{0,.02f,0}))continue;V hitN;float l=1;const int row=ray(p+V{0,1.22f,0},-n,l,hitN);if(row<0)continue;
  set();user.eye=p+n*4.f+V{0,2,0};const V side={-n.z,0,n.x};auto* s=C::born(p,side,55u+i,F_::Civilian);s->state=C::Gaze;s->pose=C::Stand;s->until=simTick+9000;s->threat=p+side*9.f;s->dread=.9f;s->danger=C::Collapse;go(50);if(!C::count)continue;++tried;auto& a=C::souls[0];
  if(a.holdRow){++held;wallAt=p;wallN=n;const V to=a.hold-a.holdN*.10f-a.holdN*-.13f;float d=.30f;V q;if(ray(to,-a.holdN,d,q)==-1)++air;if(held==1||held==4){char nm[40];sprintf(nm,"manner-hold-%d",held==1?1:2);shot(nm,p+n*1.5f+side*2.3f+V{0,1.5f,0},p+V{0,1,0});}}}
 sprintf(line,"beside a wall %d of %d hold on to it, %d of them to nothing",held,tried,air);test(tried>5&&held*2>=tried&&!air,line);
 if(held){auto& a=C::souls[0];if(a.holdRow){const int row=a.holdRow-1;removed[row]=1;edited(row);go(12);test(a.holdRow!=row+1,"let go when it is no longer there");removed[row]=0;edited(row);}}
 // Turning round on the spot, and ducking from something overhead.
 set();{auto* s=C::born(ground(road),V{1,0,0},4242,F_::Civilian);s->state=C::Gaze;s->pose=C::Stand;s->until=simTick+900;s->threat=road+V{-9,0,0};char nm[40];float most_=0;V f=s->f;for(int k=0;k<6;k++){for(int j=0;j<9;j++){go(1);most_=mx(most_,acosf_(dot(f,C::souls[0].f)));f=C::souls[0].f;}sprintf(nm,"manner-turn-%d",k);shot(nm,road+V{0,1.3f,3.1f},road+V{0,.9f,0},.38f);}sprintf(line,"turns round at %.1f degrees a tick at most",most_*57.3f);test(most_<.105f&&f.x<-.8f,line);}
 set();for(int i=0;i<4;i++){auto* s=C::born(ground(road+V{i*1.2f-1.8f,0,0}),V{0,0,1},909u+i*5,F_::Civilian);s->state=C::Startled;s->since=simTick;s->until=simTick+90;s->threat=road+V{3,16,9};s->fear=.75f;}go(34);shot("manner-duck",road+V{0,1.5f,4.6f},road+V{0,.9f,0});
 // Pushed but not knocked flat: how long do they fight to stay up?
 set();float up=0;for(int i=0;i<5;i++){auto* s=C::born(ground(road+V{0,0,i*1.6f-3.2f}),C::aim(i*1.3f),3131u+i*11,F_::Civilian);C::throwDown(*s,V{3.1f,.3f,0},3);}
 {char nm[40];for(int k=0;k<90;k++){go(1);for(int i=0;i<C::count;i++)if(C::limp(C::souls[i])&&Live::Dolls::hipsOf(Live::Dolls::doll[C::souls[i].doll-1]).y-C::souls[i].floor>.55f)up+=1.f/(60*5);if(k%12==8&&k<80){sprintf(nm,"manner-fall-%d",k/12);shot(nm,road+V{2.2f,1.7f,8.2f},road+V{1.6f,.6f,0});}}}
 sprintf(line,"shoved, they stay on their feet for %.2f s on average",up);test(up>.35f&&up<1.6f,line);
 // Each way of standing there frightened, close to.
 if(shots){set();for(int i=0;i<5;i++){auto* s=C::born(ground(road+V{i*.95f-1.9f,0,0}),V{0,0,1},400u+i,F_::Civilian);s->seed=3000u+i;s->state=C::Gaze;s->pose=C::Stand;s->until=simTick+900;s->since=simTick;s->threat=road+V{0,2,9};s->dread=.9f;}go(50);shot("manner-poses",road+V{0,1.6f,4.6f},road+V{0,1.0f,0});}
 // Part of an office comes away with people at work in it: nobody near carries on as they were.
 {namespace R=C::Routine;clearWorld();visitStreet();consume();user.mode=0;C::survey();C::clearAll();Render::DayClock::jump(0);int post=-1,busiest=0;auto works=[&](int i){return R::desk(C::places[i])&&R::active(C::places[i],10)&&C::places[i].p.y>6;};for(int i=0;i<C::placeN;i+=5)if(works(i)){int here=0;C::near(C::places[i].p,9,[&](int j){here+=works(j)&&ab(C::places[j].p.y-C::places[i].p.y)<1;});if(here>busiest){busiest=here;post=i;}}
  if(post<0)logline("MANNER no office on this map");else{
   const V at=C::places[post].p;const int owner=int((C::places[post].address-1)>>16);const V eye=at+V{0,1.2f,2};user.eye=eye;camera=look(eye,at);for(int k=0;k<40;k++){user.eye=eye;tick();eventCount=0;}
   static int rows[64];int n=0;query(at+V{0,1,0},{9,1.6f,9},[&](int r){const Box& b=boxes[r];if(n<64&&!removed[r]&&!::Doors::owns(r)&&int(b.group/100)-70000==owner&&b.s.y>1.1f&&mx(b.s.x,b.s.z)>.85f)rows[n++]=r;});
   static U who[64];int whoN=0;for(int i=0;i<C::count&&whoN<64;i++){auto& s=C::souls[i];if(ab(s.p.y-at.y)<2.5f&&C::flat2(s.p-at)<26*26&&!C::spared(s.look))who[whoN++]=s.key;}
   if(shots){BellQA::frame(look(eye+V{0,.5f,2},at),"manner-office-1");}
   for(int k=0;k<n;k++){removed[rows[k]]=1;edited(rows[k]);}
   int early=0,late=0;for(int k=0;k<420;k++){user.eye=eye;tick();eventCount=0;if(k==75||k==419){int calm=0;for(int i=0;i<C::count;i++)for(int j=0;j<whoN;j++)if(C::souls[i].key==who[j]){auto& s=C::souls[i];calm+=s.dread<.2f||s.state==C::AtPost||s.pose==C::Phone;}(k==75?early:late)=calm;if(shots)BellQA::frame(look(eye+V{0,.5f,2},at),k==75?"manner-office-2":"manner-office-3");}}
   sprintf(line,"%d walls gone beside %d people at work: %d still at ease after a second, %d after seven",n,whoN,early,late);test(whoN>2&&n&&early*5<=whoN&&late*5<=whoN,line);
   for(int k=0;k<n;k++){removed[rows[k]]=0;edited(rows[k]);}}}
 C::clearAll();logline("MAP MANNER %s",bad?"FAIL":"PASS");
}
}
