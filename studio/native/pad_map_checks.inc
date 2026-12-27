// The controller on the British map, through the same path as real presses.
namespace PadMapQA {
static int passed,failed;
static void test(bool ok,const char* what){(ok?passed:failed)++;logline("PADMAP %s %s",ok?"PASS":"FAIL",what);}
enum {Up=1,Down=2,Left=4,Right=8,Start=16,Select=32,L3=64,R3=128,L1=256,R1=512,Cross=4096,Circle=8192,Square=16384,Triangle=32768};
static Pad held[2];
// One frame of play with what each player holds now.
static void frame(int n=1){
 static Pad last[2];
 for(int i=0;i<n;i++){
  if(split){pad=held[1];prior=last[1];host06=held[0];hostPrior06=last[0];}else{pad=held[0];prior=last[0];host06=hostPrior06={};}
  last[0]=held[0];last[1]=held[1];aiming06(1.f/60);inputSample06(1.f/60);tick();eventCount=0;
 }
}
static void press(int who,int buttons){held[who].buttons=buttons;frame();held[who].buttons=0;frame();}
static void fresh(){if(split)toggleSplit();numEdits=0;replay=false;pause=slow=false;held[0]=held[1]={};Menu::open(Menu::NONE);clearWorld();visitStreet();consume();memset(keys,0,sizeof keys);Toy::selected=Toy::guestSelected=Arsenal::Gun;frame(12);}
static void all(){
 BellQA::mapStart();fresh();
 test(user.mode==1,"on foot");
 press(0,Circle);frame(10);test(Gait::body[0].down&&Gait::body[0].low>.6f&&!Menu::page&&user.mode==1,"Circle crouches");press(0,Circle);frame(30);test(!Gait::body[0].down,"and stands up again");
 {const bool was=third06[0];press(0,R3);test(third06[0]!=was,"R3 changes the view");press(0,R3);const bool now2=third06[0];press(0,Square);test(third06[0]==now2,"Square leaves the view alone");}
 press(0,R1);test(Toy::selected==Arsenal::Flak&&!Menu::page,"R1 takes the next weapon");
 press(0,L1);test(Menu::page==Menu::WHEEL,"L1 opens the weapon wheel");held[0].buttons=L1;frame();held[0].buttons=0;frame();test(!Menu::page,"and closes it");
 Arsenal::pick(0,Arsenal::Gun);held[0].lt=255;frame(30);test(aim06[0]>.95f&&Toy::selected==Arsenal::Gun&&getCamera().tanHalfY<.45f,"L2 aims");held[0].lt=0;frame(40);test(aim06[0]==0,"and lets go");
 press(0,Left);test(!slow&&FaultKey::asked==1,"left on the d-pad asks for a fault");FaultKey::asked=0;held[0].buttons=Select;frame();press(0,Select|Left);test(slow&&!FaultKey::asked,"Select and left slows time");held[0].buttons=Select;frame();press(0,Select|Left);test(!slow,"and lets it run");
 press(0,Up);test(Menu::page==Menu::MAP,"up opens vehicles");Menu::open(Menu::NONE);press(0,Down);test(!Menu::page&&user.mode==1,"down does nothing alone");
 // Explosives: plant with R2, set off with L2.
 Arsenal::pick(0,Arsenal::Explosives);user.pitch=-.9f;frame(20);held[0].rt=255;frame(2);held[0].rt=0;frame(30);const int set=Arsenal::planted(0);held[0].lt=255;frame();held[0].lt=0;frame(3);test(set==1&&!Arsenal::planted(0),"L2 sets the explosives off");
 // Start again.
 fresh();Flight::storeGround(0);const V home=user.eye;held[0].ly=32767;frame(120);held[0].ly=0;frame();const float far=len(user.eye-home);press(0,Select);frame(2);test(far>5&&len(user.eye-home)<3,"Select starts again from the start");
 logline("PADMAP walked %.1f and came back to %.1f",far,len(user.eye-home));
 // A car.
 fresh();BellQA::check(WorldTraffic::bring(0),"Room for a car");StreetMotor::board(0);frame(4);test(user.mode==2,"in a car");
 {const bool was=carCab06;press(0,R3);test(carCab06!=was,"R3 changes the view in a car");press(0,R3);held[0].rt=255;frame(3);test(throttleInput>.9f&&!Menu::page,"R2 drives");held[0].rt=0;held[0].buttons=Cross;frame(2);test(brakeInput,"Cross is the handbrake");held[0].buttons=0;frame();press(0,Circle);test(user.mode==2,"Circle does nothing at the wheel");press(0,Triangle);frame(20);test(user.mode==1,"Triangle gets out");}
 // Two players.
 fresh();toggleSplit();frame(4);test(split,"two players");guest.eye=user.eye+V{60,30,0};guest.mode=0;frame();press(1,Down);test(len(guest.eye-user.eye)<8,"down brings player 2 beside player 1");
 press(1,Circle);frame(10);test(Gait::body[1].down&&!Gait::body[0].down,"each crouches alone");press(1,Circle);frame(20);
 press(1,R1);test(Toy::guestSelected==Arsenal::Flak&&Toy::selected==Arsenal::Gun,"each has their own next weapon");
 Flight::startMode=0;Flight::launch06(0,2,false);frame(3);test(Flight::forSeat(0).pilot==1,"player 1 flies");press(1,Down);{auto* a=Flight::aboard(1);test(a&&a==Flight::aboard(0)&&a->walkers[1].inside,"down puts player 2 in that plane");}
 if(Flight::aboard(1))Flight::leaveSeat(1);frame(2);Flight::leave();fresh();toggleSplit();Flight::launch06(1,2,false);frame(3);press(0,Down);{auto* a=Flight::aboard(0);test(a&&a==Flight::aboard(1)&&a->walkers[0].inside,"and the other way about");}
 fresh();toggleSplit();BellQA::check(WorldTraffic::bring(0),"Room for a car");StreetMotor::board(0);frame(3);press(1,Down);test(passengerCar,"down rides along in the car");
 // A plane.
 fresh();Flight::startMode=0;Flight::launch06(0,2,false);frame(3);{auto& a=Flight::forSeat(0);const bool was=a.cockpit,gear=a.gearDown;press(0,R3);test(a.cockpit!=was,"R3 changes the view in a plane");press(0,Square);test(a.gearDown!=gear,"Square works the wheels");
  press(0,Circle);test(Flight::active(),"a tap of Circle keeps you aboard");held[0].buttons=Circle;frame(45);held[0].buttons=0;frame();test(!Flight::active()&&user.mode!=2,"holding it jumps out");}
 // A lift.
 fresh();{bool done2=false;for(int r=streetFirst;r<streetEnd&&!done2;r++){bool across;if(!Lifts::doors(r,across))continue;const Box b=boxes[r];const V out=Lifts::front(r,across);if(dot(out,out)<.5f)continue;V p=b.p+out*1.3f;p.y=b.p.y-1.2f;const float y=footing(p+V{0,.45f,0},.8f);if(y<p.y-.3f)continue;
   user.mode=1;user.eye={p.x,y+1.696f,p.z};user.yaw=atan2f(-out.x,out.z);user.pitch=0;user.v=user.vy=0;user.grounded=true;frame(2);if(Lifts::facing(user)<0)continue;press(0,Square);auto& a=Lifts::rides[0];if(a.stage!=1)continue;done2=true;
   const int was=a.aim;press(0,a.aim>0?Down:Up);test(a.aim!=was&&!Menu::page,"the d-pad chooses the floor");const float want=a.base[a.aim];press(0,Square);test(a.stage==2,"Square sends the lift");int k=0;while(Lifts::riding(0)&&k++<900)frame();test(user.mode==1&&ab(user.eye.y-want-1.7f)<.5f,"and it arrives");
  }test(done2,"a lift was found");}
 logline("PADMAP %s passed=%d failed=%d",failed?"FAIL":"PASS",passed,failed);if(failed)fail("controller checks");
}
}
