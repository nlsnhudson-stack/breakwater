// The two seat slots remain stable. A replacement transfers ownership of the
// complete old airframe to a bounded pool with the same simulation and draw path.
constexpr int planes=Airline::n+2,retained=16,capacity06=planes+retained;static_assert(capacity06<=mostPlanes);
struct Origin {
 User player;int valid,mode,vehicle;
 V velocity;float bank;
};
struct FlightBook {
 Origin start[2],approach[2];
 State retired[retained];
 int count;
 int parked;User car;DriveState carState;
 B hold[capacity06][capacity06];
} book,savedBook;
void keepPassenger(){
 if(!passengerCar||book.parked)return;
 book.parked=1;book.car=user;book.carState=wheelState;
}
int totalPlanes(){return planes+book.count;}
State& at(int i){return i==0?plane:i==1?second:i<planes?Airline::live.jets[i-2]:book.retired[i-planes];}
bool extraRunway(){
 for(int i=0;i<book.count;i++)if(Airline::incoming(book.retired[i]))return true;
 return false;
}
static bool originValid(const Origin& o){
 if(!o.valid)return true;
 return o.valid==1&&U(o.mode)<=5&&U(o.vehicle)<(o.mode<4?count:Road::choiceCount())&&U(o.player.mode)<=2&&
  len(o.player.eye)<(skiptonMode?22000:merseyMode?18000:15000)&&ab(o.player.yaw)<1e6f&&ab(o.player.pitch)<2&&ab(o.bank)<8&&len(o.velocity)<780;
}
void storeGround(int who){
 User u=who?guest:user;
 book.start[who]={u,1,u.mode==2?5:4,motorChoice};
}
static void storeAir(int who,State& a){
 User u={a.p,a.yaw,a.pitch,0,0,0,bool(a.grounded)};
 bool first=!book.approach[who].valid;
 // Alongside and service intercepts are airborne even after a runway start.
 int mode=a.grounded?1:a.assist?3:startMode==0?0:2;
 book.approach[who]={u,1,mode,a.model,a.v,a.bank};
 if(!book.start[who].valid||(who&&first))book.start[who]=book.approach[who];
}
// Recovery can land outside the current traffic broad phase. Check actual
// moving bodies at the destination as well as the loaded collision map.
static bool trafficSpace(V p,V h,int ignore=-1){
 for(int i=0;i<Actors::nCars;i++){
  auto& t=Actors::states[i];if(i==ignore||t.hidden)continue;
  V d=p-t.p;
  if(ab(d.x)>h.x+60||ab(d.z)>h.z+60)continue;
  U type=Actors::seeds[i].kind;
  if(d.y<-h.y||d.y>Actors::shellHeight(type)+h.y)continue;
  float l=Actors::halfLength(type),w=Actors::halfWidth(type);
  if(ab(d.x)<h.x+l*ab(t.dir.x)+w*ab(t.dir.z)&&ab(d.z)<h.z+l*ab(t.dir.z)+w*ab(t.dir.x))return false;
 }
 return true;
}
// Check the hull envelope and the first quarter second of flight. Grounded
// starts use a wheel contact height and a runway lane, never an altitude lift.
static bool room06(const State& a,int who){
 float l=length(a.model),s=span(a.model),r=fleet[a.model].spec.radius;
 V p=a.p;auto q=a.orient();
 if(mapMode){const V c=streetOrigin+World::middle;if(p.y>1190||len(V{p.x-c.x,0,p.z-c.z})>World::reach+4000)return false;}
 else if(ab(p.x)>5800||ab(p.z-(merseyMode?merseyOrigin.z:0))>(merseyMode?4790:5800)||p.y>1190)return false;
 if(a.grounded){
  if(!Apron::inLane(p))return false;
  if(ab(runway(p,12)-(p.y-fleet[a.model].spec.height-.07f))>.16f)return false;
 }
 for(int j=0;j<totalPlanes();j++){
  auto& b=at(j);if(!b.exists)continue;
  V rel=b.p-p,dv=b.v-a.v;float t=clamp(-dot(rel,dv)/(dot(dv,dv)+.001f),0,.28f);
  if(len(rel+dv*t)<.51f*(mx(s,l)+mx(span(b.model),length(b.model)))+2)return false;
 }
 auto& other=who?user:guest;
 if(split&&!aboard(1-who)&&len(other.eye-p)<.54f*mx(s,l)+1)return false;
 for(int j=0;j<(a.grounded?1:2);j++){
  V c=p+a.v*(j*.22f);
  if(!a.grounded&&c.y<r+2.f)return false;
  V h={.51f*(ab(q.x.x)*s+ab(q.z.x)*l)+r,r*.86f,.51f*(ab(q.x.z)*s+ab(q.z.z)*l)+r};
  if(overlap(c,h)||!trafficSpace(c,h))return false;
 }
 return true;
}
static bool findRoom06(State& a,int who){
 V desired=a.p;
 for(int i=0;i<28;i++){
  a.p=desired;
  if(a.grounded)a.p.x+=i*(mx(span(a.model),length(a.model))+8);
  else if(merseyMode&&a.assist){
   // A parallel offset would line the landing up with the grass.
   float back=i*(mx(span(a.model),length(a.model))+8);
   a.p.x-=back;a.p.y+=back*.04f;
  }else if(i){
   // Alternate lateral lanes at each altitude, starting directly above.
   int col=i%3;
   a.p+=a.orient().x*((col==0?0.f:col==1?1.f:-1.f)*(span(a.model)+14.f))+V{0,(i/3)*mx(28,length(a.model)+6.f),0};
  }
  if(room06(a,who))return true;
 }
 return false;
}
