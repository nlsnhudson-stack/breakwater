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
 return k==1?850:k==3?420:k==8?350:k==9?260:k==2?230:k==10?200:k==7?180:k==11?135:150;
}
struct Shedding06 {V p,dir;float speed;U kind,mask,colour;};
static Phys::Pool<Shedding06> shed06;
static U colour06(const Seed& src){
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
static U tear06(Damage& d,U mesh,V q,float damage){
 int type=Coach::type06(mesh);auto& shell=Coach::shells[type];
 float before=d.wear;
 const bool cars=Cars06::enabled;
 auto hit=Cars06::assessHit(q.x,q.y,q.z,damage,toughness06(mesh),
                            d.wear,d.crumple[0],d.crumple[1],d.fuel);
 d.wear=mn(1,d.wear+(cars?hit.wearAdd:damage/toughness06(mesh)));
 if(cars){
  for(int i=0;i<4;i++)d.crumple[i]=mn(1,d.crumple[i]+hit.crumpleAdd[i]);
  d.fuel=mn(1,d.fuel+hit.fuelAdd);
  if(hit.ignite&&!d.exploded)Cars06::ignite(d.fire);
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
 if(primary>=0&&!(d.missing&(1u<<primary))&&(shell.available&(1u<<primary))&&
    damage>=Cars06::detachDamage(Cars06::partForZone(primary))&&count<1)
  count=1;
 if(d.wear>=1){count+=4;d.disabled=true;}
 U lost=0;
 for(int n=0;n<count&&n<7;n++){
  int best=-1;float score=1.e9f;
  for(U mask=shell.available&~d.missing;mask;mask&=mask-1){
   int j=__builtin_ctz(mask);
   // Wheels stay on until the car is properly wrecked, then they can be
   // torn off by a hit near the corner like any other part.
   if(j>=20&&d.wear<(cars?.38f:.56f))continue;
   auto& parts=shell.zone[j];
   float distance=1.e9f;
   for(int k=0;k<parts.n;k++){
    auto& cell=parts[k];
    distance=mn(distance,Phys::dist2(q,cell.p,cell.h));
   }
   float s=distance*(cars?Cars06::partToughness(Cars06::partForZone(j)):1.f);
   if(j>=20)s+=.23f;
   if(j==primary)s-=.85f;   // struck part first
   if(s<score){best=j;score=s;}
  }
  if(best<0)break;
  lost|=1u<<best;d.missing|=1u<<best;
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
 return Cars06::stepFire(d.fuel,d.fire,d.wear,d.disabled,d.exploded,dt);
}
