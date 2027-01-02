// Horses: every gait in pictures, hooves that stay where they land, speeds, a jump,
// that running into a wall breaks nothing, a headbutt that leaves a way through,
// getting on and off, and the ones in the fields. --map --map-horse
namespace HorseQA {
using namespace Live;namespace P=HorsePose;
static void shot(const char* n,V from,V at){camera=look(from,at);BellQA::frame(camera,n);}
static Horse::Nag& mine(){return Horse::nag[Horse::on[0]];}
static void go(int n,float fwd,float side=0,bool gallop=false,bool jump=false){for(int k=0;k<n;k++){travel(1.f/60,fwd,side,gallop,jump&&!k);tick();Phys::blend=1;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;}}
static void from(const char* n,float ahead,float side,float up,float aimUp=1.15f,float aimX=.1f){const auto& s=mine().s;const V f=P::flat(s.yaw),r={-f.z,0,f.x};shot(n,s.p+f*ahead+r*side+V{0,up,0},s.p+f*aimX+V{0,aimUp,0});}
static int wrong;static bool test(bool ok,const char* what){logline("HORSE %s %s",ok?"ok":"FAIL",what);wrong+=!ok;return ok;}
static void start(V p,float yaw){clearWorld();visitStreet();consume();user.mode=1;user.eye=p;user.yaw=yaw;user.pitch=0;lastFallEye06[0]=p;if(!Horse::start(0))fail("No room for the horse");third06[0]=true;}
static void run(){
 BellQA::mapStart();clearWorld();visitStreet();consume();char name[40];const V home=user.eye;
 // The longest clear run near the start: where to gallop.
 float yaw=0,best=0;V n,at=home;for(int k=0;k<96;k++){const float a=k*.13f;float d=170;ray(home-V{0,.9f,0},P::flat(a),d,n);float e=d;ray(home+V{0,.6f,0}+P::flat(a+1.57f)*.9f,P::flat(a),e,n);float g=e;ray(home+P::flat(a-1.57f)*.9f,P::flat(a),g,n);if(g>best){best=g;yaw=a;}}
 logline("HORSE run=%.0f m",best);start(at,yaw);go(30,0);
 from("stand-side",0,4.0f,1.5f);from("stand-front",3.6f,2.0f,1.7f);from("stand-back",-3.4f,-2.2f,1.9f);from("stand-face",2.2f,1.0f,2.0f,1.85f,1.1f);
 third06[0]=true;camera=getCamera();BellQA::frame(camera,"view-third");third06[0]=false;user.pitch=-.12f;go(2,0);camera=getCamera();BellQA::frame(camera,"view-first");user.pitch=-.85f;go(2,0);camera=getCamera();BellQA::frame(camera,"view-down");user.pitch=0;
 struct Pace {const char* name;float push;bool fast;int warm;float lo,hi;};static const Pace pace[]={{"walk",.5f,false,150,1.2f,2.1f},{"trot",1,false,200,3.4f,4.6f},{"canter",1,true,62,5.0f,9.0f},{"gallop",1,true,260,11.f,14.f}};
 for(auto& q:pace){
  start(at,yaw);if(!strcmp(q.name,"canter"))HorseSettings::v.gallop=7.0f;go(q.warm,q.push,0,q.fast);if(!strcmp(q.name,"canter"))go(60,q.push,0,q.fast);
  float slide=0,bad=0;V was[4];bool down[4]={};P::worst=0;int landed=0;const float period=P::cover(mine().s.speed,mine().s.gait)/mine().s.speed;const int frames=mx(8,int(period*60+.5f));int shots=0;float low=9,high=-9;
  for(int k=0;k<frames*2;k++){go(1,q.push,0,q.fast);auto& s=mine().s;for(int i=0;i<4;i++){const auto& h=s.hoof[i];if(h.down&&down[i])slide=mx(slide,len(h.at-was[i]));landed+=k&&h.down&&!down[i];down[i]=h.down;was[i]=h.at;}low=mn(low,s.bob);high=mx(high,s.bob);
   if(k<frames&&k*8/frames>=shots){sprintf(name,"%s-%d",q.name,shots++);from(name,.1f,4.4f,1.35f);}}
  from((sprintf(name,"%s-front",q.name),name),4.2f,1.9f,1.5f);from((sprintf(name,"%s-rear",q.name),name),-4.f,-2.2f,2.1f);bad=P::worst;
  logline("HORSE gait %s v=%.2f gait=%.2f period=%.2f slide=%.4f short=%.3f landed=%d bob=%.3f..%.3f",q.name,mine().s.speed,mine().s.gait,period,slide,bad,landed,low,high);
  test(mine().s.speed>q.lo&&mine().s.speed<q.hi,q.name);test(slide<.002f,"Hooves stay where they land");test(landed>=7&&landed<=10,"Four footfalls a stride");HorseSettings::v.gallop=12.5f;
 }
 // A jump at the gallop.
 start(at,yaw);go(110,1,0,true);{const float y=mine().s.p.y;float top=0;int air=0;go(1,1,0,true,true);for(int k=0;k<70;k++){if(k%7==0&&k<56){sprintf(name,"jump-%d",k/7);from(name,.1f,5.0f,1.5f,1.5f);}go(1,1,0,true);top=mx(top,mine().s.p.y-y);air+=mine().s.air;}logline("HORSE jump top=%.2f ticks=%d",top,air);test(top>1.1f&&top<1.6f&&!mine().s.air,"A jump goes up and comes down");}
 // Turning on the spot and while moving.
 start(at,yaw);go(40,.5f);const float y0=mine().s.yaw;go(80,.4f,1);from("turn",3.5f,2.4f,1.9f);test(ab(P::turnTo(y0,mine().s.yaw))>.8f,"It turns");
 // A wall. Ride at it flat out: nothing breaks. Then the headbutt.
 {float d=0;V wall,way,hit;bool got=false;for(int k=0;k<400&&!got;k++){const float a=k*.37f;const V q=home+P::flat(a)*(4+k*.13f);if(Horse::groundAt(q-V{0,1.68f,0})<-900)continue;for(int j=0;j<8&&!got;j++){const V f=P::flat(j*.785f);bool flat_=true;float near=0;for(int i=-2;i<3&&flat_;i++)for(float y=-.9f;y<1.3f;y+=.5f){float e=22;const V r={-f.z,0,f.x};const int row=ray(q+V{0,y,0}+r*(i*.35f),f,e,n);if(row<0||ab(dot(n,f))<.97f||(boxes[row].flags&255u)==4){flat_=false;break;}if(!near)near=e;if(ab(e-near)>.12f)flat_=false;}
    if(flat_&&near>12&&near<21){float back=6;const int b=ray(q+f*(near+1.0f)+V{0,-.5f,0},f,back,n);if(back>4.5f){got=true;wall=q+f*near;way=f;d=near;(void)b;}}}}
  if(test(got,"Found a wall with a room behind it")){const float face_=atan2f(way.x,-way.z);start(wall-way*12.f,face_);const int edits=numEdits;const V s0=mine().s.p;go(220,1,0,true);const float gap=dot(wall-mine().s.p,way);logline("HORSE wall gone=%.1f gap=%.2f edits=%d speed=%.1f",dot(mine().s.p-s0,way),gap,numEdits-edits,mine().s.speed);
  test(numEdits==edits&&gap>.3f,"Running into a wall breaks nothing and stops");from("wall-stop",-2.2f,4.0f,2.0f);
  go(20,0);Horse::butt(0);for(int k=0;k<38;k++){go(1,0);if(k%5==0){sprintf(name,"butt-%d",k/5);from(name,-.3f,4.2f,1.7f);}}test(Horse::holes==1,"The headbutt makes a hole");go(70,0);
  {const auto& s=mine().s;const V keep=s.p;shot("hole",wall-way*6.5f+V{0,.1f,0}+V{-way.z,0,way.x}*1.5f,wall);(void)keep;}
  const V p0=mine().s.p;go(200,.5f);const float through=dot(mine().s.p-wall,way);logline("HORSE through=%.2f moved=%.2f butts=%d",through,len(mine().s.p-p0),Horse::butts);from("through",-4.5f,1.2f,2.2f);if(through<=1){const auto& s=mine().s;const V f=P::flat(s.yaw);const V q=s.p+f*.12f;logline("HORSE stuck mask=%x now=%x yaw=%.2f under y=%.2f sheer=%d",Horse::touching(q,s.yaw,s.p,false,true),Horse::touching(s.p,s.yaw,s.p,false,true),s.yaw,Horse::under(q,s.yaw).y-s.p.y,Horse::under(q,s.yaw).sheer);
    const V mid=q+f*.66f+V{0,1.0f,0};query(mid,{.3f,.5f,.3f},[&](int i){const auto& b=boxes[i];if(!Terrain::ignore(i))logline("HORSE box %d at %.2f %.2f size %.2f %.2f %.2f mat %d fwd %.2f",i,b.p.y-s.p.y,dot(b.p-s.p,V{-f.z,0,f.x}),b.s.x,b.s.y,b.s.z,b.flags&255,dot(b.p-s.p,f));});for(int j=0;j<Phys::bodies.n;j++){auto& b=Phys::bodies[j];const V d=b.p-mid;if(ab(d.x)<b.ext.x+.3f&&ab(d.y)<b.ext.y+.5f&&ab(d.z)<b.ext.z+.3f)logline("HORSE body %d pinned=%d core=%d mass=%.2f ext %.2f %.2f %.2f at %.2f %.2f %.2f",j,b.pinned,b.core,b.mass,b.ext.x,b.ext.y,b.ext.z,d.x,d.y,d.z);}logline("HORSE loose=%d",Phys::overlap(mid,{.3f,.5f,.3f},Phys::Standing));}
   test(through>1.0f,"Horse and rider fit through the hole");}}
 // On and off.
 start(home,yaw);go(20,0);streetVehicleToggle();test(Horse::on[0]<0&&user.mode==1,"Gets off");go(50,0);{const auto& h=Horse::nag[Horse::count-1];const V f=P::flat(h.s.yaw),r={-f.z,0,f.x};shot("off",h.s.p+f*2.5f+r*4.f+V{0,1.8f,0},h.s.p+V{0,1.1f,0});}
 streetVehicleToggle();test(Horse::on[0]>=0,"Gets back on");for(int k=0;k<4;k++){go(9,0);sprintf(name,"mount-%d",k);from(name,1.0f,-4.f,1.7f);}go(30,0);
 // The fields.
 clearWorld();visitStreet();consume();Horse::find();test(Horse::count>=40,"Horses in the fields");int field=0;for(int i=0,done=0;i<Horse::count&&done<3;i+=23,++done){auto& h=Horse::nag[i];user.mode=0;user.eye=h.home+V{6,3,6};for(int k=0;k<400;k++){tick();eventCount=0;}Phys::blend=1;sprintf(name,"field-%d",done);const V p=h.s.p;shot(name,p+V{4.5f,1.9f,4.2f},p+V{0,.9f,0});field+=Horse::drawn;logline("HORSE field %d at %.0f %.0f mode=%d drawn=%d",i,p.x-streetOrigin.x,p.z-streetOrigin.z,h.mode,Horse::drawn);}test(field>2,"Field horses are drawn");
 // A car coming up behind waits for the horse, and goes on when it has gone.
 start(home,yaw);go(60,0);{namespace A=Actors;int car=-1,seen_=0,moving_=0;float best=1e9f;for(int w=0;w<600&&car<0;w+=60){go(60,0);for(int i=0;i<Cars06::merseySlots;i++){auto& a=A::states[A::nRoad+i];const float q=A::sq(a.p-user.eye);seen_+=!a.hidden;moving_+=!a.hidden&&a.speed>3;if(a.hidden||a.speed<3||q>best)continue;best=q;car=A::nRoad+i;}logline("HORSE road cars=%d moving=%d",seen_,moving_);}
  test(car>=0,"A car to ride in front of");if(car>=0){auto& a=A::states[car];auto& h=Horse::nag[Horse::on[0]];const V at=a.p+a.dir*17.f;h.s.p=at;h.s.yaw=atan2f(a.dir.x,-a.dir.z);h.s.speed=0;P::setDown(h.s);user.yaw=h.s.yaw;user.eye=at+V{0,2.4f,0};float near=1e9f;
   for(int k=0;k<240;k++){go(1,0);const float l=len(a.p-h.s.p);near=mn(near,l);if(k==150)from("behind",2.f,7.f,2.6f);}logline("HORSE road car=%d near=%.2f speed=%.2f",car,near,a.speed);test(near>2.6f&&a.speed<.5f,"A car stops behind the horse");}}
 clearWorld();visitStreet();consume();Horse::find();{auto& h=Horse::nag[0];user.eye=h.s.p+V{1.2f,1.69f,0};user.mode=1;Horse::toggle(0);test(Horse::riding(0),"A field horse can be ridden");go(100,0);from("bare-rider",1.5f,3.6f,1.9f);go(160,1,0,true);from("bare-gallop",.2f,4.6f,1.5f);}
 if(wrong)fail("Horse");logline("MAP HORSE PASS");
}
}
