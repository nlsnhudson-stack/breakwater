// London residents only. Transit06 already snapshots the complete State.
// Walking fields become body velocity (speed, dwell, cruise), age (t) and
// a second contact position (check, hold, panic). Signals and bays are
// otherwise unused by a fallen walker. No new actor IDs or save sections.
namespace Casualties {
enum Cause {Vehicle=1,Debris=2,Blast=3,Direct=4};
constexpr U tag=0x4c430000u;
static bool down(const State& a){return (a.light&0xffff0000u)==tag;}
static bool down(int i){return i>=nFleet&&i<nAgents&&down(states[i]);}
static bool dead(const State& a){return down(a)&&(a.light&16);}
static bool dead(int i){return down(i)&&dead(states[i]);}
static U missing(const State& a){return down(a)?a.light&15:0;}
static U missing(int i){return down(i)?missing(states[i]):0;}
static int cause(const State& a){return down(a)?int((a.light>>5)&7):0;}
static V limb(const State& a){return {a.check,a.hold,a.panic};}
static void place(State& a,V p){a.check=p.x;a.hold=p.y;a.panic=p.z;}
static U pack(V v){
 auto q=[](float x){return U(int(clamp(x*16+(x>0?.5f:-.5f),-511,511)))&1023u;};
 return q(v.x)|(q(v.y)<<10)|(q(v.z)<<20);
}
static V unpack(U value){
 auto f=[](U x){return (int((x&1023u)^512u)-512)/16.f;};
 return {f(value),f(value>>10),f(value>>20)};
}
static bool valid(const State& a){
 if(!down(a))return a.light==0;
 U m=missing(a);
 return !(a.light&0xff00u)&&cause(a)>=Vehicle&&cause(a)<=Direct&&a.sign==1&&
        sq(a.dir)>.97f&&sq(a.dir)<1.03f&&a.dir.y==0&&sq(a.p)<1.e9f&&
        !a.hidden&&!a.moving&&a.t>=0&&a.t<=32&&ab(a.stamp)<1.e9f&&
        ab(a.speed)<35&&ab(a.dwell)<35&&ab(a.cruise)<35&&
        (!m? !a.bay&&sq(limb(a))==0 : dead(a)&&!(m&(m-1))&&sq(limb(a))<1.e9f&&a.bay<(1u<<30));
}
static bool hit(State& a,V point,V velocity,float severity,int why){
 if(streetMode||why<Vehicle||why>Direct||!(severity>=4)||!(sq(velocity)<1.e10f)||
    !(sq(point)<1.e9f)||a.hidden)return false;
 bool prior=down(a),fatal=severity>=11,split=severity>=23;
 if(prior&&(!fatal||(dead(a)&&(!split||missing(a)))))return false;
 V f=norm(V{velocity.x,0,velocity.z});
 if(sq(f)<.5f)f=norm(V{a.p.x-point.x,0,a.p.z-point.z});
 if(sq(f)<.5f)f={1,0,0};
 V side={-f.z,0,f.x};
 float push=clamp(severity*.36f,1.15f,10.f);
 a.dir=-f;a.sign=1;a.committed=a.hidden=a.moving=a.brake=a.parked=false;
 a.speed=push*f.x;a.cruise=push*f.z;
 a.dwell=clamp(.13f*severity+velocity.y*.08f,.35f,5.8f);
 a.stamp=clockTime;a.stride=0;a.t=prior?.55f:0;
 a.light=tag|(U(why)<<5)|(fatal?16u:0u);a.bay=0;place(a,{});
 if(split){
  // Only a sleeve or trouser leg separates. The original side of the
  // contact determines which, even for a sideways impact.
  bool leg=point.y-a.p.y<.83f;
  float s=dot(point-a.p,side)<0?-1.f:1.f;
  a.light|=(leg?4u:1u)<<(s>0?1:0);
  place(a,a.p+side*(s*(leg?.11f:.26f))+V{0,prior?.16f:leg?.43f:1.08f,0});
  a.bay=pack(f*(push*.61f)+side*(s*3.15f)+V{0,4.8f,0});
 }
 if(!prior)LondonFlee::alarm(a.p,14.f);
 return true;
}
static bool hit(int i,V p,V v,float strength,int why){
 return i>=nFleet&&i<nAgents&&hit(states[i],p,v,strength,why);
}
static float ground(V p,float reach){
 V top=p+V{0,.153f,0};float depth=reach+.18f;
 float y=floorY(top,depth);
 if(Phys::pieces)y=mx(y,Phys::floor(top,depth));
 return y;
}
// Body and detached clothing have independent ballistic arcs, wall
// contacts, rebound and sliding friction. Sample the entire vertical step.
static bool move(V& p,V& v,float dt,float radius,V along={}){
 v.y=mx(-30,v.y-9.81f*dt);
 for(int axis=0;axis<2;axis++){
  float& speed=axis?v.z:v.x;if(!speed)continue;
  V q=p;(axis?q.z:q.x)+=dt*speed;
  bool wall=false;
  V extent={radius+ab(along.x),radius,radius+ab(along.z)};
  query(q+V{0,radius+.17f,0},extent,[&](int i){
   auto& b=boxes[i];
   float gap=axis?b.p.z-p.z:b.p.x-p.x;
   if(gap*speed>0&&(b.flags&255)!=8&&!Terrain::ignore(i)&&b.p.y+b.s.y*.5f>p.y+.17f)wall=true;
  });
  if(wall)speed*=-.16f;else p=q;
 }
 float y=ground(p,mx(0,-v.y*dt));
 float next=p.y+v.y*dt;
 if(y< -990&&next< -120)y=-120;
 if(v.y<=0&&next<=y+.003f){
  p.y=y+.003f;
  v.y=v.y< -2.f?-v.y*.17f:0;
  float drag=mx(0,1-8*dt);
  v.x*=drag;v.z*=drag;
  if(sq(v)<.07f){v={};return true;}
 }else p.y=next;
 return false;
}
static void step(State& a,float dt){
 if(!down(a)||dt<=0)return;
 a.t=mn(a.t+dt,32.f);
 if(a.parked&&clockTime<a.stamp+.48f)return;
 a.stamp=clockTime;
 V v={a.speed,a.dwell,a.cruise};
 bool rest=move(a.p,v,dt,.18f,a.dir*(.63f*mn(1,a.t/.4f)));
 a.speed=v.x;a.dwell=v.y;a.cruise=v.z;
 if(missing(a)){
  V p=limb(a),d=unpack(a.bay);
  rest=move(p,d,dt,.072f)&&rest;
  place(a,p);a.bay=pack(d);
 }
 a.parked=rest&&a.t>.55f;
}
static void step(int i,float dt){if(down(i))step(states[i],dt);}
// Keep the pedestrian's own coat, cuffs, shoes and hair. Rotate about the
// pelvis while the contact point moves. Each bent limb has two segments.
static void draw(const State& a,U face,U hair,U coat,U trousers,U scarf,U seed,bool near){
 float progress=mn(1,a.t/.48f);
 float tilt=1.57079633f*progress*(2-progress);
 float c=cosf(tilt),s=sinf(tilt);
 V f=a.dir,side={f.z,0,-f.x};
 float yaw=atan2f(-f.z,f.x);
 float lift=dead(a)?0:.012f*(1+sinf(clockTime*3.4f+float(seed&63)));
 auto joint=[&](float x,float y,float z){
  return a.p+f*(x*c-(y-.84f)*s)+side*z+V{0,y*c+(.166f+x)*s,0};
 };
 auto block=[&](float x,float y,float z,float l,float h,float w,U ink){
  emit({joint(x,y,z),{l*.5f,h*.5f,w*.5f},ink,7,yaw,tilt});
 };
 auto rod=[](V from,V to,float r,U ink){
  V d=to-from;
  float horizontal=__builtin_sqrtf(d.x*d.x+d.z*d.z);
  emit({(from+to)*.5f,{len(d)*.5f+.012f,r,r},ink,7,atan2f(-d.z,d.x),atan2f(d.y,horizontal)});
 };
 block(.002f,.838f,0,.256f,.138f,.37f,trousers);
 block(lift,1.10f,0,.28f,.53f,.404f,coat);
 block(lift,1.325f,0,.246f,.115f,.449f,coat);
 block(.016f,1.402f,0,.244f,.087f,.319f,scarf);
 block(.012f,1.566f,0,.22f,.267f,.206f,face);
 block(-.012f,1.684f,0,.245f,.103f,.232f,hair);
 block(-.086f,1.58f,0,.083f,.19f,.227f,hair);
 if(near){
  block(.132f,1.55f,0,.038f,.059f,.042f,face);
  block(.146f+lift,1.135f,0,.022f,.408f,.019f,0xaaa79c);
  block(.163f+lift,1.24f,.079f,.032f,.304f,.078f,scarf);
  for(int j=-1;j<=1;j+=2)block(.126f,1.594f,j*.05f,.013f,.009f,.043f,0x302c29);
 }
 U lost=missing(a);
 for(int i=0;i<2;i++){
  float sign=i?1.f:-1.f;
  float flare=float((seed>>(i*3))&7)*.024f;
  if(!(lost&(1u<<i))){
   V arm=joint(.015f,1.31f,sign*.24f);
   V elbow=joint(-.074f,1.045f+s*.078f,sign*(.27f+s*(.085f+flare*.62f)));
   V wrist=joint(-.09f,.78f+s*(.171f+flare),sign*(.265f+s*(.254f+flare)));
   rod(arm,elbow,.072f,coat);rod(elbow,wrist,.064f,coat);
   rod(wrist,wrist+norm(wrist-elbow)*.101f,.053f,face);
  }
  if(!(lost&(4u<<i))){
   V hip=joint(-.014f,.837f,sign*.104f);
   V knee=joint(s*(.038f+flare*.66f),.464f,sign*(.109f+s*flare));
   V ankle=joint(-.08f,.089f+s*.057f,sign*(.108f+s*(.049f+flare*.59f)));
   rod(hip,knee,.081f,trousers);rod(knee,ankle,.073f,trousers);
   rod(ankle,ankle+f*(c*.213f-s*.046f)+V{0,s*.212f,0},.077f,0x211e21);
  }
 }
 if(lost){
  bool leg=lost&12;
  V p=limb(a)+V{0,.084f,0};
  float spin=a.bay?sinf(a.t*16.f)*mn(1.f,mx(0,limb(a).y-a.p.y)*2.3f):0;
  V dir=norm(f*.54f+side*(lost&10?.87f:-.87f)+V{0,spin,0});
  V start=p-dir*(leg?.359f:.269f),end=p+dir*(leg?.36f:.279f);
  rod(start,p,leg?.08f:.07f,leg?trousers:coat);
  rod(p,end,leg?.072f:.061f,leg?trousers:coat);
  if(leg)rod(end,end+V{0,.19f,0},.076f,0x211e21);
  else rod(end,end+dir*.104f,.052f,face);
 }
}
}
