// Reuse London's walk rig. Find continuous, unobstructed lengths of actual
// footway so a newly placed shelter, hedge or cafe never clips a walk cycle.
namespace StreetLife {
struct Route {V a,b,f;int role;U seed;};
static Route routes[72];static int count;
static bool clear(V p){
 return !overlap(p+V{0,.93f,0},{.27f,.848f,.27f});
}
static void pavement(V start,V dir,int steps,U salt){
 int begin=-1;float last=0;
 for(int j=0;j<=steps;++j){
  V q=start+dir*(.3f*j);
  q.y=floorY({q.x,.49f,q.z},.53f);
  bool ok=j<steps&&q.y>.07f&&q.y<.22f&&clear(q);
  if(begin>=0&&(!ok||ab(last-q.y)>.095f||j-begin>=61)){
   if(j-begin>=19&&count<48){
    V a=start+dir*(.3f*(begin+1)),b=start+dir*(.3f*(j-2));a.y=b.y=last;
    routes[count++]={a,b,dir,0,Phys::mix(salt+j)};
   }
   begin=-1;
  }
  if(begin<0&&ok)begin=j;
  last=q.y;
 }
}
static void prepare(){
 if(count)return;
 for(int side=-1;side<=1;side+=2){
  pavement(streetOrigin+V{-58,0,side*5.637f},{1,0,0},390,side+202);
  pavement(streetOrigin+V{side*4.64f,0,-12},{0,0,-1},179,side+299);
 }
 int walkers=count;
 for(auto lot:HighStreet::lots){
  if(lot.type<HighStreet::Pub||count>=72)continue;
  auto f=HighStreet::frame(streetOrigin,lot);
  float x=0,z=0;
  switch(lot.type){
   case HighStreet::Pub:x=.29f;z=8.71f;break;
   case HighStreet::Bakery:case HighStreet::Chippy:x=1.37f;z=6.01f;break;
   case HighStreet::Market:x=2.3f;z=2.91f;break;
   case HighStreet::Cafe:x=-lot.w*.5f+2.35f;z=3.28f;break;
   case HighStreet::Library:x=-1.85f;z=6.01f;break;
   case HighStreet::Chemist:x=1.53f;z=6.56f;break;
   case HighStreet::Cinema:x=-lot.w*.5f+3.71f;z=6.7f;break;
   case HighStreet::Office:x=-.79f;z=6.03f;break;
   default:continue;
  }
  V q=f.at(x,0,z);if(!clear(q))continue;
  routes[count++]={q,q,f.at(x,0,z-1)-q,lot.type==HighStreet::Bakery?12:1,Phys::mix(lot.owner)};
 }
 logline("BELL LIFE pavement=%d staff=%d",walkers,count-walkers);
}
static void draw(){
 if(!streetView(camera.eye))return;
 prepare();
 for(int i=0;i<count;i++){
  auto& r=routes[i];Actors::State a={};
  float t=Actors::clockTime*(.95f+.43f*Phys::noise(r.seed))+37*Phys::noise(r.seed+1);
  float path=len(r.b-r.a),leg=path+2.f;float at=t-2*leg*fl(t/(2*leg));
  bool reverse=at>leg;if(reverse)at-=leg;
  float dist=clamp(at,0,path);
  V p=r.a+r.f*(reverse?path-dist:dist),v=p-camera.eye;
  if(!inView(v,2,dot(v,v)))continue;
  if(Phys::pieces&&(!clear(p)||floorY(p+V{0,.13f,0},.53f)<p.y-.15f))continue;
  if(len(p-user.eye)<.56f||len(p-camera.eye)<.49f)continue;
  float angle=atan2f(-r.f.z,r.f.x);
  if(path>0){
   angle+=reverse?3.141593f:0.f;
   angle+=3.141593f*clamp((at-path-.66f)/1.16f,0,1);
  }else angle+=.27f*sinf(1.64f*t);
  a.p=p;a.moving=at<path;a.dir={cosf(angle),0,-sinf(angle)};a.stride=dist*5.61f;
  Actors::Model m={p,a.dir,{-a.dir.z,0,a.dir.x},angle};
  Actors::walkModel(m,{0,4,0,r.seed,0},a,true,r.role);++Actors::people;
 }
}
}
