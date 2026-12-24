// Arcade effects all feed the same journal and exact material partitioner.
namespace Toy {
const char* names[]={"Hammer","Pulse","Comet","Time bubble","Jam Tea","Duck Parade","Disco Bin","Star stickers","Remote","Scatter","Skyburst","Radio","Plane run","Tide Bell","Prism","Machine Gun","Bubble Choir","Daisy Chain"};
U palette[]={0xffb236,0x5aeaf4,0xff792e,0xcb80fd,0xff336f,0xffc833,0x51ead3,0xfdf278,0xf383e5,0xc2ff4c,0x76d4ff,0xcb98ff,0x7dd8cb,0x68f9ba,0xfb7ac2,0x72f5ff,0xb4a1ff,0xffac61};
constexpr int size=sizeof(names)/sizeof(names[0]);
static_assert(size==sizeof(palette)/sizeof(palette[0]));
int selected=1,cursor,guestSelected=1;
int damage[2][size];
int power(int who,int tool){
 if(U(who)>1||U(tool)>=size||tool==12)return 100;
 int v=damage[who][tool];
 return !v?100:v<25?25:v>200?200:v;
}
struct Show {V from,to,dir;float radius;int kind,start,end,id;bool wait;int owner;V boatPoint;};
Show shows[192];
static bool release07(int who){
 if(mapMode)return Arsenal::detonate(who);
 int n=0;
 for(auto& s:shows)if(s.wait&&s.owner==who){s.wait=false;s.end=simTick+5+n*2;++n;}
 if(n)notice("Star cascade");
 return n>0;
}
void clear(){memset(shows,0,sizeof shows);cursor=0;if(mapMode)Arsenal::clear();}
void burst(Show& s){
 V p=s.to;float r=s.radius;int k=s.kind;
 if(Marine::tagged(s.id))p=s.to=Marine::at(Marine::fleet.boats[Marine::slot(s.id)],s.boatPoint);
 if(k==15)Audio::cue(Audio::Settle,p,.19f);
 else if(k==16||k==17)Audio::cue(Audio::Tinkle,p,k==16?.24f+.009f*(s.end-s.start):.27f);
 else if(k!=0)Audio::cue(Audio::Burst,p,clamp(.28f+r*.12f,.3f,1));
 if(Marine::tagged(s.id))Marine::hit(s.id,p,r);
 else if(s.id==-4||s.id==-6)execute({simTick,s.id==-4?-7:-6,p,s.dir,r},true);
 else if(s.id<=-100)execute({simTick,s.id,Actors::localHit(-100-s.id,p),s.dir,r},true);
 else {
  if(k!=15)Marine::blast(p,r);
  execute({simTick,0,p,s.dir,r,k==15?.14f:k==0?.32f:.75f,k==0||k==9||k==15?1:2},true);
 }
 if(k==15){puff({p,.095f,palette[k],PuffVisualOnly|7u});return;}
 for(int i=0;i<(k==0?1:k==6?16:5);i++){
  float a=i*2.4f;
  puff({p+V{cosf(a),sinf(a),.1f}*(i*r*.037f),k==0?.22f:.72f,k==6?palette[i%12]:palette[k],PuffVisualOnly|(k==1?5u:7u)});
 }
}
bool use(float r,User* who,const Camera* source){
 if(replay)return false;
 if(mapMode)return Arsenal::use(who,source);
 if(U(selected)>=size||aimRow==-1)return false;
 // Snapshot the equipped slot before Remote borrows the sticker pattern.
 // Shows and replay commands carry their final radii, independent of the UI.
 const float gain=power(who?1:0,selected)/100.f;
 int k=selected==8?7:selected;
 if((aimRow==-4||aimRow==-6)&&k!=12&&k!=7&&k<15)
  return execute({simTick,aimRow==-4?-7:-6,aimPoint,aimDir,(k==0?.25f:r)*gain},true)>0;
 Camera cam=source?*source:who?look(who->eye,who->eye+forward(who->yaw,who->pitch)):getCamera();V p=aimPoint,d=aimDir;
 if(k==0||k==15){
  int code=aimSource>=0?boxes[aimSource].flags&255:3;
  // The partition samples 10 cm cells. Very small radii can fall
  // between all the samples. Leave a core for both precision tools.
  r=k==15?.085f+.045f*gain:mx(.094f+.016f*gain,Phys::biteRadius(code)*gain);
  p+=d*(r*.31f);
  if(k==0||aimSource>=0)r/=Phys::biteReach(code);
 }else{
  if(k==2||k==3)r=mn(r*1.45f,16);
  r*=gain;
 }
 if(k==12){
  if(Flight::active()||Flight::rider[1].inside||Flight::plane.pilot==2||Actors::riding>=0){notice("Leave the vehicle first");return false;}
  // A real unoccupied airframe follows the same step, sweep and debris path.
  // Uncrewed flyovers must not mutate a player's checkpoint or passenger.
  auto& book=Flight::book;
  if(Flight::plane.exists){
   if(book.count==Flight::retained){notice("Aircraft limit reached");return false;}
   book.retired[book.count++]=Flight::plane;
  }
  int mode=Flight::startMode;Flight::startMode=0;
  {Flight::Bind use(Flight::plane);Flight::startBody(2);}
  Flight::startMode=mode;
  for(int j=0;j<Flight::planes;j++)Flight::contacts.cooldown[0][j]=0;
  for(int j=Flight::planes;j<Flight::totalPlanes();j++)book.hold[0][j]=0;
  auto& a=Flight::plane;a.pilot=0;a.throttle=1;a.rpm=1;
  V horizontal=norm(V{d.x,0,d.z});if(len(horizontal)<.5f)horizontal=forward(user.yaw);
  a.yaw=atan2f(horizontal.x,-horizontal.z);a.pitch=-.084f;
  V run=forward(a.yaw,a.pitch);
  // Plane run always launches the same physical aircraft.
  a.p=p-run*238.f;a.v=run*(Flight::speed(2)*1.34f);
  notice("Atlas 90    /    Plane run");return true;
 }
 int count=k==5?5:k==9||k==17?7:k==11?4:k==13||k==16?3:k==14?6:1;
 for(int i=0;i<count;i++){
  float a=i*2.39996f;
  V t=p;
  if(k==13)t+=d*(r*i*.62f);
  if(k==16)t+=(cam.up*.58f+cam.right*.31f)*(i*r);
  if(k==17&&i<6){
   float angle=i*1.04719755f;
   t+=(cam.right*sinf(angle)+cam.up*cosf(angle))*(r*.72f);
  }
  if(k==14&&i){
   float spin=(i-1)*1.25663706f;
   t+=(cam.right*cosf(spin)+cam.up*sinf(spin))*(r*.91f);
  }
  if(k==9&&i)t+=cam.right*(r*.8f*cosf(a))+cam.up*(r*.8f*sinf(a));
  if(k==5)t+=cam.right*(r*.52f*(i-2));
  if(k==11)t+=cam.right*(r*.78f*(i-1));
  V start=cam.eye+cam.dir*.85f+cam.right*.28f-cam.up*.17f;
  if(k==10||k==11){start=t+V{0,46,0};d={0,-1,0};}
  int delay=k==15?1:k==16?12+i*10:k==17?7+i*5:k==13?12+14*i:k==14?9+3*i:k==0?2:k==1?1:k==2?30:k==3?135:k==4?23:k==5?32+i*9:k==6?45:k==7?0:k==9?4:22+i*13;
  // Later uses must not overwrite pending stars or an active countdown.
  int tries=0;while(tries<192&&(shows[cursor].wait||(shows[cursor].radius>0&&shows[cursor].end>=simTick))){cursor=(cursor+1)%192;++tries;}
  if(tries==192){notice("All markers placed    /    D-pad Right to release");return true;}
  auto& s=shows[cursor];cursor=(cursor+1)%192;
  float part=k==17?(i==6?.48f:.32f):k==16?.46f:k==9?.42f:k==14?.38f:count>1?.66f:1.f;
  s={start,t,d,r*part,k,simTick,simTick+delay,aimRow,k==7,who?1:0};
  if(Marine::tagged(aimRow)){
   auto& b=Marine::fleet.boats[Marine::slot(aimRow)];
   s.boatPoint=Marine::Hull::local(b.damage,Marine::relative(b,t-b.m.p));
  }
 }
 if(k==7)notice("Star placed   /   D-pad Right to release");
 return true;
}
void step(){
 if(mapMode){Arsenal::step();return;}
 for(auto& s:shows)if(s.radius>0&&!s.wait&&s.end==simTick){burst(s);}
}
void draw(){
 if(mapMode){Arsenal::draw();return;}
 for(auto& s:shows){
  if(s.radius<=0||(!s.wait&&simTick>s.end+18))continue;
  int k=s.kind;U tint=palette[k];float age=simTick-s.start;
  float t=s.wait?1:clamp(age/mx(1,s.end-s.start),0,1);
  float scale=clamp(len(s.to-s.from)*.012f,.10f,.78f);
  V p=s.from+(s.to-s.from)*t;
  if(k==14)tint=palette[(s.end-s.start-9)/3+1];
  if(k==5||k==4)p.y+=5*t*(1-t);
  if(k==16)p.y+=t*(1-t)*mn(3.f,len(s.to-s.from)*.38f);
  if(k==17)tint=s.end-s.start==37?0xffdd39u:(s.end-s.start-7)%10?0xff87bau:0xfff4c6u;
  if(k==15){
   // Tiny squares of light blink down the line and disintegrate at contact.
   int elapsed=simTick-s.end;
   if(elapsed>4)continue;
   float w=clamp(scale*.084f,.013f,.05f)*(5-mx(0,elapsed))*.2f;
   for(int j=0;j<6;j++){
    float f=clamp(.15f+.14f*j+.16f*elapsed,0,1);
    emit({s.from+(s.to-s.from)*f,{w,w,w},j%2?tint:0xfff6b4u,32772,age*.3f,0});
   }
   continue;
  }
  if(!s.wait&&simTick>s.end){
   float q=(simTick-s.end)/19.f;
   V right=norm(cross(s.dir,ab(s.dir.y)<.98f?V{0,1,0}:V{0,0,1})),up=cross(right,s.dir);
   for(int i=0;i<24;i++){
    float a=6.28318f*i/24+q*.3f,v=.014f+s.radius*.016f*(1-q);
    emit({s.to-s.dir*.16f+(right*cosf(a)+up*sinf(a))*(q*s.radius),{v,v,v},k==6?palette[i%12]:tint,32772,a,a});
   }
   continue;
  }
  if(k==16||k==17){
   V right=norm(cross(s.dir,ab(s.dir.y)<.99f?V{0,1,0}:V{0,0,1})),up=cross(right,s.dir);
   int n=k==16?18:6;
   for(int j=0;j<n;j++){
    float a=j*6.28318531f/n+age*.085f;
    float w=scale*(k==16?.13f:.37f);
    emit({p+(right*cosf(a)+up*sinf(a))*scale*(k==16?.89f:.54f),{w,w,w},
          k==16&&j<4?0xfffaffu:tint,32772,a,a});
   }
   if(k==17)emit({p,{scale*.32f,scale*.32f,scale*.32f},0xffd33au,32772,age*.21f,0});
   continue;
  }
  if(k==13||k==14){
   V r=norm(cross(s.dir,ab(s.dir.y)<.99f?V{0,1,0}:V{0,0,1})),u=cross(r,s.dir);
   int n=k==13?18:6;
   float rad=k==13?(.04f+.73f*t)*s.radius:scale;
   for(int j=0;j<n;j++){
    float a=j*(6.2831853f/n)+age*(k==13?.08f:.28f);
    V q=r*cosf(a)+u*sinf(a);
    float m=k==13?.027f+.027f*t:scale*.27f;
    emit({p+q*rad,{m,m,m},j%3?tint:0xfff4b8u,32772,a,a});
   }
   continue;
  }
  if(k==7||k==3)p=s.to-s.dir*.13f;
  auto part=[&](V d,V h,U c){emit({p+d*scale,h*scale,c,32772,age*.012f,0});};
  if(k==5){
   part({},{1,.66f,.66f},tint);part({.55f,.8f,0},{.53f,.54f,.53f},tint);
   part({1.21f,.75f,0},{.29f,.12f,.4f},0xff6900);part({.75f,.93f,0},{.12f,.12f,.55f},0x101515);
  }else if(k==6){
   part({},{.8f,1,.7f},0x213444);
   for(int i=0;i<6;i++)part({0,-.8f+i*.3f,0},{.83f,.079f,.73f},palette[(simTick/4+i)%12]);
  }else if(k==7||k==3){
   for(int i=0;i<4;i++)emit({p,{scale,.15f*scale,.14f*scale},tint,32772,age*.025f,i*.7854f});
  }else{
   part({},{.44f,.44f,.44f},tint);
   for(int j=1;j<=18;j++){
    float u=clamp(t-j*.015f,0,1),v=scale*(19-j)*.014f;
    emit({s.from+(s.to-s.from)*u,{v,v,v},tint,32772,u,age*.09f});
   }
  }
 }
}
}
