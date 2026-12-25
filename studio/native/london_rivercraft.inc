// Local X forward and Z starboard. Part stays the 32-byte life.bin
// record. Only generated fittings use the upper material bits.
namespace Rivercraft {
static U taper(U mat,float aft,float fore){
 float wide=mx(aft,fore);
 if(wide<=0)return mat;
 U q=U(clamp(ab(aft-fore)/wide*255,0,254));
 return q?mat|0x40000000u|(aft<fore?0x01000000u:0u)|(q<<16):mat;
}
static U angle(U mat,U axis,float radians){
 radians-=6.283185307f*fl((radians+3.14159265f)/6.283185307f);
 return mat|(axis<<28)|(U(int(clamp(radians,-3.15f,3.15f)*1024)+4096)<<15);
}
static U tilt(U mat,float radians){return angle(mat,1,radians);}
static U yaw(U mat,float radians){return angle(mat,2,radians);}
static U roll(U mat,float radians){return angle(mat,3,radians);}
// The three axes of a fitting that is turned. The fifth kind is a plate of a
// hull's side: how far it runs outwards for each metre forward and upward.
struct Facing {V f,u,r;};
static Facing facing(U mat){
 const U kind=mat>>28;
 if(kind==5){
  float x=(int((mat>>18)&1023)-512)*(1.f/256),y=(int((mat>>8)&1023)-512)*(1.f/256);
  V r=norm(V{-x,-y,1}),f=norm(V{1,0,x});return {f,cross(r,f),r};
 }
 float a=(int((mat>>15)&8191)-4096)*(1.f/1024),c=cosf(a),s=sinf(a);
 if(kind==1)return {{c,s,0},{-s,c,0},{0,0,1}};
 if(kind==2)return {{c,0,-s},{0,1,0},{s,0,c}};
 if(kind==3)return {{1,0,0},{0,c,s},{0,-s,c}};
 return {{1,0,0},{0,1,0},{0,0,1}};
}
template<class P,class Frame>static void shaped(const P& p,V at,float heading,const Frame& frame){
 U kind=p.mat>>28,mat=p.mat&255,paint=p.rgb|0x08000000u;
 float trim=frame.trim,bank=frame.roll;
 if(kind==4){
  U q=(p.mat>>16)&255;
  paint|=0x80000000u|((q&3)<<24)|((p.mat&0x01000000u)<<4);
  mat|=0xc000u|((q>>2)<<8);
 }else if(kind==5){
  auto s=facing(p.mat);V f=frame.turn(s.f),u=frame.turn(s.u),r=frame.turn(s.r);
  heading+=atan2f(-f.z,f.x);trim=atan2f(f.y,__builtin_sqrtf(f.x*f.x+f.z*f.z));bank=atan2f(-r.y,u.y);
 }else{
  float a=(int((p.mat>>15)&8191)-4096)*(1.f/1024);
  if(kind==3)bank+=a;
  else if(!bank&&!trim){if(kind==1)trim=a;else heading+=a;}
  else{
   // Rotate the local fitting first, then recompose its orthonormal
   // frame in the renderer's yaw / tilt / roll order as the boat heels.
   float c=cosf(a),s=sinf(a);
   V f=frame.turn(kind==1?V{c,s,0}:V{c,0,-s});
   V u=frame.turn(kind==1?V{-s,c,0}:V{0,1,0});
   V r=cross(f,u);
   heading+=atan2f(-f.z,f.x);
   trim=atan2f(f.y,__builtin_sqrtf(f.x*f.x+f.z*f.z));
   bank=atan2f(-r.y,u.y);
  }
 }
 emit({at,p.h,paint,mat|(U(int(bank*8192))<<16),heading,trim});
}
constexpr U navy=0x173044,porcelain=0xf2eee1,bar=0xb7c4c7,steel=0x64727a,teak=0xb37b4d,
 bronze=0xd5a557,black=0x192127,pane=0x335c6e,lit=0xffefc9,safety=0xf46627,oxblood=0x833e39;
constexpr int budget=740;
struct Yard {
 Part* strip;
 int n,k;
 U coat;
 void b(float x,float y,float z,float l,float h,float w,U c,U m=4){
  if(n==budget||!(l>0&&h>0&&w>0))fail("River panel envelope");
  strip[n++]={{x,y,z},{l,h,w},c,m};
 }
 void rail(float start,float end,float y,float z,float h,int posts){
  for(int i=0;i<=posts;i++)b(start+(end-start)*i/posts,y+h*.5f,z,.047f,h,.047f,bar);
  b((start+end)*.5f,y+h,z,end-start+.04f,.062f,.064f,teak,6);
  b((start+end)*.5f,y+h*.54f,z,end-start,.026f,.028f,bar);
 }
 void tube(float x0,float z0,float x1,float z1,float y,float d,U c){
  float dx=x1-x0,dz=z1-z0;
  b((x0+x1)*.5f,y,(z0+z1)*.5f,__builtin_sqrtf(dx*dx+dz*dz)+.012f,d,d,c,yaw(4,atan2f(-dz,dx)));
 }
 void cleat(float x,float y,float z,float size){
  b(x,y+.019f,z,.32f*size,.038f,.16f*size,black);
  for(int j=-1;j<=1;j+=2)b(x+j*.084f*size,y+.075f,z,.046f*size,.104f,.082f*size,bar);
  b(x,y+.129f,z,.44f*size,.045f,.075f*size,bar);
 }
 // Continuous waterline and deck plan. Short transverse stations keep the
 // cut geometry close to the curved surface even at the stem. The original
 // hollow hulls, four chambers and the tunnel between floats remain intact.
 void bow(float a,float tip,float z,float width,float deck,float draft,U c){
  int steps=k<2?9:k==2?13:16;
  float curve=k==2?.33f:k<2?.59f:k==3?.7f:1.11f;
  float x0=a,w0=width;
  for(int j=1;j<=steps;j++){
   float t=float(j)/steps,x1=a+(tip-a)*t;
   float w1=width*(1-.955f*t+curve*t*(1-t));
   float x=(x0+x1)*.5f,l=x1-x0;
   float keel=-draft*(1-(k==2?.19f:.43f)*t*t);
   float rim=k<2?.058f:.113f;
   U shape=taper(4,w0,w1);
   b(x,(keel-.066f)*.5f,z,l,-.066f-keel,2*w0,oxblood,shape);
   b(x,(deck-rim-.066f)*.5f,z,l,deck-rim+.066f,2*w0,c,shape);
   b(x,deck-rim*.5f,z,l,rim,2*w0,k==3||k<2?teak:steel,taper(6,w0,w1));
   for(int s=-1;s<=1;s+=2){
    float za=z+s*w0,zb=z+s*w1;
    tube(x0,za,x1,zb,deck-rim-.042f,k<2?.064f:.105f,black);
    if(k!=2){
     float h=k<2?.22f:.72f;
     tube(x0,za,x1,zb,deck+h,k<2?.029f:.048f,bar);
     if(j%3==1||j==steps)b(x0,deck+h*.5f,za,.038f,h,.038f,bar);
    }
   }
   x0=x1;w0=w1;
  }
  b(tip-.011f,deck-.17f,z,.049f,.35f,2*w0+.039f,bar);
  if(k!=2)cleat(a+(tip-a)*.53f,deck,z,k<2?.87f:1.48f);
 }
 // Spoked wheel, telegraph, backlit chart and instrument cluster, aligned
 // to the six existing seated cameras. Centre of the windscreen stays clear.
 void helm(){
  constexpr V eyes[]={{.22f,1.57f,.41f},{1.59f,1.27f,.62f},{8.43f,4.84f,.51f},
                     {8.39f,4.91f,.63f},{4.38f,5.02f,.48f},{-13.81f,5.62f,0}};
  V e=eyes[k];float r=k==1?.14f:k==0?.168f:.191f;
  float x=e.x+(k==1?.398f:.536f),y=e.y-(k==1?.229f:.295f),z=e.z;
  float seat=k==1?.89f:k==0?.69f:k==2?4.43f:k==3?3.68f:k==4?4.37f:4.86f;
  if(k==3)b(x+.075f,4.045f,z,.29f,.725f,1.35f,navy);
  b(x+.14f,y-.118f,z-.16f,.215f,.24f,k<2?.89f:1.35f,navy);
  b(x+.162f,y+.011f,z-.16f,.255f,.042f,k<2?.92f:1.4f,k==4?steel:teak,6);
  b(x+.088f,y,z,.185f,.082f,.082f,black);
  for(int i=0;i<24;i++){
   float a=i*.261799388f;
   b(x,y+r*cosf(a),z+r*sinf(a),.032f,.029f,.292f*r,k==3||k==5?teak:black,roll(6,a));
   if(i%4==0)b(x,y+.5f*r*cosf(a),z+.5f*r*sinf(a),.022f,r,.016f,bar,roll(4,a));
  }
  b(x-.014f,y,z,.045f,.069f,.069f,bronze);
  b(x-.039f,y,z,.009f,.044f,.044f,black);
  float chart=z-(k<2?.369f:.49f);
  b(x+.107f,y+.13f,chart,.066f,.206f,.316f,black,tilt(4,-.14f));
  b(x+.067f,y+.13f,chart,.011f,.175f,.285f,0x174951,7);
  // Radar sweep, twin range rings, heading marker and contact echoes.
  for(int i=0;i<18;i++){
   float a=.349066f*i;
   for(int j=1;j<=2;j++)b(x+.057f,y+.13f+j*.036f*cosf(a),chart+j*.036f*sinf(a),
       .004f,.003f,j*.0126f,0x61ad92,roll(7,a));
  }
  b(x+.053f,y+.153f,chart+.027f,.004f,.072f,.004f,0x81e9a2,roll(7,.855f));
  b(x+.049f,y+.132f,chart,.005f,.011f,.009f,lit,7);
  for(int i=0;i<5;i++){
   float a=i*2.71f+.5f;
   b(x+.049f,y+.13f+.051f*cosf(a),chart+.049f*sinf(a),.004f,.007f,.009f,0xade6b6,7);
   b(x+.056f,y+.181f-i*.021f,chart-.11f,.005f,.007f,.017f+.006f*(i%3),i==0?bronze:0x95cabb,7);
  }
  for(int i=0;i<3;i++)b(x+.058f,y+.191f-i*.027f,chart+.116f,.007f,.015f,.015f,i==0?safety:bar,7);
  if(k!=1)for(int s=-1;s<=1;s+=2){
   float z0=z+s*.103f;
   b(x+.188f,y+.101f,z0,.075f,.144f,.196f,black);
   for(int j=0;j<12;j++){
    float a=j*.523599f;
    b(x+.144f,y+.104f+.049f*cosf(a),z0+.049f*sinf(a),.013f,.013f,.008f,j<3?safety:porcelain,roll(7,a));
   }
   b(x+.139f,y+.12f,z0+s*.012f,.011f,.044f,.007f,bronze,roll(7,s*.65f));
  }
  b(x+.11f,y+.094f,z+.236f,.032f,.17f,.031f,bar,tilt(4,.28f));
  b(x+.087f,y+.179f,z+.236f,.067f,.054f,.061f,safety);
  b(e.x-.22f,seat+.095f,z,.41f,.19f,.48f,black,6);
  b(e.x-.33f,seat+.403f,z,.098f,.49f,.49f,navy,tilt(6,.115f));
 }
 void screen(float x,float y,float w,float h,U c,float a){
  b(x,y,0,.078f,h,w,pane,tilt(5,a));
  for(int j=-2;j<=2;j++)
   b(x,y,j*w*.248f,.102f,h+.048f,.053f,c,tilt(4,a));
  for(int j=-1;j<=1;j+=2)b(x-j*sinf(a)*h*.5f,y+j*cosf(a)*h*.5f,0,.103f,.055f,w+.05f,c);
 }
 void ring(float x,float y,float z,float r,U c){
  for(int i=0;i<12;i++){
   float a=.523598776f*i;
   b(x+r*cosf(a),y+r*sinf(a),z,.36f*r,.61f*r,.37f*r,
     i%3||c==black?c:porcelain,tilt(6,a));
  }
 }
 void launch(){
  bow(2.53f,4.74f,0,1.357f,.686f,.55f,coat);
  for(int s=-1;s<=1;s+=2){
   b(-.92f,.531f,s*1.388f,6.88f,.061f,.043f,porcelain);
   b(-.92f,.774f,s*1.307f,6.85f,.075f,.165f,coat,6);
   b(-.92f,.83f,s*1.308f,6.86f,.062f,.127f,black,6);
   rail(-4.21f,k?-3.16f:-1.42f,.841f,s*1.32f,.243f,k?2:4);
   cleat(-3.75f,.859f,s*1.05f,.84f);
   for(int i=0;i<4;i++)b(-4.698f,.665f+i*.053f,s*.46f,.048f,.021f,.423f,steel);
   b(-4.54f,.186f,s*.46f,.303f,.098f,.685f,bar);
   b(-4.45f,.826f,s*.46f,.389f,.086f,.624f,coat);
   for(int i=0;i<3;i++){
    float x=-2.84f+i*1.1f;
    b(x,1.049f,s*.61f,.71f,.058f,.609f,porcelain,6);
    b(x-.181f,1.213f,s*.61f,.068f,.26f,.52f,teak,tilt(6,.095f));
   }
   if(!k)for(int i=0;i<2;i++)b(-2.82f+i*1.93f,.811f,s*1.18f,.316f,.163f,.112f,bar);
  }
  for(int j=-5;j<=5;j++)b(-.97f,.689f,j*.191f,6.45f,.01f,.013f,0x704e3a,6);
  if(!k){
   screen(1.15f,1.363f,1.74f,.418f,black,.358f);
   b(.97f,1.12f,0,.48f,.077f,1.67f,porcelain);
  }else{
   screen(2.25f,1.317f,2.12f,.615f,porcelain,.315f);
   for(int s=-1;s<=1;s+=2){
    b(-.46f,1.592f,s*1.187f,5.56f,.084f,.07f,black);
    b(-.48f,1.803f,s*1.102f,5.29f,.042f,.065f,bar);
    b(2.152f,1.02f,s*1.065f,.46f,.14f,.11f,porcelain);
   }
   b(-1.34f,1.903f,0,1.51f,.083f,.95f,pane,5);
  }
 }
 void passenger(){
  if(k==2){
   for(int s=-1;s<=1;s+=2){
    bow(10.52f,16.52f,s*3.017f,1.04f,1.27f,.90f,coat);
    b(-2.61f,.307f,s*4.064f,26.47f,.089f,.038f,porcelain);
    // Wrap-around saloon windscreens and corner pillars.
    tube(9.61f,s*3.73f,11.09f,s*2.71f,3.43f,.11f,porcelain);
    tube(9.61f,s*3.73f,11.09f,s*2.71f,2.216f,.127f,navy);
    b(10.35f,2.82f,s*3.22f,1.81f,1.17f,.066f,pane,yaw(5,s*.603f));
    b(9.62f,2.76f,s*3.76f,.102f,1.37f,.084f,navy);
    b(11.07f,2.76f,s*2.68f,.104f,1.28f,.094f,navy);
    b(9.28f,5.371f,s*2.161f,.36f,.147f,.163f,s<0?0xe34534:0x27b586);
    for(int i=0;i<5;i++){
     float x=-10.8f+i*4.33f;
     b(x,3.648f,s*3.93f,2.23f,.046f,.033f,porcelain);
    }
    cleat(11.74f,1.49f,s*2.95f,1.3f);
    rail(-13.18f,-10.4f,3.99f,s*3.26f,.47f,4);
   }
   screen(10.96f,2.821f,5.39f,1.18f,navy,.207f);
   screen(9.393f,4.888f,3.96f,.876f,porcelain,.18f);
   // Solar array ribs and roof-mounted radome.
   for(int j=-2;j<=2;j++)b(-3.91f,4.359f,j*1.176f,14.17f,.027f,.029f,bar);
   b(5.86f,5.72f,0,.718f,.094f,.846f,navy);
  }else{
   bow(9.91f,14.55f,0,3.455f,1.16f,.97f,coat);
   screen(9.171f,4.871f,4.86f,1.108f,porcelain,-.142f);
   for(int s=-1;s<=1;s+=2){
    b(-1.23f,3.22f,s*3.143f,20.83f,.093f,.055f,navy);
    b(-1.26f,3.685f,s*3.254f,21.8f,.076f,.051f,porcelain);
    b(-2.08f,.189f,s*3.466f,23.91f,.078f,.042f,oxblood);
    ring(6.98f,4.02f,s*2.628f,.287f,safety);
    rail(-12.59f,-10.39f,3.699f,s*2.706f,.792f,2);
    b(8.83f,5.416f,s*2.715f,.372f,.086f,.12f,s<0?0xf44635:0x30b67d);
    cleat(-13.475f,1.16f,s*2.752f,1.47f);
    for(int i=0;i<6;i++){
     float x=-10.19f+i*3.68f;
     b(x,.73f,s*3.614f,.189f,.712f,.129f,black,6);
     b(x,1.19f,s*3.615f,.042f,.276f,.043f,bar);
    }
   }
   rail(3.31f,9.2f,5.64f,2.492f,.305f,6);
   rail(3.31f,9.2f,5.64f,-2.492f,.305f,6);
  }
 }
 void work(){
  bool tug=k==4;
  float width=tug?4.31f:5.41f,y=tug?4.945f:5.495f,h=tug?1.11f:1.23f;
  float x=tug?2.35f:-15.97f,l=tug?5.58f:5.77f;
  bow(tug?5.935f:18.015f,tug?9.27f:21.87f,0,tug?3.025f:4.935f,tug?1.57f:1.62f,tug?1.11f:1.17f,coat);
  screen(x+l*.5f,y,width,h,porcelain,-.166f);
  b(x-l*.5f,y,0,.076f,h,width,pane,5);
  for(int s=-1;s<=1;s+=2){
   b(x,y,s*width*.5f,l,h,.084f,pane,5);
   b(x-l*.5f,y,s*width*.48f,.123f,h,.11f,porcelain);
   b(x,y-h*.5f,s*(width*.5f+.03f),l,.081f,.102f,navy);
   b(x,y+h*.5f,s*(width*.5f+.095f),l+.16f,.062f,.14f,black);
   b(x+l*.404f,y+h*.63f,s*(width*.5f+.252f),.34f,.14f,.116f,s<0?0xe54c35:0x269877);
   if(tug){
    // Hanging tyre fenders, inset exhaust mouths and a towing winch.
    for(int j=0;j<5;j++){
     float u=-6.04f+2.52f*j;
     ring(u,.874f,s*3.326f,.436f,black);
     b(u,1.434f,s*3.32f,.101f,.337f,.095f,steel);
    }
    b(-2.84f,4.923f,s*1.41f,.765f,.056f,.661f,black);
    b(-3.13f,4.311f,s*1.872f,.171f,.805f,.076f,porcelain,tilt(4,-.43f));
    b(-2.814f,4.311f,s*1.872f,.171f,.805f,.076f,porcelain,tilt(4,-.43f));
    for(int i=0;i<8;i++)b(-3.99f+i*.25f,2.177f,s*2.067f,.142f,.414f,.061f,black);
    b(-5.9f,2.114f,s*.873f,.934f,.885f,.14f,black);
    cleat(-7.223f,1.57f,s*2.21f,1.67f);
   }else{
    for(int i=0;i<=4;i++)b(x+(i-2)*1.397f,y,s*width*.5f,.104f,h,.128f,porcelain);
    for(int i=0;i<7;i++)b(-18.81f+i*.93f,3.06f,s*3.82f,.093f,.792f,.099f,steel);
    rail(-19.85f,-12.43f,4.038f,s*3.83f,.872f,7);
    // Container corner posts and high-contrast locking bars at the bow.
    for(int i=0;i<4;i++){
     float x0=-7.64f+i*7.13f,y0=i%2?4.35f:4.81f;
     for(int j=-1;j<=1;j+=2){
      b(x0+j*3.45f,(1.62f+y0)*.5f,s*4.347f,.14f,y0-1.62f,.093f,steel);
      if(!i)b(17.273f,2.931f,s*(2.19f+j*1.157f),.082f,2.471f,.067f,bar);
     }
    }
    cleat(-20.75f,1.62f,s*3.725f,1.53f);
   }
  }
  if(tug)for(int j=-5;j<=5;j++)b(-5.92f,2.117f,j*.13f,.641f,.651f,.101f,j%2?bronze:teak,6);
 }
 void construct(const Craft& c){
  auto* old=panels+c.first;
  coat=old[k==2?1:k==5?14:1].rgb;
  for(U i=0;i<c.count;i++){
   Part p=old[i];
   // Retain the authored variants, seats, stacks and deck supports.
   // Substitute corner glazing, new stem stations and replacement gear.
   if(k<2){
    if((i>=1&&i<=6)||(!k&&(i==20||i==33))||(k==1&&(i==47||i==48)))continue;
   }else if(k==2){
    if((i>=2&&i<=10)||(i>=15&&i<=23)||i==33||i==108||i==179||i==190||i==195||i==199)continue;
    if(i==27)p.mat=taper(4,6.96f,5.94f);
   }else if(k==3){
    if((i>=1&&i<=7)||i==207)continue;
    if(i==9){p.p.x=-2.175f;p.size.x=24.17f;}
   }else if(k==4){
    if((i>=1&&i<=5)||i==12||(i>=52&&i<=63)||(i>=99&&i<=110))continue;
    if(i==6){p.p.x=-1.38f;p.size.x=14.63f;}
   }else if((i>=1&&i<=5)||i==10)continue;
   strip[n++]=p;
  }
  if(k<2)launch();else if(k<4)passenger();else work();
  helm();
 }
};
static void refit(){
 constexpr U expected[]={36,50,201,214,111,176};
 for(int j=0;j<nShips;j++)if(boats[j].count!=expected[boats[j].type])fail("Unexpected life.bin hull variant");
 auto* next=make<Part>(nShips*budget);
 int offset=0;
 for(int j=0;j<nShips;j++){
  auto& c=boats[j];
  Yard yard={next+offset,0,int(c.type)};
  yard.construct(c);
  c.first=offset;c.count=yard.n;offset+=yard.n;
 }
 dealloc(panels);panels=next;
 logline("RIVER REFIT boats=%d panels=%d",nShips,offset);
}
}
