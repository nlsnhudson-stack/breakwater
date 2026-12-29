// The four weapons, the hands that hold them and everything they leave behind.
namespace ArsenalArt {
static Part gun,gunBolt,gunRound,gunLink,gunLid,gunFlash[3],
 tube,tubeTrigger,rocketNose,rocketBody,rocketFlame,ready,
 charge,chargeLamp,remote,remoteKey,remoteLamp,
 sledge,handR,handL,cuff,arm,casing;

static void finishWeapon(Part&,int);
static void buildGun(){
 Pen p;Pen metal=p.with(Gunmetal,0x4a4f57),dark=p.with(Gunmetal,0x33373d),poly=p.with(Rubber,0x3a3d3c),tan=p.with(Paint,0x8a7a5a),steel=p.with(Steel,0x8a8a8a);
 gun=shape([&](){
  // Receiver, stepped so the cover and the feed tray read as separate parts.
  metal.box({0,3.2f,-9},{4.6f,6.2f,40},.35f);
  dark.box({0,-.1f,-14},{3.7f,1.2f,28},.2f);
  metal.box({0,7.3f,-7},{5.3f,2.2f,27},.55f);
  dark.box({0,8.55f,-7},{2.3f,.6f,26},.12f);
  for(int i=0;i<13;i++)dark.box({0,9.02f,-18.6f+i*2.f},{2.35f,.55f,1.05f},.1f);
  for(int s=-1;s<=1;s+=2){
   for(int i=0;i<4;i++)metal.bolt({2.3f*s,1.5f+(i&1)*3.1f,-25.f+i*8.6f},{float(s),0,0},.52f);
   dark.box({2.42f*s,3.2f,-9},{.5f,1.7f,22},.18f);
   steel.bolt({2.3f*s,.7f,6.5f},{float(s),0,0},.8f);
  }
  p.with(Print,0xb7b5a4).box({2.36f,5.1f,-17.5f},{.16f,1.5f,5.4f},.05f);
  // Ejection port with a bright chamber lip.
  p.with(Steel,0x55585c).box({2.42f,3.9f,-20},{.34f,2.5f,7.4f},.12f);
  p.with(Gunmetal,0x0b0c0e).box({2.62f,3.9f,-20},{.10f,1.7f,6.2f},.03f);
  // Feed tray and its spring-loaded pawls on the left.
  metal.box({-3.5f,5.6f,-13.5f},{3.2f,.55f,9.8f},.15f);
  dark.box({-2.95f,7.5f,-13.5f},{1.7f,1.3f,8.2f},.3f);
  // Barrel: trunnion, stepped tube, gas block, slotted flash hider.
  {const float s[][2]={{0,0},{0,2.45f},{4.2f,2.45f},{4.6f,2.05f},{5.4f,2.05f},{5.6f,1.32f},{25,1.26f},{25.2f,1.62f},{27,1.62f},{27.2f,1.14f},{47,1.02f},{47.2f,1.42f},{48.6f,1.5f},{48.9f,1.5f}};
   metal.lathe({0,3.6f,-29},{0,0,-1},s,14,22);}
  metal.ring({0,3.6f,-77.6f},{0,0,-1},.62f,1.52f,1.3f);
  metal.ring({0,3.6f,-84.2f},{0,0,-1},.72f,1.62f,1.2f);
  for(int i=0;i<6;i++){float a=i*1.0471976f;metal.box({1.22f*cosf(a),3.6f+1.22f*sinf(a),-81.4f},{.62f,.62f,6.2f},.14f);}
  p.with(Gunmetal,0x050506).rod({0,3.6f,-77},{0,3.6f,-83},.64f);
  // Perforated guard: hoops joined by strips, open to the barrel inside.
  for(int i=0;i<6;i++)dark.ring({0,3.6f,-31.5f-i*3.5f},{0,0,-1},2.35f,2.75f,1.15f,20);
  for(int i=0;i<10;i++){float a=i*.62831853f;dark.box({2.55f*cosf(a),3.6f+2.55f*sinf(a),-40.5f},{.55f,.55f,19},.13f);}
  // Gas tube, regulator and the handguard under it.
  metal.rod({0,-.1f,-27},{0,-.1f,-55},.92f);
  metal.box({0,1.7f,-54.6f},{1.9f,4.8f,2.6f},.35f);
  steel.rod({0,-.1f,-55},{0,-.1f,-57},.62f);
  {const float s[][2]={{-28,1.1f},{-28,-3.3f},{-31,-4},{-47,-3.6f},{-49,-2.2f},{-49,.9f}};poly.slab(s,6,0,5.4f,.8f);}
  for(int i=0;i<7;i++)for(int s=-1;s<=1;s+=2)p.with(Rubber,0x2a2c2c).box({2.72f*s,-1.3f,-31.5f-i*2.4f},{.42f,3.2f,1.15f},.2f);
  // Front grip.
  {const float s[][2]={{-36.4f,-3.6f},{-40.2f,-3.7f},{-39.6f,-13.5f},{-36.2f,-13.7f}};poly.slab(s,4,0,3.2f,.85f);}
  // Carrying handle.
  {V h[]={{2.4f,6.2f,-29.2f},{3.4f,11.2f,-27.4f},{3.4f,12.2f,-21},{3.4f,12.2f,-13.6f},{3.4f,11.6f,-12.6f}};metal.pipe(h,5,.42f,10);
   poly.rod({3.4f,12.2f,-22.6f},{3.4f,12.2f,-13.2f},1.05f,1.05f,14,.3f);}
  // Sights.
  dark.box({0,8.f,-54.6f},{1.5f,8.2f,1.3f},.25f);
  for(int s=-1;s<=1;s+=2)dark.box({.8f*s,12.6f,-54.6f},{.28f,2.2f,1.5f},.1f);
  steel.rod({0,12,-54.6f},{0,13.5f,-54.6f},.16f);
  p.with(Shine,0x9dff6a).ball({0,13.5f,-54.6f},{.13f,.13f,.13f},8);
  dark.box({0,10.6f,3.4f},{3.4f,1.6f,2.8f},.3f);
  dark.ring({0,12.7f,3.8f},{0,0,-1},.52f,1.2f,.8f,18);
  for(int s=-1;s<=1;s+=2)dark.box({1.55f*s,12.3f,3.4f},{.4f,2.9f,2},.14f);
  metal.rod({1.6f,10.8f,3.4f},{2.9f,10.8f,3.4f},.62f);
  // Skeleton stock with a rubber pad.
  {const float s[][2]={{10,5.9f},{12,.6f},{16,1.2f},{16,5.9f}};metal.slab(s,4,0,4.2f,.45f);}
  steel.rod({0,4.6f,12},{0,4.6f,27},1.42f);
  {const float s[][2]={{25,6.8f},{23,3},{37,-5.2f},{39,-4.6f},{39,6.4f}};poly.slab(s,5,0,3.9f,.75f);}
  {const float s[][2]={{38.8f,6.7f},{38.8f,-5},{41,-4.6f},{41,6.2f}};p.with(Rubber,0x17181a).slab(s,4,0,4.5f,.6f);}
  {const float s[][2]={{27.4f,3.6f},{35.6f,-1.8f},{36.4f,3.4f}};p.with(Gunmetal,0x15171a).slab(s,3,0,4.08f,.12f);}
  // Pistol grip, trigger and guard.
  {const float s[][2]={{-2.1f,-.4f},{2.9f,-.4f},{5.6f,-11},{1.6f,-11.6f}};poly.slab(s,4,0,3.3f,.95f);}
  {V g[]={{0,-.6f,-8.4f},{0,-3.6f,-8},{0,-4.4f,-6.4f},{0,-4.3f,-1.6f}};metal.pipe(g,4,.34f,8);}
  {V t[]={{0,-.4f,-4.4f},{0,-1.8f,-5},{0,-3.2f,-4.6f}};steel.pipe(t,3,.36f,8);}
  metal.rod({-2.2f,.6f,.4f},{-3.1f,.6f,.4f},.62f);
  // Folded bipod.
  for(int s=-1;s<=1;s+=2){
   metal.rod({1.5f*s,-1.5f,-52.6f},{2.25f*s,-5,-33},.55f);
   metal.rod({2.25f*s,-5,-33},{2.4f*s,-5.6f,-29.6f},.78f);
   poly.box({2.42f*s,-5.8f,-28.8f},{1.4f,1.7f,2.6f},.4f);
  }
  metal.box({0,-1.6f,-53.4f},{4.2f,1.6f,2.2f},.35f);
  // Ammunition box, hung under the feed tray.
  tan.box({-8.2f,-4.5f,-13.5f},{10,12.6f,16.6f},.7f);
  tan.box({-8.2f,2.1f,-13.5f},{10.7f,1.5f,17.3f},.45f);
  for(int i=0;i<3;i++)tan.box({-13.35f,-4.5f,-18.4f+4.9f*i},{.5f,9,1.5f},.22f);
  for(int i=0;i<3;i++)tan.box({-8.2f-3.f+3.f*i,-4.5f,-5.05f},{1.1f,8.6f,.5f},.2f);
  metal.box({-8.2f,.6f,-4.9f},{2.2f,3,.7f},.2f);
  p.with(Print,0xd8c86a).box({-8.2f,-8.6f,-4.98f},{6.4f,1.9f,.2f},.06f);
  metal.box({-3.3f,1.4f,-13.5f},{1.3f,4.6f,6},.2f);
 });
 finishWeapon(gun,Arsenal::Gun);
 gunLid=shape([&](){tan.box({0,.45f,0},{10.7f,.9f,9},.35f);});
 gunBolt=shape([&](){
  steel.box({0,0,0},{1,1.2f,3.2f},.2f);steel.rod({.3f,0,0},{3.2f,0,0},.5f);
  p.with(Rubber,0x1c1d1f).ball({3.5f,0,0},{.95f,.95f,.95f},12);
 });
 // A round lies along -Z, its case to the rear.
 auto round=[&](bool bullet){
  const float c[][2]={{0,0},{0,.52f},{.12f,.60f},{.3f,.60f},{.38f,.50f},{.55f,.50f},{.65f,.585f},{3.9f,.56f},{4.5f,.40f},{5.1f,.40f},{5.1f,.33f}};
  p.with(Brass,0xffffff).lathe({0,0,2.6f},{0,0,-1},c,11,12);
  if(bullet){const float b[][2]={{5,.385f},{6,.37f},{7,.24f},{7.5f,.07f},{7.55f,0}};p.with(Brass,0xffffff).lathe({0,0,2.6f},{0,0,-1},b,5,12);}
 };
 gunRound=shape([&](){round(true);});
 casing=shape([&](){round(false);});
 gunLink=shape([&](){dark.ring({0,0,.9f},{0,0,-1},.56f,.72f,1.5f,12);dark.box({.75f,0,.2f},{.8f,.34f,1.4f},.08f);});
 for(int k=0;k<3;k++)gunFlash[k]=shape([&](){
  // Crossed, uneven tongues of hot gas.
  U hot=0xffe9b0,warm=0xff9a3a;
  for(int i=0;i<7;i++){
   float a=i*.8975979f+k*.41f,l=7.f+4.5f*sinf(i*2.3f+k*1.7f);V r={cosf(a),sinf(a),0},s={-sinf(a),cosf(a),0};
   V tip=r*l+V{0,0,-5.f-l*.5f};
   p.with(Shine,warm).tri(s*1.3f,-s*1.3f,tip,{0,0,1},{0,0,1},{0,0,1});
  }
  for(int i=0;i<2;i++){V s=i?V{1,0,0}:V{0,1,0};float l=17.f+3.f*k;
   p.with(Shine,warm).tri(s*2.3f,-s*2.3f,V{0,0,-l},{0,0,1},{0,0,1},{0,0,1});
   p.with(Shine,hot).tri(s*1.5f,-s*1.5f,V{0,0,-l*.72f},{0,0,1},{0,0,1},{0,0,1});}
  p.with(Shine,hot).ball({0,0,-1.6f},{2.1f,2.1f,2.9f},10);
 });
}
static void buildTube(){
 Pen p;Pen olive=p.with(Paint,0x5d6540),metal=p.with(Gunmetal,0x454a51),poly=p.with(Rubber,0x343736),steel=p.with(Steel,0x8a8a8a);
 constexpr float h=9;
 tube=shape([&](){
  {const float s[][2]={{0,5.6f},{0,6.75f},{.4f,7},{3.4f,7},{4,6.5f},{4.4f,5.5f},{60,5.5f},{60.4f,5.9f},{62,5.9f},{62.4f,5.5f},{86,5.3f},{90,4.4f},{92,4.3f},{102,7.1f},{102.8f,7.2f},{103,6.8f},{102.6f,6.5f},{92,3.7f}};
   olive.lathe({0,h,-58},{0,0,1},s,18,34);}
  // Dark smooth bore, seen when the tube is empty.
  p.with(Gunmetal,0x1c1f22).lathe({0,h,-58},{0,0,1},(const float[][2]){{0,5.6f},{.2f,5.05f},{60,5.05f}},3,30);
  p.with(Gunmetal,0x040405).rod({0,h,-20},{0,h,-19},5.06f,5.06f,24);
  p.with(Rubber,0x202224).ring({0,h,-59.2f},{0,0,1},5.7f,7.35f,2.2f,34);
  p.with(Paint,0xc79a22).lathe({0,h,-50.5f},{0,0,1},(const float[][2]){{0,5.54f},{2.2f,5.54f}},2,34);
  p.with(Paint,0x2a2b22).lathe({0,h,-47.4f},{0,0,1},(const float[][2]){{0,5.54f},{.8f,5.54f}},2,34);
  p.with(Hazard,0xffffff).lathe({0,h,27},{0,0,1},(const float[][2]){{0,5.62f},{3.4f,5.60f}},2,34);
  // Clamps with bolted lugs carry the grips and the sight.
  for(int i=0;i<3;i++){float z=i==0?-27.f:i==1?-4.f:12.f;
   metal.ring({0,h,z},{0,0,1},5.4f,6.05f,3,34);metal.box({0,h-6.5f,z+1.5f},{3.2f,2.3f,3},.4f);
   for(int s=-1;s<=1;s+=2)steel.bolt({1.6f*s,h-6.4f,z+1.5f},{float(s),0,0},.6f);
  }
  // Rail between the clamps.
  metal.box({0,h-7.4f,-7},{2.6f,1.6f,42},.35f);
  for(int i=0;i<15;i++)metal.box({0,h-8.35f,-25.6f+i*2.4f},{2.7f,.6f,1.2f},.12f);
  // Rear grip, trigger housing and guard.
  metal.box({0,h-9.3f,-1.4f},{3.3f,2.6f,11},.45f);
  {const float s[][2]={{-2.2f,-1.2f},{2.7f,-1.2f},{4.9f,-11.6f},{.9f,-12.2f}};poly.slab(s,4,0,3.4f,1.f);}
  {V g[]={{0,-1.4f,-8.4f},{0,-4.2f,-8},{0,-5,-6.6f},{0,-4.9f,-1.6f}};metal.pipe(g,4,.34f,8);}
  {const float s[][2]={{-25.6f,.2f},{-21.4f,.2f},{-21.8f,-10.6f},{-25.4f,-10.4f}};poly.slab(s,4,0,3.4f,1.f);}
  poly.ball({0,-10.7f,-23.6f},{1.9f,.9f,2},14);
  metal.box({-2.1f,h-9.2f,1.6f},{.8f,1,2.4f},.2f);
  // Shoulder rest: a curved pad under the tube.
  {const float s[][2]={{17,h-5},{34,h-5},{33,h-8.6f},{29,h-9.4f},{20,h-8.8f}};p.with(Rubber,0x26282a).slab(s,5,0,8.4f,1.5f);}
  metal.box({0,h-5.6f,25.5f},{5,1.4f,14},.4f);
  // Optical sight on its bracket.
  metal.box({-6.8f,h+1.5f,-7.4f},{3.4f,1.6f,5},.35f);
  metal.box({-9.4f,h+3.4f,-8.6f},{2.4f,5,6},.4f);
  p.with(Paint,0x4a5036).box({-10.4f,h+7.2f,-10},{5.6f,6,13.6f},.75f);
  p.with(Rubber,0x202224).ring({-10.4f,h+7.4f,-3.3f},{0,0,1},1.65f,2.5f,3.4f,26);
  p.with(Glass,0x101828).rod({-10.4f,h+7.4f,-2.9f},{-10.4f,h+7.4f,-1.6f},1.7f,1.7f,22);
  metal.ring({-10.4f,h+7.4f,-16.8f},{0,0,-1},2.1f,2.75f,2.6f,28);
  p.with(Glass,0x101828).rod({-10.4f,h+7.4f,-16.6f},{-10.4f,h+7.4f,-17.8f},2.2f,2.2f,26);
  for(int i=0;i<2;i++){metal.rod({-10.4f,h+10.1f,-12.f+i*4.4f},{-10.4f,h+11.6f,-12.f+i*4.4f},1.25f,1.15f,16);}
  p.with(Print,0xbdb98e).box({-13.24f,h+7,-10},{.2f,2.8f,6.6f},.05f);
  for(int i=0;i<4;i++)steel.bolt({-13.18f,h+5.f+(i&1)*4.4f,-15.4f+(i/2)*10.6f},{-1,0,0},.42f);
  // Folding iron sights on top.
  for(int i=0;i<2;i++){float z=i?-30.f:6.f;metal.box({0,h+6.1f,z},{2.6f,1.2f,3},.3f);
   for(int s=-1;s<=1;s+=2)metal.box({.9f*s,h+8,z},{.35f,3.2f,1.4f},.12f);metal.rod({0,h+6.4f,z},{0,h+8.4f,z},.16f);}
  // Data plate and stencilled band on the side the player sees.
  for(int i=0;i<5;i++){float a=2.72f+i*.12f;
   p.with(Print,0xcfcaa6).on(unit.move({0,h,20}).roll(a)).box({5.56f,0,0},{.16f,.72f,8},.03f);}
  // Venturi throat and scorched mouth.
  p.with(Steel,0x4a4038).lathe({0,h,34},{0,0,1},(const float[][2]){{0,3.4f},{10.4f,6.4f}},2,30);
  // Sling: a webbing strap sagging between two swivels.
  steel.ring({4.6f,h-4.6f,-34},{1,0,0},.7f,1.1f,.5f,14);steel.ring({4.6f,h-4.6f,35.6f},{1,0,0},.7f,1.1f,.5f,14);
  for(int i=0;i<10;i++){
   float a=i/10.f,b=(i+1)/10.f;auto at=[&](float t){return V{5.2f+2.2f*t*(1-t),h-5.4f-34.f*t*(1-t),-34+69.6f*t};};
   V d=at(b)-at(a),side=norm(cross({1,0,0},norm(d))),w=V{1.4f,0,0},n={0,1,0};(void)side;
   p.with(Cloth,0x4b4d3a).quad(at(a)-w,at(a)+w,at(b)+w,at(b)-w,n,n,n,n);
  }
 });
 finishWeapon(tube,Arsenal::Launcher);
 tubeTrigger=shape([&](){V t[]={{0,0,0},{0,-1.5f,-.6f},{0,-3,-.1f}};steel.pipe(t,3,.38f,8);});
 ready=shape([&](){p.with(Shine,0xffffff).ball({0,0,0},{.42f,.42f,.42f},10);});
 // The rocket, nose at the origin, pointing down -Z.
 rocketNose=shape([&](){
  const float s[][2]={{0,0},{.1f,.7f},{1.1f,1},{1.3f,1.5f},{4,2.9f},{8,4.1f},{12,4.75f},{16,4.9f},{16.2f,4.9f}};
  p.with(Brass,0xffffff).lathe({0,0,0},{0,0,1},s,4,16);
  p.with(Paint,0x5b6b3c).lathe({0,0,0},{0,0,1},s+3,6,30);
  p.with(Paint,0xd4a526).lathe({0,0,12.6f},{0,0,1},(const float[][2]){{0,4.85f},{1.7f,4.93f}},2,30);
 });
 rocketBody=shape([&](){
  const float s[][2]={{16.2f,4.9f},{24,4.9f},{27,3.7f},{29,3.5f},{58,3.5f},{58.4f,3.8f},{62,3.8f},{62.2f,2.4f}};
  p.with(Paint,0x4f5c36).lathe({0,0,0},{0,0,1},s,3,30);
  p.with(Steel,0x707070).lathe({0,0,0},{0,0,1},s+2,6,26);
  p.with(Hazard,0xffffff).lathe({0,0,31},{0,0,1},(const float[][2]){{0,3.56f},{3,3.56f}},2,26);
  for(int i=0;i<6;i++){
   Pose r=unit.roll(i*1.0471976f);V n={1,0,0};Pen f=p.with(Gunmetal,0x5a6068).on(r);
   f.quad({.16f,3.4f,48},{.16f,9.6f,55},{.16f,9.6f,60.4f},{.16f,3.4f,60.6f},n,n,n,n,0,1,1,0);
   f.quad({-.16f,3.4f,48},{-.16f,9.6f,55},{-.16f,9.6f,60.4f},{-.16f,3.4f,60.6f},-n,-n,-n,-n,0,1,1,0);
  }
 });
 rocketFlame=shape([&](){
  const float s[][2]={{0,2.4f},{6,4.2f},{18,3},{44,.1f}},t[][2]={{0,1.6f},{8,2.4f},{26,.1f}};
  p.with(Shine,0xff8a2a).lathe({0,0,62},{0,0,1},s,4,14);p.with(Shine,0xfff0c0).lathe({0,0,62},{0,0,1},t,3,12);
 });
}
static void buildCharge(){
 Pen p;Pen wrap=p.with(Putty,0x7b7a4a),tape=p.with(Cloth,0x15171b),poly=p.with(Rubber,0x3b3e3c);
 charge=shape([&](){
  for(int i=-1;i<=1;i++){
   wrap.box({5.35f*i,0,0},{5.1f,19,5},.75f);
   // Folded wrapper ends.
   for(int s=-1;s<=1;s+=2){wrap.box({5.35f*i,9.55f*s,0},{4.3f,.55f,3.6f},.25f);}
  }
  p.with(Print,0xd8d3b0).box({-5.35f,-3.8f,2.52f},{3.9f,8.4f,.14f},.04f);
  p.with(Hazard,0xffffff).box({5.35f,-6.6f,2.52f},{4.4f,2.6f,.14f},.04f);
  for(int s=-1;s<=1;s+=2){tape.box({0,s*6.3f+.7f,0},{16.6f,1.9f,5.45f},.35f);}
  // Timer unit with a dark display, two switches and a stub aerial.
  p.with(Paint,0x2f3432).box({1.6f,1.6f,3.7f},{9,6.4f,2.6f},.5f);
  p.with(Glass,0x101820).box({.4f,2.8f,5.02f},{5.2f,2.4f,.16f},.05f);
  for(int i=0;i<2;i++){poly.box({-1.4f+2.f*i,-.4f,5.05f},{1.3f,.8f,.4f},.15f);}
  p.with(Steel,0x8a8a8a).bolt({5.4f,4.1f,5},{0,0,1},.35f);p.with(Steel,0x8a8a8a).bolt({-2.2f,4.1f,5},{0,0,1},.35f);
  p.with(Gunmetal,0x4a4f57).ring({4.6f,.1f,4.9f},{0,0,1},.5f,.95f,.4f,16);
  poly.rod({5.2f,4.6f,3.9f},{5.2f,6.2f,3.9f},.55f);poly.rod({5.2f,6,3.9f},{5.2f,14.6f,3.9f},.24f,.16f,8);
  {V w[]={{-2.6f,2.6f,4},{-4.4f,3.4f,4.6f},{-5.6f,5.6f,3.6f},{-5.4f,8.2f,2.8f},{-5.3f,9,1}};p.with(Shine,0).with(Paint,0xb1281e).pipe(w,5,.24f,7);}
  {V w[]={{-2.6f,1.2f,4},{-4.8f,1.2f,4.8f},{-6.8f,-.6f,4},{-6.4f,-1.4f,2.6f}};p.with(Paint,0x20242a).pipe(w,4,.24f,7);}
  {V w[]={{5.9f,2.6f,4},{7.4f,3.4f,4.4f},{7.9f,5.2f,3.4f},{6.2f,8.6f,2.7f},{5.4f,9,1}};p.with(Paint,0xc99b1d).pipe(w,5,.24f,7);}
 });
 chargeLamp=shape([&](){p.with(Shine,0xffffff).ball({4.6f,.1f,5.1f},{.55f,.55f,.42f},12);});
 remote=shape([&](){
  {const float s[][2]={{-2.1f,3.4f},{2.4f,3.4f},{3.6f,-9.4f},{-.6f,-9.8f}};poly.slab(s,4,0,3.3f,1);}
  p.with(Paint,0x3a403c).box({0,5.2f,-.4f},{4.4f,4.6f,5.6f},.7f);
  p.with(Hazard,0xffffff).box({0,4.2f,2.46f},{3.2f,1.3f,.14f},.04f);
  p.with(Gunmetal,0x4a4f57).ring({0,7.4f,-.2f},{0,1,0},1.05f,1.6f,.7f,20);
  poly.rod({1.4f,7,-2.2f},{1.4f,9.2f,-2.3f},.5f);p.with(Steel,0x9a9a9a).rod({1.4f,9,-2.3f},{1.6f,20,-2.9f},.17f,.11f,8);p.with(Steel,0x9a9a9a).ball({1.6f,20.1f,-2.9f},{.3f,.3f,.3f},8);
 });
 remoteKey=shape([&](){p.with(Paint,0xc02318).rod({0,0,0},{0,1.7f,0},.98f,.92f,18,.25f);});
 remoteLamp=shape([&](){p.with(Shine,0xffffff).ball({-1.3f,6.6f,2.3f},{.36f,.36f,.3f},10);});
}
static void buildSledge(){
 Pen p;Pen wood=p.with(Wood,0xc08a4e),steel=p.with(Steel,0x808080);
 sledge=shape([&](){
  // Hickory, waisted in the middle and swelling at both ends.
  const float s[][2]={{0,0},{0,1.55f},{.5f,2.0f},{3,2.05f},{10,1.72f},{30,1.55f},{52,1.62f},{66,1.8f},{75,1.95f},{88.4f,1.95f},{88.6f,1.7f},{88.6f,0}};
  Pose oval=unit;oval.x=oval.x*.86f;oval.z=oval.z*1.18f;
  wood.on(oval).lathe({0,-44,0},{0,1,0},s,12,24);
  // Rubber sleeve with collars at the grip.
  const float g[][2]={{0,2.0f},{.3f,2.42f},{2.2f,2.42f},{2.6f,2.16f},{17,1.98f},{17.4f,2.2f},{18.6f,2.2f},{19,1.78f}};
  p.with(Rubber,0x2b2e30).on(oval).lathe({0,-42.6f,0},{0,1,0},g,8,24);
  // Scuffed overstrike guard below the head.
  const float o[][2]={{0,1.95f},{.3f,2.3f},{7,2.4f},{7.4f,2.05f}};
  p.with(Rubber,0x1c1e20).on(oval).lathe({0,29.6f,0},{0,1,0},o,4,24);
  // Forged head: eight-sided cheeks and drawn, domed faces.
  constexpr float y=41;
  const float body[][2]={{-6.1f,4.05f},{-5.7f,4.5f},{5.7f,4.5f},{6.1f,4.05f}};
  p.with(Paint,0x9c2b20).on(unit.move({0,y,0}).roll(.39269908f)).lathe({0,0,0},{0,0,1},body,4,8,true);
  for(int s2=-1;s2<=1;s2+=2){
   const float f[][2]={{5.9f,4.06f},{7.3f,3.55f},{8.3f,3.55f},{9,4.2f},{10.6f,4.45f},{11.4f,4.2f},{11.75f,3.4f},{11.9f,1.8f},{11.95f,0}};
   steel.on(unit.move({0,y,0}).roll(.39269908f)).lathe({0,0,0},{0,0,float(s2)},f,9,8,true);
  }
  steel.box({0,y+4.35f,0},{4.6f,.6f,6.4f},.2f);
  wood.on(oval).rod({0,y+4,0},{0,y+4.95f,0},1.85f);
  steel.box({0,y+4.98f,0},{.55f,.4f,3.4f},.1f);
  p.with(Print,0xd9d4c4).box({4.2f,y,0},{.12f,2.2f,5.4f},.04f);
  p.with(Print,0xd9d4c4).box({-4.2f,y,0},{.12f,2.2f,5.4f},.04f);
 });
}
// A gloved right fist around an upright bar at the origin. Fingers pass the
// front (-Z), the thumb closes over the back.
static void buildHand(){
 Pen p;Pen skin=p.with(Leather,0x4a3f33),pad=p.with(Leather,0x2b2622),shell=p.with(Rubber,0x3a3d3f);
 auto make=[&](float s){
  auto rod=[&](const Pen& q,V a,V b,float r,float e){float l=len(b-a),k[2][2]={{0,r},{l,e}};a.x*=s;b.x*=s;q.lathe(a,b-a,k,2,14);q.ball(b,{e,e,e},12);q.ball(a,{r,r,r},12);};
  auto ball=[&](const Pen& q,V c,V r){c.x*=s;q.ball(c,r,18);};
  ball(skin,{3.1f,-.3f,1.9f},{2.15f,4.7f,3.3f});ball(pad,{1.9f,-1.4f,3.2f},{2.1f,3.7f,1.7f});
  ball(skin,{3.5f,-2.6f,3.4f},{2.0f,3.0f,2.6f});
  for(int j=0;j<4;j++){
   float y=3.25f-j*2.08f,r=j==3?.86f:.98f,in=j==0?.25f:0;
   V a={3.7f,y,.3f},b={3.35f,y-.1f,-2.4f+in},c={.55f,y-.2f,-3.35f+in},d={-2.25f,y-.1f,-2.2f+in},e={-2.75f,y,-.35f};
   rod(skin,a,b,r*1.1f,r);rod(skin,b,c,r,r*.95f);rod(pad,c,d,r*.95f,r*.9f);rod(pad,d,e,r*.9f,r*.78f);
   // Knuckle guards and a seam at each joint.
   V k=b*.55f+a*.45f;k.x=(k.x+.62f)*s;shell.box(k,{.9f,1.45f,2.1f},.35f);
  }
  rod(skin,{2.3f,2.6f,3.4f},{-.4f,3.7f,3.1f},1.42f,1.2f);rod(skin,{-.4f,3.7f,3.1f},{-2.7f,3.4f,1.4f},1.16f,.96f);
  V back={4.95f*s,-1.1f,1.7f};shell.box(back,{.7f,5.2f,3.6f},.32f);
  rod(p.with(Leather,0x3a3128),{3.6f,-3.4f,4.2f},{4,-5,7},2.75f,2.85f);
 };
 handR=shape([&](){make(1);});handL=shape([&](){make(-1);});
 // Knitted cuff and jacket sleeve run from the wrist along -Z... towards +Z.
 cuff=shape([&](){const float s[][2]={{0,2.7f},{.4f,3.35f},{4.4f,3.6f},{5,3.2f}};p.with(Leather,0x211d1a).lathe({0,0,0},{0,0,1},s,4,20);
  p.with(Rubber,0x3a3d3f).box({0,3.5f,2.4f},{3,.6f,2.6f},.25f);});
 arm=shape([&](){
  // Unit length: stretched to the elbow. Folds come from the profile.
  const float s[][2]={{0,3.6f},{.03f,4.3f},{.10f,4.45f},{.16f,4.2f},{.28f,4.75f},{.36f,4.5f},{.52f,5.15f},{.62f,4.95f},{.80f,5.7f},{1.02f,6.2f}};
  p.with(Cloth,0x3f4650).lathe({0,0,0},{0,0,1},s,10,24);
  const float b[][2]={{.205f,4.95f},{.255f,5.05f}};p.with(Cloth,0xff8628).lathe({0,0,0},{0,0,1},b,2,24);
 });
}
static void buildFlak();static void buildGuide();
static void finishWeapon(Part& base,int tool){
 if(isTest&&opt("--export-weapons")){
  char name[48];sprintf(name,"weapon-%d.dat",tool);H f=openf(name,true);
  if(!::put(f,verts+base.first,base.count*sizeof(Vert)))fail("Weapon preview");closef(f);
 }
 const auto* d=WeaponSettings::find(tool);if(!d)return;
 if(d->paint)for(int i=base.first;i<base.first+base.count;i++)if(verts[i].mat==Paint)verts[i].ink=d->paint;
 for(U j=0;j<d->n;j++){const auto& a=d->detail[j];Pen{}.with(a.material,a.colour).box(a.p,a.size);}
 base.count=total-base.first;
}
static void build(){
 if(total)return;
 verts=make<Vert>(room);
 buildGun();buildTube();buildCharge();buildSledge();buildHand();buildFlak();buildGuide();
 logline("WEAPON MESH triangles=%d",total/3);
}

// One hand on a grip and the arm behind it, ending at a point in the world.
static void grip(int who,float side,Pose at,V elbow){
 sleeveTint=who?V{.36f,.035f,.045f}:V{.045f,.058f,.075f};
 put(side<0?handL:handR,at);
 V wrist=at.at({4.05f*side,-5.2f,7.2f}),d=elbow-wrist;float l=len(d);if(l<.001f)return;
 V z=d/l,x=norm(cross(ab(dot(z,norm(at.y)))>.95f?norm(at.x):norm(at.y),z)),y=cross(z,x);float k=len(at.x);
 put(cuff,{wrist-z*(1.1f*k),x*k,y*k,z*k});
 put(arm,{wrist+z*(2.2f*k),x*k,y*k,z*mx(.02f,l-2.2f*k)});
 sleeveTint={-1,0,0};
}
}
