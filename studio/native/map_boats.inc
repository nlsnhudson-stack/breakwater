// Inside Live::Marine. Starting at the helm of a ship drawn in Studio: which
// designs this map has, a good stretch of open water for each, and the way
// between the wheel, the deck and the quay.
namespace Boats {
static bool has(int design){for(int j=0;j<total();j++)if(vessel(j)==Kit::first+4+design)return true;return false;}
static bool offered(int design){return U(design)<U(Kit::Own::count)&&has(design);}
static const Kit::Own::Head& head(int design){return *Kit::Own::designs[design].head;}
static const char* name(int design){return head(design).name;}
// The designs keep only a name of their own, so the sort is told by its length.
static int sort(int design){float l=head(design).half;return l<6?0:l<14?1:l<20?2:l<94?3:4;}
static const char* kind(int design){static const char* const k[]={"MOTOR BOAT","TRAWLER","RIVER FERRY","CONTAINER SHIP","OCEAN LINER"};return k[sort(design)];}
static const char* about(int design){static const char* const k[]={"Light and quick, and turns in its own length.","Works the coast. Steady, with a wheelhouse up top.","Carries passengers up and down the river.","A deck stacked with boxes. Plan your turns early.","A town afloat. Slow to answer and very hard to stop."};return k[sort(design)];}
static int turnOf[capacity],turns;
// Take the one of its sort nobody will miss: not yet used, whole, far away.
// The last one steered is left where it lies while there is another.
static int pick(int design){
 int best=-1;float most=-1e9f;
 for(int j=0;j<total();j++){
  if(vessel(j)!=Kit::first+4+design||ShipGuest::driving(j)||ShipGuest::deckWalker(j))continue;
  auto& b=fleet.boats[j];float s=mn(9000.f,len(b.m.p-user.eye))-(b.freeHull?20000+turnOf[j]*100.f:0)-(b.damage.count||Hull::sunk(b.damage)?10000:0)-(j==pilot()?1e6f:0);
  if(s>most){most=s;best=j;}
 }
 return best;
}
static bool wide(V p,float r,float least){
 if(World::depthAt(p)<least)return false;
 for(int k=0;k<24;k++){float a=k*.2617994f;if(World::depthAt(p+V{sinf(a),0,cosf(a)}*(k%2?r:r*.55f))<least)return false;}
 return true;
}
// Big ships start off the port, small ones on the water nearest the town.
static V harbour(int v){
 V sum={};int n=0;const float l=Kit::length[Kit::craft(v).type];
 if(l>10)for(int j=0;j<total();j++)if(World::ships[j].route<0&&Kit::length[type(j)]>20){sum+=V{World::ships[j].x,0,World::ships[j].z};++n;}
 return streetOrigin+(n&&sort(v-Kit::first-4)!=2?sum/float(n):World::head.start);
}
static bool berth(int j,Helm::Motion& out){
 const int v=vessel(j),t=type(j);const float l=Kit::length[t],w=Kit::beam[t],need=Helm::hulls[t].draft+1.2f;const V from=harbour(v);
 for(int pass=0;pass<3;pass++){
  const float room=l*(pass==0?1.8f:pass==1?1.35f:1.1f)+9,run=l*2+(pass==0?420:pass==1?240:120),step=mx(14.f,l*.35f);
  for(float r=0;r<4600;r+=step)for(int k=0,n=1+int(r*6.2831853f/step);k<n;k++){
   const float a=k*6.2831853f/n;V p=from+V{r*sinf(a),0,r*cosf(a)};p.y=Helm::waterline();
   if(!wide(p,room,need))continue;
   bool ok=true;
   for(int i=0;ok&&i<total();i++)if(i!=j&&!wreck(i))ok=len(fleet.boats[i].m.p-p)>l+Kit::length[type(i)]+40;
   // Out of the way of whatever sails past.
   for(U i=0;ok&&pass<2&&i<World::water.points;i+=2){V d=streetOrigin+World::courses[i]-p;d.y=0;ok=dot(d,d)>(w+6)*(w+6);}
   if(!ok)continue;
   float best=0;V way={};
   for(int i=0;i<48;i++){
    V f=forward(i*.1308997f),s=Helm::right(f)*(w+4);float q=l;while(q<1600&&World::depthAt(p+f*q)>=need&&World::depthAt(p+f*q+s)>=need&&World::depthAt(p+f*q-s)>=need)q+=6;
    if(q>best){best=q;way=f;}
   }
   if(best<run)continue;
   Helm::Motion m={p,way,0,0,0,0};
   for(float q=0;ok&&q<mn(best-l,l+180);q+=mn(l,20.f)){auto c=m;c.p+=way*q;ok=Helm::clear(c,v);}
   // Room for the view from astern, and to turn either way at speed.
   if(ok&&pass<2){V n,aim=p+V{0,Kit::height[t]*.48f,0};float back=2.12f*l+14.f;const float far=back;ray(aim,norm(way*-.95f+V{0,.302f,0}),back,n);ok=back>far-.5f;}
   for(int side=-1;ok&&pass<2&&side<2;side+=2){auto c=m;for(int i=0;ok&&i<80;i++)ok=Helm::step(c,v,1,i<40?0.f:float(side),false,1,.25f).speed<=0;}
   if(ok){out=m;return true;}
  }
 }
 return false;
}
static bool start(int design){
 if(!mapMode||replay||!offered(design))return false;
 stamp=-1;sync(simTick);const int j=pick(design);Helm::Motion m;if(j<0||!berth(j,m))return false;
 if(Flight::active())Flight::leave();if(user.mode==2)streetParkCar();
 release();Swim::bath[0]={};user.mode=0;user.v=user.vy=0;
 auto& b=fleet.boats[j];if(b.damage.count)Hull::clear();
 b={};b.m=m;b.freeHull=1;sleepState[j]={};turnOf[j]=++turns;board(j);
 // The quick restart brings the same design again. The spare numbers of a
 // start on the ground say which, so the save keeps its shape.
 Flight::book.approach[0]={};Flight::book.start[0]={user,1,4,motorChoice,{0,0,float(design+1)},0};
 return true;
}
static int startedOn(const Flight::Origin& o){return mapMode&&o.valid&&o.mode==4&&!o.player.mode&&o.velocity.z>=1&&o.velocity.z<=Kit::Own::count?int(o.velocity.z)-1:-1;}
// From the deck to a quay or a bank alongside, close to where you stand.
static bool ashore(){
 int j=pilot();auto& b=fleet.boats[j];const V foot=fleet.seat.walk.foot;const V r=Helm::right(b.m.dir);
 for(int k=0;k<9;k++)for(int side=-1;side<=1;side+=2)for(int along=0;along<7;along++){
  V p=b.m.p+b.m.dir*(clamp(foot.x,-Kit::length[type(j)],Kit::length[type(j)])+(along%2?1:-1)*((along+1)/2)*2.f)+r*(side*(Kit::beam[type(j)]+1+k*.56f));
  float y=level(p+V{0,4.3f,0},4);if(y<Helm::waterline()+.43f||overlap({p.x,y+.97f,p.z},{.32f,.93f,.32f}))continue;
  release();user.eye={p.x,y+1.69f,p.z};user.mode=1;user.grounded=true;notice("Ashore");return true;
 }
 return false;
}
static void takeWheel(){auto& a=fleet.seat;OnDeck::motion[0]={};a.walk={};a.offset=0;a.pitch=-.072f;follow();notice("At the wheel    /    F or Triangle to walk about");}
static void leaveWheel(){
 int j=pilot();Walker w={};
 if(bridgeLanding(j,w)||recoverFooting(j,w)){w.yaw=0;w.pitch=-.12f;fleet.seat.walk=w;throttle=rudder=0;brake=false;follow();notice("On deck    /    F or Triangle by the wheel to steer");}
 else if(!Swim::overboard(j))depart(true);
}
// F, V and Triangle. True when one of them was pressed.
static bool swap(){
 const bool f=pressed['F'],v=pressed['V']||tap(32768);if(!f&&!v)return false;
 if(!fleet.seat.walk.deck)leaveWheel();
 else if(ShipGuest::driving(pilot())&&nearWheel(pilot(),fleet.seat.walk))notice("P2 is at the wheel");
 else if(byWheel())takeWheel();
 else if(!v||!ashore())notice("Walk to the wheel to steer    /    C or Square goes there");
 return true;
}
}
