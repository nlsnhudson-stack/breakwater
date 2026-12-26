// What is loose in a cabin: people when the skin goes, people upside down, and
// seats that are shot, blown and crashed off the floor. --map --map-loose [--loose=N] [--loose-shots]
static void mapLoose(){
 using namespace Flight;namespace P=Aboard;namespace D=Dolls;mapStart();int bad=0;const bool shots=opt("--loose-shots");const int only=option("--loose=",-1);char name[60],what_[40];
 auto test=[&](bool ok,const char* what,int c){if(!ok){++bad;logline("FAIL %s: %s",Flight::name(c),what);}};auto go=[&](int n){while(n--){tick();eventCount=0;}Phys::blend=1;};
 auto start=[&](int c,float high)->State&{user.mode=0;clearWorld();P::clear();HullSkin::clear();visitStreet();consume();launch06(0,c,false);auto& a=plane;a.p=streetOrigin+World::middle+V{0,high,0};a.yaw=.6f;a.pitch=a.bank=0;a.v=forward(.6f)*speed(c)*.8f;a.gear=a.gearDown=0;a.throttle=.6f;a.assist=0;go(20);return a;};
 auto pic=[&](State& a,V from,V to,const char* what,int c){if(!shots)return;const auto q=a.orient();Camera v=look(a.p+q.rotate(from),a.p+q.rotate(to));v.right=norm(cross(v.dir,q.y));v.up=norm(cross(v.right,v.dir));v.tanHalfY=.72f;sprintf(name,"loose%d-%s",c,what);frame(v,name);};
 auto blow=[&](State& a,float z,float t){const float r=CabinRush::skin(a.model,z,t);const V m{cosf(t)*r,sinf(t)*r,z};Arsenal::explode(a.p+a.orient().rotate(m*1.02f),a.orient().rotate(-norm(V{m.x,m.y,0})),3.5f,1);};
 for(int c=0;c<count;c++)if(offered(c)&&chairs[c].n>=20&&(only<0||only==c)){
  const float fl_=cabin[c].floor;Bind use(plane);
  // 1. A hole beside people who are standing, and a player further along.
  const float z=(fleet[c].spec.radius>3?.17f:-.10f)*length(c); // clear of the wing
  for(int low=0;low<2;low++){
   auto& a=start(c,low?90.f:900.f);enter(0);auto& s=a.walkers[0];s.local={0,fl_,z+5};s.v={};go(30);P::Load* l=P::of(a);if(!l){test(false,"There is somebody aboard",c);break;}
   auto& near_=l->r[l->n+P::flyers];auto& far_=l->r[l->n+P::flyers+1];near_.at={0,fl_,z+2.2f};near_.to=near_.at;far_.at={0,fl_,z+(z>0?-20:20)};far_.to=far_.at;const float before=s.local.z;const int seats0=a.looseCount;a.bankStick=a.pitchStick=0;
   blow(a,z,atan2f(fl_+1.f,fleet[c].spec.radius*.9f));float pull=0;int gone=-1;float at=0;for(int k=0;k<300;k++){go(1);pull=mx(pull,len(airPull(a,{0,fl_+.9f,z+2.2f})));if(gone<0&&near_.how==P::Nobody)gone=k;if(k==150)at=s.local.z;if(!low&&(k==6||k==24||k==70)){sprintf(what_,"hole%d",k);pic(a,{-.5f,fl_+1.5f,z+6.5f},{.6f,fl_+1.f,z-1},what_,c);}}
   const auto* air=airOf(a);logline("LOOSE %s %s hole %.1f m2, pull %.0f, steward %d (left at %d), far one %d, player %.1f of 5 m, seats off %d, air left %.2f",Flight::name(c),low?"low ":"high",air?air->area:0,pull,int(near_.how),gone,int(far_.how),before-at,a.looseCount-seats0,air?air->left:0);
   if(!low){test(gone>=0,"Somebody standing by the hole goes out of it",c);test(far_.how!=P::Nobody,"Somebody far down the cabin does not",c);test(before-at>.02f||!s.inside,"A player down the aisle is drawn towards it",c);test(a.looseCount>seats0,"The blast takes seats off",c);}
  }
  // 2. Upside down, and back.
  {auto& a=start(c,900);enter(0);a.walkers[0].local={0,fl_,z+12};go(30);P::Load* l=P::of(a);auto turn=[&](float to,int n){for(int k=0;k<n;k++){a.pilot=0;const float d=clamp(to-a.bank,-.06f,.06f);a.bank+=d;a.pitch=0;a.v=forward(a.yaw)*speed(c)*.8f;a.p.y=mx(a.p.y,streetOrigin.y+700);go(1);}};
   turn(3.14159f,200);int up=0,standing=0,arms=0;for(int i=l->n;i<l->n+l->crew;i++){auto& r=l->r[i];if(P::atControls(*l,i)||r.how==P::Nobody)continue;++standing;if(r.doll&&D::alive(r.doll)){const V p=l->part[0].q.inverse(D::doll[r.doll-1].p[0]);up+=p.y>cabinAt07(c,{0,p.y,r.at.z}).floor+cabinAt07(c,{0,r.at.y,r.at.z}).ceiling*.5f||p.y>r.at.y+1.1f;}}
   float swing=0;for(int k=0;k<40;k++){turn(3.14159f,1);for(int i=0;i<l->n;i++){auto& r=l->r[i];if(r.how==P::Belted&&r.doll&&D::alive(r.doll)){auto& d=D::doll[r.doll-1];if(!k)++arms;swing=mx(swing,len(d.v[Figures::LowerL]));}}}
   for(int i=0;i<3;i++){sprintf(what_,"over%d",i);pic(a,{0,fl_+1.1f,z+4.f-7*i},{.2f,fl_+1.1f,z-2.f-7*i+(i==1?12.f:0.f)},what_,c);}
   turn(0,60);turn(0,600);int feet=0;for(int i=l->n;i<l->n+l->crew;i++){auto& r=l->r[i];feet+=!P::atControls(*l,i)&&(r.how==P::Standing&&!r.doll);}
   logline("LOOSE %s upside down: %d of %d standing are on the roof, %d strapped in throw their arms about at up to %.1f m/s; right way up again %d stand",Flight::name(c),up,standing,arms,swing,feet);test(standing>0&&up>=standing-1,"Those who stood lie on the roof",c);test(arms>=8&&swing>1.5f,"Those in their seats flail",c);test(feet>=standing-2,"They get up again when it is over",c);pic(a,{0,fl_+1.5f,z+4},{0,fl_+1,z-3},"after",c);}
  // 3. Shot off the floor, bit by bit, and knocked in two.
  {auto& a=start(c,900);enter(0);go(5);int item=-1;for(U j=0;j<chairs[c].n;j++)if(centreOfSeat[c][j].y-extentOfSeat[c][j].y<fl_+.2f&&centreOfSeat[c][j].z>z&&(item<0||ab(centreOfSeat[c][j].x)<ab(centreOfSeat[c][item].x)))item=int(j);const V p=centreOfSeat[c][item];
   int n=0;while(CabinKit06::mounted(a,item)&&n<20){CabinKit06::tapSeat(a,item,{0,0,-1},1,p,15);go(2);++n;}test(n>1&&n<9,"A few bullets free a seat",c);test(a.looseCount>=1,"It is loose, not gone",c);go(240);const auto still_=[&]{int k=0;for(int i=0;i<a.looseCount;i++)k+=len(a.fittings[i].body.v)<.3f;return k;};int slot=-1;for(int i=0;i<a.looseCount;i++)if(a.fittings[i].item==U(item))slot=i;
   const V lie=slot>=0?a.fittings[slot].body.p:V{};const bool in=slot>=0&&a.fittings[slot].body.away==inCabin;logline("LOOSE %s seat %d off after %d bullets, lies at %.2f %.2f %.2f (was %.2f %.2f %.2f), at rest %d of %d",Flight::name(c),item,n,lie.x,lie.y,lie.z,p.x,p.y,p.z,still_(),a.looseCount);
   test(in&&lie.y>fl_-.1f&&lie.y<fl_+cabin[c].ceiling+2,"It lies in the cabin",c);test(still_()==a.looseCount,"And it comes to rest",c);pic(a,{lie.x*.3f,fl_+1.5f,lie.z+3},{lie.x,fl_+.4f,lie.z},"seat",c);
   if(slot>=0){for(int k=0;k<6&&!a.fittings[slot].part;k++){knockSeat(a,slot,{0,.3f,-1},a.fittings[slot].body.p,1.7f);go(1);}int parts=0;for(int i=0;i<a.looseCount;i++)parts+=a.fittings[i].item==U(item)&&a.fittings[i].part;test(parts==2,"Struck again it breaks in two",c);go(200);pic(a,{0,fl_+1.5f,lie.z+3},{lie.x,fl_+.3f,lie.z-1},"split",c);}}
  // 4. Into the ground: rows of them come up.
  {auto& a=start(c,170);enter(0);for(int k=0;k<900&&!(a.crashed&&len(a.v)<.5f);k++){if(!a.crashed){a.pitch=mx(-.5f,a.pitch-.02f);a.v=forward(a.yaw,a.pitch)*mn(90,len(a.v));}go(1);}go(120);int in=0,split_=0;for(int i=0;i<a.looseCount;i++){in+=a.fittings[i].body.away==inCabin;split_+=a.fittings[i].part==2;}
   logline("LOOSE %s crashed: seats off %d, %d of them still inside, %d broken in two, room for %d",Flight::name(c),a.looseCount,in,split_,seatCap[c]);test(a.looseCount>5,"A crash tears seats up",c);}
 }
 if(bad)fail("What is loose in a cabin does not behave");logline("MAP LOOSE PASS");
}
