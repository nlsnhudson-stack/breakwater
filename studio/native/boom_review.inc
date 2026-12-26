// One rocket into each kind of thing on the map, photographed and timed, so the
// size, the look, the damage and the cost can be laid side by side.
namespace ArsenalQA {
static void boom(const char* name,V at,V dir,float away,float r,int from){
 Camera c;{V side=norm(cross(dir,V{0,1,0}));const V mid=at+V{0,.8f,0};V to=norm(-dir*.75f+side*.66f+V{0,.28f,0});V n;float d=away;ray(mid,to,d,n);if(d<away*.7f){to=norm(-dir*.75f-side*.66f+V{0,.28f,0});d=away;ray(mid,to,d,n);}c=look(mid+to*mx(4.f,d-.3f),mid);c.tanHalfY=.55f;}
 user.mode=0;user.eye=c.eye;for(int i=0;i<30;i++){tick();eventCount=0;}
 const int edits=numEdits,bodies=Phys::bodies.n;int puffs=0,most=0;double worst=0,sum=0,draw=0;
 explode(at,dir,r,from);char n[40];
 for(int k=1;k<=300;k++){
  double t=now();tick();t=1000*(now()-t);sum+=t;worst=mx(float(worst),float(t));user.mode=0;user.eye=c.eye;puffs+=eventCount;most=mx(most,eventCount);
  if(k==4||k==22||k==60||k==300){sprintf(n,"%s-%d",name,k==4?0:k==22?1:k==60?2:3);snap(n,c);}else if(k<120){Phys::blend=1;double q=now();render(c,false,0,0);glFinish();draw=mx(float(draw),float(1000*(now()-q)));SwapBuffers(dc);}else Render::GPU::impacts(events,eventCount,drawTime());
  eventCount=0;
 }
 logline("BOOM %-10s r=%.1f tick mean=%.2f worst=%.2f picture worst=%.1f, puffs %d (most %d), edits %d, bodies +%d, still moving %d",name,r,sum/300,worst,draw,puffs,most,numEdits-edits,Phys::bodies.n-bodies,Phys::moving);
}
static void clean(){numEdits=0;replay=false;user.mode=0;Marine::release();clearWorld();visitStreet();consume();eventCount=0;}
static void review(){
 BellQA::mapStart();pictures=true;const float r=float(option("--blast=",35))*.1f;const int only=option("--what=",-1);const bool dark=opt("--dark");if(dark)Menu::act(Menu::NIGHT);
 const V road=streetOrigin+V{-318,0,419.3f};constexpr int cars[]={7,0,14,2,4,5,11,8};
 for(int j=0;j<8;j++)if(only<0||only==j){
  const int c=cars[j];clean();for(int i=0;i<Cars06::merseySlots;i++)Actors::states[Actors::nRoad+i].hidden=true;user.eye=road+V{0,1.7f,0};user.yaw=1.5707963f;
  if(!WorldTraffic::bring(c)){logline("BOOM no vehicle %d",c);continue;}const int id=Actors::nRoad+c;auto& a=Actors::states[id];a.p=road+V{0,a.p.y-road.y,0};a.dir={0,0,1};
  const auto& q=Coach::Street::plan(Cars06::merseyFirst+c);char n[24];sprintf(n,"boom-v%d",c);boom(n,a.p+V{-q.w-.1f,q.roof*.45f,0},{1,0,0},9+q.l*1.1f,r,0);
  auto& d=Actors::dents[id];int off=0;for(U m=d.missing;m;m&=m-1)++off;logline("BOOM   vehicle %d wear %.2f fire %.2f exploded %d, lost %d parts, moved %.1f m, turned %.2f",c,d.wear,d.fire,int(d.exploded),off,len(V{a.p.x-road.x,0,a.p.z-road.z}),a.dir.z);
 }
 if(only<0||only==8){ // A train where it stands.
  clean();if(Rail::count){const int id=Actors::nRoad+Rail::slots[0][0];auto& a=Actors::states[id];const V s{-a.dir.z,0,a.dir.x};user.eye=a.p+s*8.f+V{0,3,0};for(int i=0;i<20;i++){tick();eventCount=0;}const auto& q=Coach::Street::plan(Actors::seeds[id].kind);
   boom("boom-train",a.p+s*(q.w+.1f)+V{0,1.4f,0},-s,16,r,0);auto& d=Actors::dents[id];int off=0;for(U m=d.missing;m;m&=m-1)++off;logline("BOOM   train wear %.2f fire %.2f lost %d speed %.1f",d.wear,d.fire,off,a.speed);}
 }
 for(int j=0;j<3;j++)if(only<0||only==9+j){ // An airliner, a fighter and a small one, standing.
  clean();const int model=j==0?2:j==1?0:1;Flight::startMode=1;Flight::launch06(0,model,false);auto& a=Flight::forSeat(0);if(!a.exists)continue;Flight::startMode=2;
  const V road2=a.p;Flight::leave();for(int i=0;i<40;i++){tick();eventCount=0;}auto q=a.orient();const float w=Flight::fleet[a.model].spec.radius;char n[24];sprintf(n,"boom-p%d",j);
  if(!a.exists){logline("BOOM plane %d gone after leaving",model);continue;}
  boom(n,a.p+q.rotate({-w-.1f,0,-2}),q.rotate({1,0,0}),Flight::length(a.model)*.7f+6,r,0);logline("BOOM   plane %s impacts %d crashed %d tears %d",Flight::name(a.model),a.impacts,int(a.crashed),a.tears);(void)road2;
 }
 {bool seen[64]={};int k=12;for(int j=0;j<Marine::total();j++){const int v=Marine::vessel(j);if(!Marine::Kit::own(v)||seen[v&63])continue;seen[v&63]=true;if(only>=0&&only!=k){++k;continue;}++k;
  clean();auto& b=Marine::fleet.boats[j];user.eye=b.m.p+V{0,8,0};Marine::sync(simTick);const int t=Marine::type(j);const V f=b.m.dir,s{-f.z,0,f.x};float d=80;V n;const V from=b.m.p+s*60.f+V{0,1.2f,0};int row=Marine::trace(from,-s,d,n);if(row<0)continue;
  char name[24];sprintf(name,"boom-s%d",v&63);boom(name,from-s*(d-.05f),-s,12+Marine::Kit::length[t]*.35f,r,0);logline("BOOM   ship %s cuts %d",Marine::names[t],int(b.damage.count));}}
 if(only<0||only==30){clean();fresh(Launcher,16);const V side=norm(cross(townN,{0,1,0}));(void)side;boom("boom-house",townP+townN*.05f,-townN,17,r,0);}
 logline("BOOM done");
}
}
