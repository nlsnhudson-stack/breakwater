// Damage is local to the struck point. Keep the chassis and drivetrain
// separate from body loss so even a stripped van can limp home.
static float toughness06(U k){
 return k==1?850:k==3?420:k==8?350:k==9?260:k==2?230:k==10?200:k==7?180:k==11?135:150;
}
static U tear06(Damage& d,U mesh,V q,float damage){
 int type=Coach::type06(mesh);auto& shell=Coach::shells[type];
 float before=d.wear;
 d.wear=mn(1,d.wear+damage/toughness06(mesh));
 int count=int(d.wear*14)-int(before*14);
 if(damage>=18&&count<1)count=1;
 if(d.wear>=1){count+=4;d.disabled=true;}
 U lost=0;
 for(int n=0;n<count&&n<7;n++){
  int best=-1;float distance=1.e9f;
  for(U mask=shell.available&~d.missing;mask;mask&=mask-1){
   int j=__builtin_ctz(mask);
   if(j>=20&&d.wear<.56f)continue;
   auto& parts=shell.zone[j];
   for(int k=0;k<parts.n;k++){
    auto& cell=parts[k];
    float r=Phys::dist2(q,cell.p,cell.h);
    if(j>=20)r+=.23f;
    if(r<distance){best=j;distance=r;}
   }
  }
  if(best<0)break;
  lost|=1u<<best;d.missing|=1u<<best;
 }
 return lost;
}
struct Shedding06 {V p,dir;float speed;U kind,mask,colour;};
static Phys::Pool<Shedding06> shed06;
static U colour06(const Seed& src){
 static const U vans[]={0xdce0df,0x36647e,0xeee6da,0xbfd1e0,0xddd9d1};
 static const U sports[]={0xbb1e37,0xff863a,0x21558b,0x214839,0xd8a540,0x277ca4};
 return src.kind==3?vans[(src.seed>>9)%5]:src.kind==7?sports[(src.seed>>9)%6]:src.rgb&0xffffff;
}
