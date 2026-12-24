// The three berths on the outer Thames. Local +z always goes inland.
// Included in HighStreet after the courtyard and harbour furniture helpers.
namespace Wharves {
namespace G=Haven::Grounds;
constexpr F port[]={
 {{4900,.11f,-90},1,0,0,street}, // trawler
 {{4700,.11f,92},-1,0,0,street}, // freight
 {{4610,.11f,-90},1,0,0,street}  // passenger
};
constexpr int span[]={42,74,64},rear[]={42,76,62};
constexpr U yellow=0xe5b146,green=0x34675b,ice=0xc9e0dd;
static void hedge(F f,int n){
 for(int i=0;i<n;i++){
  int t=hash(i+993)%7;
  f.b(i*1.975f,0,0,1.98f,.26f,.992f,0x88634e,brick);
  f.b(i*1.975f,.26f,0,1.987f,.881f+t*.024f,1.12f,tint(0x426237,t*3),leaf);
  f.b(i*1.975f,1.14f+t*.024f,0,1.839f,.183f,.971f,tint(0x557839,t*3),leaf);
 }
}
static void capstan(F f){
 f.b(0,0,0,.883f,.087f,.782f,iron,metal);
 f.b(0,.086f,0,.482f,.457f,.488f,iron,metal);
 f.b(0,.54f,0,.961f,.179f,.621f,yellow,metal);
 for(int s=-1;s<=1;s+=2)f.b(.338f*s,.087f,0,.095f,.063f,.109f,steel,metal);
}
static void ring(F f){
 f.b(0,0,0,.11f,1.59f,.11f,teal,metal);
 f.b(0,1.36f,-.077f,.46f,.081f,.141f,iron,metal);
 f.b(0,1.595f,0,.317f,.073f,.315f,cream,metal);
 for(int i=0;i<16;i++){
  float a=i*Marks::tau/16;
  f.b(.384f*cosf(a),.946f+.384f*sinf(a),-.177f,.17f,.171f,.137f,i%4?0xea5e29:cream,lit);
 }
}
static void apron(int count){
 // Each original 4 m quay wall has its own river edge. Use its landward
 // face rather than a straight line that would overhang the channel.
 V roots[128];int trees=0;
 int walls[3][40]={},n[3]={};
 for(int i=0;i<count;i++){
  const auto& b=boxes[i];V p=b.p;
  if(p.x<4530||p.x>4950||ab(p.z)>180)continue;
  if((b.flags&2048)&&p.y-.5f*b.s.y<.115f&&trees<128)roots[trees++]=p;
  if(b.flags||b.group||b.rgb!=0x92836c||b.s.x!=4||b.s.z!=2.25f)continue;
  for(int k=0;k<3;k++)if(ab(p.x-port[k].o.x)<span[k]&&ab(p.z-port[k].o.z)<17&&n[k]<40)
   walls[k][n[k]++]=i;
 }
 for(int k=0;k<3;k++){
  F f=port[k];
  for(int j=0;j<n[k];j++){
   const Box& wall=boxes[walls[k][j]];
   float x=(wall.p.x-f.o.x)*f.dx,foot=(f.o.z-wall.p.z)*f.dx+.5f*wall.s.z;
   float back=float(rear[k])-(ab(x)>span[k]-15?10:0);
   int slabs=1+int((back-foot)*.204f);
   float d=(back-foot)/slabs;
   for(int i=0;i<slabs;i++){
    float z=foot+(i+.5f)*d;
    V p=f.at(x,0,z);bool trunk=false;
    for(int t=0;t<trees;t++)if(ab(roots[t].x-p.x)<2.42f&&ab(roots[t].z-p.z)<.5f*d+.54f)trunk=true;
    if(!trunk){
     U c=k==0?0xa39781:k==1?0x838687:0xb4ad9f;
     f.b(x,-.11f,z,4,.11f,d,tint(c,int(hash(i*92+j)%10)-5),0);
    }
   }
   // Keep the central ten metres clear for V disembarkation on the wall.
   if(ab(x)<5)continue;
   f.b(x,0,foot-1.912f,3.601f,.017f,.118f,yellow,lit);
   if(j%3==1)capstan(f.sub(x,0,foot-1.262f));
   if(j%6==3)ring(f.sub(x,0,foot-.592f));
   if(j%5==2)Marks::lampPost(f.sub(x,0,foot-.48f),4.77f,teal);
  }
  for(int s=-1;s<=1;s+=2){
   hedge(f.sub(s*6,0,rear[k]-2,s>0?0:2),(span[k]-20)/2);
   hedge(f.sub(s*(span[k]-3),0,k==2?29:11,3),(rear[k]-(k==2?42:24))/2);
  }
 }
 logline("LONDON QUAY walls=%d,%d,%d tree roots=%d",n[0],n[1],n[2],trees);
}

static F building(F f,int id){
 f.kind=0;return f.owner(id);
}
static void terminal(F a){
 // Glazed arrivals hall and a clear way through to the taxi rank behind.
 F f=building(a.sub(0,0,24),94840);
 for(int s=-1;s<=1;s+=2){
  Marks::curtain(f.sub(0,0,s*9,s>0?2:0),36,6.58f,7,5.12f,navy);
  Marks::curtain(f.sub(s*18,0,0,s>0?3:1),18,6.58f,4,0,navy);
  f.b(0,5.82f,s*9.172f,36.61f,.75f,.285f,navy,metal);
  for(int i=-2;i<=2;i++){
   float x=i*6.552f;
   if(s==1)f.b(x,6.545f,0,.243f,.41f,18.31f,navy,metal);
   mount(f.sub(x,0,s*4.746f),6.545f,cream,true);
  }
  // Contrasting threshold, canopy with inset roof lights, and queue posts.
  F entry=f.sub(0,0,s*9.21f,s>0?2:0);
  entry.b(0,0,0,4.976f,.024f,2.633f,0x537f88,lit);
  entry.b(0,3.859f,-2.14f,19.31f,.22f,4.659f,glass,pane);
  for(int k=-3;k<=3;k++)entry.b(k*3.125f,3.689f,-2.132f,.194f,.172f,4.644f,navy,metal);
  for(int t=-1;t<=1;t+=2){
   entry.b(t*9.37f,0,-4.013f,.251f,3.7f,.25f,navy,metal|post);
   Courts::bed(entry.sub(t*7.561f,0,-3.895f),144+t);
   for(int k=0;k<3;k++)G::bollard(entry.sub(t*(3.1f+k*.883f),0,-4.079f));
  }
  Marks::panel(entry.sub(0,3.55f,-4.52f),"THAMES TERMINAL",19.47f,1.293f,navy);
  Marks::panel(entry.sub(0,2.926f,-.052f),s>0?"DEPARTURES":"ARRIVALS",4.671f,.65f,green);
 }
 Marks::vault(f.sub(0,6.58f,0),36.55f,4.689f,18.55f,0xc6d4d7);
 Marks::face(f.sub(0,8.41f,-9.438f),1.243f);
 for(int k=0;k<3;k++)for(int i=0;i<2;i++){
  Marks::seats(f.sub(-6.17f-i*6.17f,0,k*3.237f-4.82f),7,k==2?teal:navy);
  Marks::seats(f.sub(-6.17f-i*6.17f,0,k*3.237f-4,2),7,teal);
 }
 for(int k=0;k<3;k++){
  F desk=f.sub(5.74f+4.28f*k,0,3.81f);
  desk.b(0,0,0,3.844f,1.01f,1.09f,navy,metal);
  desk.b(0,1.01f,0,3.953f,.113f,1.212f,oak,wood);
  desk.b(.7f,1.123f,0,.674f,.417f,.146f,iron,metal);
  desk.b(.7f,1.143f,-.082f,.604f,.365f,.028f,glass,pane);
  desk.b(0,0,4.31f,4.19f,3.577f,.285f,teal,wood);
  Marks::panel(desk.sub(0,2.63f,4.107f),k==0?"TICKETS":k==1?"CHECK IN":"BAGS",3.88f,.84f,navy);
  seat(desk.sub(.565f,0,1.46f,2),navy);
 }
 for(int i=0;i<4;i++){
  F q=f.sub(4.023f+4.141f*i,0,0);
  for(int k=0;k<4;k++)G::bollard(q.sub(0,0,-k*1.57f));
  q.b(0,.727f,-2.355f,.053f,.084f,4.72f,teal,lit);
 }
 for(int s=-1;s<=1;s+=2){
  F h=a.sub(24.18f*s,0,15);
  Marks::flag(h.sub(0,0,-3.62f),10.3f,s>0?navy:red);
  G::shelter(h,s>0?"RIVER BUS":"TOURS",teal);
  Courts::tree(h.sub(0,0,7),43+s);
  Courts::tree(h.sub(0,0,14),163+s);
  Courts::bench(h.sub(0,0,10.51f),oak);
  for(int k=0;k<3;k++)G::parked(a.sub((8.12f+k*6.558f)*s,0,43.72f,1),k+4,true);
  Marks::lampPost(a.sub(26*s,0,43),5.68f,navy);
 }
 G::shelter(a.sub(12,0,39.34f,2),"TAXIS",navy);
 G::shuttle(a.sub(-13,0,50.34f,1),false);
 for(int i=-3;i<=3;i++)a.b(i*.863f,0,45.669f,.492f,.019f,13.174f,chalk,lit);
 for(int i=-4;i<=4;i++)G::parked(a.sub(35.91f,0,27.65f+i*3.39f,3),i+31);
 for(int i=-5;i<=4;i++)a.b(35.91f,0,29.345f+i*3.39f,5.631f,.017f,.085f,chalk,lit);
}
static void warehouse(F a){
 F f=building(a.sub(0,0,48),94841);
 // Three open loading aisles separated by full-height pallet shelving.
 for(int s=-1;s<=1;s+=2){
  F side=f.sub(s*23.86f,0,0);
  side.b(0,0,0,.291f,2.816f,28,0x914c3e,brick);
  side.b(0,2.816f,0,.292f,3.197f,28,0x426473,metal);
  side.b(0,6.013f,0,.141f,1.428f,28,glass,pane);
  side.b(0,7.441f,0,.299f,1.591f,28,0x426473,metal);
  for(int i=-6;i<=6;i++)side.b(0,0,i*2.28f,.444f,9.047f,.192f,navy,metal|post);
  for(int i=-2;i<=2;i++){
   F rack=f.sub(8*s,0,5.06f*i);
   for(int x=-1;x<=1;x+=2)for(int z=-1;z<=1;z+=2)
    rack.b(x*2.488f,0,z*2.295f,.15f,8.974f,.143f,teal,metal|post);
   for(int k=0;k<4;k++){
    rack.b(0,1.878f*k,0,5.117f,.149f,4.71f,yellow,metal);
    for(int z=-1;z<=1;z+=2){
     F pallet=rack.sub(0,.149f+1.878f*k,1.077f*z);
     pallet.b(0,0,0,4.516f,.167f,1.978f,oak,wood);
     pallet.b(0,.167f,0,4.4f,1.23f,1.886f,accent(i+15*k+s*7),wood);
     for(int j=-1;j<=1;j+=2)pallet.b(1.419f*j,.164f,0,.078f,1.246f,1.928f,steel,metal);
    }
   }
  }
  F front=f.sub(0,0,13.84f*s,s>0?2:0);
  for(int k=-1;k<=1;k++){
   F gate=front.sub(k*16,0,0);
   gate.b(0,5.351f,0,16,3.699f,.324f,0x426473,metal);
   for(int j=-1;j<=1;j+=2){
    gate.b(j*6.338f,0,0,3.324f,5.351f,.334f,0x914c3e,brick);
    gate.b(j*4.707f,0,-.163f,.173f,5.4f,.261f,yellow,metal|post);
    for(int i=0;i<6;i++)gate.b(j*4.707f,.145f+i*.433f,-.302f,.174f,.169f,.031f,iron,metal);
   }
   for(int i=0;i<5;i++)gate.b(0,5.183f+i*.172f,-.215f,9.295f,.16f,.147f,steel,metal);
   gate.b(0,6.12f,-.933f,11.2f,.231f,2.241f,slate,metal);
   mount(gate.sub(0,0,-1.128f),6.12f,cream);
  }
  Marks::panel(front.sub(0,6.704f,-.222f),"THAMES FREIGHT",23,1.687f,navy);
 }
 for(int i=-1;i<=1;i++){
  Marks::vault(f.sub(i*16,9.044f,0),16.017f,2.738f,28.2f,0x92a1ac);
  for(int j=-2;j<=2;j++){
   F truss=f.sub(i*16,0,j*5.721f);
   truss.b(0,8.729f,0,16,.32f,.261f,navy,metal);
   mount(truss,8.729f,cream,true);
  }
 }
}
static void freight(F a){
 warehouse(a);
 constexpr U paint[]={0x25605b,0x944435,0x39587b,0xce9728,0x8e362a,0x518188};
 for(int s=-1;s<=1;s+=2){
  float x=s>0?43.f:-35.f;
  F crane=a.sub(x,0,4);
  Marks::gantry(building(crane.sub(0,.061f,0),s>0?94842:94843));
  for(int j=-1;j<=1;j+=2)crane.b(j*4.077f,0,8,.329f,.061f,28,iron,metal);
  for(int strip=0;strip<2;strip++)for(int i=0;i<4;i++)for(int k=0;k<4;k++){
   float u=strip?(32.07f+6.92f*i):(53.82f+6.89f*(i%3));
   if(!strip&&i==3)continue;
   if(!strip&&k==3&&((s>0&&i==1)||(s<0&&i==0)))continue; // orchard gaps
   float v=(strip?36.6f:6.18f)+3.169f*k;
   F box=a.sub(s*u,0,v);
   U h=hash(i+17*k+291*s+81*strip);
   int tiers=1+int(h%3);
   for(int t=0;t<tiers;t++)Marks::container(box.sub(0,t*2.6f,0),paint[(h+t)%6],t==0&&i==0&&k==0);
  }
  G::flood(a.sub(61.8f*s,0,26),13.5f);
  G::flood(a.sub(52.61f*s,0,54),10.7f);
  for(int j=0;j<4;j++)a.b(s*26.7f,0,22+j*9,.144f,.012f,4.213f,chalk,lit);
  for(int i=-1;i<=1;i++)a.b(i*16+s*2.623f,0,26,.132f,.017f,14.612f,yellow,lit);
 }
 G::wagon(a.sub(16,0,26,2),green,paint[1]);
 G::wagon(a.sub(-16,0,29,2),navy,paint[3]);
 G::wagon(a.sub(11,0,4,1),ox,paint[4]);
}
static void fishBox(F a,U c,bool filled){
 a.b(0,0,0,1.13f,.298f,.798f,c,lit);
 a.b(0,.294f,0,1.173f,.062f,.828f,tint(c,17),lit);
 for(int s=-1;s<=1;s+=2)a.b(0,.19f,s*.398f,.3f,.061f,.016f,iron,lit);
 if(!filled)return;
 a.b(0,.356f,0,1.051f,.027f,.719f,ice,lit);
 for(int i=-2;i<=2;i++){
  F fish=a.sub(.193f*i,.383f,0);
  fish.b(0,0,0,.136f,.068f,.445f,i&1?0x839fa5:0x577b8a,metal);
  fish.b(0,0,.268f,.172f,.045f,.116f,steel,metal);
  fish.b(0,.065f,-.15f,.037f,.023f,.036f,iron,metal);
 }
}
static void market(F a){
 // A fish auction shed with open counters, ice crates and a landing derrick.
 F f=building(a.sub(-12,0,19),94844);
 for(int s=-1;s<=1;s+=2){
  f.b(s*13.849f,0,0,.294f,5.48f,14,0xa46048,brick);
  f.b(7.98f*s,0,6.835f,12.032f,5.48f,.327f,0xa46048,brick);
  f.b(s*13.933f,4.775f,0,.266f,.491f,14.458f,teal,wood);
  for(int i=0;i<3;i++){
   F stall=f.sub((3.8f+i*3.758f)*s,0,-3.97f);
   stall.b(0,0,0,3.598f,.786f,1.172f,teal,wood);
   stall.b(0,.785f,0,3.661f,.092f,1.28f,steel,metal);
   for(int j=-1;j<=1;j++)fishBox(stall.sub(1.203f*j,.877f,0),chalk,true);
   for(int j=-1;j<=1;j++)for(int k=0;k<=i;k++)
    fishBox(stall.sub(1.185f*j,k*.356f,8.124f),k&1?teal:yellow,false);
   mount(stall,5.336f,cream,true);
  }
  f.b(0,4.367f,s*6.89f,28,1.115f,.257f,teal,metal);
 }
 f.b(0,2.801f,6.835f,3.987f,2.681f,.327f,0xa46048,brick);
 f.b(0,5.334f,0,28,.151f,14,steel,metal);
 Marks::vault(f.sub(0,5.48f,0),28.371f,3.19f,14.29f,0x6a8b89);
 for(int i=-3;i<=3;i++){
  f.b(4.53f*i,0,-6.834f,.198f,5.34f,.224f,teal,metal|post);
  for(int j=-2;j<=2;j++){
   f.b(4.022f*i+.804f*j,3.86f,-8.863f,.805f,.196f,4.064f,(i+j)&1?cream:0x397e77,wood);
   f.b(4.022f*i+.804f*j,3.642f,-10.855f,.805f,.222f,.093f,(i+j)&1?cream:0x397e77,wood);
  }
 }
 Marks::panel(f.sub(0,4.163f,-7.116f),"FISH MARKET",15,1.751f,navy);
 for(int k=0;k<4;k++){
  F pile=a.sub(10.452f+3.112f*k,0,2.21f);
  for(int i=-1;i<=1;i+=2)for(int j=0;j<k+2;j++)
   fishBox(pile.sub(.613f*i,.356f*j,0),j&1?teal:yellow,j==k+1);
 }
 F rig=building(a.sub(23,0,1.48f),94845);
 rig.b(0,0,0,3.1f,.482f,3.13f,iron,metal);
 rig.b(0,.482f,0,1.344f,8.869f,1.338f,yellow,metal|post);
 rig.b(-3.2f,7.272f,0,12.42f,.922f,.922f,yellow,metal);
 rig.b(1.873f,6.141f,0,2.33f,1.13f,2.089f,slate,metal);
 Marks::bar(rig,{0,9.35f,0},{-9.134f,8.213f,0},.097f,iron);
 rig.b(-8.53f,4.148f,0,.074f,3.127f,.078f,iron,metal);
 rig.b(-8.53f,3.48f,0,.502f,.694f,.436f,yellow,metal);
 G::wagon(a.sub(23,0,21,3),teal,chalk);
 G::shelter(a.sub(-31,0,15),"LANDING",green);
 Marks::lampPost(a.sub(-30,0,22),5,teal);
 G::flood(a.sub(27,0,12),8.646f);
}

// The existing road runs along a terraced 20 m ridge.
// Finish on its grass verge, keeping all original lanes and kerbs intact.
static void link(F a,float run,float ground=0,float start=0){
 int strips=1+int(run/9);
 if(start!=ground)strips=20;
 float pitch=run/strips;
 for(int i=0;i<strips;i++){
  float rise=(start-ground)*(strips-i-.5f)/strips;
  F q=a.sub((i+.5f)*pitch,ground+rise,0);
  q.b(0,-.11f-rise,0,pitch,.11f+rise,7.12f,0x565d5e,2);
  for(int s=-1;s<=1;s+=2){
   q.b(0,-.11f-rise,4.29f*s,pitch,.172f+rise,1.46f,0xb7ae9f,0);
   q.b(0,0,3.29f*s,pitch,.014f,.083f,cream,lit);
  }
  if((strips==20&&i%5<2)||strips!=20)q.b(0,0,0,strips==20?pitch:1.746f,.012f,.093f,chalk,lit);
 }
}
static void approach(int s){
 constexpr float h[2][17]={
  {20,19.75f,17.6f,15.45f,13.3f,11.15f,9,8.25f,7.5f,6.75f,5.75f,4.75f,3.5f,2.5f,1.5f,.75f,.25f},
  {20,20,20,20,20,18.65f,16.5f,14.45f,12.3f,10.15f,8,6,4.25f,2.75f,1.5f,.75f,.25f}
 };
 const float* y=h[s>0];
 float z=s>0?430.f:-410.f,back=s>0?238.f:-222.f;
 F a={{0,.11f,z},1,0,0,street};
 link(a.sub(4071.7f,0,0),8.3f,20,20);
 for(int i=1;i<=17;i++){
  float g=i==17?0:y[i];
  F segment=a.sub(4060.f+i*20,0,0);
  link(segment,20,g,y[i-1]);
  if(i%2)Marks::lampPost(segment.sub(10.5f,.062f+g+(y[i-1]-g)*.475f,4.67f),5.36f,iron);
 }
 link(a.sub(4420,0,0),66.98f);
 F junction=a.sub(4492,0,0);
 junction.b(0,-.11f,0,10.04f,.11f,10.04f,0x565d5e,2);
 link(junction.sub(0,0,s*5.02f,-s),ab(z-back)-10.04f);
 F b={{4492,.11f,back},1,0,0,street};
 b.b(0,-.11f,0,10.04f,.11f,10.04f,0x565d5e,2);
 for(int i=0;i<5;i++)Marks::lampPost(b.sub(-4.72f,.062f,-s*(15+i*36)),5.31f,teal);
 float last=4497.02f;
 for(int j=2;j>=0;j--){
  if((s>0)!=(j==1))continue;
  float x=port[j].o.x;
  link(b.sub(last-4492,0,0),x-5.02f-last);
  b.b(x-4492,-.11f,0,10.04f,.11f,10.04f,0x565d5e,2);
  float reach=ab(back)-ab(port[j].o.z)-rear[j]-5.02f;
  link(port[j].sub(0,0,float(rear[j]),3),reach);
  last=x+5.02f;
 }
 for(int i=0;i<(s>0?6:12);i++){
  F lamp=b.sub(16.772f+32*i,.062f,-4.68f);
  Marks::lampPost(lamp,5.42f,teal);
 }
}
static void fence(F f,int n){
 for(int i=0;i<n;i++){
  F b=f.sub(4*i,0,0);
  b.b(0,0,0,.131f,2.16f,.136f,iron,metal);
  for(int k=0;k<3;k++)b.b(2,.19f+.851f*k,0,4,.062f,.066f,teal,metal);
  for(int k=1;k<12;k++)b.b(k/3.f,.074f,0,.038f,2,.037f,teal,metal);
 }
 f.b(4*n,0,0,.132f,2.154f,.136f,iron,metal);
}
static void depot(F a,int id,U c,const char* name){
 // Two open shutter bays, roof lights, loading lanes and pallet racks.
 F f=building(a,id);
 f.b(0,0,10.92f,36,7.68f,.16f,c,metal);
 for(int s=-1;s<=1;s+=2){
  f.b(s*17.9f,0,0,.202f,7.68f,22,c,metal);
  for(int i=-4;i<=4;i++)f.b(s*18.02f,0,i*2.694f,.146f,7.77f,.174f,slate,metal|post);
  F bay=f.sub(s*9,0,0);
  Marks::vault(bay.sub(0,7.68f,0),18,2.374f,22.38f,0x818e90);
  bay.b(0,5.14f,-10.853f,18,2.54f,.32f,c,metal);
  for(int k=-1;k<=1;k+=2){
   bay.b(k*6.41f,0,-10.853f,5.18f,5.14f,.32f,0x995948,brick);
   bay.b(k*3.815f,0,-11.027f,.246f,5.22f,.196f,yellow,metal|post);
   bay.b(k*3.483f,0,-16.54f,.128f,.021f,10.962f,cream,lit);
  }
  for(int i=0;i<4;i++){
   F rack=bay.sub(-6.63f,0,-7+i*4.31f);
   for(int j=0;j<3;j++){
    rack.b(0,j*1.64f,0,3.52f,.14f,3.97f,yellow,metal);
    rack.b(0,j*1.64f+.14f,0,3.31f,1.5f,3.75f,accent(id+j+i),wood);
   }
  }
  bay.b(0,7.52f,0,.26f,.177f,21.77f,steel,metal);
  mount(bay,7.52f,chalk,true);
 }
 Marks::panel(f.sub(0,5.53f,-11.082f),name,22,1.661f,navy);
}
static void service(F f,int id,U c,const char* name,bool freightYard){
 // Clear access across the front of every store, gated perimeter behind.
 for(int i=-3;i<=3;i++)for(int j=-3;j<=3;j++)
  f.b(i*10,-.11f,j*7,10,.11f,7,tint(0x99978f,int(hash(i+31*j)%7)),0);
 fence(f.sub(-34,0,23.59f),17);
 for(int s=-1;s<=1;s+=2){
  fence(f.sub(s*34,0,-8.41f,3),8);
  hedge(f.sub(s*32.72f,0,-7.51f,3),16);
  hedge(f.sub(s*32.2f,0,-23.39f,s>0?2:0),10);
  Marks::lampPost(f.sub(s*11.92f,0,-23.43f),5.68f,iron);
 }
 depot(f.sub(-6,0,4),id,c,name);
 G::wagon(f.sub(-15,0,-13.51f,2),c,cream);
 for(int i=0;i<2;i++)for(int j=0;j<4;j++){
  F b=f.sub(17.33f+i*7.09f,0,1.22f+j*3.372f);
  if(freightYard){
   for(int k=0;k<=int(hash(id+j+i)%3);k++)Marks::container(b.sub(0,2.6f*k,0),accent(i*66+j+k+id),false);
  }else if(!i)G::parked(b.sub(0,0,0,1),id+j);
 }
 if(!freightYard)G::shuttle(f.sub(25,0,6),false);
 G::flood(f.sub(28,0,18),9);
}
static void hinterland(){
 approach(-1);approach(1);
 // Shelter belts between the working yards and open land along the
 // edge of the estuary. Both strips sit on the original level flats.
 for(int s=-1;s<=1;s+=2){
  for(int lane=0;lane<3;lane++)for(int k=0;k<49;k++){
   U key=hash(8151+k+103*lane+903*s);
   if(key%7==0)continue;
   float x=4512.f+8.58f*k+lane*1.72f+.25f*(key%9);
   float z=s*(255.f+lane*9.62f+3.65f*sinf(k*.45f)+.29f*((key>>8)%13));
   F site={{x,-.008f,z},1,0,0,street};
   tree(site.item(),key%221,1.35f+.072f*((key>>5)%14));
  }
  for(int i=0;i<13;i++)if(i!=6){
   F rail={{4514.f+i*31.6f,0,s*247.f},1,0,0,street};
   hedge(rail.item(),16);
  }
 }
 service({{4553,.11f,-187},-1,0,0,street},94846,0x52736f,"PORT SERVICES",0);
 service({{4662,.11f,-187},-1,0,0,street},94847,0x5d7480,"PARCEL DEPOT",1);
 service({{4848,.11f,-187},-1,0,0,street},94848,0x4a716c,"COLD STORE",1);
 service({{4645,.11f,204},1,0,0,street},94849,0x496270,"BONDED STORE",1);
 // Short spurs tie the service aprons to the same approach as the quay.
 for(int i=0;i<4;i++){
  float x=i==0?4553.f:i==1?4662.f:i==2?4848.f:4645.f;
  float z=i==3?228.5f:-211.5f;
  F spur={{x,.11f,z},1,0,0,street};
  spur.b(0,-.11f,i==3?2.24f:-2.74f,14,.11f,i==3?4.48f:5.48f,0x565d5e,2);
 }
}
}
static void londonWharves(int originalCount){
 using namespace Wharves;
 int start=length;
 apron(originalCount);
 market(port[0]);freight(port[1]);terminal(port[2]);
 hinterland();
 logline("LONDON WHARVES rows=%d",length-start);
}
