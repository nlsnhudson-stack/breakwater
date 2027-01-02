// One shot for each part of the body: does it hit that part, does the hole stay on the
// spot, and does the rest of them do what it should? --map --map-wounds [--wound-shots]
namespace WoundChecks {
using namespace BellQA;
namespace C=Live::Crowd;namespace D=Live::Dolls;namespace F_=Figures;namespace St=Live::Stain;
static void run(){
 mapStart();visitStreet();consume();user.mode=0;const V road=streetOrigin+V{-232,.3f,59};const bool shots=opt("--wound-shots");const int only=option("--wound=",-1),secs=option("--wound-for=",14);char name[60];int failed=0;
 user.eye=road+V{-6,3,5};for(int k=0;k<6;k++)tick();const float y=groundY(road+V{0,1,0},3);const int blood=Quality::picks.blood;Quality::picks.blood=option("--blood=",2);
 struct Case {const char* name;int limb,twice;bool child;float pace;};static const Case cases[]={{"head",F_::Skull,0,false,0},{"chest",F_::Trunk,0,false,0},{"hip",F_::Hips,0,false,0},{"arm",F_::UpperR,0,false,0},{"forearm",F_::LowerL,0,false,1.4f},{"thigh",F_::LegL,0,false,0},{"shin",F_::CalfR,0,false,1.4f},{"legs",F_::CalfL,1,false,0},{"child",F_::Trunk,0,true,0},{"heart",F_::Trunk,0,false,0}};
 // What a rocket leaves: people at six distances from it, and a child, looked at close to. --gore [--wound-shots]
 if(opt("--gore")){
  C::clearAll();for(int j=0;j<Actors::nRoad+Actors::streetCars;j++)Actors::states[j].hidden=true;V p=road;p.y=y;C::Soul* who[7];static const float off[]={.9f,1.5f,2.2f,3.0f,4.0f,5.2f,1.4f};
  for(int i=0;i<7;i++){const float a=i*.9f;const V at=p+V{cosf(a)*off[i],0,sinf(a)*off[i]*.8f};auto* s=C::born(at,C::level(p-at),Phys::mix(i*91u+17u),i==6?F_::Child:F_::Civilian);s->state=C::Gaze;s->pose=C::Stand;s->until=simTick+9999;s->threat=p;s->since=simTick;s->drawn=-9;s->now=F_::stand(0,s->seed);who[i]=s;}
  C::blast(p+V{0,.25f,0},3.5f);for(int k=0;k<330;k++){++simTick;Actors::clockTime+=1.f/60;D::step();C::looks=44;C::hashed=false;for(auto* s:who)C::live(*s);C::Paths::run();C::stains();eventCount=0;}
  int torn=0,open_=0;for(int i=0;i<7;i++){auto& s=*who[i];int craters=0;for(auto& w:s.look.wound)craters+=w[3]>.03f;const U gone=C::limp(s)?D::cutOf(D::doll[s.doll-1].detached):0;logline("GORE %.1f m: torn %d craters %d limbs gone %x dead %d bleeds %d",off[i],int(s.look.torn),craters,gone,s.dead,s.bleed);torn+=i<6&&s.look.torn>1;open_+=craters>0;if(i==6)failed+=s.look.torn||craters||gone||s.bleed||s.dead;
   if(shots){Phys::blend=1;const V chest=C::limp(s)?D::doll[s.doll-1].p[1]:s.p+V{0,1.1f,0},head=C::limp(s)?D::doll[s.doll-1].p[2]:s.p+V{0,1.6f,0};const V face=C::limp(s)?F_::turned(D::doll[s.doll-1].q[2],{1,0,0}):s.f;
    for(int z=0;z<2;z++){Camera v=z?look(head+norm(face+V{0,.9f,0})*.85f,head):look(chest+V{-.5f,1.75f,.9f},chest);v.tanHalfY=z?.28f:.52f;for(int n=0;n<8;n++)render(v,false,0,0);sprintf(name,"gore-%d-%d",i,z);BellQA::frame(v,name);}}}
  failed+=torn<2||open_<2;Quality::picks.blood=blood;C::clearAll();logline("MAP GORE %s failed=%d",failed?"FAIL":"PASS",failed);if(failed)fail("A blast does not look like one");return;}
 D::prepare();for(int c=0;c<int(sizeof cases/sizeof *cases);c++){
  if(only>=0&&only!=c)continue;auto& q=cases[c];C::clearAll();for(int j=0;j<Actors::nRoad+Actors::streetCars;j++)Actors::states[j].hidden=true;
  V p=road;p.y=y;auto* s=C::born(p,V{-.94f,0,.34f},Phys::mix(c*77u+31u),q.child?F_::Child:F_::Civilian);s->state=C::Gaze;s->pose=C::Stand;s->until=simTick+9999;s->threat=road;s->since=simTick;s->drawn=-9;s->now=F_::stand(0,s->seed);s->pace=q.pace;
  const V from=road+V{-5,1.4f,2.2f};bool crawled=false,limped=false,hung=false;float worst=0,escape=0;V firstCrawl{};float gapRest=9;const bool heart=c==9;
  auto fire=[&](int limb){F_::Spin spin[F_::limbs];V hips;const auto seen=C::posture(*s);if(heart){const V at=C::heartOf(seen);C::shot(from,at+norm(at-from));return;}D::posed(seen,hips,spin);V b[D::ballN];float r[D::ballN];D::ballsOf(seen.look,hips,spin,b,r);for(int i=0;i<D::ballN;i++)if(D::build_[0].ball[i].part==limb){const int k=limb<F_::UpperL?i+(limb==F_::Hips?1:0):i+1;C::shot(from,b[k]+norm(b[k]-from)*3.f);return;}};
  int pic=0;for(int k=0;k<60*secs;k++){
   if(k==2){fire(q.limb);if(q.twice)fire(F_::CalfR);
    const V w={s->look.wound[0][0],s->look.wound[0][1],s->look.wound[0][2]};static constexpr U bone[]={F_::Pelvis,F_::Chest,F_::Head,F_::ArmL,F_::ArmR,F_::ForeL,F_::ForeR,F_::ThighL,F_::ThighR,F_::ShinL,F_::ShinR};gapRest=len(w-F_::rest[s->look.woman>.5f][bone[q.limb]]);logline("  %s wound at %.3f %.3f %.3f size %.3f, %.2f from the joint, state %d arms %d legs %d bleeds %d",q.name,w.x,w.y,w.z,s->look.wound[0][3],gapRest,s->state,s->armOff,s->legOff,s->bleed);}
   ++simTick;Actors::clockTime+=1.f/60;D::step();C::looks=44;C::hashed=false;C::live(*s);C::Paths::run();C::stains();eventCount=0;
   if(s->state==C::Crawl){
    if(!crawled)firstCrawl=s->p;
    escape=mx(escape,dot(s->p-firstCrawl,C::level(firstCrawl-from)));
    crawled=true;
   }
   limped|=s->legOff&&s->state==C::Flee&&s->pace>.3f;hung|=s->armOff&&s->pace>1;if(s->state==C::Flee||(s->state==C::Crawl&&!s->doll))worst=mx(worst,len(s->p-s->was));
   if(s->state==C::Crawl&&!s->doll&&k%12==0&&c==5){
    F_::Seen pose=C::posture(*s);V at[F_::bones];F_::Axes rot[F_::bones],skin[F_::bones];
    F_::place(pose,{},at,rot,skin);
    for(int j=0;j<2;j++){
     float t=s->stride/6.2831853f+.5f*j;
     if(t-fl(t)>.59f)continue;
     V wrist=at[F_::HandL+j],tip=at[F_::FingersL+j];
     float gap=tip.y-groundY(tip+V{0,.3f,0},.7f);
     if(len(wrist-pose.wristGoal[j])>.025f||gap>.06f||gap<-.01f){
      logline("PALM missed gap %.3f error %.3f",gap,len(wrist-pose.wristGoal[j]));++failed;
     }
    }
   }
   if(shots){static const int when[]={8,40,150,270,420,600,780};for(int w:when)if(w==k){Phys::blend=1;V m=s->p+V{0,.8f,0};if(C::limp(*s))m=D::doll[s->doll-1].p[1];const bool low=s->state==C::Down||s->state==C::Crawl;Camera v=look(m+V{-1.6f,low?1.4f:.5f,2.1f},m);
    if(opt("--side-check")){V across={-s->f.z,0,s->f.x};V at=s->p+V{0,low?.26f:.96f,0};v=look(at+across*(low?2.27f:2.6f)+V{0,.13f,0},at);}v.tanHalfY=.50f;for(int z=0;z<(pic?4:20);z++)render(v,false,0,0);sprintf(name,"wound-%d-%d",c,pic++);BellQA::frame(v,name);}}
  }
  const int L=q.limb;bool ok=worst<.25f;if(q.child)ok&=!s->bleed&&s->look.wound[0][3]==0;else{ok&=s->look.wound[0][3]>0&&gapRest<.42f;if(L==F_::Skull||heart)ok&=s->dead&&s->state==C::Down&&!crawled;
   else{
    ok&=!s->dead;
    if(L==F_::LowerL)ok&=!crawled&&len(s->p-p)>1.f;
    else ok&=crawled&&escape>.5f;
    if(L>=F_::LegL&&!q.twice)ok&=limped;
    if(L>=F_::UpperL&&L<=F_::LowerR)ok&=s->armOff==(1<<((L-F_::UpperL)&1))&&hung;
    if(L>=F_::LegL)ok&=(s->legOff>>((L-F_::UpperL)&1)&1)&&(!q.twice||s->legOff==3);
   }
  }
  if(St::much()<2)ok&=!St::used&&!St::drops;
  if(St::much()==2&&c==5&&secs>=14){
   bool palm=false,sole=false;for(int j=0;j<St::used;j++){palm|=St::mark[j].kind==St::Palm;sole|=St::mark[j].kind==St::Sole;}
   logline("TRAIL palm=%d sole=%d",palm,sole);ok&=palm&&sole;
  }
  failed+=!ok;logline("WOUND %-8s %s state %d dead %d hurt %d lost %.2f arms %d legs %d crawled %d limped %d swung %d fastest %.3f escape %.2fm; marks %d drops %d",q.name,ok?"PASS":"FAIL",s->state,s->dead,s->hurt,s->lost,s->armOff,s->legOff,crawled,limped,hung,worst,escape,St::used,St::drops);
 }
 if(only<0){
  C::clearAll();V spot=road;spot.y=y;
  auto* a=C::born(spot,{1,0,0},234,F_::Civilian);auto* h=C::born(spot+V{.95f,0,0},{-1,0,0},457,F_::Civilian);
  a->state=C::Down;a->since=simTick-180;a->until=simTick+240;
  h->state=C::Gaze;h->seed=3*((64-(simTick%64))*43%64);h->since=simTick-120;h->threat=spot+V{22,0,0};
  const bool helps=C::witness(*h)&&h->pose==C::Kneel&&a->until==simTick+32;
  h->alert=simTick+5;const bool stops=!C::witness(*h);
  logline("WITNESS helps=%d stops=%d",helps,stops);failed+=!helps||!stops;
  C::clearAll();
  auto* first=C::born(spot,{1,0,0},73,F_::Civilian);
  auto* second=C::born(spot+V{2,0,0},{1,0,0},73^0x40000000u,F_::Civilian);
  first->kin=2;second->kin=1;first->state=C::Going;first->goal=spot+V{1,0,0};
  C::rememberTrip(*first);first->goal=spot;first->state=C::Gaze;
  const bool returns=C::resumeTrip(*first)&&first->state==C::Going&&len(first->goal-spot)>.9f;
  bool sees=C::seeEvent(*first,spot+V{2,1.55f,0})&&!C::seeEvent(*first,spot+V{-2,1.55f,0});
  bool wall=false;for(int j=0;j<16&&!wall;j++){
   V d=C::aim(j*.392699f);first->f=d;
   V end=spot+V{0,1.55f,0}+d*38.f;
   if(C::obscured(spot+V{0,1.59f*first->look.tall,0},end))wall=!C::seeEvent(*first,end);
  }
  first->f=second->f={1,0,0};first->state=second->state=C::Flee;
  first->pace=1;second->speed=4;first->threat=second->threat=spot-V{16,0,0};
  second->threatUntil=simTick+240;second->consider=simTick+6;
  V dir={1,0,0};float pace=4;C::seekSafety(*second,dir,pace,false);
  bool paired=pace<1.5f&&second->checkBack>simTick;
  second->consider=0;C::seekSafety(*second,dir,pace,false);
  bool route=second->refugeUntil>simTick&&len(second->refuge-second->threat)>18;
  logline("CHOICES resume=%d sight=%d wall=%d companion=%d route=%d",returns,sees,wall,paired,route);
  failed+=!returns||!sees||!wall||!paired||!route;
  if(opt("--panic-shots")){
   C::clearAll();for(int j=0;j<4;j++){
    auto* actor=C::born(spot+V{0,0,(j-1.5f)*1.13f},{1,0,0},81+j,F_::Civilian);
    actor->state=C::Flee;actor->speed=actor->pace=4;actor->stride=1.6f*j;actor->pose=C::Stand;actor->drawn=-9;
   }
   for(int j=0;j<4;j++){
    V focus=spot+V{0,.93f,0};Camera view=look(focus+V{4.8f,.2f,1.55f},focus);view.tanHalfY=.39f;
    for(int i=0;i<C::count;i++)C::souls[i].stride+=1.57f;
    Actors::clockTime+=.12f;Phys::blend=1;for(int z=0;z<6;z++)render(view,false,0,0);
    sprintf(name,"panic-%d",j);BellQA::frame(view,name);
   }
  }
 }
 C::clearAll();Quality::picks.blood=blood;logline("MAP WOUNDS %s failed=%d",failed?"FAIL":"PASS",failed);if(failed)fail("A shot does not do what it should");
}
}
