// Included in Live immediately after Pad. WinMM has no dependency at startup.
namespace Sony06 {
// x64 JOYCAPSW and JOYINFOEX for this freestanding build.
struct Caps {
 uint16_t vendor,product,name[32];
 U xmin,xmax,ymin,ymax,zmin,zmax,buttons,periodMin,periodMax;
 U rmin,rmax,umin,umax,vmin,vmax,flags,maxAxes,axes,maxButtons;
 uint16_t key[32],driver[260];
};
struct Sample {
 U size,flags,x,y,z,r,u,v,buttons,button,pov,reserved[2];
};
static_assert(sizeof(Caps)==728&&sizeof(Sample)==52);
bool supported(const Caps& c){
 if(c.vendor!=0x054c||c.buttons<12||c.axes<4)return false;
 switch(c.product){
 case 0x05c4:case 0x09cc:case 0x0ba0: // DualShock 4, rev 2, USB wireless adapter
 case 0x0ce6:case 0x0df2:return true; // DualSense, Edge
 default:return false;
 }
}
short stick(U x,U lo,U hi,bool invert=false){
 if(hi<=lo)return 0;
 float v=clamp((float(x)-lo)/(hi-lo),0,1);
 if(ab(v-.5f)<.002f)return 0;
 return short(int((invert?1-v:v)*65535.f+.5f)-32768);
}
B trigger(bool pressed,U x,U lo,U hi){
 // A centred or absent axis alone must never cut a wall or advance throttle.
 if(!pressed)return 0;
 if(hi<=lo)return 255;
 return B(clamp((float(x)-lo)*255.f/(hi-lo)+.5f,0,255));
}
Pad decode(const Caps& c,const Sample& s){
 Pad p={};
 // Square, Cross, Circle, Triangle, shoulders, triggers, Share/Create,
 // Options, L3, R3. Ignore PS, touchpad and microphone buttons.
 constexpr U map[]={16384,4096,8192,32768,256,512,0,0,32,16,64,128};
 for(int i=0;i<12;i++)if(s.buttons&(1u<<i))p.buttons|=map[i];
 if((c.flags&16)&&s.pov<36000){
  constexpr U hat[]={1,9,8,10,2,6,4,5};
  p.buttons|=hat[((s.pov+2250)/4500)&7];
 }
 // WinMM X/Y and Z/Rz are sticks. Rx/Ry appear as U/V.
 p.lx=stick(s.x,c.xmin,c.xmax);p.ly=stick(s.y,c.ymin,c.ymax,true);
 p.rx=stick(s.z,c.zmin,c.zmax);p.ry=stick(s.r,c.rmin,c.rmax,true);
 p.lt=trigger(s.buttons&64,s.u,c.umin,(c.flags&4)?c.umax:0);
 p.rt=trigger(s.buttons&128,s.v,c.vmin,(c.flags&8)?c.vmax:0);
 return p;
}
struct Connection {
 bool active;U held;bool left,right;
 void filter(Pad& p){
  // On a new connection, wait for each held control to be released once.
  if(!active){active=true;held=p.buttons;left=p.lt!=0;right=p.rt!=0;}
  held&=p.buttons;p.buttons&=~held;
  if(!p.lt)left=false;if(!p.rt)right=false;
  if(left)p.lt=0;if(right)p.rt=0;
 }
};
// Discover all slots on launch or refocus, then check one at a time.
}
U sonyPads06(Pad* state,bool refresh){
 using namespace Sony06;
 static U(*caps)(Q,Caps*,U);static U(*poll)(U,Sample*);
 static bool tried;static Caps device[16];static U present,index;static double next;
 if(isTest||!win||GetForegroundWindow()!=(faultDialog?faultDialog:win))return 0;
 if(!tried){
  tried=true;
  H lib=LoadLibraryA("winmm.dll");
  if(lib){caps=(decltype(caps))GetProcAddress(lib,"joyGetDevCapsW");poll=(decltype(poll))GetProcAddress(lib,"joyGetPosEx");}
 }
 if(!caps||!poll)return 0;
 int probes=refresh?16:now()>=next?1:0;
 if(probes)next=now()+.032;
 while(probes-->0){
  U i=index;index=(index+1)&15;
  if(!caps(i,&device[i],sizeof(Caps))&&supported(device[i]))present|=1u<<i;
  else present&=~(1u<<i);
 }
 for(U i=0;i<16;i++)if(present&(1u<<i)){
  Sample s={};s.size=sizeof s;s.flags=(device[i].flags&64)?0x2bf:0xff;s.pov=0xffff;
  if(poll(i,&s)){present&=~(1u<<i);continue;}
  state[i+5]=decode(device[i],s);
 }
 return present<<4;
}
