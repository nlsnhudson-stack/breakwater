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
// Closed lanes avoid teleporting across the shoreline. The inner launch
// pool ends short of the low road bridges. Larger ferries turn offshore,
// beyond the arcade, moored freighter and lighthouse.
static int vessel(int slot){
 // Keep the launches in the inner pool and mix ferries, trawlers and
 // motorboats offshore. Each reference is a different authored vessel.
 constexpr int ships[]={0,1,2,3,4,5,6,7,22,35,29,23,40,43,24,34,37,38,47,49,42,45,50,51,52,53,54,55,56,57,58,59};
 return ships[slot];
}
struct Sailing {V p,dir;};
static Sailing ship(int j,float t){
 bool riverBoat=j<8,near=j<20;
 float r=riverBoat?26:near?130:168,leg=riverBoat?326:near?5620:8240;
 float speed=riverBoat?4:near?8:10;
 int n=riverBoat?8:12,slot=riverBoat?j:near?j-8:j-20;
 float total=2*(leg+pi*r);
 float s=phase(speed*t+total*slot/n,total),sign=1;
 if(s>=total*.5f){s-=total*.5f;sign=-1;}
 float a=(s-leg)/r;
 V p=s<leg?V{s-leg*.5f,0,-r}:V{leg*.5f+r*sinf(a),0,-r*cosf(a)};
 V f=s<leg?V{1,0,0}:V{cosf(a),0,sinf(a)};
 if(riverBoat){p={-p.z,0,p.x};f={-f.z,0,f.x};}
 return {p*sign+V{0,-1.19f+.06f*sinf(t*1.3f+j),riverBoat?3134.f:near?3820.f:4340.f},f*sign};
}
}
