// These inputs go through the live seat router and the real GPU viewport.
namespace LondonKitQA {
namespace M=Menu;
using BellQA::check;
static void run(){
 check(isTest&&!streetMode,"isolated London kit checks");
 if(split)toggleSplit();
 replay=false;numEdits=0;clearWorld();consume();memset(keys,0,sizeof keys);
 pad=prior=host06=hostPrior06={};
 M::open(M::HOME);M::paint();
 auto focus=[](int id){
  for(int i=0;i<M::count;i++)if(M::list[i].id==id){M::focus=i;return;}
  fail("menu action missing");
 };
 auto press=[](int mask,int who=0){
  pad=prior=host06=hostPrior06={};
  (split&&!who?host06:pad).buttons=mask;inputSample06(1.f/60);
  pad=prior=host06=hostPrior06={};inputSample06(1.f/60);
 };
 auto shot=[](const char* name){
  feedbackUntil=0;
  if(M::page)M::renderMenu();else render(getCamera(),true,0,0);
  capture(name);SwapBuffers(dc);
  if(glGetError())fail("menu render");
 };
 focus(M::SHIP_LIST);press(4096);check(M::page==M::SHIPS,"controller selects fleet");
 shot("bell-start-aboard.tga");
 for(int k=0;k<6;k++){
  if(k){M::open(M::HOME);M::act(M::SHIP_LIST);M::paint();}
  focus(M::SHIP_START+k);press(4096);
  check(!M::page&&Marine::pilot()==Thames::sailing+k&&Marine::fleet.seat.walk.deck==6,"correct bridge");
 }
 Marine::release();spot(2);toggleSplit();guest=user;guest.eye.x+=2;Actors::guest=guest.eye;
 user.mode=guest.mode=1;Toy::selected=1;Toy::guestSelected=15;
 for(int n=0;n<4;n++)tick();
 // Read both halves before and after a second paint. Zero changed pixels
 // in the partner's view also verifies scissoring of fades and text.
 B* before=make<B>(W*Ht*4);B* after=make<B>(W*Ht*4);
 auto isolated=[&](int owner){
  glReadPixels(0,0,W,Ht,0x1908,0x1401,before);M::paint();
  glReadPixels(0,0,W,Ht,0x1908,0x1401,after);
  int changed[2]={};
  for(int y=0;y<Ht;y++)for(int x=0;x<2*(W/2);x++){
   int i=(y*W+x)*4;
   if(memcmp(before+i,after+i,3))changed[x/(W/2)]++;
  }
  logline("KIT PIXELS owner=%d p1=%d p2=%d",owner,changed[0],changed[1]);
  check(!changed[1-owner]&&changed[owner]>W*Ht/24,"single-seat viewport");
 };
 for(int who=1;who>=0;--who){
  int selected=who?15:1;
  press(512,who);check(M::localPanel()&&M::blocks(who)&&!M::blocks(1-who)&&M::sector==selected,"correct kit owner");
  render(getCamera(),true,0,0);isolated(who);
  shot(who?"bell-kit-right.tga":"bell-kit-left.tga");
  float yaw=(who?user:guest).yaw;
  (who?host06:pad).rx=30000;inputSample06(1.f/30);pad=host06={};
  check(ab((who?user:guest).yaw-yaw)>.02f&&M::sector==selected,"partner keeps looking");
  press(32768,who);check(M::adjusting,"triangle opens damage");
  for(int k=0;k<6;k++)press(who?4:8,who);
  check(M::draft==(who?70:130)&&Toy::power(who,selected)==100,"damage only previewed");
  shot(who?"bell-damage-right.tga":"bell-damage-left.tga");
  press(4096,who);check(!M::adjusting&&Toy::power(who,selected)==(who?70:130)&&Toy::power(1-who,selected)==100,"per-user commit");
  press(32768,who);press(16384,who);press(8192,who);check(Toy::power(who,selected)==(who?70:130),"cancel reset");
  press(4096,who);check(!M::page&&user.mode==1,"accept without entering vehicle");
  press(16,who);check(M::page==M::PAUSE&&M::blocks(who),"pause owner");
  render(getCamera(),true,0,0);isolated(who);
  if(who)shot("bell-pause-right.tga");
  press(8192,who);check(!M::page,"resume");
 }
 toggleSplit();spot(2);Toy::selected=15;press(512);shot("bell-kit-solo.tga");press(8192);
 aimRow=aimSource=1;aimPoint=user.eye+forward(user.yaw)*3;aimDir=forward(user.yaw);
 Toy::clear();check(Toy::use(3),"pixel stream");float chip=Toy::shows[0].radius;
 Toy::selected=1;check(Toy::use(3),"pulse");float pulse=Toy::shows[1].radius;
 check(chip>0&&chip<pulse*.1f&&ab(pulse-3.9f)<.01f,"chip and pulse scale");
 Toy::clear();Toy::selected=15;pad.rt=prior.rt=250;kitTick06[0]=simTick-4;
 check(!kitPress06(0),"repeat cadence guard");--kitTick06[0];check(kitPress06(0),"repeat cadence");
 pad=prior={};
 // Exercise both slider limits on each item and inspect the actual
 // stored effect. Changing an active wheel never resizes earlier effects.
 int scales=0;
 for(int k=0;k<Toy::size;k++){
  Toy::selected=k;Toy::clear();press(512);press(32768);
  if(k==12){
   check(!M::adjusting&&Toy::power(0,k)==100,"fixed plane run");
   press(8192);continue;
  }
  check(M::adjusting,"tool has a slider");
  for(int n=0;n<37;n++)press(4);
  press(4096);press(4096);
  check(Toy::power(0,k)==25,"lower bound");
  aimRow=aimSource=1;aimPoint=user.eye+forward(user.yaw)*3;aimDir=forward(user.yaw);
  check(Toy::use(3),"low tool effect");float low=Toy::shows[0].radius;int next=Toy::cursor;
  press(512);press(32768);for(int n=0;n<37;n++)press(8);
  press(4096);press(4096);
  check(Toy::power(0,k)==200,"upper bound");
  check(Toy::use(3)&&low>0&&Toy::shows[next].radius>low&&Toy::shows[0].radius==low,"adjustment affects only new uses");
  scales++;
 }
 Toy::clear();spot(2);pad=prior={};jumpPair06[0]={};
 press(4096);check(user.mode==1,"single jump stays on foot");
 press(4096);check(user.mode==0,"double jump starts flight");
 press(4096);press(4096);check(user.mode==1,"double jump lands");
 logline("LONDON KIT PASS tools=%d adjustable=%d starts=6 chip=%.3f pulse=%.3f",Toy::size,scales,chip,pulse);
}
}
