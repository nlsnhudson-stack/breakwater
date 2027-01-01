// Passengers: calm while it is calm, uneasy in a steep turn, out of their minds when
// a hole is blown beside them, thrown about in their belts in a crash, and out of the
// wreck as soon as there is a way. --rider-shots takes pictures from the aisle.
namespace ArsenalQA {
static void riders(){
 BellQA::mapStart();pictures=true;const bool shots=opt("--rider-shots");const int only=option("--rider=",-1);int failed=0;namespace F=Flight;namespace P=Aboard;namespace D=Dolls;
 P::attempts=P::caught=P::released=0;
 static constexpr struct {const char* name;int model,kind,ticks;} cases[]={{"calm",2,0,240},{"turn",2,1,420},{"hole",2,2,420},{"crash",2,3,1500},{"jumbo",7,2,300},{"ditch",7,3,900},{"seat",2,4,300},{"arrive",2,5,1500},{"field",2,6,1800},{"belly",2,7,1800}};
 if(opt("--cabin-brain")){
  clean();F::HullSkin::clear();P::clear();F::startMode=1;F::launch06(0,7,false);F::startMode=2;
  auto& a=F::forSeat(0);for(int i=0;i<40;i++){tick();eventCount=0;}
  P::Load* l=P::of(a);if(!l||l->n<200){fail("CABIN no A380 population");return;}
  int id=-1;
  for(int i=0;i<l->n;i++)if(l->r[i].how==P::Belted&&l->r[i].at.y>.12f&&l->r[i].at.z<0&&ab(l->r[i].at.x)<1.3f)id=i;
  if(id<0){fail("CABIN no upper passenger");return;}
  auto& rider=l->r[id];const U who=rider.who;const V start=rider.at;
  for(int i=0;i<l->n+l->crew;i++)if(i!=id){P::letGo(l->r[i]);l->r[i].how=P::Nobody;}
  a.door=1;a.swing=1;l->flown=true;
  P::Exit exit={};auto canLeave=[&]{return P::exits(*l,a,0,start,who,exit);};
  const bool up=canLeave()&&exit.via==1;
  const U on=P::aid[7].stairs;P::aid[7].stairs=0;const bool blocked=!canLeave();P::aid[7].stairs=on;
  const int tears=a.tears;
  a.hole[a.tears++]={{0,(F::lowDeck+F::upDeck)*.5f,(F::stairsFrom+F::stairsTo)*.5f},{1,1,1}};
  const bool severed=!canLeave();a.tears=tears;
  a.door=0;const bool shut=!canLeave();a.door=1;
  bool waited=false;int stages=0;float longest=0;P::gotOut=0;
  for(int k=0;k<7800&&rider.how!=P::Nobody;k++){
   const V was=rider.at;
   if(!waited&&rider.leg==4){
    const int available=Crowd::count;Crowd::count=Crowd::most-20;
    P::leave(*l,a);Crowd::count=available;
    waited=rider.how==P::Going_&&len(rider.at-was)<.001f&&!P::gotOut;
   }
   P::leave(*l,a);++simTick;
   if(rider.via)stages|=1<<rider.via;
   if(rider.leg!=4&&rider.how!=P::Nobody)longest=mx(longest,len(was-rider.at));
  }
  bool identity=false;for(int k=0;k<Crowd::count;k++)identity|=Crowd::souls[k].seed==who;
  const bool good=waited&&up&&blocked&&severed&&shut&&stages==126&&P::gotOut==1&&identity&&longest<.11f;
  logline("CABIN stairs %s waited=%d upper=%d disabled=%d severed=%d shut=%d stages=%d out=%d identity=%d maxStep=%.3f leg=%d z=%.2f",good?"PASS":"FAIL",waited,up,blocked,severed,shut,stages,P::gotOut,identity,longest,rider.leg,rider.at.z);
  // A short head-down pull, then recovery, loss of support and overload.
  P::Rider probe={};probe.f={0,0,-1};probe.how=P::Standing;
  bool gripped=false,released=false,overload=false;
  for(int i=0;i<l->n&&!gripped;i++){
   const V c=F::centreOfSeat[7][i];if(ab(c.x)>1.2f)continue;
   probe.at={0,P::floorOf(7,i),c.z+.53f};probe.hands={};
   P::seekGrip(*l,probe,{0,9,0});if(!probe.hands.mask&&!probe.hands.step)continue;
   int before=P::caught;
   for(int k=0;k<40;k++)P::steadyFeet(*l,probe,{0,9,0},true);
   gripped=P::caught>before&&probe.hands.mask;
   auto save=probe;
   for(int k=0;k<120;k++)P::steadyFeet(*l,probe,{0,0,0},false);
   released=!probe.hands.mask;
   overload=!P::steadyFeet(*l,save,{0,66,0},true)&&!save.hands.mask;
  }
  // No invented grip in empty air.
  P::Rider empty={};empty.f={0,0,1};empty.how=P::Standing;empty.at={0,80,0};
  P::seekGrip(*l,empty,{0,9,0});gripped&=!empty.hands.mask;
  logline("CABIN grip %s caught=%d recovery=%d overload=%d",gripped&&released&&overload?"PASS":"FAIL",gripped,released,overload);
  // Fear alone must not pose both hands on an imaginary seat.
  empty.how=P::Standing;empty.fear=1;empty.pace=0;
  Figures::Stance pose;Figures::Kit held=0;
  P::posture(*l,empty,id,0,pose,held);
  if(ab(pose.arm[0])>.6f||ab(pose.arm[1])>.6f)fail("F075 reaching without a grip");
  // A safe jump onto dry ground hands a live passenger to the street crowd.
  rider={};rider.still=-1;rider.how=P::Going_;rider.leg=4;
  while(P::rnd(rider.who+91)>=.22f)++rider.who;
  const int before=Crowd::count;
  P::land(*l,id,{0,1000,0},{1,0,0},a,false);
  if(Crowd::count!=before+1||Crowd::souls[before].state!=Crowd::Flee||Crowd::souls[before].hurt)fail("F073 dry landing");
  Crowd::count=before;
  // Gravity points towards the roof. A crawling survivor can progress
  // along it, but cannot leave an intact, shut aircraft.
  auto& piece=l->part[0];piece.q={{-1,0,0},{0,-1,0},{0,0,1}};
  a.door=0;a.crashed=true;a.grounded=true;l->rest=4;
  const V down={0,-1,0};V roof={0,F::topDeck,0};
  const bool support=P::crawlFloor(a,0,down,{0,F::topDeck,0},roof);
  rider={};rider.how=P::Crawling;rider.at=roof;rider.f={0,0,-1};rider.still=-1;
  const bool sealed=!P::crawlExit(*l,a,0,rider,down);
  rider.to=roof+V{0,0,-1};rider.review=U(simTick)+200;
  for(int k=0;k<35;k++)P::crawlStep(*l,a,id,0);
  const bool advanced=rider.at.z<-.2f&&ab(rider.at.y-F::topDeck)<.07f&&rider.how==P::Crawling;
  logline("CABIN roof %s support=%d sealed=%d advanced=%d",support&&sealed&&advanced?"PASS":"FAIL",support,sealed,advanced);
  return;
 }
 for(int c=0;c<int(sizeof cases/sizeof *cases);c++){
  if(only>=0&&c!=only)continue;F::Crew::off=true;const auto& e=cases[c];clean();F::HullSkin::clear();P::clear();const bool ground=e.kind==5;
  const bool field=e.kind>5;F::startMode=ground||field?1:0;F::launch06(0,e.model,false);F::startMode=2;auto& a=F::forSeat(0);if(!a.exists){logline("RIDER no plane %d",e.model);++failed;continue;}
  if(field){a.p.y+=e.kind==6?110:16;a.grounded=0;a.gearDown=0;a.throttle=.6f;a.v=forward(a.yaw,0)*(e.kind==6?80.f:62.f);}else if(!ground)a.p.y=mx(a.p.y,e.kind==3?170:420);if(!F::enter(0)){logline("RIDER no way in");++failed;}
  D::worstGap=D::worstBend=D::worstDeep=D::longBend=D::longDeep=0;D::broke=0;D::longGap=0;P::cost=0;P::worn_=0;P::thrownOut=P::gotOut=0;const float zAt=-.10f*F::length(a.model);
  auto aisle=[&](float ahead,float up){const auto q=a.orient();const float fl_=F::cabinAt07(a.model,{0,0,zAt}).floor;const V eye=a.p+q.rotate({0,fl_+up,zAt+ahead}),to=a.p+q.rotate({0,fl_+.95f,zAt+ahead-4});Camera v=look(eye,to);v.right=q.x;v.up=norm(cross(v.right,v.dir));v.tanHalfY=.62f;return v;};
  // Looking back at their faces.
  auto faces=[&](float at){const auto q=a.orient();const float fl_=F::cabinAt07(a.model,{0,0,zAt}).floor;const V eye=a.p+q.rotate({0,fl_+1.45f,zAt+at}),to=a.p+q.rotate({0,fl_+1.0f,zAt+at+3.2f});Camera v=look(eye,to);v.right=-q.x;v.up=norm(cross(v.right,v.dir));v.tanHalfY=.60f;return v;};
  auto outside=[&]{const V m=a.p,g={m.x,mx(m.y,floorY(m+V{0,30,0},90)+1),m.z};const auto q=a.orient();Camera v=look(g+Crowd::level(q.x)*21.f+V{0,7,0}+Crowd::level(q.z)*-6.f,g);v.tanHalfY=.55f;return v;};
  int pic=0;auto photo=[&](int k){if(!shots||k%(e.ticks/6))return;char n[40];sprintf(n,"rider-%d-%d",c,pic);const bool wreck=a.crashed&&pic>=4;snap(n,wreck?outside():pic&1?aisle(3,1.5f):faces(-3));++pic;};auto after=[&](int k){if(!shots||e.kind<6||k<0||k%75!=20||k>75*11)return;char n[40];sprintf(n,"after-%d-%d",c,k/75);const auto q=a.orient();const float z=a.snapped?a.seam:F::doorway[a.model].z;const V m=a.p+q.rotate({0,0,z});V side=Crowd::level(q.x)*-1.f;const V g=m+side*13.f+Crowd::level(q.z)*(a.snapped?5.f:-3.f);const float y=floorY({g.x,m.y+20,g.z},60);Camera v=look({g.x,y+3.4f,g.z},m+side*2.f+V{0,-1.2f,0});v.tanHalfY=.58f;snap(n,v);};
  if(opt("--rider-fire")){
   for(int k=0;k<40;k++){tick();eventCount=0;}
   auto* l=P::of(a);if(!l)fail("No passengers");
   auto& w=a.walkers[0];Toy::selected=Arsenal::Gun;
   int tried=0,met=0;double worst=0;const V start=a.p;
   for(int i=0;i<l->n&&tried<10;i++){
    auto& r=l->r[i];if(r.how!=P::Belted||Crowd::spared(l->look[i])||ab(r.at.x)>1.1f)continue;
    const auto q=a.orient();Figures::Seen pose{};Figures::Limp rag;
    if(!P::riderPose(*l,i,q,pose,rag))continue;
    V pos[Figures::bones];Figures::Axes t[Figures::bones],m[Figures::bones];
    Figures::place(pose,{},pos,t,m);
    const bool chest=tried%2!=0;
    const V target=q.inverse(pos[chest?Figures::Chest:Figures::Head])+V{0,chest?.06f:.095f,0};
    w.local={0,r.at.y,r.at.z+r.f.z*.51f};w.v={};w.support=1;
    const V d=norm(target-F::localEyes(w));
    w.yaw=atan2f(d.x,-d.z);w.pitch=atan2f(d.y,__builtin_sqrtf(d.x*d.x+d.z*d.z));
    const int when=simTick;
    const bool input=opt("--rider-input")!=nullptr;
    if(tried==0&&P::roundHit(a,F::localEyes(w),d,.01f,0))fail("Shot behind cover");
    const double before=now();
    if(input){
     hitClick=true;F::walk(0,0,0,0,0);hitClick=false;
     tick();eventCount=0;
    }else{
     kitMotion06(0);F::cutFromSeat(w);
    }
    const double ms=1000*(now()-before);
    if(ms>worst)worst=ms;
    const bool direct=r.hurt&&r.since==U(when)&&l->look[i].wound[0][3]>0&&r.shot;
    logline("RIDER round %d who=%d chest=%d immediate=%d ms=%.3f",tried,i,int(chest),int(direct),ms);
    ++tried;met+=direct;
    if(shots&&tried==1)snap("rider-hit",F::view(0));
    for(int j=input?1:0;j<6;j++){tick();eventCount=0;}
   }
   logline("RIDER FIRE %s model=%d sameTick=%d/%d worst=%.3fms moved=%.2fm",opt("--rider-input")?"tick":"shot",a.model,met,tried,worst,len(a.p-start));
   if(tried<2||met!=tried||len(a.p-start)<1)fail("Passenger hit timing");
   return;
  }
  float scared=0,first=0;int most=0,dolls=0,start=0,hurt=0,left=0,strapped=0;double slow=0;bool down=false,flung=false;int since=0;
  for(int k=0;k<e.ticks;k++){
   if(e.kind==1&&k>30&&k<260){a.bankStick=k<130?1.f:-1.f;a.pitchStick=k&64?1.f:-.6f;}
   if(k==60&&e.kind==2){const float z=zAt-1.5f;const V m=F::CabinRush::skin(a.model,z,-.05f)*V{cosf(-.05f),sinf(-.05f),0}+V{0,0,z};explode(a.p+a.orient().rotate(m*1.02f),a.orient().rotate({-1,0,0}),3.5f,0);}
   if(e.kind==7&&k>10&&!a.crashed){a.gearDown=0;a.pitch=mx(-.10f,a.pitch-.01f);a.v=forward(a.yaw,a.pitch)*mn(66,len(a.v));}if(only>=0&&down&&k%150==0){const P::Load* l=P::of(a);const auto q=a.orient();logline("BELLY %d v %.2f rest %.2f tears %d snapped %d out %d up %.2f %.2f %.2f ground under side %.2f %.2f",k,len(a.v),l?l->rest:-1.f,a.tears,a.snapped,P::gotOut,q.x.y,q.y.y,q.z.y,a.p.y-floorY(a.p+q.x*8.f+V{0,4,0},30),a.p.y-floorY(a.p-q.x*8.f+V{0,4,0},30));}
   if((e.kind==3||e.kind==6)&&k>20&&!a.crashed){a.pitch=mx(-.62f,a.pitch-.02f);a.v=forward(a.yaw,a.pitch)*len(a.v);}
   if(e.kind==4&&(k==60||k==90||k==120)){F::Bind use(a);int best=0;float d=1e9f;for(U j=0;j<F::chairs[a.model].n;j++){const float w=ab(F::centreOfSeat[a.model][j].z-zAt+k*.02f)+Phys::noise(j+U(k));if(w<d&&F::CabinKit06::mounted(a,j))d=w,best=int(j);}F::CabinKit06::tapSeat(a,best,{0,.3f,1},2);}
   if(ground&&k==30){if(P::Load* l=P::of(a))l->flown=true;F::Bind use(a);if(!a.door)F::moveDoor(a);}
   double t=now();tick();t=1000*(now()-t);slow=mx(float(slow),float(t));eventCount=0;if(a.crashed&&!down){down=true;since=k;}
   const P::Load* l=P::of(a);if(!l)continue;after(down?k-since:-1);int n=0;float sum=0;dolls=0;hurt=0;strapped=0;for(int i=0;i<l->n+l->crew;i++){auto& r=l->r[i];if(r.how==P::Nobody)continue;++n;sum+=r.fear;dolls+=r.doll!=0;hurt+=r.hurt;strapped+=r.hurt&&!r.free&&r.how!=P::Loose;flung=flung||r.how==P::Flung;}if(k==5)start=n;if(n)sum/=n;if(k==40)first=sum;scared=mx(scared,sum);most=mx(most,dolls);left=n;photo(k);}
  // Seventeen degrees past what a joint does, for a tenth of a second in a crash, is not seen.
  const bool whole=D::longGap<.06f&&D::longBend<.3f&&!D::broke;bool good=start>(e.model==7?200:80)&&whole;
  if(e.kind==0)good=good&&scared<.12f&&left==start;if(e.kind==1)good=good&&scared>.25f;if(e.kind==2)good=good&&scared>.75f;if(e.kind==3||e.kind>5)good=good&&down&&most>12&&scared>.8f&&(P::gotOut+P::thrownOut)>0;if(e.kind==4)good=good&&flung;if(e.kind==5)good=good&&P::gotOut>8&&scared<.2f;
  // Flown into the ground nobody is left to walk away, nor does anybody get up again; put down on its belly nearly all of them do.
  int risen=0,dead=0;for(int i=0;i<Crowd::count;i++){auto& s=Crowd::souls[i];dead+=s.dead!=0;risen+=s.dead&&s.state!=Crowd::Down;}
  if(e.kind==3||e.kind==6)good=good&&hurt==left&&!P::gotOut&&!risen;if(e.kind==7)good=good&&hurt<left/5&&P::gotOut>5;if(e.kind==1){good=good&&!strapped;logline("RIDER turn: %d hurt, %d of them with a belt on",hurt,strapped);} // whoever has none on, or was on their feet, is thrown about and may be
  logline("RIDER %-7s %s aboard=%d left=%d fear %.2f to %.2f dolls=%d hurt=%d thrown=%d dead on the ground=%d risen=%d out=%d gap=%.3f stays=%.3f bend=%.2f stays=%.2f deep=%.3f stays=%.3f broke=%d seen=%d down at %d cost=%.3f ms worst step=%.1f ms",e.name,good?"PASS":"FAIL",start,left,first,scared,most,hurt,P::thrownOut,dead,risen,P::gotOut,D::worstGap,D::longGap,D::worstBend,D::longBend,D::worstDeep,D::longDeep,D::broke,P::worn_,down?since:-1,P::cost/e.ticks,slow);failed+=!good;
 }
 logline("CABIN grips attempts=%d secured=%d released=%d",P::attempts,P::caught,P::released);
 logline("MAP RIDERS %s failed=%d",failed?"FAIL":"DONE",failed);
}
}
