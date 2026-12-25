// How people move, through the real keys: on a street, in an aircraft at any
// angle and on a ship with a list. --map --map-walk and --walk06.
namespace WalkQA {
using BellQA::check;
static int bad,good;
static void test(bool ok,const char* name){logline("WALK %s %s",ok?"PASS":"FAIL",name);if(ok)++good;else ++bad;}
static void hold(int f,int s=0,bool run=false){keys['W']=f>0;keys['S']=f<0;keys['D']=s>0;keys['A']=s<0;keys[16]=run;}
static void step(float dt=1.f/60,bool jump=false){if(jump){pressed[32]=true;jumpPair06[0]={};}/* two quick jumps mean flying */inputSample06(dt);++simTick;eventCount=0;}
static float flat(V d){return __builtin_sqrtf(d.x*d.x+d.z*d.z);}
static const char* std_name(const char* n){static char s[60];sprintf(s,"%s-side",n);return s;}
static void street(){
 V home=streetOrigin+V{0,0,0};char line[120];
 auto put=[&](V foot,float yaw){numEdits=0;replay=false;clearWorld();consume();hold(0);user.mode=1;user.eye=foot+V{0,1.692f,0};user.yaw=yaw;user.pitch=0;user.v=user.vy=0;user.grounded=true;for(int k=0;k<12;k++)step();};
 auto pace=[&](int f,int s,bool run){put(home,1.5708f);hold(f,s,run);for(int k=0;k<20;k++)step();V a=user.eye;for(int k=0;k<30;k++)step();hold(0);return flat(user.eye-a)*2;};
 float walk=pace(1,0,false),run=pace(1,0,true),slant=pace(1,1,false),back=pace(-1,0,false);
 logline("WALK STREET walk=%.2f run=%.2f diagonal=%.2f back=%.2f",walk,run,slant,back);
 test(run>walk*1.5f,"sprint on the street");test(slant<walk*1.03f,"walking diagonally is no faster");
 // The same jump at any frame rate.
 float low=100,high=0;const float rate[]={30,60,144,240};
 for(float r:rate){put(home,0);float base=user.eye.y,top=0;step(1/r,true);for(int k=0;k<r*1.2f;k++){top=mx(top,user.eye.y-base);step(1/r);}low=mn(low,top);high=mx(high,top);if(!user.grounded||top<1){logline("WALK jump at %.0f: top %.3f eye %.3f base %.3f vy %.2f mode %d swim %d active %d",r,top,user.eye.y,base,user.vy,user.mode,Swim::current(0,user),Marine::active());}test(user.grounded,"lands");}
 sprintf(line,"jump height %.3f to %.3f at 30 to 240 frames",low,high);test(high-low<.06f&&low>1.23f&&high<1.42f,line);
 // Let go in the air: the body carries on. Turn round in the air: it does not.
 put(home,1.5708f);hold(1,0,true);for(int k=0;k<20;k++)step();step(1.f/60,true);for(int k=0;k<6;k++)step();hold(0);V left=user.eye;for(int k=0;k<60&&!user.grounded;k++)step();
 float carry=flat(user.eye-left);sprintf(line,"a running jump carries on for %.2f m with the keys let go",carry);test(carry>1.5f,line);
 for(int k=0;k<30;k++)step();left=user.eye;for(int k=0;k<20;k++)step();test(flat(user.eye-left)<.02f,"stands still after landing");
 // Pressed just before landing, it still jumps.
 put(home,0);float base=user.eye.y;step(1.f/60,true);int k=0;while(++k<90&&(user.vy>0||user.eye.y-base>.34f))step();step(1.f/60,true);float again=0;for(k=0;k<30;k++){step();again=mx(again,user.eye.y-base);}
 test(again>.8f,"a jump pressed just before landing counts");
 // Off a roof: a moment past the edge still counts.
 bool found=false,caught=false;V top{};float edge=0;int tried=0;
 for(int i=streetFirst;i<havenFirstRow&&!caught&&tried<6;i++){const auto& b=boxes[i];if(b.s.x<3||b.s.z<3||b.p.y+b.s.y*.5f<4||b.flags&16384)continue;V p={b.p.x+b.s.x*.5f-1.2f,b.p.y+b.s.y*.5f+.012f,b.p.z};
  if(overlap(p+V{1.f,.9f,0},{2.6f,.84f,.3f})||level(p+V{2.2f,0,0},2.5f)>p.y-2.4f||ab(level(p+V{0,.1f,0},.3f)-(p.y-.012f))>.01f)continue;top=p;edge=p.x+1.2f;found=true;++tried;
  put(top,1.5708f);hold(1);for(k=0;k<90&&user.grounded;k++)step();bool off=!user.grounded&&user.eye.x>edge-.1f;for(k=0;k<3;k++)step();float y=user.eye.y;step(1.f/60,true);for(k=0;k<8;k++)step();caught=off&&user.eye.y>y+.3f;
  if(!caught)logline("WALK roof at %.1f %.1f %.1f: off %d rose %.2f, trying another",top.x,top.y,top.z,off,user.eye.y-y);
 }
 if(found){test(caught,"a jump just past the edge counts");
  hold(0);for(k=0;k<300&&!user.grounded;k++)step();logline("WALK roof %.2f to %.2f, on the ground %d after %d",top.y,user.eye.y-1.692f,user.grounded,k);test(user.grounded&&user.eye.y-1.692f<top.y-1.f,"lands from a roof");}
 else logline("WALK no roof to step off");
 // Caught a few centimetres inside something solid, you can still get out.
 V door{},way{};for(U i=0;i<World::head.places;i++){int o=World::ownerAt(i);auto& p=World::parts[World::places[i].part];if(!Phys::StreetBreak::building(o)||p.rows>3500)continue;door=streetOrigin+World::places[i].p;door.y=0;way=-World::turned({0,0,1},World::places[i].owner>>30);break;}
 V side={-way.z,0,way.x};put(door-way*3.f+side*2.2f,atan2f(way.x,-way.z));user.eye.y=level(user.eye,4)+1.692f;hold(1);for(k=0;k<90;k++)step();
 V wall=user.eye;user.eye+=way*.12f;lastFallEye06[0]=user.eye;hold(-1);for(k=0;k<60;k++)step();float out=-dot(user.eye-wall,way);hold(0);
 sprintf(line,"walks %.2f m out of a wall that closed on it",out);test(out>2.f,line);
 // Crouched the head is low and the pace slow, and there must be room to get up.
 {auto& g=Gait::body[0];put(home,1.5708f);const float tall=getCamera().eye.y;keys[17]=pressed[17]=true;for(k=0;k<40;k++)step();const float bent=getCamera().eye.y;hold(1,0,true);for(k=0;k<20;k++)step();V a=user.eye;for(k=0;k<30;k++)step();const float creep=flat(user.eye-a)*2;hold(0);keys[17]=false;for(k=0;k<40;k++)step();const float up=getCamera().eye.y;
  sprintf(line,"crouching lowers the eye %.2f m, moves at %.2f, and stands up again",tall-bent,creep);test(tall-bent>.6f&&tall-bent<.8f&&creep>2.2f&&creep<3.2f&&ab(up-tall)<.03f&&!g.down,line);
  float ends=0;int n=0;for(int way=0;way<4&&flat(user.eye-a)<4;way++){put(home,1.5708f*way);hold(1,0,true);for(k=0;k<24;k++)step();keys[17]=pressed[17]=true;a=user.eye;n=0;while(n<200){ends=len(fallMotion06[0]);step();++n;if(g.slide<=0&&n>2)break;}if(opt("--trace"))logline("WALK slide way %d: %.2f m, %d steps, ends at %.2f",way,flat(user.eye-a),n,ends);if(flat(user.eye-a)>=4)break;keys[17]=false;}const float far=flat(user.eye-a);hold(0);keys[17]=false;for(k=0;k<30;k++)step();
  sprintf(line,"crouching at a run slides %.1f m in %.2f s",far,n/60.f);test(far>4&&far<9.5f,line);}
 // A jump at something chest high ends on top of it. Try every wall about here.
 {int tops=0,seen=0;float most=0;V last{};for(int i=streetFirst;i<havenFirstRow&&seen<30;i++){const auto& b=boxes[i];if(len(b.p-last)<12)continue;const float t=b.p.y+b.s.y*.5f;if(b.s.x<1.4f||b.s.z<1.4f||t<1.5f||t>2.3f||b.p.y-b.s.y*.5f>.5f)continue;
   V p={b.p.x-b.s.x*.5f-1.f,0,b.p.z};p.y=level(p+V{0,1.6f,0},4)+.012f;if(p.y<-.5f||t-p.y<1.45f||t-p.y>2.35f||overlap(p+V{0,.95f,0},{.4f,.84f,.4f})||overlap({b.p.x-b.s.x*.5f+.7f,t+1.f,b.p.z},{.9f,.95f,.4f}))continue;
   ++seen;last=b.p;put(p,1.5708f);hold(1);for(k=0;k<12;k++)step();step(1.f/60,true);for(k=0;k<70;k++)step();hold(0);const float at=user.eye.y-1.692f;if(at>t-.2f){++tops;most=mx(most,t-p.y);}else if(opt("--trace"))logline("WALK ledge %.1f %.1f %.1f high %.2f reached %.2f",p.x,p.y,p.z,t-p.y,at-p.y);}
  sprintf(line,"pulls up onto %d of %d ledges, the highest %.2f m",tops,seen,most);test(!seen||tops*10>=seen*6,line);}
 if(opt("--shots")){auto shot=[&](const char* n){BellQA::frame(getCamera(),n);third06[0]=true;BellQA::frame(getCamera(),std_name(n));third06[0]=false;};put(home,1.5708f);shot("walk-stand");keys[17]=pressed[17]=true;for(k=0;k<30;k++)step();shot("walk-crouch");hold(1);for(k=0;k<20;k++)step();shot("walk-creep");hold(0);keys[17]=false;for(k=0;k<30;k++)step();hold(1,0,true);for(k=0;k<30;k++)step();shot("walk-run");keys[17]=pressed[17]=true;for(k=0;k<14;k++)step();shot("walk-slide");keys[17]=false;hold(0);}
 // Pinned under rubble the same way.
 put(home,0);user.eye.y-=.3f;lastFallEye06[0]=user.eye;for(k=0;k<30;k++)step();test(user.eye.y>base-.05f&&user.grounded,"feet come back up out of the ground");
}
// Aircraft held at an angle, whole and with the player on board.
static void cabin(int model,float bank,float pitch,bool wreck){
 if(split)toggleSplit();numEdits=0;replay=false;clearWorld();consume();Menu::open(Menu::NONE);hold(0);
 Flight::startMode=2;Flight::launch(0,model);auto& a=Flight::forSeat(0);Flight::Bind use(a);
 a.p={0,350,1550};a.yaw=.6f;a.pitch=a.bank=0;a.v=a.omega={};if(!Flight::enter(0,true))fail("board for a walk");
 auto& s=a.walkers[0];a.pitch=pitch;a.bank=bank;a.crashed=wreck;a.pitchRate=a.rollRate=a.yawRate=0;s.lastVelocity={};s.yaw=s.pitch=0;
 char name[90],line[200];sprintf(name,"plane %d bank %.0f pitch %.0f%s",model,bank*57.3f,pitch*57.3f,wreck?" wreck":"");
 auto go=[&](int n,bool jump=false){while(n--){if(jump)pressed[32]=true;jump=false;Flight::controls(1.f/60);consume();if(s.inside)Flight::moveSeat(0,1.f/60);++simTick;}};
 auto boxed=[&](V eye){auto c=Flight::cabin[model];if(model==7)c.ceiling=5.38f;V p=a.orient().inverse(eye-a.p);return ab(p.x)<c.half-.05f&&p.y>c.floor+.05f&&p.y<c.floor+c.ceiling&&p.z>c.z0-.2f&&p.z<Flight::cabinEnd[model]+.2f;};
 go(90);bool in=s.inside;Camera c=Flight::view(0);float roll=ab(c.right.y);bool head=in&&boxed(c.eye);V rest=s.local;go(30);float slip=in?len(s.local-rest):99;bool stand=in&&s.support;
 // Up is up: a jump leaves the ground against gravity and comes back.
 float y=Flight::view(0).eye.y,up=0,off=0;V from=Flight::view(0).eye;float tall=Flight::stature(s);V where=Flight::standing07[0].ground;go(1,true);for(int k=0;k<50&&s.inside;k++){go(1);V e=Flight::view(0).eye;if(e.y-y>up){up=e.y-y;off=flat(e-from);}head&=boxed(e);}bool down=s.inside&&s.support;
 // Along the cabin, whichever way it lies.
 float far=0;if(s.inside){V was=s.local;float reach=Flight::cabinEnd[model]-Flight::cabin[model].z0;s.yaw=was.z>Flight::cabin[model].z0+reach*.5f?0:3.14159f;
  // Seats stand out like fences when it lies on its side. Go round them.
  auto start=s;auto body=Flight::standing07[0];
  for(int side=-1;side<=1;side++){s=start;Flight::standing07[0]=body;hold(1,side);go(side?24:0);hold(1);go(45);hold(0);far=mx(far,ab(s.local.z-was.z));head&=s.inside&&boxed(Flight::view(0).eye);if(!s.inside)break;}}
 // Out of the door: the view must not jump round.
 float flick=99;if(s.inside){Camera before=Flight::view(0);Flight::leaveSeat(0);Camera after=getCamera();flick=len(before.dir-after.dir)+len(before.up-after.up)+len(before.eye-after.eye);}
 bool steep=ab(pitch)>.5f;
 bool ok=in&&roll<.01f&&head&&stand&&slip<.05f&&down&&(up>.1f||tall<.95f)&&(off<.34f||up<.95f)&&(steep||far>1.6f)&&flick<.03f;
 sprintf(line,"%s: view roll %.2f head %d stands %d slips %.2f jump %.2f/%.2f lands %d walks %.2f leaves %.2f",name,roll,int(head),int(stand),slip,up,off,int(down),far,flick);test(ok,line);
 if(!ok&&opt("--trace"))logline("WALK at rest %.2f %.2f %.2f then %.2f %.2f %.2f tall %.2f ground %.2f %.2f %.2f",rest.x,rest.y,rest.z,s.local.x,s.local.y,s.local.z,tall,where.x,where.y,where.z);
 if(opt("--shots")&&(model==2||model==7)&&wreck&&Flight::enter(0,true)){s.yaw=.3f;go(60);char f[60];sprintf(f,"walk-plane-%d-%d",model,int(bank*57.3f));BellQA::frame(Flight::view(0),f);}
}
static void hull(int j){
 namespace M=Marine;auto& b=M::fleet.boats[j];const int v=M::vessel(j),t=M::type(j);char line[200];
 b.m.speed=b.m.sway=b.m.yaw=0;b.damage.trim=0;b.damage.depth=0;
 auto put=[&](V eye,V dir){M::release();ShipGuest::reset();Swim::reset();hold(0);user.mode=1;user.grounded=false;user.v=user.vy=0;user.eye=eye;user.yaw=atan2f(dir.x,-dir.z);user.pitch=0;lastFallEye06[0]=eye;fallMotion06[0]={};walkEase06[0]=0;};
 V star=M::Helm::right(b.m.dir);
 // The outermost plating over a point, looking straight down.
 auto top=[&](V p){V n;float d=80;V o=p+V{0,60,0}-b.m.p;return M::Hull::probe(b.damage,v,{dot(b.m.dir,o),o.y,dot(star,o)},{0,-1,0},d,n)?p.y+60-d:-1000.f;};
 const float lists[]={0,.5f,.7f,.9f,1.2f,1.5f};
 for(float list:lists){
  b.damage.list=list;b.m.p.y=M::Helm::waterline()+(list?6.f:0.f);
  int good=0,all=0,warp=0,aboard=0;float worst=0;
  for(int k=0;k<24;k++){
   float along=(-.5f+(k%6)*.2f)*M::Kit::length[t],across=-(M::Kit::beam[t]+4.f)+(k/6)*(M::Kit::beam[t]*.7f);
   V spot=b.m.p+b.m.dir*along+star*across;float y=top(spot);if(y<M::Helm::waterline()+1.5f)continue;
   put({spot.x,y+1.72f+1.2f,spot.z},star);all++;V last=user.eye;bool bad=false;
   for(int q=0;q<100;q++){
    if(q==40&&M::active())step(1.f/60,true);else step();
    float leap=len(user.eye-last);worst=mx(worst,leap);if(leap>.6f)bad=true;last=user.eye;
   }
   // Still on top of what was landed on, or down the slope, but never under it.
   if(M::active()){V foot=M::at(b,M::fleet.seat.walk.foot);float over=top(foot+V{0,.3f,0});if(over>foot.y+.6f&&over<foot.y+30&&ab(foot.x-spot.x)+ab(foot.z-spot.z)<.5f)bad=true;}
   warp+=bad;good+=!bad;aboard+=M::active();
  }
  sprintf(line,"dropping on a hull listing %.0f, then jumping: %d of %d never go through it, %d still aboard, biggest step %.2f m",list*57.3f,good,all,aboard,worst);test(all>3&&!warp&&aboard>all*.6f,line);
 }
 // Jumped at from alongside, the plating stops you.
 b.damage.list=0;b.m.p.y=M::Helm::waterline();int through=0,tries=0;
 for(int k=0;k<5;k++){V spot=b.m.p+b.m.dir*((-.4f+.2f*k)*M::Kit::length[t])-star*(M::Kit::beam[t]+1.2f);put({spot.x,M::Helm::waterline()+3.2f,spot.z},star);user.vy=3;fallMotion06[0]=star*5;hold(1);tries++;
  for(int q=0;q<40;q++){step();V d=user.eye-b.m.p;if(ab(dot(star,d))<M::Kit::beam[t]-.9f&&user.eye.y-1.68f<M::Helm::waterline()+4.f){through++;break;}}hold(0);}
 sprintf(line,"jumping at the side of a level hull: %d of %d go through it",through,tries);test(!through,line);
 // In every angle between a leaning wall and floor, for both players' body.
 int stuck=0,places=0;
 for(float list=.2f;list<1.5f;list+=.1f)for(int deck=1;deck<=5;deck++){
  b.damage.list=0;b.m.p.y=M::Helm::waterline()+8;if(!M::startBridge(j))fail("board for wedges");auto& w=M::fleet.seat.walk;M::Walker n={};n.deck=deck-1;if(deck==1)n={};
  if(!M::walkDeck(n,v,b.damage,0,0,0,true,-1,&b.cabins))continue;w=n;M::OnDeck::motion[0]={};M::follow();
  // Lean over a tick at a time, as it does when flooding, and slide into the corner.
  for(int q=0;q<100;q++){b.damage.list=list*mn(1,q/60.f);step();if(!M::active())break;}
  if(!M::active())continue;
  places++;V home=w.foot;float far=0;auto save=w;auto motion=M::OnDeck::motion[0];
  for(int d=0;d<8;d++){w=save;M::OnDeck::motion[0]=motion;M::follow();w.yaw=d*.7854f;hold(1);for(int q=0;q<50&&M::active();q++)step(1.f/60,q==20);hold(0);if(!M::active()){far=9;break;}far=mx(far,len(w.foot-home));}
  if(far<1.f){stuck++;logline("WALK stuck deck %d list %.0f at %.2f %.2f %.2f tall %.2f",deck,list*57.3f,home.x,home.y,home.z,M::OnDeck::motion[0].tall);}
 }
 sprintf(line,"jammed between leaning walls and floors: stuck in %d of %d places",stuck,places);test(!stuck&&places>30,line);
 b.damage={};M::release();
}
static void ship(){
 namespace M=Marine;numEdits=0;replay=false;clearWorld();consume();Menu::open(Menu::NONE);tick();M::sync(simTick);
 int j=Thames::sailing;check(M::startBridge(j),"board the liner");auto& b=M::fleet.boats[j];auto& w=M::fleet.seat.walk;b.m.speed=b.m.sway=b.m.yaw=0;
 const int v=M::vessel(j);char line[160];
 const float lists[]={0,.12f,.3f,.55f,.8f,1.15f};
 const int decks[]={3,5};
 for(int deck:decks)for(float list:lists){
  auto fresh=[&]{b.damage.list=0;w={};M::OnDeck::motion[0]={};M::Walker n={};n.deck=deck-1;if(deck==1)n={};if(!M::walkDeck(n,v,b.damage,0,0,0,true,-1,&b.cabins))return false;w=n;b.damage.list=list;M::follow();hold(0);for(int k=0;k<90&&M::active();k++)step();return M::active();};
  if(!fresh()){sprintf(line,"ship deck %d list %.0f: fell out",deck,list*57.3f);test(false,line);continue;}
  Camera c=M::view();float roll=ab(c.right.y),tall=c.eye.y-M::at(b,w.foot).y;V rest=w.foot;for(int k=0;k<30;k++)step();float slip=len(w.foot-rest);bool stand=M::OnDeck::motion[0].grounded;
  auto pace=[&](bool run){float best=0;for(int d=0;d<4;d++){if(!fresh())return 0.f;w.yaw=d*1.5708f+.02f;hold(1,0,run);for(int k=0;k<12&&M::active();k++)step();V p=M::at(b,w.foot);for(int k=0;k<18&&M::active();k++)step();if(M::active())best=mx(best,len(M::at(b,w.foot)-p)/.3f);hold(0);}return best;};
  float walk=pace(false),run=pace(true);if(!fresh())continue;
  float y=user.eye.y,up=0;step(1.f/60,true);for(int k=0;k<50&&M::active();k++){step();up=mx(up,user.eye.y-y);}
  bool ok=roll<.01f&&ab(tall-1.61f)<.35f&&stand&&slip<.05f&&walk>3.f&&run>walk*1.35f&&up>.35f&&M::active()&&M::OnDeck::motion[0].grounded;
  sprintf(line,"ship deck %d list %.0f: view roll %.2f stands %d slips %.2f walk %.1f run %.1f jump %.2f",deck,list*57.3f,roll,int(stand),slip,walk,run,up);test(ok,line);
  if(opt("--shots")){fresh();char f[60];sprintf(f,"walk-ship-%d-%d",deck,int(list*57.3f));BellQA::frame(M::view(),f);}
 }
 b.damage.list=0;hull(j);
}
static void done(){hold(0);logline("WALK %s passed=%d failed=%d",bad?"FAIL":"DONE",good,bad);}
// Up from every Underground platform to the street and back, on foot. A few
// stations have stairs at one end only, so each needs at least one way out.
static void stairs(){
 int ways=0,none=0,lost=0,rank=0;char line[120];
 for(U n=0;n<World::rails.lines;n++){
  auto& l=World::railLines[n];if(!l.closed||(rank++&1))continue;
  for(U i=0;i<l.stops;i++){auto& stop=World::stops[l.stop+i];const V p=Rail::at(l,stop.s),f=norm(Rail::at(l,stop.s+.6f)-Rail::at(l,stop.s-.6f)),mid=p+V{-f.z,0,f.x}*(5.f*stop.side);int out=0;
   for(int e=-1;e<2;e+=2){
    const V d=f*float(e),from=mid+d*15.8f+V{0,.79f,0};numEdits=0;replay=false;clearWorld();consume();hold(0);user.mode=1;user.eye=from+V{0,1.692f,0};user.yaw=atan2f(d.x,-d.z);user.pitch=0;user.v=user.vy=0;user.grounded=true;
    for(int k=0;k<12;k++)step();const float low=user.eye.y;hold(1);for(int k=0;k<600&&dot(user.eye-mid,d)<33.f;k++)step();hold(0);for(int k=0;k<20;k++)step();const float high=user.eye.y,gone=dot(user.eye-mid,d);
    if(high-low<4.f||gone<31.f){logline("WALK STAIRS %s end %d: no way up, reached %.1f m along and %.1f m up",stop.name,e,gone,high-low);continue;}
    user.yaw=atan2f(-d.x,d.z);hold(1);for(int k=0;k<600&&dot(user.eye-mid,d)>16.f;k++)step();hold(0);for(int k=0;k<20;k++)step();
    if(ab(user.eye.y-low)>.1f){lost++;logline("WALK STAIRS %s end %d: down again to %.2f, not %.2f",stop.name,e,user.eye.y,low);continue;}out++;ways++;}
   if(!out)none++;}
 }
 sprintf(line,"%d stairs climbed and come down, %d stations without a way out",ways,none);test(ways&&!none&&!lost,line);
}
static void map(){BellQA::mapStart();if(!opt("--stairs"))street();if(World::rails.lines)stairs();done();}
static void seats(int model){auto& c=Flight::chairs[model];for(U j=0;j<c.n&&j<12;j++){V p=Flight::centreOfSeat[model][j],h=Flight::extentOfSeat[model][j];logline("WALK SEAT %d of %u: %.2f %.2f %.2f half %.2f %.2f %.2f",model,c.n,p.x,p.y,p.z,h.x,h.y,h.z);}}
static void hulls(){namespace M=Marine;numEdits=0;replay=false;clearWorld();consume();Menu::open(Menu::NONE);tick();M::sync(simTick);check(M::startBridge(Thames::sailing),"board the liner");hull(Thames::sailing);done();}
static void world(){if(opt("--trace")){seats(1);seats(2);seats(7);}
 const int models[]={2,7,1};
 for(int model:models){const float banks[]={0,.4f,.8f,1.2f,1.57f,2.2f,3.14f,-1.57f};for(float q:banks)cabin(model,q,.05f,true);cabin(model,.2f,.6f,true);cabin(model,.9f,-.5f,true);}
 cabin(2,.45f,.1f,false);cabin(7,-.6f,0,false);cabin(2,1.3f,0,false);
 ship();done();
}
}
