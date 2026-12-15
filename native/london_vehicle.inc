// London uses the actor the player is standing beside. A hidden, parked
// actor with stride -1 owns the steering pose until its driver gets out.
static void londonCarSeeds(){
 using namespace Actors;
 for(int j=0;j<fixtureCount;j++){
  V p,f;int kind;U rgb;
  if(LondonParked::driverData(j,p,f,kind,rgb))seeds[reserveStart()+j]={0,U(kind),rgb,U(j)*2654435761u,0};
 }
 static_assert(Road::choices==reserveCars-fixtureCount);
 for(int j=0;j<Road::choices;j++){
  auto& spec=Road::spec(j);
  seeds[reserveStart()+fixtureCount+j]={0,spec.mesh,spec.rgb,~0u,0};
 }
}
static int londonChoice(U mesh){
 for(int k=0;k<Road::choices;k++)if(Road::spec(k).mesh==mesh)return k;
 return -1;
}
static int londonNearCar(){
 using namespace Actors;
 int picked=-1;float best=2.2f;
 for(int i=0;i<Passage::berth;i++){
  auto& a=states[i];V delta=user.eye-a.p;
  if(a.hidden||dents[i].disabled||ab(a.speed)>3||sq(delta)>100||delta.y<-.15f||delta.y>3.1f)continue;
  if(londonChoice(seeds[i].kind)<0||sq(a.dir)<.8f)continue;
  auto& t=Coach::Street::plan(seeds[i].kind);
  V right={-a.dir.z,0,a.dir.x};
  float x=clamp(dot(delta,a.dir),-t.l,t.l),z=clamp(dot(delta,right),-t.w,t.w);
  V q=a.p+a.dir*x+right*z+V{0,clamp(delta.y,.25f,t.roof),0};
  float distance=len(user.eye-q);if(distance>=best)continue;
  V sight=a.p+a.dir*x+V{0,mn(1.3f,t.roof*.8f),0}-user.eye,normal;
  float range=len(sight)-.03f;
  if(range>0&&ray(user.eye,norm(sight),range,normal)!=-1)continue;
  picked=i;best=distance;
 }
 int row=LondonParked::findDriver(user.eye,best);
 return row>=0?reserveStart()+row:picked;
}
static bool londonCarInRange(){return londonNearCar()>=0;}
void londonClaimSandbox(){
 if(streetMode||user.mode!=2||U(motorChoice)>=Road::choices)return;
 int slot=Actors::reserveStart()+Actors::fixtureCount+motorChoice;
 Actors::states[slot]=Actors::dormantCar();Actors::dents[slot]={};
}
void londonParkCar(){
 using namespace Actors;
 if(streetMode||user.mode!=2)return;
 int i=londonDriver;
 // An explicit sandbox selection (or Park drive start) also gets a space
 // on exit. Reusing the selection moves its own slot, never a traffic car.
 if(i<0&&U(motorChoice)<Road::choices)i=reserveStart()+fixtureCount+motorChoice;
 if(i<0)return;
 auto& a=states[i];a={};a.sign=1;a.parked=true;a.stamp=clockTime;
 a.dir=forward(user.yaw);a.p=user.eye-V{0,1.132f,0};
 if(wheelState.panel.missing&0xf00000u)a.p.y-=parkRide06(seeds[i].kind,wheelState.panel.missing).drop;
 dents[i]=wheelState.panel;dents[i].check=true;
 londonDriver=-1;passengerCar=carCab06=false;
}
static bool londonVehicleToggle(bool announce=true){
 using namespace Actors;
 if(user.mode==2){
  V f=forward(user.yaw),r={-f.z,0,f.x};
  auto& spec=Coach::Street::plan(Road::spec(motorChoice).mesh);
  for(int k=0;k<12;k++){
   float side=k%2?-1.f:1.f;
   V q=user.eye+(k>=10?f*((spec.l+.64f)*side):r*((spec.w+.60f)*side)+f*(k<2?0.f:((k/2)%2?-1.f:1.f)*(.85f*(1+(k-2)/4))));
   float y=level(q+V{0,.22f,0},2.65f);
   if(y<q.y-2.38f||y>q.y-.37f)continue;
   V body={q.x,y+.91f,q.z},half={.28f,.86f,.28f};
   if(overlap(body,half)||!Flight::trafficSpace(body,half))continue;
   londonParkCar();user={{q.x,y+1.692f,q.z},user.yaw,-.09f,0,0,1,true};return true;
  }
  notice("Both sides blocked    /    Move to an open space");return true;
 }
 int i=londonNearCar();
 if(i<0){if(announce)notice("Move beside a parked or slow vehicle");return false;}
 int choice=londonChoice(seeds[i].kind);if(choice<0)return false;
 auto& a=states[i];
 if(a.hidden){
  V foot,dir;int kind;U colour;int row=i-reserveStart();
  if(U(row)>=fixtureCount||!LondonParked::driverData(row,foot,dir,kind,colour)||!LondonParked::takeDriver(row))return false;
  a.p=foot;a.dir=dir;
 }
 alight();watching=passengerCar=carCab06=false;
 motorChoice=choice;motorReset();londonDriver=i;
 wheelState.panel=dents[i];
 auto ride=parkRide06(seeds[i].kind,dents[i].missing);
 user={a.p+V{0,1.132f+ride.drop,0},atan2f(a.dir.x,-a.dir.z),0,a.speed,0,2,true};
 wheelState.pitch=ride.pitch;wheelState.tyres.lean=ride.lean;
 for(int w=0;w<4;w++)wheelState.tyres.offset[w]=ride.offset[w];
 a.hidden=a.parked=true;a.sign=1;a.moving=false;a.committed=false;a.stride=-1.f;
 a.speed=a.cruise=a.dwell=0;
 notice("R2 / RT   Drive     L2 / LT   Reverse     Triangle / Y   Exit");
 return true;
}
