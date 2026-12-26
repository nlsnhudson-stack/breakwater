// Things that only go wrong together: a saved game of a ruin, a car over a heap,
// the second player in a lift, a boat on a controller.
namespace OddsQA {
using namespace Live;
static int bad;
static void say(bool ok,const char* what){bad+=!ok;logline("ODDS %s %s",ok?"PASS":"FAIL",what);}
static void go(int n){for(int k=0;k<n;k++){tick();eventCount=0;Phys::blend=1;}}
// Small houses near a place: brought down, looked over, driven across.
static void houses(){
 int done=0;
 for(int r=streetFirst;r<havenFirstRow&&done<3;r+=48997){
  const int id=boxes[r].group/100;if(!Phys::StreetBreak::building(id))continue;const int n=ownerStart[id+1]-ownerStart[id];if(n<250||n>2600)continue;
  V lo{1e9f,1e9f,1e9f},hi=-lo;for(int k=ownerStart[id];k<ownerStart[id+1];k++){const Box& b=boxes[ownerRows[k]];lo=Phys::least(lo,b.p-b.s*.5f);hi=Phys::most(hi,b.p+b.s*.5f);}
  if(hi.y-lo.y>10||hi.y-lo.y<5||hi.x-lo.x>14||hi.z-lo.z>14)continue;
  numEdits=0;clearWorld();user.mode=0;const V mid=(lo+hi)*.5f;user.eye=mid+V{20,14,20};go(10);
  // Is there a way across, from one side to the other?
  int way=-1;for(int s=0;s<4&&way<0;s++){const V f=s==0?V{1,0,0}:s==1?V{0,0,1}:s==2?V{-1,0,0}:V{0,0,-1};const float out=.5f*ab(dot(hi-lo,f))+9;if(!groundUser(V{mid.x,lo.y+.6f,mid.z}-f*out,2))continue;user.v=0;bool open=motorFits(user.eye-V{0,1.13f,0},atan2f(f.x,-f.z));if(open)way=s;}
  if(way<0)continue;const V f=way==0?V{1,0,0}:way==1?V{0,0,1}:way==2?V{-1,0,0}:V{0,0,-1};const float out=.5f*ab(dot(hi-lo,f))+9;++done;
  user.mode=0;user.eye=mid+V{20,14,20};execute({simTick,id,mid,{0,0,1},1},true);double worst=0;for(int k=0;k<900;k++){const double t=now();go(1);worst=mx(worst,1000*(now()-t));}
  int flaw[5]={},seen=0,high=0;for(int i=0;i<Phys::bodies.n;i++){auto& b=Phys::bodies[i];if(!Phys::Mound::loose(b)||!b.asleep)continue;V w;++flaw[Phys::Mound::flaw(i,w)];++seen;high+=b.p.y>lo.y+4;}
  const int hang=Phys::StreetBreak::Hanging::count(id);
  user.yaw=atan2f(f.x,-f.z);groundUser(V{mid.x,lo.y+.6f,mid.z}-f*out,2);user.yaw=atan2f(f.x,-f.z);user.v=0;const V from=user.eye;float leap=0,up=0,back=0;int k=0;float slow=1e9f;
  for(;k<60*14&&dot(user.eye-from,f)<2*out;k++){const V was=user.eye;user.yaw=atan2f(f.x,-f.z);travel(1.f/60,1,0,false,false);go(1);const float dy=user.eye.y-was.y;leap=mx(leap,dy);up=mx(up,user.eye.y-from.y);back=mx(back,-dot(user.eye-was,f));if(k>60)slow=mn(slow,ab(user.v));}
  const float went=dot(user.eye-from,f);logline("ODDS house %d rows=%d %.0fx%.0fx%.0f: pieces=%d hanging=%d flaws=%d/%d/%d/%d high=%d heaped=%.0f; car went %.1f of %.1f m in %.1f s, climbed %.2f, largest step up %.3f, slowest %.1f; step %.1f ms",id,n,hi.x-lo.x,hi.y-lo.y,hi.z-lo.z,seen,hang,flaw[1],flaw[2],flaw[3],flaw[4],high,Phys::Mound::heaped,went,2*out,k/60.f,up,leap,slow,worst);
  say(hang==0&&high==0,"a small house comes down altogether");say(went>1.9f*out,"a car gets over its rubble");say(leap<.16f&&back<.05f,"and is not thrown about");
  if(!opt("--quick")){user.mode=0;Camera c=look(mid+V{17,11,17},mid-V{0,mid.y-lo.y,0});c.tanHalfY=.6f;char nm[40];sprintf(nm,"odds-house%d",done);for(int j=0;j<3;j++)BellQA::frame(c,nm);}
 }
 say(done>=2,"small houses were found");
}
// A ruin and a fallen bridge, saved, cleared away and loaded again.
static void saved(){
 numEdits=0;clearWorld();user.mode=0;const V mid=streetOrigin+V{0,6.6f,-1360};user.eye=mid+V{-45,16,0};go(120);
 for(int j=-1;j<2;j++)execute({simTick,0,mid+V{0,-.6f,j*9.f},{0,-1,0},7.f},true);go(400);
 const U was=stateHash();const int fell=Terrain::Bridges::came,bodies=Phys::bodies.n,at=simTick;save();clearWorld();say(!Terrain::Bridges::came,"clearing puts the bridge back");
 replayStart(true,true);int n=0;while(replay&&n++<4000)go(1);
 logline("ODDS saved: lengths %d then %d, pieces %d then %d, tick %d then %d, state %08x then %08x",fell,Terrain::Bridges::came,bodies,Phys::bodies.n,at,simTick,was,stateHash());
 say(fell>3&&Terrain::Bridges::came==fell&&Phys::bodies.n==bodies,"a loaded game has the same ruin");
}
static void second(){
 numEdits=0;clearWorld();if(!split)toggleSplit();int rode=0,tried=0;
 for(int r=streetFirst;r<havenFirstRow&&rode<4&&tried<200;r++){
  bool across;if(!Lifts::doors(r,across))continue;const Box b=boxes[r];const V out=Lifts::front(r,across);if(dot(out,out)<.5f)continue;V p=b.p+out*1.3f;p.y=b.p.y-1.2f;const float y=footing(p+V{0,.45f,0},.8f);if(y<p.y-.3f||overlap(V{p.x,y+.95f,p.z},{.24f,.84f,.24f}))continue;++tried;
  user.mode=0;user.eye=p+out*4+V{0,2,0};guest.mode=1;guest.eye={p.x,y+1.696f,p.z};guest.yaw=atan2f(-out.x,out.z);guest.pitch=0;guest.v=guest.vy=0;guest.grounded=true;go(2);
  if(!Lifts::use(1)||!Lifts::riding(1))continue;auto& a=Lifts::rides[1];const float want=a.base[a.aim];Lifts::use(1);if(a.stage!=2){a={};guest.mode=1;continue;}
  int k=0;while(Lifts::riding(1)&&k++<1200)go(1);++rode;const bool ok=guest.mode==1&&ab(guest.eye.y-want-1.7f)<.5f&&!Lifts::riding(0);if(!ok)logline("ODDS lift: guest at %.1f, wanted %.1f, mode %d",guest.eye.y,want+1.7f,guest.mode);say(ok,"the second player rides a lift alone");r+=3000;
 }
 say(rode>0,"a lift was found for the second player");if(split)toggleSplit();guest.mode=0;
}
static void boat(){
 namespace M=Marine;clearWorld();int n=0;
 for(int i=0;i<Menu::MENU_SAIL+0&&n<3&&i<16;i++){
  if(!M::Boats::offered(i))continue;clearWorld();user={};user.mode=1;user.eye=streetOrigin+World::head.start;go(1);Menu::act(Menu::MENU_SAIL+i);go(1);if(!M::active())continue;++n;
  auto hold=[&](int ticks){for(int k=0;k<ticks&&M::active();k++){M::controls(1.f/60);go(1);consume();}};
  auto& b=M::fleet.boats[M::pilot()];const V p=b.m.p,f=b.m.dir;pad={};pad.rt=255;hold(600);const float fast=b.m.speed,far=dot(b.m.p-p,f);pad.lx=32767;for(int q=0;q<5;q++){hold(120);logline("ODDS   turning: %.2f, %.1f m/s, holes %d, water %.1f",atan2f(cross(f,b.m.dir).y,dot(f,b.m.dir)),b.m.speed,b.damage.count,World::depthAt(b.m.p));}const float turned=atan2f(cross(f,b.m.dir).y,dot(f,b.m.dir));pad={};pad.lt=255;const float before=b.m.speed;hold(300);const float after=b.m.speed;pad={};
  logline("ODDS boat %s: %.0f m, %.1f m/s, turned %.2f, braked from %.1f to %.1f",M::Boats::name(i),far,fast,turned,before,after);say(far>8&&ab(turned)>.08f&&after<before-.2f,"a boat answers the controller");
 }
 M::release();say(n>0,"a boat was found");pad={};
}
static void all(){BellQA::mapStart();if(!opt("--no-house"))houses();saved();second();boat();logline("ODDS %s bad=%d",bad?"FAIL":"PASS",bad);}
}
