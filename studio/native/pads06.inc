// Live::pad is P1 in solo and P2 in split. host06 is always P1 in split.
U(*padRead)(U,Pad*);Pad pad,prior,host06,hostPrior06;
static_assert(sizeof(Pad)==16);
bool tap(int mask){return (pad.buttons&mask)&&!(prior.buttons&mask);}
float axisPad(short a){return a/32768.f;}
static void curve06(Pad& p){
 auto stick=[](short& x,short& y,bool look){
  float a=axisPad(x),b=axisPad(y),d=__builtin_sqrtf(a*a+b*b);
  float v=clamp((d-.15f)/.85f,0,1);
  if(look)v=v*(.58f+.42f*v);
  float factor=32767*v/mx(.00001f,d);
  x=short(a*factor);y=short(b*factor);
 };
 stick(p.lx,p.ly,false);stick(p.rx,p.ry,true);
 auto trig=[](B t){return B(clamp((float(t)-14.f)*255.f/241.f,0,255)+.5f);};
 p.lt=trig(p.lt);p.rt=trig(p.rt);
}
bool joinBySpare06;
bool kitPress06(int who){
 int tool=who?Toy::guestSelected:Toy::selected;
 if(pad.rt>=74&&prior.rt<74)return true;
 if(mapMode)return pad.rt>=74&&tool!=7&&tool!=4&&Arsenal::ready(who);
 // The pixel stream repeats on the same simulation clock in either seat.
 if(tool==15)return pad.rt>=74&&simTick-kitTick06[who]>=5;
 // Held Pulse and Comet follow the same cadence in the cabin and outside.
 // Placement and timed gadgets still need a fresh press.
 return pad.rt>=74&&tool<=2&&simTick-kitTick06[who]>=(tool==2?30:28);
}
bool exitPad06(){return tap(2)&&!!(pad.buttons&32);}
// The British map has one layout for a controller, the same on foot and in
// everything that moves: Circle crouches, R3 changes the view, Square opens
// and works things, Triangle gets in and out, L1 is the weapon wheel, R1 the
// next weapon, L2 aims, R2 fires, Select starts again. The old maps keep theirs.
static bool viewPad(){return tap(mapMode?128:16384)&&!(mapMode&&(pad.buttons&32));}
static bool gearPad(){return tap(mapMode?16384:128)&&!(pad.buttons&32);}

// How slowly the view turns while looking down the sights.
static float steady06(int who){return 1-.45f*aim06[who];}
struct Seats06 {
 int id[2];bool dual;int joining;
 void assign(U mask,bool duo){
  for(int& n:id)if(n&&!(mask&(1u<<(n-1))))n=0;
  if(duo!=dual){
   dual=duo;id[1]=0;
   if(duo){
    if(joining&&(mask&(1u<<(joining-1))))id[1]=joining;
    // With only one pad, P1 uses the keyboard and P2 gets that pad.
    else if(!(mask&(mask-1))){id[1]=id[0];id[0]=0;}
   }
  }
  joining=0;
  if(id[0])mask&=~(1u<<(id[0]-1));
  if(id[1])mask&=~(1u<<(id[1]-1));
  for(int i=0;i<20;i++)if(mask&(1u<<i)){
   if(!duo){if(!id[0])id[0]=i+1;break;}
   if(!id[0]&&!id[1]&&(mask&(mask-1)))id[0]=i+1;
   else if(!id[1])id[1]=i+1;
   else if(!id[0])id[0]=i+1;
   if(id[0]&&id[1])break;
  }
 }
};
// Shared by the foreground poller and isolated synthetic-input checks.
struct PadRouter06 {
 Sony06::Connection devices[20];
 Seats06 seats;
 Pad history[21];
 U present,native;
 void sample(Pad* state,U connected){
  joinBySpare06=false;pad=prior=host06=hostPrior06={};
  for(int i=0;i<20;i++){
   if(connected&(1u<<i))devices[i].filter(state[i+1]);
   else{devices[i]={};state[i+1]={};}
  }
  // A Sony controller can also appear as a virtual XInput device. When
  // mixed, admit a new native pad on its first independent button press.
  // Never demote a previously assigned device for matching another player.
  native&=connected;
  if(!(connected&15))native=connected;
  else{
   U held=0;
   for(int i=1;i<=4;i++)held|=state[i].buttons|history[i].buttons;
   for(int i=5;i<=20;i++)if(state[i].buttons&~held&~history[i].buttons)native|=1u<<(i-1);
  }
  present=connected;
  U active=connected&(15|native);
  seats.assign(active,split);
  int owner=seats.id[split?1:0];
  if(!split)for(int j=1;j<=20;j++)if(j!=owner&&(active&(1u<<(j-1)))&&(state[j].buttons&~history[j].buttons&16)){
   seats.joining=j;joinBySpare06=true;break;
  }
  pad=state[owner];prior=history[owner];
  if(split){host06=state[seats.id[0]];hostPrior06=history[seats.id[0]];}
  memcpy(history,state,sizeof history);
 }
};
static bool hasController07[2];
void getInput(){
 static bool loaded;
 static PadRouter06 router;
 static double scan;
 if(isTest||!win||GetForegroundWindow()!=(faultDialog?faultDialog:win)){
  joinBySpare06=false;pad=prior=host06=hostPrior06={};
  memset(router.devices,0,sizeof router.devices);memset(router.history,0,sizeof router.history);
  router.present=0;scan=0;return;
 }
 if(!loaded){
  loaded=true;
  const char* libs[]={"xinput1_4.dll","xinput9_1_0.dll","xinput1_3.dll"};
  for(auto name:libs){
   H lib=LoadLibraryA(name);
   if(lib)padRead=(U(*)(U,Pad*))GetProcAddress(lib,"XInputGetState");
   if(padRead)break;
  }
 }
 Pad state[21]={};
 bool first=!scan,discover=now()>=scan;if(discover)scan=now()+.45;
 U active=0;
 for(int i=0;i<4;i++)if(padRead&&(discover||(router.present&(1u<<i)))){
  if(!padRead(i,&state[i+1]))active|=1u<<i;
 }
 active|=sonyPads06(state,first);
 router.sample(state,active);
 hasController07[0]=router.seats.id[0]!=0;hasController07[1]=split&&router.seats.id[1]!=0;
}
