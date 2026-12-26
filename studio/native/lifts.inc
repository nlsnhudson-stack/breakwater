// The lifts of a Studio map. A lift is found by the shape of its doors, and its
// other floors by looking for the same doors straight above and below, so one
// that has been knocked out is simply not there any more. The car runs only as
// far as the shaft is whole; hit it on the way and the brakes come on, the light
// goes, and it creeps to the nearest floor that is left.
namespace Lifts {
static constexpr int MOST=100;
struct Ride {int held,stage,t,travel,n,here,aim,low,high,jam,from,seat;float base[MOST],gap,at;V door,out,eye;float yaw;U ink;};
static Ride rides[2];
static bool doors(int r,bool& across){
 const Box& b=boxes[r];if((b.flags&255)!=4||ab(b.s.y-2.4f)>.02f)return false;
 across=b.s.x>b.s.z;const float wide=across?b.s.x:b.s.z,thin=across?b.s.z:b.s.x;return ab(wide-1.5f)<.02f&&ab(thin-.08f)<.01f;
}
// Which way the doors look: the two leaves stand a little proud of the frame.
static V front(int r,bool across){const Box b=boxes[r];V out{};query(b.p,{.4f,.2f,.4f},[&](int q){const Box& l=boxes[q];if((l.flags&255)!=4||ab(l.s.y-2.1f)>.02f)return;const float d=across?l.p.z-b.p.z:l.p.x-b.p.x;if(ab(d)>.02f&&ab(d)<.08f)out=across?V{0,0,d>0?1.f:-1.f}:V{d>0?1.f:-1.f,0,0};});return out;}
// The lift someone stands in front of.
static int facing(const User& u){
 if(!mapMode||u.mode!=1||!u.grounded)return -1;
 const V f=forward(u.yaw);int best=-1;float near=2.3f;
 query(u.eye-V{0,.6f,0},{2.3f,.5f,2.3f},[&](int r){
  bool across;if(!doors(r,across))return;const Box& b=boxes[r];V d=b.p-u.eye;d.y=0;
  const float off=across?ab(d.z):ab(d.x),side=across?ab(d.x):ab(d.z),l=len(d);if(side>.95f||off<.2f||l>near||dot(d,f)<l*.45f||dot(front(r,across),d)>=0)return;near=l;best=r;});
 return best;
}
static void draw();
static bool whole(const Ride& a,int k){bool is=false;query({a.door.x,a.base[k]+1.2f,a.door.z},{.05f,.05f,.05f},[&](int r){bool q;if(doors(r,q))is=true;});return is;}
static bool sound(const Ride& a,int k){
 // The doors are whole, and there is a floor to step out on and room to stand.
 if(!whole(a,k))return false;
 const V p={a.door.x+a.out.x*1.05f,a.base[k],a.door.z+a.out.z*1.05f};const float y=footing(p+V{0,.45f,0},.8f);
 return y>a.base[k]-.3f&&!overlap({p.x,y+.95f,p.z},{.24f,.84f,.24f});
}
static bool find(const User& u,Ride& a){
 const int r=facing(u);if(r<0)return false;bool across;doors(r,across);const Box& b=boxes[r];
 a={};a.door=b.p;a.out=front(r,across);const float mine=b.p.y-1.2f;
 query({b.p.x,mine+200,b.p.z},{.04f,460,.04f},[&](int q){bool w;if(a.n<MOST&&doors(q,w)&&w==across&&ab(boxes[q].p.x-b.p.x)<.03f&&ab(boxes[q].p.z-b.p.z)<.03f)a.base[a.n++]=boxes[q].p.y-1.2f;});
 for(int i=1;i<a.n;i++)for(int j=i;j&&a.base[j]<a.base[j-1];j--){float t=a.base[j];a.base[j]=a.base[j-1];a.base[j-1]=t;}
 for(int i=0;i<a.n;i++)if(ab(a.base[i]-mine)<.05f)a.here=i;
 // A floor missing from the row is a hole in the shaft: the car stays this side.
 a.gap=1e9f;for(int i=1;i<a.n;i++)a.gap=mn(a.gap,a.base[i]-a.base[i-1]);
 a.low=a.high=a.here;while(a.low&&a.base[a.low]-a.base[a.low-1]<a.gap*1.9f)--a.low;while(a.high<a.n-1&&a.base[a.high+1]-a.base[a.high]<a.gap*1.9f)++a.high;
 a.aim=a.here>a.low?a.low:a.high;for(int i=0;i<a.n&&a.aim!=a.here&&!sound(a,a.aim);i++)a.aim+=a.aim<a.here?1:-1;return true;
}
static void name(const Ride& a,int k,char* s){int is=k;for(int i=1;i<=k;i++){const float g=a.base[i]-a.base[i-1];if(g>=a.gap*1.9f)is+=int(g/a.gap+.5f)-1;}if(is)sprintf(s,"%d",is);else sprintf(s,"G");}
static void tell(const Ride& a){char from[8],to[8],s[96];name(a,a.here,from);name(a,a.aim,to);sprintf(s,"Lift   %s > %s     Up / Down to choose     E or Square to go",from,to);notice(s);}
static bool use(int who){
 Ride& a=rides[who];User& u=who?guest:user;
 if(a.stage>1)return true;
 if(a.stage==1){
  if(a.aim==a.here){a.stage=0;u.mode=1;notice("Lift left");return true;}
  if(!sound(a,a.aim)){notice("That floor is out of service");return true;}
  a.stage=2;a.t=a.jam=0;a.from=a.seat=a.here;a.at=a.base[a.here];a.travel=70+int(mn(360.f,ab(a.base[a.aim]-a.base[a.here])*3.2f));SoundScene::tap(6,a.door,.4f,1.2f);return true;
 }
 if(!find(u,a))return false;drawLifts=draw;
 if(a.high==a.low||a.aim==a.here||!sound(a,a.here)){a.stage=0;notice("Lift out of service");return true;}
 a.stage=1;a.t=0;a.eye=u.eye;a.yaw=u.yaw;u.mode=0;u.v=u.vy=0;tell(a);return true;
}
static bool riding(int who){return rides[who].stage>0;}
// Up and down choose the floor; a longer press runs through them.
static void choose(int who,int step){Ride& a=rides[who];if(a.stage!=1||!step)return;int k=a.aim+step;while(k>=a.low&&k<=a.high&&k!=a.here&&!sound(a,k))k+=step;if(k<a.low||k>a.high)return;a.aim=k;tell(a);}
// Whoever is in a lift neither walks nor flies, but can look about.
static bool waiting(int who){return rides[who].stage!=0;}
static bool input(float dt,int who){
 Ride& a=rides[who];User& u=who?guest:user;if(!a.stage)return false;if(u.mode){a={};return false;}
 if(a.stage==1){
  const int now=int((!who&&(keys[38]||keys[33]))||(who&&keys['I'])||(pad.buttons&1)||pad.ly>16000)-int((!who&&(keys[40]||keys[34]))||(who&&keys['K'])||(pad.buttons&2)||pad.ly<-16000);
  a.held=now?a.held+1:0;if(a.held==1||(a.held>18&&a.held%4==0))choose(who,now);
  if((!who&&pressed['F'])||tap(8192|32768)){a.stage=0;u.mode=1;return true;}
 }else if(a.t>44){u.yaw+=(who?0:dragX*.0036f*sensitivity)+dt*2.68f*axisPad(pad.rx);u.pitch=clamp(u.pitch-(who?0:dragY*.0036f*sensitivity)+dt*2.68f*axisPad(pad.ry),-1.2f,1.2f);}
 if((!who&&(pressed['E']||pressed[13]))||(who&&pressed[186])||tap(16384|4096))use(who);
 return true;
}
static V inside(const Ride& a,int k){return V{a.door.x-a.out.x*1.95f,a.base[k]+1.7f,a.door.z-a.out.z*1.95f};}
static V landing(const Ride& a,int k){const V p={a.door.x+a.out.x*1.05f,a.base[k],a.door.z+a.out.z*1.05f};return {p.x,footing(p+V{0,.45f,0},.8f)+1.696f,p.z};}
// Where the lift can still let someone out, nearest first.
static int refuge(const Ride& a){int best=-1;for(int k=a.low;k<=a.high;k++)if(sound(a,k)&&(best<0||ab(a.base[k]-a.at)<ab(a.base[best]-a.at)))best=k;return best;}
// What a saved game keeps of someone in a lift: them, outside its doors.
static User outside(int who){User u=who?guest:user;const Ride& a=rides[who];if(!a.stage||u.mode)return u;u.mode=1;u.v=u.vy=0;const int k=a.stage>1?refuge(a):-1;if(k>=0)u.eye=landing(a,k);return u;}
static bool aboard(int who){return rides[who].stage!=0;}
static void step(){
 for(int who=0;who<2;who++){
  Ride& a=rides[who];User& u=who?guest:user;if(!a.stage)continue;if(who&&!split){a={};continue;}
  // Something else has taken the player away, or the lift has been wrecked.
  if(u.mode||len(u.eye-a.eye)>1.5f){a={};continue;}
  if(a.stage>1&&a.jam){
   // Brakes on: held a moment, then down or up to the nearest floor left.
   if(++a.jam==2){notice("The shaft has been hit   /   Brakes on");SoundScene::tap(6,a.eye,.9f,.55f);Arsenal::jolt(a.eye,3,1.4f);}
   if(a.jam==14)SoundScene::tap(6,a.eye,.6f,.8f);
   if(a.jam<120){a.eye.y=a.base[a.seat]+1.7f-.16f*clamp(a.jam/6.f,0,1)+.012f*sinf(a.jam*1.1f)*clamp(1-a.jam/60.f,0,1);u.eye=a.eye;u.v=u.vy=0;continue;}
   const int k=refuge(a);if(k<0){u.eye=a.door+a.out*1.05f;u.eye.y=a.at+1.7f;u.v=u.vy=0;u.mode=1;u.grounded=false;a={};notice("The lift has been wrecked");continue;}
   a.aim=a.here=k;a.travel=mx(30,int(mn(240.f,ab(a.base[k]-a.at)*9.f)));a.from=a.seat=k;a.t=74;a.jam=0;a.stage=3;char f[8],s[48];name(a,k,f);sprintf(s,"Getting out at floor %s",f);notice(s);
  }
  const int t=++a.t,in=44,shut=74,run=shut+a.travel,open=run+34,end=open+4;
  // Under way: is the shaft still whole beside the car and at the way out?
  if(a.stage>1&&t>=in&&t<run){
   const float g=clamp(float(t-shut)/mx(1.f,float(a.travel)),0,1),ease=g*g*(3-2*g);if(a.stage==2)a.at=a.base[a.from]+(a.base[a.aim]-a.base[a.from])*ease;
   if(a.stage==2&&t%6==0){int k=a.low;for(int i=a.low;i<=a.high;i++)if(ab(a.base[i]-a.at)<ab(a.base[k]-a.at))k=i;const int way=a.aim>a.from?1:-1;bool ok=whole(a,k)&&sound(a,a.aim);for(int i=1;i<4&&ok;i++){const int j=k+way*i;if((a.aim-j)*way>=0)ok=whole(a,j);}if(!ok){a.jam=1;k=refuge(a);if(k>=0)a.seat=k;a.eye=inside(a,a.seat);u.eye=a.eye;continue;}}
  }const float face=atan2f(a.out.x,-a.out.z);
  if(a.stage==1){}
  else if(t<in){const float q=clamp((t-18)/26.f,0,1);V to=a.door+a.out*.62f;to.y=a.base[a.here]+1.7f;a.eye=a.eye+(to-a.eye)*(q*q*.35f);float d=face+3.14159f-u.yaw;d=atan2f(sinf(d),cosf(d));u.yaw+=d*.14f;u.pitch*=.86f;}
  else if(t<end){
   if(t==in){u.yaw=face;u.pitch=0;SoundScene::tap(5,a.door,.4f,1.1f);}
   if(t>=shut+a.travel/2)a.seat=a.aim;a.eye=inside(a,a.seat); // at a floor's own height, clear of the slabs between
   if(t>shut&&t<run){a.eye.y+=.004f*sinf(t*.9f);if(t%30==0&&a.stage==2){int k=a.low;for(int i=a.low;i<=a.high;i++)if(ab(a.base[i]-a.at)<ab(a.base[k]-a.at))k=i;char s[40],f[8],to[8];name(a,k,f);name(a,a.aim,to);sprintf(s,"Floor %s   /   Going to %s",f,to);notice(s);}}if(t==run){SoundScene::tap(6,{a.door.x,a.base[a.aim]+1.2f,a.door.z},.4f,1.2f);char s[32],f[8];name(a,a.aim,f);sprintf(s,"Floor %s",f);notice(s);}
  }else{const int k=sound(a,a.aim)?a.aim:refuge(a);if(k<0){a.jam=100;continue;}u.eye=landing(a,k);u.yaw=face;u.mode=1;u.grounded=true;u.v=u.vy=0;if(k!=a.aim)notice("That floor has gone   /   Out at the nearest");a={};continue;}
  u.eye=a.eye;u.v=u.vy=0;
 }
}
// The car, drawn round whoever is in it, and its doors.
static void draw(){
 for(int who=0;who<2;who++){
  Ride& a=rides[who];if(a.stage<2)continue;const bool z=ab(a.out.z)>.5f;const int t=a.t,in=44,shut=74,run=shut+a.travel;
  const V side=z?V{1,0,0}:V{0,0,1};auto put=[&](V o,float x,float y,float d,float w,float h,float l,U c,U f){emit({o+side*x+V{0,y+h*.5f,0}+a.out*d,z?V{w*.5f,h*.5f,l*.5f}:V{l*.5f,h*.5f,w*.5f},c,f,0,0});};
  constexpr U metal=4,wood=6,lamp=32775,plain=0;const U warm=0xffe6bd,steel=0x9aa4a8;
  if(t<in){V o={a.door.x,a.base[a.here],a.door.z};const float w=clamp(t/24.f,0,1)*.56f;put(o,0,.02f,.085f,1.2f,2.1f,.01f,warm,lamp);for(int s=-1;s<=1;s+=2)put(o,s*(.3f+w),.02f,.105f,.6f,2.1f,.03f,steel,metal);continue;}
  const bool dark=(a.jam||a.stage==3)&&((simTick/3)%7<3||a.jam>20);const U glow=dark?0x5a5046:0xd9b98a;const V e=a.eye;const V o={e.x+a.out.x*.5f,e.y-1.7f,e.z+a.out.z*.5f};const float part=t<shut?1-clamp((t-in)/26.f,0,1):clamp((t-run)/26.f,0,1);
  put(o,0,.02f,0,1.9f,.03f,2.1f,0x2f3840,wood);put(o,0,2.36f,0,1.9f,.05f,2.1f,0xb9b5a8,metal);for(int s=-1;s<=1;s+=2)put(o,s*.5f,2.34f,-.1f,.2f,.02f,1.3f,glow,dark?metal:lamp);if(a.jam||a.stage==3)put(o,0,2.31f,-.9f,.3f,.05f,.08f,0xff3a22,lamp);
  for(int s=-1;s<=1;s+=2){put(o,s*.93f,.03f,0,.05f,2.35f,2.1f,0x5a3f28,wood);for(int i=0;i<3;i++)put(o,s*.9f,1.05f,(i-1)*.66f,.02f,1.1f,.6f,0x6f4f33,wood);put(o,s*.87f,.95f,0,.04f,.06f,1.8f,0x7d878c,metal);put(o,s*.78f,.03f,1.02f,.36f,2.35f,.05f,0x6d777c,plain);}
  put(o,0,.03f,-1.03f,1.9f,2.35f,.05f,0x5a3f28,wood);put(o,0,1.f,-1.f,1.5f,1.1f,.02f,0x9fb0b6,metal);put(o,0,.95f,-.97f,1.6f,.06f,.04f,0x7d878c,metal);put(o,0,2.12f,1.02f,1.3f,.26f,.05f,0x6d777c,plain);
  // Behind the doors, light from the landing; over them, how far there is to go.
  put(o,0,.03f,1.08f,1.3f,2.1f,.02f,part>.02f?0xe8c998:0x14181b,part>.02f?lamp:metal);for(int s=-1;s<=1;s+=2)put(o,s*(.3f+part*.55f),.03f,1.055f,.59f,2.1f,.03f,0x8b969b,plain);
  const float gone=clamp(float(t-shut)/mx(1.f,float(a.travel)),0,1);for(int i=0;i<9;i++){const float at=(i+.5f)/9;const bool on=a.aim>a.here?at<=gone+.06f:at>=1-gone-.06f;put(o,(at-.5f)*.9f,2.2f,.985f,.07f,.07f,.02f,on?0xffb14a:0x3a3f42,on?lamp:metal);}
  for(int i=0;i<8;i++)put(o,.76f+(i%2?.05f:-.05f),1.02f+(i/2)*.1f,.985f,.06f,.06f,.02f,i==(a.aim%8)?0xffb14a:0xe8e6de,i==(a.aim%8)?lamp:metal);
 }
}
}
