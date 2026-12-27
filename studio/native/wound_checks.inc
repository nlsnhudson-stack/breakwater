// One shot for each part of the body: does it hit that part, does the hole stay on the
// spot, and does the rest of them do what it should? --map --map-wounds [--wound-shots]
namespace WoundChecks {
using namespace BellQA;
namespace C=Live::Crowd;namespace D=Live::Dolls;namespace F_=Figures;namespace St=Live::Stain;
static void run(){
 mapStart();visitStreet();consume();user.mode=0;const V road=streetOrigin+V{-232,.3f,59};const bool shots=opt("--wound-shots");const int only=option("--wound=",-1),secs=option("--wound-for=",14);char name[60];int failed=0;
 user.eye=road+V{-6,3,5};for(int k=0;k<6;k++)tick();const float y=groundY(road+V{0,1,0},3);const int blood=Quality::picks.blood;Quality::picks.blood=option("--blood=",2);
 struct Case {const char* name;int limb,twice;bool child;float pace;};static const Case cases[]={{"head",F_::Skull,0,false,0},{"chest",F_::Trunk,0,false,0},{"hip",F_::Hips,0,false,0},{"arm",F_::UpperR,0,false,0},{"forearm",F_::LowerL,0,false,1.4f},{"thigh",F_::LegL,0,false,0},{"shin",F_::CalfR,0,false,1.4f},{"legs",F_::CalfL,1,false,0},{"child",F_::Trunk,0,true,0}};
 D::prepare();for(int c=0;c<int(sizeof cases/sizeof *cases);c++){
  if(only>=0&&only!=c)continue;auto& q=cases[c];C::clearAll();for(int j=0;j<Actors::nRoad+Actors::streetCars;j++)Actors::states[j].hidden=true;
  V p=road;p.y=y;auto* s=C::born(p,V{-.94f,0,.34f},Phys::mix(c*77u+31u),q.child?F_::Child:F_::Civilian);s->state=C::Gaze;s->pose=C::Stand;s->until=simTick+9999;s->threat=road;s->since=simTick;s->drawn=-9;s->now=F_::stand(0,s->seed);s->pace=q.pace;
  const V from=road+V{-5,1.4f,2.2f};bool crawled=false,limped=false,hung=false;float worst=0;int met=-1;float gapRest=9;
  auto fire=[&](int limb){F_::Spin spin[F_::limbs];V hips;const auto seen=C::posture(*s);D::posed(seen,hips,spin);V b[D::ballN];float r[D::ballN];D::ballsOf(seen.look,hips,spin,b,r);for(int i=0;i<D::ballN;i++)if(D::build_[0].ball[i].part==limb){const int k=limb<F_::UpperL?i+(limb==F_::Hips?1:0):i+1;C::shot(from,b[k]+norm(b[k]-from)*3.f);return;}};
  int pic=0;for(int k=0;k<60*secs;k++){
   if(k==2){fire(q.limb);for(int i=0;i<11;i++)if((i==q.limb))met=i;if(q.twice)fire(F_::CalfR);
    const V w={s->look.wound[0][0],s->look.wound[0][1],s->look.wound[0][2]};static constexpr U bone[]={F_::Pelvis,F_::Chest,F_::Head,F_::ArmL,F_::ArmR,F_::ForeL,F_::ForeR,F_::ThighL,F_::ThighR,F_::ShinL,F_::ShinR};gapRest=len(w-F_::rest[s->look.woman>.5f][bone[q.limb]]);logline("  %s wound at %.3f %.3f %.3f size %.3f, %.2f from the joint, state %d arms %d legs %d bleeds %d",q.name,w.x,w.y,w.z,s->look.wound[0][3],gapRest,s->state,s->armOff,s->legOff,s->bleed);}
   ++simTick;Actors::clockTime+=1.f/60;D::step();C::looks=44;C::hashed=false;C::live(*s);C::Paths::run();C::stains();eventCount=0;
   crawled|=s->state==C::Crawl;limped|=s->legOff&&s->state==C::Flee&&s->pace>.3f;hung|=s->armOff&&s->pace>1;if(s->state==C::Flee||(s->state==C::Crawl&&!s->doll))worst=mx(worst,len(s->p-s->was));
   if(shots){static const int when[]={8,40,150,270,420,600,780};for(int w:when)if(w==k){Phys::blend=1;V m=s->p+V{0,.8f,0};if(C::limp(*s))m=D::doll[s->doll-1].p[1];const bool low=s->state==C::Down||s->state==C::Crawl;Camera v=look(m+V{-1.6f,low?1.4f:.5f,2.1f},m);v.tanHalfY=.50f;for(int z=0;z<(pic?4:20);z++)render(v,false,0,0);sprintf(name,"wound-%d-%d",c,pic++);BellQA::frame(v,name);}}
  }
  const int L=q.limb;bool ok=worst<.25f;if(q.child)ok&=!s->bleed&&s->look.wound[0][3]==0;else{ok&=s->look.wound[0][3]>0&&gapRest<.42f;if(L==F_::Skull)ok&=s->dead&&s->state==C::Down;else if(L<=F_::Hips||L==F_::Trunk)ok&=s->hurt&&s->state==C::Down;else if(L<=F_::LowerR)ok&=s->armOff==(1<<((L-F_::UpperL)&1))&&hung;else ok&=(s->legOff>>((L-F_::UpperL)&1)&1)&&(L<=F_::LegR||q.twice?crawled:limped);}
  failed+=!ok;logline("WOUND %-8s %s state %d dead %d hurt %d lost %.2f arms %d legs %d crawled %d limped %d swung %d fastest %.3f; marks %d drops %d",q.name,ok?"PASS":"FAIL",s->state,s->dead,s->hurt,s->lost,s->armOff,s->legOff,crawled,limped,hung,worst,St::used,St::drops);
 }
 C::clearAll();Quality::picks.blood=blood;logline("MAP WOUNDS %s failed=%d",failed?"FAIL":"PASS",failed);if(failed)fail("A shot does not do what it should");
}
}
