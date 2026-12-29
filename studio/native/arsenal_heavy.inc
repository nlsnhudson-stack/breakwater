// The anti-aircraft gun, the guided missile and the box it is fired from.
namespace ArsenalArt {
static Part flakBody,flakBarrel,flakRound,guide,guideScreen,guideReady,seeker;
static void buildFlak(){
 Pen p;Pen green=p.with(Paint,0x4d5540),metal=p.with(Gunmetal,0x484d55),dark=p.with(Gunmetal,0x2e3238),steel=p.with(Steel,0x8a8a8a),rubber=p.with(Rubber,0x24272a);
 flakBody=shape([&](){
  // Cradle: two receivers side by side, joined by a deep bridge.
  for(int s=-1;s<=1;s+=2){
   green.box({8.5f*s,4,-25},{9.6f,11.5f,36},.9f);metal.box({8.5f*s,10.4f,-24},{7.2f,1.6f,31},.4f);
   dark.box({8.5f*s,4,-6.2f},{8.2f,9.4f,3},.5f);steel.rod({8.5f*s,4,-5},{8.5f*s,4,-2.6f},2.3f,2,20);
   metal.ring({8.5f*s,4,-42.5f},{0,0,-1},2.9f,5.1f,5,26);metal.ring({8.5f*s,4,-48},{0,0,-1},2.8f,4.3f,3,26);
   for(int i=0;i<5;i++)steel.bolt({13.4f*s,1.f+(i&1)*6.4f,-39.f+i*7},{float(s),0,0},.62f);
   for(int i=0;i<6;i++)dark.box({13.35f*s,4,-37.f+i*3.1f},{.5f,5.2f,1.3f},.15f);
   // Ammunition drum on the outside, ribbed like a biscuit tin.
   green.lathe({14.6f*s,3,-22},{float(s),0,0},(const float[][2]){{0,0},{0,11.4f},{.5f,12},{2.6f,12},{2.9f,11.5f},{4.6f,11.5f},{4.9f,12},{7.2f,12},{7.8f,11.3f},{7.8f,4},{8.4f,3.8f},{8.4f,0}},12,34);
   for(int i=0;i<6;i++){const float a=i*1.0472f;metal.box({22.5f*s,3+7.4f*cosf(a),-22+7.4f*sinf(a)},{.5f,1.8f,1.8f},.2f);}
   p.with(Hazard,0xffffff).lathe({22.3f*s,3,-22},{float(s),0,0},(const float[][2]){{0,10.9f},{.12f,9.6f}},2,34);
   p.with(Print,0xd6cfa2).box({8.5f*s,11.3f,-30},{4.6f,.14f,7.4f},.04f);
   // Spade grips on their yoke.
   metal.rod({11.5f*s,1.5f,-5},{11.5f*s,1.5f,2.6f},1.1f);
   rubber.lathe({11.5f*s,-7.4f,3.6f},{0,1,0},(const float[][2]){{0,0},{0,1.7f},{1,2.2f},{3,1.95f},{5,2.15f},{7,1.95f},{9,2.15f},{11,1.95f},{13,2.2f},{14,1.7f},{14,0}},11,20);
   metal.box({11.5f*s,7.4f,2.4f},{3.4f,1.6f,5},.45f);metal.box({11.5f*s,-8.2f,2.4f},{3.4f,1.4f,5},.45f);
   steel.box({9.7f*s,8.6f,3.4f},{1.5f,1,3.2f},.3f);
  }
  metal.box({0,3,-24},{8,6.4f,28},.8f);dark.box({0,7.2f,-20},{4.6f,2.4f,16},.5f);
  metal.box({0,2.2f,-4.4f},{22,3.2f,2.6f},.6f);steel.rod({0,-1,-26},{0,-10,-26},3,3.6f,24);
  // The spider sight: a post, two rings and four wires, with a bead in the middle.
  metal.rod({0,8,-33},{0,19.4f,-33},.8f,.55f,14);
  metal.ring({0,25.6f,-33.4f},{0,0,1},6.1f,6.5f,.7f,40);metal.ring({0,25.6f,-33.3f},{0,0,1},2.9f,3.15f,.5f,32);
  for(int i=0;i<4;i++){const float a=i*1.5708f+.7854f;metal.rod({3.f*cosf(a),25.6f+3.f*sinf(a),-33},{6.3f*cosf(a),25.6f+6.3f*sinf(a),-33},.15f,.15f,8);}
  p.with(Shine,0xffb03a).ball({0,25.6f,-33},{.3f,.3f,.3f},10);
 });
 finishWeapon(flakBody,Arsenal::Flak);
 flakBarrel=shape([&](){
  metal.lathe({0,0,0},{0,0,-1},(const float[][2]){{0,0},{0,2.7f},{10,2.7f},{10.6f,2.3f},{40,1.95f},{74,1.62f},{74.4f,2.1f},{76.4f,2.1f},{76.8f,1.6f}},9,24);
  // Return spring round the breech end and a slotted brake at the mouth.
  for(int i=0;i<11;i++)steel.ring({0,0,-11.5f-i*2.15f},{0,0,-1},2.3f,3.05f,.95f,20);
  metal.lathe({0,0,-76.8f},{0,0,-1},(const float[][2]){{0,1.6f},{.6f,2.9f},{3,3.05f},{3.2f,2.2f},{4.6f,2.2f},{4.8f,3.1f},{7,3.1f},{7.2f,2.2f},{8.6f,2.2f},{8.8f,3.2f},{11.4f,3.3f},{11.8f,3},{11.8f,1.3f}},13,24);
  p.with(Gunmetal,0x050506).rod({0,0,-84},{0,0,-88.7f},1.32f,1.32f,18);
 });
}
static void buildGuide(){
 Pen p;Pen shell=p.with(Paint,0x7a6f52),metal=p.with(Gunmetal,0x454a51),poly=p.with(Rubber,0x2f3331),steel=p.with(Steel,0x8a8a8a);
 guide=shape([&](){
  constexpr float h=11;
  // An eight-sided tube with a foam bumper at each end.
  shell.on(unit.move({0,h,-62}).roll(.39269908f)).lathe({0,0,0},{0,0,1},(const float[][2]){{0,7.6f},{.6f,8.3f},{112,8.3f},{112.6f,7.6f}},4,8,true);
  for(int k=0;k<2;k++){const float z=k?46.f:-65.f;p.with(Rubber,0x191b1d).on(unit.move({0,h,z}).roll(.39269908f)).lathe({0,0,0},{0,0,1},(const float[][2]){{0,7},{.8f,9.6f},{6.4f,9.9f},{7.2f,9.2f},{7.2f,6.8f}},5,8,true);}
  p.with(Gunmetal,0x101214).lathe({0,h,-64.9f},{0,0,1},(const float[][2]){{0,7},{.1f,6.7f},{60,6.7f}},3,30);
  for(int i=0;i<4;i++)metal.on(unit.move({0,h,-44.f+i*24}).roll(.39269908f)).lathe({0,0,0},{0,0,1},(const float[][2]){{0,8.35f},{.3f,8.8f},{2.4f,8.8f},{2.7f,8.35f}},4,8,true);
  p.with(Hazard,0xffffff).on(unit.move({0,h,-53}).roll(.39269908f)).lathe({0,0,0},{0,0,1},(const float[][2]){{0,8.38f},{3.6f,8.38f}},2,8,true);
  p.with(Print,0x2a2a22).box({-8.0f,h+1,-34},{.14f,2.6f,15},.04f);p.with(Print,0x2a2a22).box({0,h+8.05f,12},{4,.14f,14},.04f);
  // Command unit on the left, its screen turned to the eye.
  metal.box({-9.4f,h-1,-10},{3.4f,6.4f,9},.6f);
  p.with(Paint,0x3d4438).box({-16.8f,h+1.4f,-13},{13.4f,13.4f,15},1.5f);p.with(Rubber,0x15171a).box({-16.8f,h+1.8f,-4.9f},{12.2f,10.8f,2.2f},.9f);
  p.with(Glass,0x0c1210).box({-16.8f,h+2.2f,-3.7f},{9.8f,7.8f,.5f},.12f);
  metal.ring({-16.8f,h+3.4f,-20.3f},{0,0,-1},2.7f,3.7f,3,28);p.with(Glass,0x101828).rod({-16.8f,h+3.4f,-20},{-16.8f,h+3.4f,-22},2.8f,2.8f,26);
  metal.ring({-20.6f,h-2.4f,-20.3f},{0,0,-1},1.2f,1.9f,1.6f,20);
  for(int i=0;i<3;i++)poly.box({-20.f+i*3.2f,h-4.1f,-3.7f},{2,1.1f,.7f},.25f);
  // A pistol grip under the tube and one under the box.
  metal.box({0,h-9.6f,-2},{3.6f,3,12},.5f);
  {const float s[][2]={{-2.2f,-.4f},{2.7f,-.4f},{4.9f,-11},{.9f,-11.6f}};poly.slab(s,4,0,3.4f,1.f);}
  {V g[]={{0,-.8f,-8},{0,-3.8f,-7.6f},{0,-4.6f,-6.2f},{0,-4.5f,-1.6f}};metal.pipe(g,4,.34f,8);}
  {V t[]={{0,-.6f,-4.4f},{0,-2,-5},{0,-3.4f,-4.6f}};steel.pipe(t,3,.36f,8);}
  poly.rod({-16.8f,h-5.4f,-13},{-16.8f,h-16.5f,-12},1.75f,1.9f,18,.7f);
  {const float s[][2]={{16,h-7.6f},{34,h-7.6f},{33,h-11},{28,h-12},{19,h-11.2f}};p.with(Rubber,0x26282a).slab(s,5,0,9,1.5f);}
  {V g[]={{3.4f,h+7.6f,-26},{3.4f,h+12,-24},{3.4f,h+12,-12},{3.4f,h+7.6f,-10}};metal.pipe(g,4,.55f,10);}
 });
 finishWeapon(guide,Arsenal::Guided);
 guideScreen=shape([&](){p.with(Shine,0xffffff).box({-16.8f,13.2f,-3.42f},{9,7,.06f},.02f);});
 guideReady=shape([&](){
  p.with(Shine,0xffffff).ring({-16.8f,13.2f,-3.36f},{0,0,1},1.5f,1.72f,.03f,28);
  for(int s=-1;s<=1;s+=2){p.with(Shine,0xffffff).box({-16.8f+2.9f*s,13.2f,-3.34f},{1.7f,.16f,.03f},.01f);p.with(Shine,0xffffff).box({-16.8f,13.2f+2.6f*s,-3.34f},{.16f,1.2f,.03f},.01f);}});
 // The missile, nose at the origin and pointing down -Z.
 seeker=shape([&](){
  p.with(Glass,0x20140c).ball({0,0,5.6f},{5.2f,5.2f,5.6f},24);
  p.with(Steel,0x9a9a9a).lathe({0,0,5},{0,0,1},(const float[][2]){{0,5.2f},{.6f,5.75f},{2.4f,6.2f},{2.8f,6.2f}},4,30);
  p.with(Paint,0xb9b6a8).lathe({0,0,7.8f},{0,0,1},(const float[][2]){{0,6.2f},{48,6.2f}},2,30);
  p.with(Paint,0xc23a22).lathe({0,0,16},{0,0,1},(const float[][2]){{0,6.26f},{3,6.26f}},2,30);p.with(Hazard,0xffffff).lathe({0,0,44},{0,0,1},(const float[][2]){{0,6.26f},{4,6.26f}},2,30);
  p.with(Paint,0x4c5148).lathe({0,0,55.8f},{0,0,1},(const float[][2]){{0,6.2f},{.4f,6.5f},{58,6.5f},{62,5.8f}},4,30);
  p.with(Steel,0x5a5148).lathe({0,0,117},{0,0,1},(const float[][2]){{0,3.6f},{1,4.4f},{7,5.1f},{7.2f,4.6f},{1,3.2f}},5,26);
  for(int i=0;i<4;i++){Pose r=unit.roll(.7854f+i*1.5708f);V n={1,0,0};Pen f=p.with(Gunmetal,0x5a6068).on(r);
   for(int s=-1;s<=1;s+=2){V o={.22f*s,0,0};
    f.quad(V{0,6,30}+o,V{0,15,42}+o,V{0,15,47}+o,V{0,6,50}+o,n*float(s),n*float(s),n*float(s),n*float(s),0,1,1,0);
    f.quad(V{0,6.3f,88}+o,V{0,19,104}+o,V{0,19,113}+o,V{0,6.3f,115}+o,n*float(s),n*float(s),n*float(s),n*float(s),0,1,1,0);}
  }
 });
}
}
