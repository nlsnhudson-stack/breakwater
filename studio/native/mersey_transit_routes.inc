// Track and ship centre lines use Kingshaven metres. The constructor and
// traffic renderer sample these same curves, including the four viaducts.
namespace Lines {
constexpr float pi=3.141592654f,radius=72,arc=.5f*pi*radius;
constexpr int across=3000-2*int(radius),along=3360-2*int(radius);
constexpr float circuit=2*(across+along)+4*arc;
static float phase(float d,float span){return d-span*fl(d/span);}
static V bend(V centre,float angle,float r){return centre+V{r*cosf(angle),0,r*sinf(angle)};}
static V ring(float s){
 s=phase(s,circuit);
 float sign=1;
 if(s>=circuit*.5f){s-=circuit*.5f;sign=-1;}
 V p;
 if(s<across)p={s-across*.5f,7.416f,-1680};
 else if(s<across+arc)p=bend({across*.5f,7.416f,-along*.5f},(s-across)/radius-.5f*pi,radius);
 else if(s<across+along+arc)p={1500,7.416f,s-across-arc-along*.5f};
 else p=bend({across*.5f,7.416f,along*.5f},(s-across-along-arc)/radius,radius);
 return {p.x*sign,p.y,p.z*sign};
}
// Ease the grade in and out over a carriage length. The viaduct is fully
// elevated before the first road, and level through the station throat.
static float approach(float z){
 float d=clamp(394-z,0,144);
 float q=d<16?d*d/32:d>128?128-(144-d)*(144-d)/32:d-8;
 return 7.2f*q/128;
}
constexpr int trains=13,boats=32;
static bool central(int route){return route==9||route==12;}
static int stops(int route){return route==8?9:central(route)?3:2;}
static float headway(int route){return route==8?29:central(route)?48:64;}
constexpr float dwell=7;
static const char* station(int route,int stop){
 static constexpr const char* metro[]={"NORTH END","PINE HILL","ST ANNES","VICTORIA","HIGH STREET","MARITIME MUSEUM","CROWN GREEN","SOUTH PARK","RIVERSIDE"};
 if(route==8)return metro[stop];
 if(central(route))return stop==0?"KINGSHAVEN CENTRAL":stop==1?"MILL ROAD":"NORTH JUNCTION";
 if(route==10)return stop?"WEST FIELDS":"BEACON ROAD";
 return stop?"EAST FIELDS":"CASTLE ROAD";
}
// Each shuttle is double-ended. Keep carriage order and the door side
// fixed through the reversal. Only the velocity changes sign.
static V point(int route,float stop,float offset=0){
 if(route==8)return {-300,-7.214f,-1872+480*stop+offset};
 if(central(route)){
  float z=418-906*stop-offset;
  return {route==9?-776.f:-784.f,.216f+approach(z),z};
 }
 return {(route==10?-1.f:1.f)*(1608+1416*stop+offset),7.416f,840};
}
static int side(int route){return route==12?-1:1;}
struct Run {
 int route,stop,next;
 float progress,open,elapsed;
 V at(float along=0)const{
  return route<8?ring(progress+along):point(route,progress,along);
 }
};
static Run train(int route,float t){
 if(route<8)return {route,0,0,t*21+circuit*route/8,0,0};
 int last=stops(route)-1;
 float h=headway(route);
 float s=phase(t+h*(route==8?4:route==12?2:0),2*h*last);
 int leg=fl(s/h),a=leg>last?2*last-leg:leg,b=a+(leg<last?1:-1);
 float local=s-leg*h;
 // Constant cruise between symmetric five-second acceleration ramps.
 float travel=h-dwell,u=clamp(local-dwell,0,travel),v=travel-u;
 float d=u<5?u*u*.1f:v<5?travel-5-v*v*.1f:u-2.5f;
 float door=clamp(mn(local,dwell-local)*1.6f,0,1);
 return {route,a,b,a+(b-a)*d/(travel-5),door,local};
}
// Follow the actual bank courses and four-metre coastal tiles. Structures
// such as piers and quay walls are tested separately against the live world.
constexpr float westEast=5280,northLimit=4800,southLimit=5350;
static bool navigable(float x,float z){
 if(!(ab(x)<westEast&&z>-northLimit&&z<southLimit))return false;
 if(z>=sea)return true;
 if(ab(x)>=1440&&z>=shore(4*fl(x/4)+2.f))return true;
 return ab(x-riverX(2.5f*fl(z/2.5f)+1.25f))<river-.055f;
}
constexpr int riverBoats=20;
static int vessel(int slot){
 constexpr int ships[]={0,2,1,4,3,7,5,9,6,11,22,23,32,24,26,36,28,27,37,31,
                        40,43,34,47,45,41,46,51,50,54,55,57};
 static_assert(sizeof(ships)/sizeof(*ships)==boats);
 return ships[slot];
}
struct Sailing {V p,dir;};
// Offset along the bank normal. Offsetting in X alone squeezes the
// lanes together on the diagonal headwaters. Survey both directions
// by distance, so craft neither accelerate in bends nor cut corners.
struct Fairway {
 static constexpr int north=-4740,south=3560,steps=(south-north)/2;
 struct Mark {V p,dir;float d;};
 Mark run[2][steps+1];
 float turn,total,city;
 void survey(bool fast){
  turn=fast?33:15;
  float d=0;
  for(int side=0;side<2;side++){
   auto m=run[side];
   for(int i=0;i<=steps;i++){
    float z=side?south-i*2:north+i*2;
    float r=fast?23:11;
    r+=(turn-r)*soft(1-mn(south-z,z-north)/140);
    V f=norm(V{riverX(z+2)-riverX(z-2),0,4})*(side?-1.f:1.f);
    m[i].p=V{riverX(z),0,z}+V{-f.z,0,f.x}*r;
    if(i)d+=len(m[i].p-m[i-1].p);
    m[i].d=d;
    if(!side&&z==0)city=d;
    if(i==0||i==steps)m[i].dir=f;
    if(i>=2)m[i-1].dir=norm(m[i].p-m[i-2].p);
   }
   d+=pi*turn;
  }
  total=d;
 }
 Sailing sample(float s)const{
  auto m=run[s>=run[1][0].d];
  auto& end=m[steps];
  if(s>=end.d){
   float a=(s-end.d)/turn,c=cosf(a),w=sinf(a);
   V f=end.dir,n={-f.z,0,f.x};
   return {end.p+(n*(c-1)+f*w)*turn,f*c-n*w};
  }
  int lo=0,hi=steps;
  while(hi-lo>1){int mid=(lo+hi)/2;if(m[mid].d<=s)lo=mid;else hi=mid;}
  auto& a=m[lo];auto& b=m[hi];
  float u=(s-a.d)/(b.d-a.d);
  return {a.p+(b.p-a.p)*u,norm(a.dir+(b.dir-a.dir)*u)};
 }
};
static Fairway aven[2];
static float shipSpeed(int slot){return slot<10?9.5f:slot<riverBoats?5.3f:slot<26?6.5f:8.f;}
static Sailing ship(int j,float t){
 Sailing q;
 if(j<riverBoats){
  auto& lane=aven[j/10];
  if(!lane.total)lane.survey(j<10);
  // Stagger the crossing of Jubilee Bridge. Opposite directions each
  // have their own bank, and the two turning circles are concentric.
  int i=j%10,k=i==1?4:i==4?1:i;
  float out=lane.city+(j<10?-64.f:52.f);
  float back=lane.run[1][Fairway::south/2].d+(j<10?-71.f:156.f);
  float start=k<4?out+(back-out)*k/4:back+(out+lane.total-back)*(k-4)/6;
  q=lane.sample(phase(start+t*shipSpeed(j),lane.total));
 }else{
  // Coastal traffic runs beyond Alexandra Pier and the river turns.
  bool inner=j<26;
  float r=inner?130:135,leg=inner?5620:8240,total=2*(leg+pi*r);
  float s=phase(t*shipSpeed(j)+total*(j-(inner?20:26))/6,total),sign=1;
  if(s>=total*.5f){s-=total*.5f;sign=-1;}
  float a=(s-leg)/r;
  V p=s<leg?V{s-leg*.5f,0,-r}:V{leg*.5f+r*sinf(a),0,-r*cosf(a)};
  V f=s<leg?V{1,0,0}:V{cosf(a),0,sinf(a)};
  q={p*sign+V{0,0,inner?3820.f:4190.f},f*sign};
 }
 q.p.y=-1.19f+.06f*sinf(t*1.3f+j);
 return q;
}
}
