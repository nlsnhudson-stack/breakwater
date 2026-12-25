// Convert fill fractions to cubic metres before transferring water or
// computing moments. Cut placement and room capacity share the stations.
static float volume[17]={5.7f,7.6f,38,55,49,104,10800,6750,42};
constexpr float density=1.025f;
static float capacity(U type,int i){
 const auto& h=holds[type];
 return volume[type]*.5f*(endX(type,i)-startX(type,i))/(h.bow-h.aft);
}
static float contents(const Damage& d,U type){
 float sum=0;
 for(int i=0;i<bays(type);i++)sum+=capacity(type,i)*d.water[i];
 return sum;
}
static float flood(const Damage& d,U type){return clamp(contents(d,type)/volume[type],0,1);}
static float tonnes(const Damage& d,U type){return contents(d,type)*density;}
static float aboard(const Damage& d,int vessel,const Cabin::Water& w){
 U t=MarineKit::craft(vessel).type;if(!large(t))return tonnes(d,t);
 if(!d.count)return 0;
 auto& profile=MarineGeometry::profile(vessel);auto& plan=Cabin::plan(vessel);
 float result=0;
 for(int i=0;i<bays(t);i++)result+=d.water[i]*profile.hold[i].capacity;
 for(int i=0;i<plan.count;i++){
  auto r=plan.rooms[i];result+=Cabin::size(Cabin::section(d,r,r.lo.x))*mn(1.f,w.fill[i]);
  if(Cabin::bowRoom(d,plan,i,r.hi.x))result+=Cabin::size(Cabin::section(d,r,r.hi.x))*Cabin::fraction(w,d,plan,i,r.hi.x);
 }
 return result*density;
}
// Effective waterplane area per class, from the floodable plan and its
// sealed shoulders. Open launches carry less reserve than twin pontoons.
// These are game tuning factors, not real vessel stability specifications.
static float planeArea(U type){
 if(type==8&&MarineKit::custom)return waterplane;
 constexpr float section[]={.86f,.92f,.78f,.94f,.97f,1.03f,1.1f,1.04f,.98f};
 return volume[type]*section[type]/(holds[type].roof-holds[type].floor);
}
static float reserve(const Damage& d,U type){
 if(sunk(d)||parted(d))return 0;
 return clamp(1-contents(d,type)/(planeArea(type)*deck[type]),0,1);
}
// Exchange m³ through a real passage. Equal fractions in two pitched
// rooms can put the surfaces at different heights. Cap the transfer at
// the sill and the common free surface to avoid one-frame flow reversal.
static void transfer(Damage& d,U type,const Skin& m,const Frame& f,float dt){
 for(int j=0;j<m.paths;j++){
  const auto& link=m.path[j];auto& hole=link.hole;
  int a=firstBay(link.wall,type),b=nextBay(link.wall,type);
  if(d.water[a]+d.water[b]<=0)continue;
  auto ga=room(d,type,a).sounding(f),gb=room(d,type,b).sounding(f);
  float ya=ga.level(d.water[a]),yb=gb.level(d.water[b]);
  if(ya<yb){int i=a;a=b;b=i;auto g=ga;ga=gb;gb=g;float y=ya;ya=yb;yb=y;}
  float sill=lowerLip(hole,f);
  if(ya<=sill||ya-yb<.0001f||d.water[b]>=1)continue;
  float ca=capacity(type,a),cb=capacity(type,b);
  float available=ca*(d.water[a]-ga.fraction(sill));
  float move=mn(available,mn(cb*(1-d.water[b]),dt*discharge(hole,f,ya,yb)));
  if(move<=0)continue;
  auto overshoots=[&](float x){
   return ga.level(d.water[a]-x/ca)<gb.level(d.water[b]+x/cb);
  };
  if(overshoots(move)){
   float l=0,r=move;
   for(int k=0;k<12;k++){float x=(l+r)*.5f;if(overshoots(x))r=x;else l=x;}
   move=l;
  }
  d.water[a]=mx(0,d.water[a]-move/ca);d.water[b]=mn(1,d.water[b]+move/cb);
 }
}
// The visible fracture and the pressure apertures share a jagged seam.
static V fault(U type,int wall,float t){
 auto& h=holds[type];int i=firstBay(wall,type);
 bool centre=longitudinal(wall,type);
 float middle=.5f*(startX(type,i)+endX(type,i));
 float span=centre?endX(type,i)-startX(type,i):h.outer-h.inner;
 float side=(starboard(i,type)?1.f:-1.f)*.5f*(h.outer+h.inner);
 float along=(t-3)*mn(.58f,span*.097f);
 float meander=.21f*sinf(3.4f*t+wall)+.067f*sinf(t*7.43f);
 float y=h.floor+(h.roof-h.floor)*(.27f+.034f*t+meander*.12f);
 return {centre?middle+along:endX(type,i),y,centre?0:side+along};
}
static void pressure(Damage& d,int vessel,const Frame& f,const Skin& m,U type,float dt=1.f/30,const float* measured=nullptr){
 auto& h=holds[type];float height=h.roof-h.floor;
 float y[mostCells];
 int gone=0;for(int i=0;i<bays(type);i++)gone+=d.water[i]>.84f;
 for(int i=0;i<bays(type);i++)y[i]=measured?measured[i]:room(d,type,i).level(f,d.water[i]);
 for(int wall=0;wall<walls(type);wall++){
  bool centre=longitudinal(wall,type);
  if(centre&&h.inner>0)continue;
  int a=firstBay(wall,type),b=nextBay(wall,type);
  if(mx(d.water[a],d.water[b])<.26f||d.crack[wall]>=7)continue;
  float breadth=centre?endX(type,a)-startX(type,a):h.outer-h.inner;
  float area=breadth*height;
  V base=fault(type,wall,3);base.y=h.floor;
  float net=0;
  for(int n=-1;n<=1;n++){
   V strip=base;
   (centre?strip.x:strip.z)+=n*breadth/3;
   float floor=f.at(strip).y+mn(0,height*f.c*f.a);
   auto load=[&](int k){
    if(d.water[k]<=0)return 0.f;
    float head=mx(0,y[k]-floor),wet=mn(height,head/mx(.02f,ab(f.c*f.a)));
    return wet*(head-.5f*wet*ab(f.c*f.a));
   };
   net+=ab(load(a)-load(b));
  }
  // Integrate the difference between both sides. Only overload can
  // puncture a wall. Equalising the levels stops further progression.
  float loss=clamp(m.missing[wall]/area,0,1);
  // The walls of a ship drawn in Studio hold a flooded compartment back for as
  // long as she floats near her marks. Only once she is well down does the
  // weight of water above the deck break through to the next.
  // With two holds gone the whole hull works and strains, and they start to weep.
  float rating=drawn(type)?(.5f*height+(centre?.6f:.9f))*(gone<2?1.f:gone<3?.58f:.5f):mx(1.38f,.5f*height*(centre?.59f:.72f));
  float stress=net/(3*height*rating*(1-.8f*loss));
  float& crack=d.crack[wall];
  if(stress<1){
   crack=mx(crack,clamp((stress-.46f)*1.8f,0,.96f));continue;
  }
  int k=int(crack);
  float growth=dt*clamp(.23f+(stress-1)*1.35f,.23f,2.3f);
  if(crack+growth<k+1){crack+=growth;continue;}
  crack=float(k+1);
  constexpr int order[]={3,2,4,1,5,0,6};
  V p=fault(type,wall,float(order[k]));
  float r=mn(.178f,.086f+.112f*(stress-1)+.012f*(k%3));
  if(solid(d,vessel,p)&&hit(d,vessel,f.at(p),r))return;
 }
}
namespace G=MarineGeometry;
static float holdLevel(const Damage& d,int v,int i){
 auto& s=G::profile(v).hold[i];return G::level(s,Frame(d,s.centroid.x),d.water[i]);
}
static float ingress(const Damage& d,const Skin& m,int i,float sea,float y){
 float rate=0;
 for(int k=0;k<m.leaks;k++){
  auto& q=m.leak[k];if(q.cell==i)rate+=discharge(q,Frame(d,q.sill.x),sea,y);
 }
 if(parted(d)){
  auto& s=G::profile(m.vessel).hold[i];Room r=s.bounds;
  if(ab(r.lo.x-d.seam)<.1f||ab(r.hi.x-d.seam)<.1f){
   Breach mouth={{d.seam,r.lo.y,(r.lo.z+r.hi.z)*.5f},r.hi.y-r.lo.y,r.hi.z-r.lo.z};
   rate+=discharge(mouth,Frame(d,s.centroid.x),sea,y);
  }
 }
 return rate;
}
// Route spill through real openings. A completely waterlogged hold can
// transmit sea pressure through a submerged inlet. Budget this source once
// per hold so multiple stairways cannot each receive the full inlet flow.
#include "ship_water.inc"
static void stairFlow(Damage& d,int v,Cabin::Water& w,float sea,float dt,Cabin::Load& load){
 U t=MarineKit::craft(v).type;
 if(!large(t)||!d.count)return;
 if(MarineKit::own(v)){load=ShipWater::flow(d,v,w,skin(d,v),sea,dt);return;}
 auto& layout=Cabin::plan(v);auto& m=skin(d,v);auto& model=G::profile(v);
 float forced[6]={};
 for(int n=0;n<6+m.hatches;n++){
  const Breach* hole=n>=6?&m.hatch[n-6]:nullptr;
  int i=hole?hole->cell:n;V lip=hole?hole->sill:stairHatch(v,i);
  int j=layout.find(lip);auto& s=model.hold[i];
  if(parted(d)&&(lip.x>=d.seam)!=(s.centroid.x>=d.seam))continue;
  float& q=d.water[i];float exterior=0;
  float& fill=j<0?exterior:Cabin::bowRoom(d,layout,j,lip.x)?w.bow[j]:w.fill[j];
  if(!q&&j>=0&&!fill)continue;
  Frame f(d,lip.x);
  float sill=f.at(lip).y;
  if(hole)sill-=.5f*(ab(f.s)*hole->width+ab(f.b*f.c)*hole->height);
  else sill-=2*ab(f.s);
  Room r=j>=0?Cabin::section(d,layout.rooms[j],lip.x):Room{{0,0,0},{1,1,1}};
  float cap=Cabin::size(r);
  float above=mx(sill,j<0?sea:r.level(f,fill));
  float below=mx(sill,holdLevel(d,v,i));
  float area=hole?hole->width:stairWidth(v,i),length=hole?hole->height:1.6f;
  auto flow=[&](float head){return dt*.61f*area*mn(length,head)*__builtin_sqrtf(19.62f*head);};
  float vol=0;
  if(above>below&&q<1){
   vol=mn(flow(above-below),s.capacity*mx(0,G::fraction(s,f,above)-q));
   if(j>=0)vol=mn(vol,cap*mx(0,fill-r.sounding(f).fraction(below)));
  }else if(j>=0&&fill<1){
   if(below>above){
    vol=-mn(flow(below-above),mn(s.capacity*mx(0,q-G::fraction(s,f,above)),
                                 cap*mx(0,r.sounding(f).fraction(below)-fill)));
   }else if(q>=.999999f&&sea>above){
    float source=mx(0,dt*ingress(d,m,i,sea,above)-forced[i]),out=flow(sea-above);
    float supply=source*out/mx(.000001f,__builtin_sqrtf(source*source+out*out));
    vol=-mn(supply,cap*mx(0,r.sounding(f).fraction(sea)-fill));
    forced[i]-=vol;
    if(vol<0){fill=mn(1,fill-vol/cap);load.volume-=vol;continue;}
   }
  }
  if(vol==0)continue;
  q=clamp(q+vol/s.capacity,0,1);
  if(j>=0){
   fill=clamp(fill-vol/cap,0,1);
   load.volume-=vol;load.roll-=vol*lip.z;load.pitch+=vol*lip.x;
  }
 }
}
static void floodHolds(Damage& d,int vessel,const Skin& m,float dt,float sea){
 auto& model=G::profile(vessel);U type=MarineKit::craft(vessel).type;
 float y[mostCells];
 for(int i=0;i<bays(type);i++){
  const auto& s=model.hold[i];Frame f(d,s.centroid.x);
  y[i]=G::level(s,f,d.water[i]);
  if(MarineKit::own(vessel))continue; // ship_water.inc has moved it already
  float rate=ingress(d,m,i,sea,y[i]);
  if(rate==0)continue;
  float diff=G::fraction(s,f,sea)-d.water[i];
  d.water[i]=clamp(d.water[i]+clamp(rate*dt/s.capacity,mn(0,diff),mx(0,diff)),0,1);
 }
 auto spill=[&](int a,int b,const Breach& hole){
  if(y[a]<y[b]){int j=a;a=b;b=j;}
  if(!d.water[a]||d.water[b]>=1)return;
  auto& from=model.hold[a];auto& to=model.hold[b];
  if(parted(d)&&(from.centroid.x>=d.seam)!=(to.centroid.x>=d.seam))return;
  Frame f(d,hole.sill.x);
  float flux=discharge(hole,f,y[a],y[b])*dt;
  if(flux<=0)return;
  float donor=from.capacity*(d.water[a]-G::fraction(from,f,mx(y[b],lowerLip(hole,f))));
  float roomLeft=to.capacity*(G::fraction(to,f,y[a])-d.water[b]);
  float change=mn(flux,.5f*mn(donor,roomLeft));if(change<=0)return;
  d.water[a]=mx(0,d.water[a]-change/from.capacity);
  d.water[b]=mn(1,d.water[b]+change/to.capacity);
 };
 if(!MarineKit::own(vessel))for(int k=0;k<m.paths;k++)spill(firstBay(m.path[k].wall,type),nextBay(m.path[k].wall,type),m.path[k].hole);
 if(!parted(d))pressure(d,vessel,Frame(d),m,type,dt,y);
}
static void step(Damage& d,int vessel,float dt,Cabin::Load cabins={},bool wreck=false,
                 Cabin::Water* w=nullptr,float sea=0,float bed=-82.f){
 if(!d.count||(sunk(d)&&!wreck)||dt<=0)return;
 auto& m=skin(d,vessel);U type=MarineKit::craft(vessel).type;
 if(!m.n){d.gone=1;d.engine=1;return;}
 if(!cabins.volume&&!m.leaks&&!parted(d)&&!contents(d,type)&&!d.depth&&!d.list&&!d.trim)return;
 while(dt>.000001f){
  float h=mn(dt,1.f/30);dt-=h;
  if(large(type)){
   floodHolds(d,vessel,m,h,sea);
   if(!wreck)Hydro::advance(d,vessel,h,w,sea,bed);
   if(sunk(d)&&!wreck)return;
   continue;
  }
  Frame frame(d);
  for(int i=0;i<bays(type);i++){
   auto gauge=room(d,type,i).sounding(frame);
   float diff=gauge.fraction(sea)-d.water[i];
   float flow=ingress(d,m,i,sea,gauge.level(d.water[i]))*h/capacity(type,i);
   d.water[i]+=clamp(flow,mn(0,diff),mx(0,diff));
  }
  transfer(d,type,m,frame,h);pressure(d,vessel,frame,m,type,h);
  if(wreck)continue;
  float half=MarineKit::length[type],beam=MarineKit::beam[type];
  float roll=cabins.roll,pitch=cabins.pitch,area=planeArea(type);
  for(int i=0;i<bays(type);i++){
   auto r=room(d,type,i);V p=(r.lo+r.hi)*.5f;float amount=d.water[i]*capacity(type,i);
   pitch-=amount*(p.x-(holds[type].aft+holds[type].bow)*.5f);roll+=amount*p.z;
  }
  auto damp=[&](float& q,float& speed,float goal){
   speed+=h*(4*(goal-q)-3.3f*speed);q+=speed*h;
  };
  damp(d.list,d.rollRate,roll*3/(area*beam*beam));
  damp(d.trim,d.trimRate,pitch*3/(area*half*half));
  float rise=(contents(d,type)+cabins.volume)/area;
  if(rise<=deck[type]||d.depth<deck[type])damp(d.depth,d.down,rise);
  else{d.down+=h*(9.81f*(rise-deck[type])/rise-.175f*d.down*ab(d.down));d.depth+=d.down*h;}
  if(d.depth+half+beam+6.f>=-bed){
   float low=lowestPanel(m,Frame(d),-1);
   if(low<=bed){
    d.depth-=bed-low;d.down=0;
    if(d.depth>MarineKit::height[type]+beam*ab(sinf(d.list))+half*ab(sinf(d.trim))+.65f){
     d.gone=1;d.engine=1;d.rollRate=d.trimRate=0;return;
    }
   }
  }
 }
}
