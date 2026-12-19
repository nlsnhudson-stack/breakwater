// Only the player can skip the wait, on a second explicit use of the
// same platform. The other four services and the simulation keep time.
namespace Routes=HighStreet::Haven::Lines;
static float timetable[Routes::trains];
struct Ride {
 int route,door;
 bool requested;
 V eye;
};
static Ride rider;
static int waiting,callStop;
static double callUntil;
static void reset(){
 rider={};waiting=callStop=0;callUntil=0;
 for(auto& t:timetable)t=0;
}
static Routes::Run service(int route){
 return Routes::train(route,simTick/60.f+timetable[route]);
}
static float doorAt(int door){return (door/2-1)*16.25f+(door%2?4.2f:-4.2f);}
static V edge(int route,int stop,float along,float across){
 V p=Routes::point(route,float(stop),along);
 V f=Routes::point(route,float(stop),along+1)-p;
 return merseyOrigin+p+V{-f.z,0,f.x}*(across*Routes::side(route));
}
static bool landing(int route,int stop,int door,V& foot){
 float h=route==8?.644f:Routes::central(route)&&stop==0?.423f:.474f;
 foot=edge(route,stop,doorAt(door),3.09f);
 float y=floorY(foot+V{0,h+.08f,0},.17f);
 if(ab(y-foot.y-h)>.055f)return false;
 foot.y=y;
 return !overlap(foot+V{0,.927f,0},{.31f,.886f,.31f});
}
static int doors(const Routes::Run& run){
 if(!run.open||!Phys::pieces)return 0;
 int blocked=0;V foot;
 for(int i=0;i<6;i++)if(!landing(run.route,run.stop,i,foot))blocked|=1<<i;
 return blocked;
}
static void aboard(const Routes::Run& run){
 // Stand clear of both moving door leaves and the fixed passenger seats.
 rider.eye=merseyOrigin+run.at(doorAt(rider.door))+V{0,2.125f,0};
 user.eye=rider.eye;
}
static void itinerary(const char* action,int route,int stop,const char* instructions){
 char text[156];
 sprintf(text,"%s%s   /   %s",action,Routes::station(route,stop),instructions);
 notice(text);
}
static float waitFor(int route,int stop){
 auto run=service(route);
 if(run.stop==stop&&run.elapsed<.5f)return 1-run.elapsed;
 float h=Routes::headway(route),wait=h-run.elapsed;
 int s=run.next,dir=run.next-run.stop,last=Routes::stops(route)-1;
 while(s!=stop){
  if(s==last||!s)dir=-dir;
  s+=dir;wait+=h;
 }
 return wait+1;
}
static bool board(int route,int stop,int door){
 auto run=service(route);
 if(run.stop!=stop||run.open<.72f){
  float wait=waitFor(route,stop);
  if(waiting!=route||callStop!=stop||now()>callUntil){
   waiting=route;callStop=stop;callUntil=now()+5;
   char text[120];
   sprintf(text,"%s   /   Train in %d s   /   G or Triangle again to skip wait",Routes::station(route,stop),int(wait));
   notice(text);return true;
  }
  timetable[route]+=wait;
  run=service(route);
 }
 waiting=0;V foot;
 if(!landing(route,stop,door,foot)){
  notice("Platform obstructed   /   Try another door");return true;
 }
 rider={route,door,false,{}};
 user.mode=0;third06[0]=false;user.v=user.vy=user.pitch=0;user.grounded=false;
 user.yaw=route==8?-1.57f:route==9?1.57f:route==12?-1.57f:route==10?0.f:3.14159f;
 aboard(run);
 itinerary("Next stop   ",route,run.next,"G or Triangle to leave");
 return true;
}
static void leave(const Routes::Run& run){
 for(int k=0;k<6;k++){
  V foot;
  if(!landing(run.route,run.stop,(k+rider.door)%6,foot))continue;
  user.eye=foot+V{0,1.692f,0};user.mode=1;user.grounded=true;user.v=user.vy=user.pitch=0;
  rider={};itinerary("",run.route,run.stop,"G or Triangle to board");return;
 }
 rider.requested=false;
 notice("Platform damaged   /   Stay aboard or F for free flight");
}
static void rideTick(){
 // Several fixed steps can run after the frame's input sample. Keep the
 // eye in the same doorway, and never pull a teleported user back aboard.
 if(!rider.route)return;
 if(user.mode||len(user.eye-rider.eye)>.05f){rider={};return;}
 auto run=service(rider.route);
 if(rider.requested&&run.open>.72f)leave(run);
 else aboard(run);
}
static bool rideInput(float dt){
 if(rider.route&&(user.mode||len(user.eye-rider.eye)>.05f))rider={};
 bool use=pressed['G']||tap(32768);
 if(!rider.route){
  if(!use||user.mode!=1||serviceBusy()||pause||help)return false;
  for(int i=8;i<Routes::trains;i++)for(int k=0;k<Routes::stops(i);k++){
   V centre=edge(i,k,0,3.98f),delta=user.eye-centre;
   if(ab(delta.y-2.2f)>.6f)continue;
   V f=edge(i,k,1,3.98f)-centre;
   float along=dot(delta,f),across=dot(delta,{-f.z,0,f.x});
   if(ab(along)>25||ab(across)>2.27f)continue;
   int door=0;
   for(int j=1;j<6;j++)if(ab(along-doorAt(j))<ab(along-doorAt(door)))door=j;
   return board(i,k,door);
  }
  return false;
 }
 if(pressed['F']||exitPad06()){rider={};notice("Free flight");return true;}
 auto run=service(rider.route);
 if((use||rider.requested)&&run.open>.72f){leave(run);return true;}
 if(use){
  rider.requested=!rider.requested;
  if(rider.requested)itinerary("Stopping at   ",run.route,run.next,"G or Triangle to cancel");
  else notice("Stop request cancelled");
 }
 user.yaw+=dragX*.0036f*sensitivity+dt*(2.f*(!split)*(keys[39]-keys[37])+2.68f*axisPad(pad.rx));
 float look=-dragY*.0036f*sensitivity+dt*2.68f*axisPad(pad.ry);
 user.pitch=clamp(user.pitch+look*(invertLook?-1.f:1.f)+dt*1.67f*(!split)*(keys[38]-keys[40]),-1.53f,1.53f);
 aboard(run);
 return true;
}
