// Damage is local to the struck point. Keep the chassis and drivetrain
// separate from body loss so even a stripped van can limp home.
//
// Cars06 rework: zones are semantic parts (wheels, windows, doors, bonnet,
// boot, rear quarters). The struck part comes off first once the hit passes
// its own threshold -- glass shatters early, a door/bonnet/boot tears off
// in a proper crash, wheels need a real wrecking -- then neighbouring
// panels follow by distance weighted by part toughness, so repeated hits
// progressively strip the car to its chassis core. Each hit also folds the
// matching crumple zone, can start a fuel leak (rear hits) and can ignite
// an engine fire (hard frontal hits / sparks into leaking fuel), which
// stepCarFire06 then advances to explosion or burnout.
static float toughness06(U k){
 if(Cars06::mersey(k))return Coach::Street::merseyTune(k).toughness;
 return k==1?850:k==3?420:k==8?350:k==9?260:k==2?230:k==10?200:k==7?180:k==11?135:150;
}
struct Shedding06 {V p,dir;float speed;U kind,mask,colour;};
static Phys::Pool<Shedding06> shed06;
static U colour06(const Seed& src){
 if(streetMode)return Coach::Street::plan(src.kind).colour;
 if(src.seed==~0u)return src.rgb&0xffffff; // explicit sandbox paint
 static const U vans[]={0xdce0df,0x36647e,0xeee6da,0xbfd1e0,0xddd9d1};
 static const U sports[]={0xbb1e37,0xff863a,0x21558b,0x214839,0xd8a540,0x277ca4};
 return src.kind==3?vans[(src.seed>>9)%5]:src.kind==7?sports[(src.seed>>9)%6]:src.rgb&0xffffff;
}
// Release every queued shedding through the recorded edit path. Impact
// shedding is normally flushed by execute(); explosions happen inside
// Actors::update, so they flush here instead of being cleared unseen.
static void flushShed06(){
 for(int j=0;j<shed06.n;j++){
  auto& s=shed06[j];
  Live::release06(s.p,s.dir,s.speed,s.kind,s.mask,s.colour);
 }
 shed06.n=0;
}
static U tear06(Damage& d,U mesh,V q,float damage,bool collision=false,bool legacyCollision=false){
 int type=Coach::type06(mesh);auto& shell=Coach::shells[type];
 float before=d.wear;
 const bool cars=Cars06::enabled;
 int target=streetMode?Coach::Street::nearest(type,d.missing,q):-1;
 auto hit=Cars06::assessHit(q.x,q.y,q.z,damage,toughness06(mesh),
                            d.wear,d.crumple[0],d.crumple[1],d.fuel);
 // Bell Street mode 1 commands from older saves must shed precisely the
 // same panels so that the rest of the recorded rubble keeps its IDs.
 collision=collision&&streetMode&&cars;
 bool driving=collision&&!legacyCollision;
 if(driving){
  // Light transients can crease the skin without hurting the chassis as
  // much as a solid blow. Repeated impacts load an already folded seam.
  float load=damage/(104.f+.62f*toughness06(mesh));
  float crush=mx(mx(d.crumple[0],d.crumple[1]),mx(d.crumple[2],d.crumple[3]));
  hit.wearAdd=mn(.158f,load*(1+.16f*crush));
  hit.fuelAdd*=.37f;
  for(int i=0;i<4;i++){
   float fold=hit.crumpleAdd[i]*(1.05f+.13f*d.crumple[i]);
   hit.crumpleAdd[i]=mn(.289f,fold);
  }
 }else if(collision){
  hit.wearAdd=mn(.132f,damage/(120.f+1.2f*toughness06(mesh)));
  hit.fuelAdd*=.37f;
  for(int i=0;i<4;i++)hit.crumpleAdd[i]=mn(.235f,hit.crumpleAdd[i]*.84f);
 }
 d.wear=mn(1,d.wear+(cars?hit.wearAdd:damage/toughness06(mesh)));
 if(cars){
  for(int i=0;i<4;i++)d.crumple[i]=mn(1,d.crumple[i]+hit.crumpleAdd[i]);
  d.fuel=mn(1,d.fuel+hit.fuelAdd);
  bool hardFront=streetMode&&target==Coach::Street::Engine&&damage>26;
  bool ignite=hit.ignite||hardFront;
  if(driving)ignite=ignite&&before>=.75f&&damage>32.f&&d.count>=7;
  else if(collision)ignite=ignite&&before>=.55f&&d.count>=5;
  else if(streetMode&&damage<55.f)ignite=ignite&&before>=.40f&&d.count>=4;
  if(ignite&&!d.exploded)Cars06::ignite(d.fire);
 }
 int count=int(d.wear*14)-int(before*14);
 if(damage>=18&&count<1)count=1;
 // The struck part itself: a window shatters or a door/bonnet/boot tears
 // off on a hit that passes that part's threshold, even on a fresh car.
 int primary=cars?Cars06::zoneForHit(q.x,q.y,q.z,Coach::bay06(type),
                                     Coach::belt06(type)):-1;
 // A low hit out at a corner is a wheel hit, not a door hit.
 if(cars&&q.y<.58f&&ab(q.z)>.60f&&ab(q.x)>1.0f)
  primary=20+(q.x<0?2:0)+(q.z>0?1:0);
 if(streetMode){
  primary=target;
  // One direct strike removes the selected part, with spill into adjacent
  // assemblies reserved for heavy contacts and a collapsing chassis.
  count=primary>=0&&damage>=Cars06::detachDamage(Cars06::component(primary,true))?1:0;
  if(damage>39)count+=int((damage-24)/21);
  if(damage>=7&&d.wear>.68f)count++;
  if(!count&&damage>1&&int(d.wear*12)>int(before*12))count=1;
 }
 if(primary>=0&&!(d.missing&(1u<<primary))&&(shell.available&(1u<<primary))&&
    damage>=Cars06::detachDamage(Cars06::partForZone(primary))&&count<1)
  count=1;
 if(collision){
  using namespace Coach::Street;
  // The grille and engine share a mesh. A nose impact buckles the
  // leading bonnet seam first. Only a wreck can rip the engine out.
  if(primary==Engine&&d.wear<(driving?.89f:.68f)&&!(d.missing&(1u<<Bonnet)))primary=Bonnet;
  float seam=Cars06::detachDamage(Cars06::component(primary,true));
  bool shaken=int(d.wear*10)>int(before*10);
  count=(damage>=seam||shaken)?1:0;
  if(damage>34.f&&before>.32f)count++;
 }
 if(d.wear>=1){count+=4;d.disabled=true;}
 U lost=0;
 for(int n=0;n<count&&n<7;n++){
  int best=-1;float score=1.e9f;
  for(U mask=shell.available&~d.missing;mask;mask&=mask-1){
   int j=__builtin_ctz(mask);
   if(driving){
    using namespace Coach::Street;
    // Spread the blow from the broken glazing to the adjacent doors
    // and roof. A direct wheel strike is more destructive than an end
    // crush. Keep one wheel on that axle until the hub itself is hit.
    if((j==Floor&&d.wear<.96f)||(j==Cabin&&d.wear<.88f)||
       (j==Engine&&d.wear<.89f)||(j==Roof&&d.wear<.59f))continue;
    if(j>=Wheel&&j==primary&&d.wear<.245f)continue;
    if(j>=Wheel&&j!=primary){
     bool otherGone=d.missing&(1u<<(j^1));
     if(d.wear<(otherGone?.86f:.66f))continue;
    }
   }else if(collision){
    using namespace Coach::Street;
    // Progress from exterior panels to running gear and only then
    // through the load-bearing structure. A rear shunt cannot pluck
    // an undamaged front wheel off a lightly creased chassis.
    if((j==Floor&&d.wear<.92f)||(j==Cabin&&d.wear<.76f)||
       (j==Engine&&d.wear<.68f)||(j==Roof&&d.wear<.49f))continue;
    if(j>=Wheel&&d.wear<(primary==j?.245f:.57f))continue;
   }
   // Wheels stay on until the car is properly wrecked, then they can be
   // torn off by a hit near the corner like any other part.
   if(j>=20&&d.wear<(cars?.38f:.56f)&&!(streetMode&&j==primary))continue;
   auto& parts=shell.zone[j];
   float distance=1.e9f;
   for(int k=0;k<parts.n;k++){
    auto& cell=parts[k];
    distance=mn(distance,Phys::dist2(q,cell.p,cell.h));
   }
   if(driving){
    float reach=1.45f+1.61f*d.wear;
    if(distance>reach*reach&&d.wear<.88f)continue;
   }else if(collision&&d.wear<.60f&&distance>2.25f)continue;
   float s=distance*(cars?Cars06::partToughness(Cars06::component(j,streetMode)):1.f);
   if(j>=20)s+=.23f;
   if(j==primary)s-=.85f;   // struck part first
   if(s<score){best=j;score=s;}
  }
  if(best<0)break;
  lost|=1u<<best;d.missing|=1u<<best;
  if(streetMode){
   if(best==Coach::Street::Engine||best==Coach::Street::Floor)d.disabled=true;
   // Both windscreen pillars belong to the roof assembly. Once it tears
   // loose, release the unsupported front and rear panes, and both decks
   // of bus glazing. Other side windows stay with their doors.
   if(driving&&best==Coach::Street::Roof){
    U panes=mesh==1?0xffc00u:(1u<<Coach::Street::Windshield)|(1u<<Coach::Street::RearGlass);
    U glass=panes&shell.available&~d.missing;
    d.missing|=glass;lost|=glass;
   }
   // A detached door takes its pane. A direct glass hit leaves the door.
   if(best>=2&&best<=5){
    U glass=(1u<<(best+10))&shell.available&~d.missing;
    d.missing|=glass;lost|=glass;
   }
  }
 }
 return lost;
}
// Explosion: every remaining body panel, window and front wheel is blown
// off as debris; the chassis core and rear wheels stay as the wreck.
static U explode06(Damage& d,U mesh){
 int type=Coach::type06(mesh);auto& shell=Coach::shells[type];
 U lost=shell.available&~d.missing;
 lost&=~((1u<<22)|(1u<<23));
 d.missing|=lost;d.wear=1;d.disabled=true;
 for(int i=0;i<4;i++)d.crumple[i]=mn(1,d.crumple[i]+.55f);
 return lost;
}
// Burnout without fuel: glass goes, interior chars, shell stays as a wreck.
static U burnOut06(Damage& d,U mesh){
 int type=Coach::type06(mesh);auto& shell=Coach::shells[type];
 U lost=0;
 for(int j=10;j<20;j++)if((shell.available&(1u<<j))&&!(d.missing&(1u<<j)))lost|=1u<<j;
 d.missing|=lost;d.wear=1;d.disabled=true;
 return lost;
}
// Advance one car's fuel/fire state. Returns a Cars06::FireEvent; the
// caller owns world effects (debris, puffs, audio) for the terminal event.
static int stepCarFire06(Damage& d,float dt){
 if(!Cars06::enabled)return Cars06::FireNone;
 if(streetMode&&d.fire>0&&!d.exploded){
  // A local fire can disable and scorch the car while leaving the shell
  // on its wheels. Only a substantial leak on a badly crushed wreck can
  // feed a fuel flash. Limit the feed even then, giving the driver time
  // to get clear. Keep the actual leak intact until the terminal event.
  bool engine=(d.missing&(1u<<Coach::Street::Engine))&&d.crumple[0]>.67f;
  bool boot=(d.missing&(1u<<Coach::Street::Boot))&&d.crumple[1]>.52f;
  bool severe=d.wear>=.92f||(d.wear>=.70f&&d.count>=5);
  bool ruptured=severe&&d.fuel>.43f&&(engine||boot||d.crumple[1]>.65f);
  float feed=ruptured?.42f:0.f;
  int event=Cars06::stepFire(feed,d.fire,d.wear,d.disabled,d.exploded,dt);
  if(event!=Cars06::FireNone)d.fuel=0;
  return event;
 }
 return Cars06::stepFire(d.fuel,d.fire,d.wear,d.disabled,d.exploded,dt);
}
