// Hudson Land. The rides of the map turn, climb, drop and swing here. Everything that
// stands still is ordinary map blocks (studio/rides.mjs) and breaks like any other; the
// moving parts come from map-park.bin beside the map (studio/parkpack.mjs). A piece of
// track whose blocks are gone holds no train: what runs on to it flies off, with the
// people in it. People are in park_people.inc, pictures in park_draw.inc.
namespace Park {
namespace F=Figures;namespace C=Crowd;
enum Type:int {None,Comet,Wheel,Ship,Gallopers,Chairs,Tower,Waltzer,Dodgems};
enum Phase:int {Load,Run,Unload};
struct RideRow {int type,turn;float x,y,z,r,hub;int cars,group,groups,seat,seats,point,queue;float high,zf;int cell,cells;float pace;};
struct GroupRow {int frame,arg,car,needs,shape,shapes;V c,h;};
struct ShapeRow {V a,b;float w,d;U c,mat;int kind;};
struct SeatRow {V p;int face,pose;};
struct RodRow {V a,b;float w,d;U c,mat;int cell,fine;};
struct CellRow {V p;float s;};
struct LineRow {V p,up;};
struct NodeRow {float x,z;};struct GateRow {float x,y,z;int turn;};
struct LinkRow {int a,b;};struct SpotRow {float x,z,a;int k;};
struct Frame {V p,x,y,z;V at(V q)const{return p+x*q.x+y*q.y+z*q.z;}V turn(V q)const{return x*q.x+y*q.y+z*q.z;}V back(V q)const{return {dot(x,q),dot(y,q),dot(z,q)};}};
struct Way {Frame f;float open,hurt;U until;bool gone;}; // the emergency gates
struct Pose {float yaw,tilt;U pitch;};
constexpr int mostRides=16,mostCars=160,mostSeats=420,mostNodes=200,mostGates=12;
struct Car {Frame now,was;V v,q,u,vWas;float a,b,c,age;int body;bool off;};
struct Group {bool gone;float hurt;};
struct Seat {U who,since;B how;float blend;V from,face;F::Look look;}; // 0 empty, 1 taken, 2 kept for somebody, 3 a player, 4 getting off
struct Train {float s,v;bool running;int phase;float t;};
struct Ride {const RideRow* d;Frame base,now,was;int car0,seat0,phase,stop,line,sent;float t,angle,rate,want,swing,pace_,high,vy,lift,lean,long_,hold;bool closed,fallen;V middle;float reach;U checked;};
static RideRow* rows_;static GroupRow* groupRows;static ShapeRow* shapeRows;static SeatRow* seatRows;static V* pointRows;static RodRow* rodRows;static CellRow* cellRows;static LineRow* lineRows;static NodeRow* nodeRows;static LinkRow* linkRows;static SpotRow* spotRows;static GateRow* gateRows;static Way gate_[mostGates];static int gates,opened;static char (*titles)[24];
static U sizes[16];static float lineStep;static bool found,there,awake_;
static Ride ride[mostRides];static int rides;static Car car[mostCars];static int cars;static Seat seat[mostSeats];static int seats;static Group* group;static int* cellHome;static B* cellGone;static int* cellBody;static Pose* rodPose;static int* lineCell;
static Train train[2];static float lapLong,stopAt,holdAt,liftEnd,brakeAt,leaveAt;
static int on[2]={-1,-1};static V parkMid;static float parkReach;
static int flown,thrown_,broke; // for the checks
static V low_,high_;static int shown,pieces_; // drawn this frame
static float soft(float a,float b,float x){x=clamp((x-a)/(b-a),0,1);return x*x*(3-2*x);}
static float chase(float a,float b,float d){return a<b?mn(b,a+d):mx(b,a-d);}
static Frame spunZ(const Frame& f,float a){const float c=cosf(a),s=sinf(a);return {f.p,f.x*c+f.y*s,f.y*c-f.x*s,f.z};}
static Frame spunY(const Frame& f,float a){const float c=cosf(a),s=sinf(a);return {f.p,f.x*c-f.z*s,f.y,f.x*s+f.z*c};}
static Frame between(const Frame& a,const Frame& b,float t){if(t>=1)return b;Frame f;f.p=a.p+(b.p-a.p)*t;f.x=norm(a.x+(b.x-a.x)*t);f.y=a.y+(b.y-a.y)*t;f.z=norm(cross(f.x,f.y));f.y=cross(f.z,f.x);return f;}
static Seat& seatOf(const Ride& r,int k,int i){return seat[r.seat0+k*r.d->seats+i];}
static const SeatRow& place_(const Ride& r,int i){return seatRows[r.d->seat+i];}
static V faceOf(const Frame& f,int face){return face==0?f.x:face==1?-f.x:face==2?f.z:-f.z;}
// ---- Reading it in -----------------------------------------------------------------------
static bool near_(V p,float r){return there&&p.x>low_.x-r&&p.x<high_.x+r&&p.z>low_.z-r&&p.z<high_.z+r&&p.y<high_.y+r;}
template<class T> static bool table(H f,T*& to,U n){to=make<T>(n+1);return !n||get(f,to,n*U(sizeof(T)));}
static void blank();static bool paradeTables(H f);namespace Parade {static void blank();static void struck(V p,float reach,bool blast,V v);static bool overlap(V p,V half);static bool ray(V o,V d,float& dist,V& n);}
static Pose posed(V x,V y,V z){auto a=Sleigh::Art::angles(x,y,z);return {a.yaw,a.tilt,a.pitch};}
static Pose rodWay(V d){const V x=norm(d),z=norm(cross(x,ab(x.y)>.96f?V{0,0,1}:V{0,1,0}));return posed(x,cross(z,x),z);}
static void find(){
 if(found)return;found=true;H f=openf("map-park.bin");if(!valid(f))return;
 U head[4];bool ok=get(f,head,16)&&head[0]==0x4b524150u&&head[1]==3&&head[2]==16&&get(f,sizes,64);memcpy(&lineStep,&head[3],4);
 ok=ok&&sizes[0]<=mostRides&&sizes[8]<=mostNodes&&table(f,rows_,sizes[0])&&table(f,groupRows,sizes[1])&&table(f,shapeRows,sizes[2])&&table(f,seatRows,sizes[3])&&table(f,pointRows,sizes[4])&&table(f,rodRows,sizes[5])&&table(f,cellRows,sizes[6])&&table(f,lineRows,sizes[7])&&table(f,nodeRows,sizes[8])&&table(f,linkRows,sizes[9])&&table(f,spotRows,sizes[10])&&sizes[11]<=mostGates&&table(f,gateRows,sizes[11])&&paradeTables(f);
 if(ok){titles=(char(*)[24])make<B>(24*(sizes[0]+1));ok=get(f,titles,24*sizes[0]);}closef(f);if(!ok||!sizes[0]){logline("PARK unreadable");return;}
 rides=int(sizes[0]);const V o=streetOrigin;for(U i=0;i<sizes[4];i++)pointRows[i]+=o;for(U i=0;i<sizes[5];i++){rodRows[i].a+=o;rodRows[i].b+=o;}for(U i=0;i<sizes[6];i++)cellRows[i].p+=o;for(U i=0;i<sizes[7];i++)lineRows[i].p+=o;for(U i=0;i<sizes[8];i++){nodeRows[i].x+=o.x;nodeRows[i].z+=o.z;}for(U i=0;i<sizes[10];i++){spotRows[i].x+=o.x;spotRows[i].z+=o.z;}
 group=make<Group>(sizes[1]+1);cellHome=make<int>(sizes[6]+1);cellGone=make<B>(sizes[6]+1);cellBody=make<int>(sizes[6]+1);rodPose=make<Pose>(sizes[5]+1);lineCell=make<int>(sizes[7]+1);
 for(U i=0;i<sizes[5];i++)rodPose[i]=rodWay(rodRows[i].b-rodRows[i].a);
 // Which block of the map each length of tube stands for: the one its middle is in.
 int lost=0;for(U i=0;i<sizes[6];i++){cellHome[i]=-1;float best=1e9f;const V p=cellRows[i].p;query(p,{.02f,.02f,.02f},[&](int k){const auto& b=boxes[k];if(b.group/100<=95000)return;const V d=b.p-p;if(ab(d.x)>b.s.x*.5f+.02f||ab(d.y)>b.s.y*.5f+.02f||ab(d.z)>b.s.z*.5f+.02f)return;const float v=b.s.x*b.s.y*b.s.z;if(v<best){best=v;cellHome[i]=k;}});lost+=cellHome[i]<0;}
 for(U j=0;j<sizes[7];j++){lineCell[j]=-1;float best=1e9f;const float s=j*lineStep,L=sizes[7]*lineStep;for(U i=0;i<sizes[6];i++)if(cellRows[i].s>=0){float d=ab(cellRows[i].s-s);d=mn(d,ab(d-L));if(d<best){best=d;lineCell[j]=int(i);}}}
 // Shapes with no size given for the whole: work out the box round them.
 for(U g=0;g<sizes[1];g++){auto& a=groupRows[g];if(a.h.x>0)continue;V lo{1e9f,1e9f,1e9f},hi=-lo;for(int i=0;i<a.shapes;i++){auto& q=shapeRows[a.shape+i];const V p=q.kind?Phys::least(q.a,q.b):q.a-q.b,w=q.kind?Phys::most(q.a,q.b):q.a+q.b;lo=Phys::least(lo,p);hi=Phys::most(hi,w);}a.c=(lo+hi)*.5f;a.h=(hi-lo)*.5f;}
 low_={1e9f,0,1e9f};high_={-1e9f,0,-1e9f};
 for(int i=0;i<rides;i++){auto& r=ride[i];r.d=&rows_[i];auto& d=*r.d;const U t=U(d.turn)&3u;r.base={o+V{d.x,d.y,d.z},World::turned({1,0,0},t),{0,1,0},World::turned({0,0,1},t)};r.car0=cars;r.seat0=seats;cars+=d.cars;seats+=d.cars*d.seats;
  r.reach=d.type==Comet?0:d.type==Wheel?d.r+4:d.type==Tower?6:d.type==Ship?d.hub+5:13;r.middle=r.base.p+V{0,d.type==Wheel?d.hub:2,0};
  for(int k=1;k<d.queue;k++)r.long_+=len(pointRows[d.point+k]-pointRows[d.point+k-1]);if(d.type!=Comet)for(int k=0;k<2;k++){const float e=k?30.f:-30.f;low_=Phys::least(low_,r.base.p+V{e,0,e});high_=Phys::most(high_,r.base.p+V{e,d.hub+20,e});}}
 for(U i=0;i<sizes[7];i++){low_=Phys::least(low_,lineRows[i].p-V{6,0,6});high_=Phys::most(high_,lineRows[i].p+V{6,10,6});}
 gates=int(sizes[11]);for(int i=0;i<gates;i++){const auto& g=gateRows[i];const U t=U(g.turn)&3u;gate_[i].f={o+V{g.x,g.y,g.z},World::turned({1,0,0},t),{0,1,0},World::turned({0,0,1},t)};low_=Phys::least(low_,gate_[i].f.p);high_=Phys::most(high_,gate_[i].f.p);}
 for(int i=0;i<rides;i++)if(ride[i].d->type==Comet){ride[i].middle=(low_+high_)*.5f;ride[i].reach=200;}
 if(cars>mostCars||seats>mostSeats){logline("PARK too much: cars=%d seats=%d",cars,seats);rides=0;return;}
 parkMid=(low_+high_)*.5f;parkMid.y=o.y;parkReach=len(V{high_.x-low_.x,0,high_.z-low_.z})*.5f;there=true;
 logline("PARK rides=%d groups=%u cars=%d seats=%d cells=%u loose=%d",rides,sizes[1],cars,seats,sizes[6],lost);blank();
}
// ---- Where the parts are ------------------------------------------------------------------
static LineRow lineAt(float s){const int n=int(sizes[7]);float u=s/lineStep;u-=fl(u/n)*n;const int i=int(u)%n,j=(i+1)%n;const float t=u-int(u);return {lineRows[i].p+(lineRows[j].p-lineRows[i].p)*t,norm(lineRows[i].up+(lineRows[j].up-lineRows[i].up)*t)};}
static V lineDir(float s){return norm(lineAt(s+.5f).p-lineAt(s-.5f).p);}
static Frame onLine(float s){const auto a=lineAt(s);const V x=norm(lineAt(s+1).p-lineAt(s-1).p),z=norm(cross(x,a.up));const V y=cross(z,x);return {a.p+y*.28f,x,y,z};}
static bool railThere(float s){const int n=int(sizes[7]);float u=s/lineStep;u-=fl(u/n)*n;const int c=lineCell[int(u)%n];return c<0||!cellGone[c];}
static float waltz(const Ride& r,float a){return .19f*(1+sinf(3*a+r.angle))*soft(0,.4f,ab(r.rate));}
// The turning part, and a group's own frame in it.
static Frame frameOf(const Ride& r,const GroupRow& g,bool old){
 if(g.frame==2)return old?car[r.car0+g.arg].was:car[r.car0+g.arg].now;const Frame& f=old?r.was:r.now;if(g.frame==0)return f;
 const int n=r.d->type==Wheel?r.d->cars:r.d->type==Waltzer?8:12;const float a=6.2831853f*g.arg/n;if(r.d->type==Wheel)return spunZ(f,a);Frame q=spunY(f,a);if(r.d->type==Waltzer)q.p.y+=waltz(r,a);return q;
}
static void settleCars(Ride& r,bool start=false){
 auto& d=*r.d;const Frame& b=r.base;if(start){r.now=b;r.was=b;}r.was=start?r.now:r.now;
 Frame m=b;if(d.type==Wheel){m.p+=b.y*d.hub;m=spunZ(m,r.angle);}else if(d.type==Ship){m.p+=b.y*d.hub;m=spunZ(m,r.swing);}else if(d.type==Tower)m.p+=b.y*(d.high+r.high);else if(d.type==Chairs){m.p+=b.y*(d.hub-3.1f*(1-r.lift));m=spunY(m,r.angle);}else if(d.type==Gallopers||d.type==Waltzer)m=spunY(m,r.angle);
 r.now=m;if(start)r.was=m;
 for(int k=0;k<d.cars;k++){auto& c=car[r.car0+k];if(c.off)continue;Frame q=m;
  if(d.type==Comet){auto& t=train[k/4];q=onLine(t.s-1.55f-(k%4)*2.78f);}
  else if(d.type==Wheel){const float a=r.angle+6.2831853f*k/d.cars;q=b;q.p+=b.y*d.hub+b.x*(sinf(a)*d.r)-b.y*(cosf(a)*d.r);c.a+=c.b/60;c.b+=(-c.a*7.f-c.b*.7f)/60;q=spunZ(q,c.a);}
  else if(d.type==Gallopers){const float a=6.2831853f*(k>>1)/12;Frame s=spunY(m,a);const float R=k&1?5.45f:3.95f,up=r.lift;q.x=-s.z;q.y=b.y;q.z=s.x;q.p=s.p+s.x*R+b.y*(.16f+.27f*up*(1+sinf(r.angle*5.5f+k*2.4f)));}
  else if(d.type==Chairs){const float a=6.2831853f*((k>>1)/12.f)+(k&1?.131f:-.131f);Frame s=spunY(m,a);const float e=r.lean+.02f*sinf(k*3.1f+r.t*1.7f)*soft(.1f,.7f,ab(r.rate)),c0=cosf(e),s0=sinf(e);const V hang=s.p+s.x*d.r+b.y*.12f;q.y=b.y*c0-s.x*s0;q.x=-s.z;q.z=cross(q.x,q.y);q.p=hang-q.y*5.f;}
  else if(d.type==Waltzer){const float a=6.2831853f*k/8;Frame s=spunY(m,a);q=s;q.p=s.p+s.x*d.r+b.y*(.36f+waltz(r,a));q.x=-s.x;q.z=-s.z;q=spunY(q,c.a);}
  else if(d.type==Dodgems){q=b;q.p=b.at({c.q.x,d.high,c.q.z});q=spunY(q,c.a);}
  c.was=start?q:c.now;c.now=q;{const V mid{0,d.type==Ship?-7.f:d.type==Wheel?-1.f:.5f,0};c.v=start?V{}:(q.at(mid)-c.was.at(mid))*60;}if(len(c.v)>45)c.v=norm(c.v)*45;}
}
static void blank(){
 memset(group,0,sizeof(Group)*(sizes[1]+1));memset(cellGone,0,sizes[6]+1);for(U i=0;i<=sizes[6];i++)cellBody[i]=-1;memset(car,0,sizeof car);memset((void*)seat,0,sizeof seat);on[0]=on[1]=-1;awake_=false;flown=thrown_=broke=0;
 lapLong=sizes[7]*lineStep;auto at_=[&](float x){float best=1e9f;int k=0;const V o=ride[0].base.p;int c=-1;for(int i=0;i<rides;i++)if(ride[i].d->type==Comet)c=i;if(c<0)return 0.f;const auto& b=ride[c].base;(void)o;for(U i=0;i<sizes[7];i++){const V q=b.back(lineRows[i].p-b.p);if(ab(q.z)>1.6f||q.y>7)continue;const float l=ab(q.x-x);if(l<best){best=l;k=int(i);}}return k*lineStep;};
 stopAt=at_(8);leaveAt=at_(13);holdAt=at_(-6.5f);brakeAt=at_(-58);int top=0;for(U i=0;i<sizes[7];i++)if(lineRows[i].p.y>lineRows[top].p.y)top=int(i);liftEnd=top*lineStep+4;
 train[0]={stopAt,0,false,Load,6};train[1]={lapLong*.78f,19,true,Run,20};for(auto& g:gate_){g.open=g.hurt=0;g.until=0;g.gone=false;}opened=0;Parade::blank();
 for(int i=0;i<rides;i++){auto& r=ride[i];const U h=Phys::mix(i*977u+71u);r.phase=i%3==0?Load:Run;r.t=r.phase==Run?8+20*Phys::noise(h):2;r.stop=0;r.line=0;r.angle=r.rate=r.want=r.swing=r.pace_=r.high=r.vy=r.lift=r.lean=r.hold=0;r.closed=r.fallen=false;r.sent=0;r.checked=0;
  if(r.d->type==Dodgems)for(int k=0;k<r.d->cars;k++){auto& c=car[r.car0+k];c.q={-7.4f+3.7f*(k%5),0,k<5?-3.2f:1.6f};c.a=Phys::noise(h+k)*6.28f;}settleCars(r,true);}
}
static void reset(){if(there)blank();}
// ---- Coming apart ------------------------------------------------------------------------------
// A solid piece of the map at this place, or a part of one still held up.
static bool solid(V p,float e=.16f){bool got=false;query(p,{e,e,e},[&](int k){const auto& b=boxes[k];got|=!(removed[k])&&b.group/100>95000&&ab(b.p.x-p.x)<b.s.x*.5f+e&&ab(b.p.y-p.y)<b.s.y*.5f+e&&ab(b.p.z-p.z)<b.s.z*.5f+e;});
 if(!got&&Phys::pieces)Phys::near06(p,{e,e,e},[&](int i){const auto& b=Phys::bodies[i];got|=b.pinned&&b.owner>95000&&Phys::together(b.p-p,b.ext+V{e,e,e});return got;});return got;}
// Blocks in the shape of the thing, loose, going the way it was going.
static int loosen(const Frame& f,const ShapeRow* s,int n,V v,V spin,float mass){
 const int id=Phys::body(0,false);int parts=0;
 auto put=[&](V p,V h,const ShapeRow& q){if(parts>=40)return;++parts;h=Phys::most(h,{.02f,.02f,.02f});Phys::attach(id,p,h,0);Phys::parts[Phys::bodies[id].first].paint=q.c;};
 for(int i=0;i<n;i++){auto& q=s[i];if(!q.kind){put(q.a,q.b,q);continue;}const V d=q.b-q.a,m=Phys::mag(d);const float l=len(d),w=q.w*.5f;const float e=mx(m.x,mx(m.y,m.z));const int k=e>.93f*l?1:mn(4.f,1+l/.9f);for(int j=0;j<k;j++)put(q.a+d*((j+.5f)/k),m*(.5f/k)+V{w,w,q.d*.5f},q);}
 if(!parts)put({},{.05f,.05f,.05f},s[0]);Phys::seal(id);auto& b=Phys::bodies[id];b.owner=b.story=0;b.vehicle=b.chip=true;b.material=Materials::Steel;b.mass=mass;
 const Pose a=posed(f.x,f.y,f.z);b.yaw=b.oldYaw=a.yaw;b.tilt=b.oldTilt=a.tilt;b.pitch=b.oldPitch=float(short(a.pitch>>16))/8192.f;b.r=Phys::rotation(b.yaw,b.tilt,b.pitch);b.ext=b.r.extent(b.half);b.p=b.prev=f.at(b.center);b.v=v;b.spin=spin.y;b.roll=spin.z;b.spinPitch=spin.x;return id;
}
static V groupSpeed(const Ride& r,const GroupRow& g){const Frame a=frameOf(r,g,true),b=frameOf(r,g,false);V v=(b.at(g.c)-a.at(g.c))*60;return len(v)>45?norm(v)*45:v;}
static void carOff(Ride& r,int k,V v);
static void groupOff(Ride& r,int j,V push){
 auto& g=groupRows[r.d->group+j];auto& a=group[r.d->group+j];if(a.gone)return;const int index=r.d->group+j;
 if(g.car>=0){carOff(r,g.car,car[r.car0+g.car].v+push);return;}
 const Frame f=frameOf(r,g,false);const V v=groupSpeed(r,g)+push;a.gone=true;++broke;r.closed=true;const U h=Phys::mix(index*911u+simTick);auto n=[&](U k){return Phys::noise(h+k)-.5f;};
 int boxes_=0;for(int i=0;i<g.shapes;i++)boxes_+=!shapeRows[g.shape+i].kind;
 if(boxes_>=g.shapes/2)loosen(f,shapeRows+g.shape,g.shapes,v,{2*n(1),2*n(2),3*n(3)},1.6f);
 else{int made=0;for(int i=0;i<g.shapes&&made<5;i++){auto& s=shapeRows[g.shape+i];if(!s.kind||len(s.b-s.a)<.8f)continue;++made;
   // Each long tube by itself, laid along its own length.
   ShapeRow one=s;const V d=f.turn(s.b-s.a);const float l=len(d);const V x=d/l,z=norm(cross(x,ab(x.y)>.96f?V{0,0,1}:V{0,1,0}));one.kind=0;one.a={};one.b={l*.5f,s.w*.5f,s.d*.5f};loosen({f.at((s.a+s.b)*.5f),x,cross(z,x),z},&one,1,v+V{3*n(i+9),2*n(i+19),3*n(i+29)},{3*n(i+4),3*n(i+5),4*n(i+6)},.5f);}}
 Phys::updateCounts();if(!replay)Audio::cue(Audio::Bend,f.at(g.c),.8f);
 // What hung from it goes too.
 if(r.d->type==Ship){int arms=0;for(int i=0;i<4;i++)arms+=!group[r.d->group+i].gone;if(arms<3)carOff(r,0,car[r.car0].v);return;}
 for(int i=0;i<r.d->groups;i++){auto& q=groupRows[r.d->group+i];if(q.needs==j&&q.car>=0)carOff(r,q.car,car[r.car0+q.car].v);}
}
static void carOff(Ride& r,int k,V v){
 auto& c=car[r.car0+k];if(c.off)return;int first=-1,n=0;for(int i=0;i<r.d->groups;i++){auto& g=groupRows[r.d->group+i];if(g.car==k){first=g.shape;n=g.shapes;group[r.d->group+i].gone=true;}}if(first<0)return;
 const U h=Phys::mix(U(r.car0+k)*733u+simTick);const float q=len(v);const V spin=q<1?V{.4f*(Phys::noise(h)-.5f),.3f,.3f}:V{(Phys::noise(h)-.5f)*.13f*q,(Phys::noise(h+1)-.5f)*.09f*q,(Phys::noise(h+2)-.62f)*.12f*q};
 c.off=true;c.age=0;c.vWas=v;c.body=loosen(c.now,shapeRows+first,n,v,spin,r.d->type==Ship?9.f:6.5f);r.closed=true;++flown;Phys::updateCounts();if(!replay){Audio::cue(Audio::Tear,c.now.p,.9f);C::alarm(c.now.p,70,C::Collapse);}
}
// Everything that turns comes down.
static void collapse(Ride& r){if(r.fallen)return;r.fallen=r.closed=true;for(int i=0;i<r.d->groups;i++){auto& g=groupRows[r.d->group+i];if(g.car<0&&!group[r.d->group+i].gone)groupOff(r,i,{});}for(int k=0;k<r.d->cars;k++)if(r.d->type!=Dodgems&&r.d->type!=Comet)carOff(r,k,car[r.car0+k].v);if(!replay)Audio::cue(Audio::Collapse,r.middle,1);}
static float apart(const Ride& r,const GroupRow& g,V p){ // how far the nearest part of it is
 const Frame f=frameOf(r,g,false);const V q=f.back(p-f.p);const float whole=Phys::dist2(q,g.c,g.h+V{.1f,.1f,.1f});if(g.car>=0||whole>36)return __builtin_sqrtf(whole);float best=1e9f;
 for(int i=0;i<g.shapes;i++){auto& s=shapeRows[g.shape+i];float d;if(!s.kind)d=Phys::dist2(q,s.a,s.b);else{const V e=s.b-s.a;const float t=clamp(dot(q-s.a,e)/mx(1e-4f,dot(e,e)),0,1);const V o=q-s.a-e*t;d=dot(o,o);}best=mn(best,d);}return __builtin_sqrtf(best);
}
static void throwRiders(Ride& r,int k,V from,float force);
// ---- The emergency gates -----------------------------------------------------------------
// Two leaves between posts. Shut to anybody outside; whoever is frightened inside, or pushes
// from inside, gets through. +z of the frame is outside.
constexpr float leafWide=1.93f,leafHigh=2.6f;
static Frame leafOf(const Way& g,int s){const float a=(s?1.f:-1.f)*1.5f*g.open;Frame f=spunY(g.f,a);f.p=g.f.p+g.f.x*(s?1.94f:-1.94f);return f;} // hung on its post
static void leafShapes(int s,ShapeRow* out,int& n){n=0;const float e=s?-1.f:1.f;const U c=0x1f4a3d;auto b=[&](float x,float y,float w,float h,float d,U paint){out[n++]={{e*x,y,0},{w*.5f,h*.5f,d*.5f},0,0,paint,4,0};};
 b(.05f,1.35f,.09f,2.5f,.09f,c);b(1.84f,1.35f,.09f,2.5f,.09f,c);b(.95f,.16f,1.8f,.09f,.07f,c);b(.95f,2.55f,1.8f,.09f,.07f,c);b(.95f,1.1f,1.7f,.13f,.15f,0xd8322c);for(int i=1;i<6;i++)b(.05f+i*.3f,1.35f,.04f,2.4f,.04f,c);}
static void gateOff(Way& g,V push){if(g.gone)return;g.gone=true;for(int s=0;s<2;s++){ShapeRow q[12];int n;leafShapes(s,q,n);const U h=Phys::mix(simTick+s*97u);loosen(leafOf(g,s),q,n,push,{2*Phys::noise(h)-1,2*Phys::noise(h+1)-1,2*Phys::noise(h+2)-1},1.1f);}Phys::updateCounts();if(!replay)Audio::cue(Audio::Bend,g.f.p,.7f);}
static void gatesStep(){
 for(int i=0;i<gates;i++){auto& g=gate_[i];if(g.gone||C::away(g.f.p)>170)continue;
  for(int w=0;w<1+int(split);w++){const auto& u=w?guest:user;if(u.mode!=1)continue;const V q=g.f.back(u.eye-g.f.p);if(ab(q.x)<2.1f&&q.z<0&&q.z>-2.f&&ab(q.y-1.7f)<1.6f)g.until=simTick+150;}
  if((simTick+i*3)%10==0)C::around(g.f.p-g.f.z*3,9,[&](C::Soul& s){if(s.dead)return;const V q=g.f.back(s.p-g.f.p);if(q.z<0&&(s.state==C::Flee||s.fear>.25f))g.until=mx(g.until,U(simTick)+260);});
  const bool want=U(simTick)<g.until;if(want&&g.open<=0){++opened;if(!replay)Audio::cue(Audio::BearingCrack,g.f.p,.3f);}
  // Never shut on somebody in the way.
  if(!want&&g.open>=1){bool busy=false;C::around(g.f.p+g.f.z,2.4f,[&](C::Soul&){busy=true;});const V q=user.eye-g.f.p;busy|=user.mode==1&&len(V{q.x,0,q.z})<2.6f;if(busy)continue;}
  g.open=chase(g.open,want?1.f:0.f,want?1/22.f:1/70.f);
  const int post=solid(g.f.at({2.1f,1.6f,0}),.1f)+solid(g.f.at({-2.1f,1.6f,0}),.1f);if(simTick%11==0&&post<2&&near_(g.f.p,0))gateOff(g,g.f.z*.6f);}
}
static bool gateShut(V p,V half){if(!near_(p,4))return false;for(int i=0;i<gates;i++){auto& g=gate_[i];if(g.gone||g.open>.3f)continue;const V q=g.f.back(p-g.f.p);const bool flat=ab(g.f.x.x)>.5f;const float hx=flat?half.x:half.z,hz=flat?half.z:half.x;if(ab(q.x)<2+hx&&ab(q.z)<.08f+hz&&q.y-half.y<leafHigh&&q.y+half.y>.1f)return true;}return false;}
// Anything that cuts the town cuts the rides as well: see Phys::impact.
static void struck(V p,float radius,V v,int mode){
 if(!near_(p,radius+8)||replay)return;const bool blast=mode==2||radius>1.8f;for(int i=0;i<gates;i++){auto& g=gate_[i];if(g.gone)continue;const V q=g.f.back(p-g.f.p);const float d=__builtin_sqrtf(Phys::dist2(q,{0,1.3f,0},{1.95f,1.3f,.1f}));if(d>(blast?radius*1.15f:radius+.12f))continue;g.hurt+=blast?3:radius;if(g.hurt>.9f)gateOff(g,norm(v+V{0,.01f,0})*mn(9.f,2+.35f*len(v)));}const float reach=blast?radius*1.15f:radius+.12f;Parade::struck(p,reach,blast,v);
 for(int i=0;i<rides;i++){auto& r=ride[i];if(r.fallen||len(p-r.middle)>r.reach+reach+4)continue;
  for(int j=0;j<r.d->groups;j++){auto& a=group[r.d->group+j];if(a.gone)continue;auto& g=groupRows[r.d->group+j];const float d=apart(r,g,p);if(d>reach)continue;
   const float k=clamp(1.15f-d/mx(.3f,reach),.2f,1);a.hurt+=(blast?2.4f:radius)*k;const float stand=g.car>=0?(r.d->type==Ship?2.2f:1.25f):.75f;if(a.hurt<stand)continue;
   const Frame f=frameOf(r,g,false);V out=f.at(g.c)-p;out=norm(out+V{0,.6f*len(out)+.2f,0});const V push=blast?out*mn(15.f,(3+1.5f*radius)*k):norm(v)*mn(9.f,1+.3f*len(v));const int c=g.car;groupOff(r,j,push);if(c>=0&&blast&&k>.55f)throwRiders(r,c,p,8+9*k);}
  int gone=0,all=0;for(int j=0;j<r.d->groups;j++)if(groupRows[r.d->group+j].car<0){++all;gone+=group[r.d->group+j].gone;}if(r.d->type==Wheel&&gone*3>all)collapse(r);}
}
// An aeroplane through the spokes: both of them lose by it.
struct Trace {V p;Flight::Attitude q;int age,model;};static Trace trace_[2];
static void aircraft(int slot){
 auto& a=Flight::at(slot);auto& t=trace_[slot];if(!a.exists){t.age=-1;return;}const auto after=a.orient();const bool same=a.age>0&&t.age==a.age-1&&t.model==a.model;const V origin=same?t.p:a.p-a.v*(1.f/60);const auto before=same?t.q:after;t={a.p,after,a.age,a.model};
 const float size=.65f*mx(Flight::span(a.model),Flight::length(a.model))+6;if(!near_(a.p,size))return;auto& m=Flight::fleet[a.model];
 for(int i=0;i<rides;i++){auto& r=ride[i];if(r.fallen||len(a.p-r.middle)>r.reach+size)continue;
  for(int j=0;j<r.d->groups;j++){auto& g=groupRows[r.d->group+j];if(group[r.d->group+j].gone)continue;const Frame f=frameOf(r,g,false);if(len(f.at(g.c)-a.p)>size+len(g.h))continue;
   int part=-1;V at{},rel{};float bite=.3f;
   for(int k=0;k<m.n&&part<0;k++){auto& p=m.samples[k];if(a.piece[Flight::fragment(a,p)].away||Flight::cutOut(a,p))continue;const V q=Flight::probeLocal(a,p),x=origin+before.rotate(q),y=a.p+after.rotate(q);const int n=1+int(len(y-x)/.6f);for(int u=0;u<=n;u++){const V w=x+(y-x)*(float(u)/n);if(Phys::dist2(f.back(w-f.p),g.c,g.h)>p.r*p.r+.2f)continue;if(apart(r,g,w)<p.r+.15f){part=p.part;at=w;rel=(y-x)*60-groupSpeed(r,g);bite=p.r;break;}}}
   if(part<0)continue;const float speed=len(rel);const bool heavy=g.car>=0;groupOff(r,j,norm(rel)*mn(24.f,speed*.42f));if(heavy)throwRiders(r,g.car,at,speed*.5f);
   Flight::Bind use(a);Flight::Contact h={};h.point=at;h.local=after.inverse(at-a.p);h.normal=-norm(rel);h.relative=rel;h.sample=at;h.r=bite;h.incoming=speed*(heavy?.8f:.5f);h.resistance=heavy?1.3f:.9f;h.found=true;const float loss=heavy?.90f:.965f;a.v=a.v*loss;a.assist=0;++a.impacts;if(speed>9)Flight::tear(part,h,rel);if(!part&&speed>38&&!a.crashed&&heavy)Flight::crash(at,false,false);
   if(!replay)Audio::cue(Audio::PlaneCrash,at,.8f);C::alarm(at,110,C::Blast);}
  int gone=0,all=0;for(int j=0;j<r.d->groups;j++)if(groupRows[r.d->group+j].car<0){++all;gone+=group[r.d->group+j].gone;}if(r.d->type==Wheel&&gone*3>all)collapse(r);}
}
// What the blocks of the map still hold up, looked at a few times a second.
static void hold(){
 if(Phys::pieces||numEdits||(simTick&63)==0)for(U i=0;i<sizes[6];i++){const int k=cellHome[i];if(k<0)continue;const bool gone=removed[k]&&!(cellBody[i]>=0&&Phys::bodies[cellBody[i]].pinned);if(!gone){cellGone[i]=0;if(!removed[k])cellBody[i]=-1;continue;}
  if(cellBody[i]<0||(simTick+i)%24==0){int got=-1;const V p=cellRows[i].p;if(cellBody[i]>=0){const auto& b=Phys::bodies[cellBody[i]];for(int q=b.first;q>=0;q=Phys::parts[q].next)if(Phys::parts[q].src==k&&len(Phys::parts[q].at-p)<.5f)got=cellBody[i];}
   if(got<0&&(!cellGone[i]||(simTick+i)%96==0))for(int j=0;j<Phys::bodies.n&&got<0;j++){const auto& b=Phys::bodies[j];if(b.owner!=int(boxes[k].group/100))continue;for(int q=b.first;q>=0;q=Phys::parts[q].next)if(Phys::parts[q].src==k&&len(Phys::parts[q].at-p)<.5f){got=j;break;}}cellBody[i]=got;if(got>=0&&Phys::bodies[got].pinned){cellGone[i]=0;continue;}}
  if(!cellGone[i]){cellGone[i]=1;for(auto& r:ride)if(r.d&&r.d->type==Comet&&cellRows[i].s>=0&&!r.closed){r.closed=true;++broke;}}}
 if(simTick%7)return;for(int i=0;i<rides;i++){auto& r=ride[i];auto& d=*r.d;if(r.fallen)continue;const Frame& b=r.base;
  if(d.type==Wheel||d.type==Ship){if(!solid(b.at({0,d.hub,0}),.5f))collapse(r);}
  else if(d.type==Gallopers){if(!solid(b.at({0,2.6f,0}),.7f)&&!solid(b.at({0,3.8f,0}),.7f))collapse(r);}
  else if(d.type==Chairs){if(!solid(b.at({0,5.f,0}),.6f)||!solid(b.at({0,2.f,0}),.6f))collapse(r);}
  else if(d.type==Tower){const float y=d.high+r.high+1;int ok=0;for(int k=0;k<4;k++)ok+=solid(b.at({k&1?.8f:-.8f,y,k&2?.8f:-.8f}),.2f);int base_=0;for(int k=0;k<4;k++)base_+=solid(b.at({k&1?.8f:-.8f,1.4f,k&2?.8f:-.8f}),.2f);if(ok<2||base_<1)collapse(r);}}
}
// ---- In the way --------------------------------------------------------------------------------
static bool overlap(V p,V half){
 if(!near_(p,4))return false;if(gateShut(p,half)||Parade::overlap(p,half))return true;const V mine=half;for(int i=0;i<rides;i++){auto& r=ride[i];if(r.fallen)continue;if(r.d->type!=Comet&&len(V{p.x-r.middle.x,0,p.z-r.middle.z})>r.reach+3)continue;
  for(int j=0;j<r.d->groups;j++){auto& g=groupRows[r.d->group+j];if(g.car<0||group[r.d->group+j].gone)continue;const Frame& f=car[r.car0+g.car].now;const V c=f.at(g.c)-p;const float l=g.h.x+g.h.y+g.h.z;if(ab(c.x)>l+mine.x||ab(c.y)>l+mine.y||ab(c.z)>l+mine.z)continue;V n;float d;if(Phys::intersect(c,Phys::Basis{f.x,f.y,f.z},g.h,Phys::flat,mine,n,d)&&d>.001f)return true;}}
 return false;
}
// On foot: a ride car stops you, but one that has moved onto you lets you out.
static bool inWay(V p,V half){const V me=user.eye-V{0,.78f,0};if(gateShut(p,half)&&!gateShut(me,{.05f,.8f,.05f}))return true;return overlap(p,half)&&!overlap(user.eye-V{0,.78f,0},{.24f,.8f,.24f});}
static bool ray(V o,V d,float& dist,V& n){
 if(!there||(!near_(o,2)&&!near_(o+d*mn(dist,80.f),80)))return false;bool hit=Parade::ray(o,d,dist,n);
 for(int i=0;i<rides;i++){auto& r=ride[i];if(r.fallen)continue;const V m=r.middle-o;const float t=clamp(dot(m,d),0,dist);if(len(m-d*t)>r.reach)continue;
  for(int j=0;j<r.d->groups;j++){auto& g=groupRows[r.d->group+j];if(group[r.d->group+j].gone)continue;const Frame f=frameOf(r,g,false);const V c=f.at(g.c)-o;const float u=clamp(dot(c,d),0,dist),l=len(g.h);const V e=c-d*u;if(dot(e,e)>l*l)continue;const V a=f.back(o-f.p),b=f.back(d);V q;
   if(g.car>=0){if(rayBox(a,b,g.c,g.h,dist,q)){n=f.turn(q);hit=true;}}
   else for(int k=0;k<g.shapes;k++){auto& s=shapeRows[g.shape+k];if(!s.kind){if(rayBox(a,b,s.a,s.b,dist,q)){n=f.turn(q);hit=true;}}else{const V x=s.b-s.a;const float l2=len(x);const V X=x/l2,Z=norm(cross(X,ab(X.y)>.96f?V{0,0,1}:V{0,1,0})),Y=cross(Z,X),mid=(s.a+s.b)*.5f,w=a-mid;if(rayBox({dot(w,X),dot(w,Y),dot(w,Z)},{dot(b,X),dot(b,Y),dot(b,Z)},{},{l2*.5f,s.w*.5f,s.d*.5f},dist,q)){n=f.turn(X*q.x+Y*q.y+Z*q.z);hit=true;}}}}}
 return hit;
}
static int hit(V p,V d,float strength){const int was=flown+broke;float total=0;struck(p,mx(.3f,strength),d,0);for(int i=0;i<rides;i++)for(int j=0;j<ride[i].d->groups;j++)total+=group[ride[i].d->group+j].hurt>0;return flown+broke>was||total>0;}
}
