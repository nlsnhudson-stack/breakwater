// Bodies thrown about every way there is: do they stay in one piece, bend only
// where people bend, stay out of the ground, come to rest, and get up again?
// --doll-shots takes a strip of pictures of each.
namespace DollChecks {
using namespace BellQA;
namespace C=Live::Crowd;namespace D=Live::Dolls;namespace F_=Figures;
static V carAt,carV,carF;static float carL,carW,carH;static bool carOn;static int slot;
static void run(){
 mapStart();visitStreet();consume();user.mode=0;const V road=streetOrigin+V{-232,.3f,59};const bool shots=opt("--doll-shots");const int only=option("--doll=",-1);char name[60];
 user.eye=road+V{-6,3,5};for(int k=0;k<6;k++)tick();const float y=groundY(road+V{0,1,0},3);
 struct Case {const char* name;float v;int kind,ticks;};static const Case cases[]={{"shove",3,0,420},{"car-8",8,1,420},{"car-14",14,1,420},{"car-30",30,1,600},{"bus-13",13,2,420},{"blast-near",3,3,480},{"blast-far",3,4,420},{"roof",12,5,600},{"shot",3,6,420},{"trip",4,7,420},{"tower",60,5,720},{"heap",3,8,600}};
 int failed=0;
 if(only<0){
  C::clearAll();const int blood=Quality::picks.blood;
  const V here={road.x,y+.02f,road.z};
  for(int g=0;g<4;g++){
   Quality::picks.blood=g%3;
   auto& s=*C::born(here,{1,0,0},232u+g,g==3?F_::Child:F_::Civilian);
   C::throwDown(s,{1,2,0},1);
   C::blastInjury(s,here+V{.35f,1,0},1.4f);
   bool good=C::limp(s)&&bool(s.dead)==(g!=3);
   if(good){
    auto& d=D::doll[s.doll-1];good=bool(d.detached)==(g==2);
    if(d.detached){for(U i:D::ends)if(d.detached>>i&1)d.v[i].z+=3;for(int j=0;j<9;j++)D::run(d);float most=0;for(U i:D::ends)if(d.detached>>i&1){const float e=len(D::separation(d,1,i));most=mx(most,e);good=good&&e>.02f;}logline("DOLL limbs gone %x, furthest %.2f",d.detached,most);good=good&&most>.10f&&d.tone==0;}
   }
   failed+=!good;logline("DOLL blast injury %d %s",g,good?"PASS":"FAIL");
  }
  C::clearAll();
  Quality::picks.blood=2;
  auto& near=*C::born(here,{1,0,0},321,F_::Civilian);
  C::blast(here+V{.35f,.9f,0},3.5f);
  if(!near.dead||!C::limp(near)||!D::doll[near.doll-1].detached){
   logline("FAIL F082 close rocket impact");++failed;
  }
  Quality::picks.blood=blood;
  C::clearAll();
  const int active=D::awake;D::awake=D::busiest;
  auto& s=*C::born(here,{1,0,0},87u,F_::Civilian);C::throwDown(s,{3,5,0},3);
  const bool cheap=!C::limp(s)&&ab(s.spin)>1;
  failed+=!cheap;logline("DOLL overflow %s",cheap?"PASS":"FAIL");D::awake=active;
 }
 for(int c=0;c<int(sizeof cases/sizeof *cases);c++){
  if(only>=0&&only!=c)continue;for(int j=0;j<Actors::nRoad+Actors::streetCars;j++)Actors::states[j].hidden=true;auto& q=cases[c];C::clearAll();D::worstGap=D::worstBend=D::worstDeep=D::longBend=D::longDeep=0;D::broke=0;D::spent=0;carOn=false;float far=0,quick=0,most=0;int rest=-1,up=-1;const int crowd=q.kind==8?36:q.kind==4?9:q.kind==3?5:3;V seenAt[40];
  for(int i=0;i<crowd;i++){V p=road+V{(i%6)*.75f-1.0f,0,(i/6)*.8f+(i%2)*.25f-(crowd>9?2.f:0)};if(q.kind==1||q.kind==2)p=road+V{float(i)*1.3f,0,(i-1)*.62f};p.y=y+(q.kind==5?(q.v>40?46.f:q.v)+i*.6f:0);auto* s=C::born(p,q.kind==6?V{-1,0,0}:C::aim(1.9f*i+.4f),Phys::mix(c*77u+i*5u+3u),i%7==6?F_::Child:F_::Civilian);s->state=C::Gaze;s->pose=C::Stand;s->until=simTick+9999;s->threat=road;s->since=simTick;s->drawn=-9;s->now=F_::stand(0,s->seed);seenAt[i]=p;}
  Camera v=look(road+V{q.kind==5?-3.f:-2.6f,1.5f,q.kind==5?7.5f:5.6f},road+V{q.kind==1||q.kind==2?2.6f:.6f,.75f,0});v.tanHalfY=q.kind==8||q.v>25?.75f:.52f;camera=v;
  int pic=0;auto photo=[&](int k){if(!shots)return;static const int when[]={0,8,16,28,44,70,130,260,300,330,360,400};for(int w:when)if(w==k){Phys::blend=1;if(C::limp(C::souls[0])){const V m=D::doll[C::souls[0].doll-1].p[1];Camera w=look(m+V{-2.2f,mx(1.3f,road.y+1.6f-m.y),3.4f},m);w.tanHalfY=.52f;v=w;}for(int z=0;z<(k?3:20);z++)render(v,false,0,0);sprintf(name,"doll-%02d-%02d",c,pic++);BellQA::frame(v,name);}};
  if(q.kind==1||q.kind==2){carOn=true;carF={1,0,0};carV={q.v,0,0};float best=1e9f;for(int j=0;j<Actors::nRoad+Actors::streetCars;j++){const U t=Actors::seeds[j].kind;const float w=ab(Actors::shellHeight(t)-(q.kind==2?4.3f:1.46f))+.2f*ab(Actors::halfLength(t)-(q.kind==2?5.2f:2.2f));if(!Cars06::ship(t)&&w<best){best=w;slot=j;}}const U t=Actors::seeds[slot].kind;carL=Actors::halfLength(t);carW=Actors::halfWidth(t);carH=Actors::shellHeight(t);carAt=road+V{-carL-1.2f,y-road.y,0};}
  for(int k=0;k<q.ticks;k++){
   if(k==1){if(q.kind==0)for(int i=0;i<crowd;i++)C::throwDown(C::souls[i],C::aim(2.f*i)*q.v,4);if(q.kind==3||q.kind==4)C::blast(road+V{.5f,.2f,-.9f},q.kind==3?3.2f:6.f);if(q.kind==5)for(int i=0;i<crowd;i++){auto& s=C::souls[i];s.state=C::Fall;s.goal=s.p+V{0,.5f,0};s.v={1.2f,0,0};s.since=simTick;}if(q.kind==6)for(int i=0;i<crowd;i++){V p=C::souls[i].p+V{0,.5f+.45f*i,0};C::shot(p-V{4,0,0},p+V{4,0,0});}if(q.kind==7)for(int i=0;i<crowd;i++){auto& s=C::souls[i];s.pace=q.v;C::throwDown(s,s.f*q.v+V{0,.8f,0},0);if(C::limp(s)){auto& d=D::doll[s.doll-1];d.v[F_::CalfL]=d.v[F_::CalfR]=s.f*.6f;}}if(q.kind==8)C::blast(road+V{.8f,.2f,0},5);}
   ++simTick;Actors::clockTime+=1.f/60;if(carOn){carAt+=carV*D::dt;if(carAt.x>road.x+60)carOn=false;{auto& a=Actors::states[slot];a.p=carAt;a.dir=carF;a.speed=len(carV);a.sign=1;a.committed=true;a.parked=false;a.hidden=!carOn;a.stamp=float(simTick);}C::hashed=false;C::traffic(carAt,carF,carL,carW,q.v,true,carH);}
   
   D::step();for(int i=0;i<C::count;i++)C::live(C::souls[i]);eventCount=0;
   Stain::step([](V p,float drop){return groundY(p,drop);},[](V p){return overlap(p,{.02f,.02f,.02f});});
   int busy=0;for(auto& d:D::doll)if(d.used){busy+=!d.asleep;for(U b=0;b<F_::limbs;b++){quick=mx(quick,len(d.v[b]));most=mx(most,d.p[b].y-y);}}if(k>5&&!busy&&rest<0)rest=k;if(busy)rest=-1;
   if(only>=0&&k%12==1&&C::limp(C::souls[0])){auto& d=D::doll[C::souls[0].doll-1];logline("  t%d hips %.2f %.2f %.2f v %.1f %.1f %.1f spin %.1f chest y %.2f foot y %.2f quiet=%d asleep=%d knock %.1f gap %.3f deep %.3f",k,d.p[0].x-road.x,d.p[0].y-y,d.p[0].z-road.z,d.v[0].x,d.v[0].y,d.v[0].z,len(d.w[0]),d.p[1].y-y,d.p[9].y-y,d.quiet,d.asleep,d.knock,D::worstGap,D::worstDeep);}
   int stood=0;for(int i=0;i<C::count;i++)stood+=C::souls[i].state!=C::Down&&C::souls[i].state!=C::Rise&&C::souls[i].state!=C::Fall;if(k>5&&stood&&up<0)up=k;if(k>5&&!busy)for(int i=0;i<C::count&&k<300;i++)if(C::souls[i].hurt==0)C::souls[i].until=mn(int(C::souls[i].until),simTick+20);
   photo(k);}
  if(rest<0)for(int i=0;i<D::most;i++){auto& d=D::doll[i];if(d.used&&!d.asleep){int f=0;float w=0;for(U b=0;b<F_::limbs;b++){const float e=len(d.v[b])+.12f*len(d.w[b]);if(e>w)w=e,f=b;}logline("  restless %d: part %d at %.2f, age %.1f, air %.2f, quiet %d, held up %.2f",i,f,w,d.age,d.air,d.quiet,d.p[0].y-y);}}
  int under_=0,hurt=0,down=0;for(int i=0;i<C::count;i++){auto& s=C::souls[i];far=mx(far,__builtin_sqrtf(C::flat2(s.p-seenAt[i])));under_+=s.p.y<y-1.2f;hurt+=s.hurt;down+=s.state==C::Down;}
  const bool ok=D::worstGap<.035f&&D::worstBend<.45f&&D::worstDeep<.16f&&D::longBend<.15f&&D::longDeep<.05f&&!D::broke&&!under_&&rest>=0;failed+=!ok;
  logline("DOLL %-10s %s gap=%.3f bend=%.2f(%d) deep=%.3f stays bent=%.2f deep=%.3f broke=%d rest=%d up=%d thrown=%.1f high=%.1f quick=%.1f hurt=%d down=%d of %d cost=%.3f ms a tick",q.name,ok?"PASS":"FAIL",D::worstGap,D::worstBend,D::bentAt,D::worstDeep,D::longBend,D::longDeep,D::broke,rest,up,far,most,quick,hurt,down,crowd,D::spent/q.ticks);
 }
 C::clearAll();logline("MAP DOLLS %s failed=%d",failed?"FAIL":"PASS",failed);
}
}
