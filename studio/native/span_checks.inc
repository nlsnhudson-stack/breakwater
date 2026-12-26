// A road bridge blown from under the traffic: what is on it comes down with it,
// nobody drives on over the gap, and nothing is left hanging in the air.
namespace SpanQA {
using namespace Live;
static void run(){
 BellQA::mapStart();static const struct {const char* name;V p,dir;} spans[]={{"stone bridge",{0,4,-392},{0,0,1}},{"steel bridge",{117,5,1311},{1,0,.05f}},{"tall bridge",{-431,19,2130},{1,0,-.1f}},{"flyover",{0,6.6f,-1360},{0,0,1}}};
 int bad=0;const int only=option("--span=",-1);
 for(int n=0;n<4;n++){
  if(only>=0&&n!=only)continue;const auto& s=spans[n];
  clearWorld();user.mode=0;const V side{-s.dir.z,0,s.dir.x},mid=streetOrigin+s.p;user.eye=mid+side*45+V{0,16,0};face(user.eye,mid);
  for(int k=0;k<1500;k++){tick();eventCount=0;}
  auto near=[&](int i,float r){auto& a=Actors::states[i];V d=a.p-mid;d.y=0;return !a.hidden&&dot(d,d)<r*r;};
  int crossing=0;for(int i=Actors::nRoad;i<Actors::nRoad+Actors::streetCars;i++)crossing+=near(i,60)&&Actors::states[i].p.y>mid.y-3;
  // The player's own car stands in the middle.
  user.mode=2;user.eye=mid+V{0,1.2f,0};user.yaw=atan2f(s.dir.x,-s.dir.z);user.v=0;for(int k=0;k<20;k++){tick();travel(1.f/60,0,0,false,false);eventCount=0;}const float stood=user.eye.y;
  auto shot=[&](const char* when){if(opt("--quick"))return;char nm[80];sprintf(nm,"span-%d-%s",n,when);Phys::blend=1;Camera c=look(mid+side*52+V{0,20,0}-s.dir*18,mid);c.tanHalfY=.62f;for(int k=0;k<3;k++)BellQA::frame(c,nm);};
  shot("a");
  for(int j=-1;j<2;j++)execute({simTick,0,mid+s.dir*(j*9.f)-V{0,.6f,0},{0,-1,0},7.f},true);
  double worst=0,sum=0;
  for(int k=0;k<900;k++){const double t=now();tick();travel(1.f/60,0,0,false,false);const double ms=1000*(now()-t);worst=mx(worst,ms);sum+=ms;Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;if(k==90)shot("b");}
  logline("SPAN saves %d %d %d %d kept %d eye %.1f %.1f %.1f mode %d",Safety::saves[0],Safety::saves[1],Safety::saves[2],Safety::saves[3],Safety::kept[0],user.eye.x-mid.x,user.eye.y-mid.y,user.eye.z-mid.z,int(user.mode));
  shot("c");
  // Nobody waits in the air. A car may stand on rubble, or be afloat or under.
  int hanging=0,down=0;for(int i=Actors::nRoad;i<Actors::nRoad+Actors::streetCars;i++)if(near(i,60)){auto& a=Actors::states[i];if(WorldTraffic::onRails(i))continue;down+=a.p.y<mid.y-2.5f;
   float floor=-1e3f;for(int j=-1;j<2;j++)floor=mx(floor,level(a.p+a.dir*(j*1.2f)+V{0,.8f,0},3.2f));if(floor<a.p.y-1.1f&&a.p.y>-3.f){++hanging;logline("SPAN %s: car %d hangs at %.1f %.1f %.1f, floor %.1f, committed %d parked %d speed %.1f",s.name,i,a.p.x-streetOrigin.x,a.p.y,a.p.z-streetOrigin.z,floor,int(a.committed),int(a.parked),a.speed);}}
  const bool fell=user.eye.y<stood-1.5f;bad+=hanging+!fell;
  logline("SPAN %s: %d cars on it, %d came down, %d left hanging, the player's went from %.1f to %.1f; steps average %.1f ms, slowest %.0f ms, pieces %d %s",s.name,crossing,down,hanging,stood,user.eye.y,sum/900,worst,Phys::pieces,hanging||!fell?"FAIL":"PASS");
 }
 // The same bridges with a support blown away instead.
 for(int n=0;n<4;n++){
  if(only>=0&&n!=only)continue;const auto& s=spans[n];clearWorld();user.mode=0;const V mid=streetOrigin+s.p,side{-s.dir.z,0,s.dir.x};user.eye=mid+side*45+V{0,16,0};face(user.eye,mid);for(int k=0;k<600;k++){tick();eventCount=0;}
  namespace T=Terrain::Bridges;T::open();int b=-1,j=-1;float best=1e9f;for(int i=0;i<T::all.n;i++)for(int k=0;k<T::all[i].m;k++){const V d=T::at(T::all[i],T::all[i].holds[k].at).p-mid;if(len(d)<best){best=len(d);b=i;j=k;}}
  if(b<0){++bad;continue;}auto& h=T::all[b].holds[j];const V foot=T::at(T::all[b],h.at).p;const float y=streetOrigin.y+mx(h.low+1.5f,mn(foot.y-streetOrigin.y-2.5f,mx(.6f,.5f*(h.low+foot.y-streetOrigin.y))));
  const int came=T::came;int shots=0;double worst=0;for(;shots<12&&T::harm[T::all[b].firstHold+j]>=0;shots++){execute({simTick,0,{foot.x,y,foot.z},{0,-1,0},7.f},true);for(int k=0;k<20;k++){const double t=now();tick();worst=mx(worst,1000*(now()-t));eventCount=0;}}
  auto shot=[&](const char* when){if(opt("--quick"))return;char nm[80];sprintf(nm,"span-%d-%s",n,when);Phys::blend=1;Camera c=look(foot+side*62+V{0,14,0}-s.dir*22,foot);c.tanHalfY=.62f;for(int k=0;k<3;k++)BellQA::frame(c,nm);};
  for(int k=0;k<700;k++){const double t=now();tick();worst=mx(worst,1000*(now()-t));Render::GPU::impacts(events,eventCount,drawTime());eventCount=0;if(k==30)shot("d");}
  shot("e");const bool down=T::harm[T::all[b].firstHold+j]<0&&T::came>came;bad+=!down;logline("SPAN %s: support gone after %d charges, %d lengths came down, slowest step %.0f ms %s",s.name,shots,T::came-came,worst,down?"PASS":"FAIL");
 }
 logline("SPAN %s bad=%d",bad?"FAIL":"PASS",bad);
}
}
