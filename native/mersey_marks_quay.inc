// Shared with road traffic. Six-metre vertical curves ease the approach
// onto a short level crown. The two abutments end before the quay roads.
static float bridgeGrade(float x){
 float d=clamp(82-ab(x),0,70);
 float rise=d<6?d*d/12:d>64?64-(70-d)*(70-d)/12:d-3;
 return rise*(7.35f/64);
}
// Half-metre courses keep each physical riser below 6 cm. Local z=60
// is midstream. Only Jubilee belongs to a landmark owner.
static void bridgeDeck(F f,bool jubilee){
 float edge=jubilee?8.915f:6.79f;
 F g=f;
 for(int i=-164;i<164;i++){
  if(!jubilee&&(i+164)%48==0)g=f.item();
  float x=(i+.5f)*.5f,z=60+x,y=bridgeGrade(x);
  float h=ab(x)>59?y+.21f:.62f;
  g.b(0,y-h,z,2*edge+.42f,h,.502f,jubilee?0x50545b:0x787373,2);
  if((i+164)%16<6)g.b(0,y,z,.144f,.012f,.501f,chalk,2);
  for(int s=-1;s<=1;s+=2){
   float w=jubilee?4:2;
   g.b(s*(5+w*.5f),y,z,w,.145f,.502f,stone);
   g.b(s*4.774f,y,z,.09f,.012f,.501f,cream,2);
   if(ab(x)>60)continue;
   g.b(s*edge,y-.62f,z,.349f,.841f,.502f,teal,metal);
   if(i%2==0){
    g.b(s*edge,y+.144f,z,.091f,1.101f,.092f,teal,metal);
    g.b(s*edge,y+1.16f,z+.25f,.092f,.146f,1.003f,jubilee?brass:teal,metal);
    if(jubilee)g.b(s*edge,y+.621f,z+.25f,.092f,.136f,1.003f,teal,metal);
   }
  }
 }
}
// Jubilee Bridge. 120 m suspended span between the masonry quays.
static void jubilee(F f){
 constexpr U sea=0x217075;
 bridgeDeck(f,true);
 for(int i=0;i<12;i++)if(i!=2&&i!=9){
  float z=i*10+5;
  for(int j=-1;j<=1;j+=2)lampPost(f.sub(j*7.7f,bridgeGrade(z-60)+.145f,z),3.575f,sea);
 }
 for(int k=0;k<2;k++){
  float z=k?94:26;
  float y=bridgeGrade(z-60);
  F p=f.sub(0,y,z);
  p.b(0,-1.738f,0,24.89f,1.218f,8,ashlar,brick);
  for(int j=-1;j<=1;j+=2){
   p.b(j*8.023f,-10-y,0,8.851f,8.262f+y,7.35f,ashlar,brick|post);
   p.b(j*8.023f,-2.388f,0,9.273f,.65f,7.815f,stone);
   p.b(j*10,-.52f,0,5.42f,.665f,7.7f,stone);
   F base=p.sub(j*10,.145f,0);
   for(int i=0;i<6;i++){
    F a=level(base.sub(0,i*3.61f,0),i);
    if(i)deck(a,5.112f,7.442f,stone,j*1.029f,1.696f,4.246f);
    flight(a.sub(j*1.029f,0,-2.123f),1.628f,3.61f,4.246f,stone,19);
    for(int s=-1;s<=1;s+=2){
     // Stone returns and narrow stair lights above the river.
     F side=a.sub(s*2.355f,0,0,s>0?3:1);
     for(int u=-1;u<=1;u+=2){
      side.b(u*1.9725f,0,0,2.725f,3.41f,.398f,0xc1b194,brick|post);
      side.b(u*3.16f,0,-.215f,.564f,3.3f,.245f,stone);
      side.b(u*.659f,.757f,-.201f,.133f,1.968f,.185f,buff);
     }
     side.b(0,0,0,1.22f,.817f,.398f,buff,brick);
     side.b(0,2.641f,0,1.22f,.769f,.398f,buff,brick);
     side.b(0,.817f,0,1.22f,1.824f,.104f,0x415767,pane);
     side.b(0,.817f,-.102f,.124f,1.824f,.199f,sea,metal);
     side.b(0,2.142f,-.112f,1.22f,.087f,.19f,sea,metal);
     side.b(0,.716f,-.162f,1.722f,.139f,.462f,stone);
     slope(side,0,2.641f,-.21f,1.786f,.511f,.363f,.249f,.36f,stone);
     for(int u=-1;u<=1;u+=2)a.b(u*1.825f,0,s*3.532f,1.464f,3.41f,.387f,0xae9077,brick|post);
     if(i){
      a.b(0,0,s*3.532f,2.202f,.88f,.387f,buff,brick);
      a.b(0,.88f,s*3.532f,2.202f,1.937f,.092f,glass,pane);
      a.b(0,.88f,s*3.532f,.108f,1.937f,.159f,iron,metal);
     }
     a.b(0,2.817f,s*3.532f,2.202f,.594f,.387f,buff,brick);
     a.b(0,3.3f,s*3.695f,5.55f,.31f,.296f,stone);
     a.b(s*2.559f,3.3f,0,.293f,.31f,7.217f,stone);
    }
    mount(a.sub(-j*.877f,0,.847f),3.41f,brass,true);
   }
   F t=level(base.sub(0,21.66f,0),6);
   deck(t,5.54f,7.767f,slate,j*1.029f,1.696f,4.246f);
   for(int a=-1;a<=1;a+=2)for(int b=-1;b<=1;b+=2)
    colonnette(t.sub(a*1.976f,0,b*3.062f),4.325f,.705f,stone);
   t.b(0,4.322f,0,5.666f,.429f,7.85f,stone);
   slope(t,0,4.751f,0,5.66f,5.147f,7.782f,1.036f,2.433f,sea,metal);
   flag(t.sub(-.414f,9.898f,0),4.744f,ox);
  }
  F cross=level(p.sub(0,12,0),3);
  arch(cross,14.94f,5.87f,3.483f,sea,7.414f,metal);
  cross.b(0,7.413f,0,15.13f,.432f,3.877f,stone);
  panel(cross.sub(0,6.606f,k?1.865f:-1.865f,k*2),"JUBILEE BRIDGE",10.781f,1.191f,teal);
  for(int j=-1;j<=1;j+=2)rail(cross.sub(0,7.845f,j*1.754f),15,sea,10);
 }
 // Twin continuous chains, central sag and shorter shore anchor chains.
 for(int j=-1;j<=1;j+=2){
  auto chain=[](float z){
   float a=ab(z-60);
   float top=bridgeGrade(34)+21.665f,base=bridgeGrade(60)+1.125f,low=bridgeGrade(0)+4.49f;
   return a>34?base+(top-base)*(60-a)/26:low+(top-low)*(a/34)*(a/34);
  };
  for(int i=0;i<300;i++){
   float z=i*.4f,a=chain(z),b=chain(z+.4f);
   f.b(j*8.622f,mn(a,b),z+.2f,.343f,ab(b-a)+.352f,.3999f,sea,metal);
   if(i%10==5){
    float y=bridgeGrade(z-60);
    f.b(j*8.622f,y+.141f,z,.119f,a-y,.122f,steel,metal);
    f.b(j*8.622f,a-.134f,z,.413f,.578f,.512f,brass,metal);
   }
  }
 }
}
// Standard ribbed ISO boxes, some with the doors pinned open.
static void container(F a,U c,bool opened){
 for(int j=-1;j<=1;j+=2){
  a.b(0,j>0?2.51f:0,0,6,.09f,2.42f,c,metal);
  a.b(0,.09f,j*1.165f,6,2.42f,.09f,c,metal|post);
  if(j==1||!opened)a.b(2.952f*j,.09f,0,.096f,2.42f,2.259f,c,metal|post);
  for(int i=0;i<13;i++)a.b((i-6)*.475f,.091f,j*1.227f,.141f,2.416f,.063f,tint(c,-16),metal);
  a.b(j*2.82f,.126f,-1.219f,.094f,2.345f,.065f,steel,metal);
 }
 a.b(-2.109f,1.62f,-1.224f,1.081f,.463f,.072f,cream,metal);
 if(opened){
  for(int j=0;j<4;j++)a.b(.282f+j*.614f,.09f,.291f,.578f,.791f,.732f,oak,wood);
 }
}
static void gantry(F a){
 constexpr U paint=0xee9229;
 for(int j=-1;j<=1;j+=2){
  a.b(j*4.077f,0,0,1.782f,.95f,9.8f,iron,metal);
  for(int k=-1;k<=1;k+=2){
   a.b(j*4.077f,.95f,k*3.881f,1.043f,22.21f,1.126f,paint,metal|post);
   a.b(j*4.077f,1.254f,k*3.881f,1.127f,1.057f,1.198f,iron,metal);
  }
  a.b(j*4.077f,12.3f,0,1.043f,1.25f,7.762f,paint,metal);
  a.b(j*4.077f,23.16f,3.5f,1.126f,1.81f,40.1f,paint,metal);
  a.b(j*4.077f,24.97f,-3.881f,.791f,9.863f,.831f,paint,metal|post);
  bar(a,{4.077f*j,34.655f,-3.881f},{4.077f*j,24.97f,22.99f},.356f,slate);
  bar(a,{4.077f*j,34.655f,-3.881f},{4.077f*j,24.97f,-16.1f},.356f,slate);
  a.b(j*4.077f,34.833f,-3.881f,.351f,.395f,.363f,red,lamp);
  a.b(j*4.077f,13.088f,9.93f,.103f,10.072f,.106f,iron,metal);
 }
 a.b(0,33.72f,-3.881f,8.112f,1.115f,.821f,paint,metal);
 for(int j=0;j<8;j++)a.b(0,23.54f,-15+j*5.37f,8.14f,.684f,.419f,paint,metal);
 a.b(0,23.05f,9.93f,9.448f,1.441f,3.082f,iron,metal);
 a.b(0,12.629f,9.93f,9.39f,.476f,1.293f,paint,metal);
 a.b(0,22.18f,-13.305f,8.104f,3.992f,5.403f,slate,metal);
 a.b(0,23.546f,4.519f,8.114f,.411f,.411f,paint,metal);
 F cab=a.sub(0,19.61f,4.519f);
 cab.b(0,0,0,3.384f,.438f,3.16f,paint,metal);
 cab.b(0,.438f,0,3.237f,2.736f,3.074f,glass,pane);
 cab.b(0,3.143f,0,3.38f,.842f,3.161f,paint,metal);
}
static void coaster(F f){
 // Waterline -1.2. Real gangway rises from quay to the open weather deck.
 F a=f.sub(0,1.728f,66);
 a.b(0,-.316f,0,61,.316f,11.5f,0x586565,metal);
 for(int j=-1;j<=1;j+=2){
  a.b(0,-5.6f,j*5.621f,61,3.254f,.258f,0x993327,metal|post);
  a.b(0,-2.346f,j*5.621f,61,2.03f,.258f,navy,metal|post);
  a.b(0,-.861f,j*5.755f,61,.246f,.096f,cream,metal);
  a.b(30.372f*j,-5.6f,0,.256f,5.284f,11,navy,metal|post);
  for(int i=0;i<8;i++){
   float w=11.46f-i*1.27f;
   a.b(j*(30.91f+.82f*i),-.316f,0,.82f,.316f,w,slate,metal);
   a.b(j*(30.91f+.82f*i),-3.84f,0,.82f,3.524f,w,navy,metal);
   for(int k=-1;k<=1;k+=2)a.b(j*(30.91f+.82f*i),0,k*(w*.5f-.124f),.82f,.79f,.229f,cream,metal);
  }
 }
 panel(a.sub(24.325f,-1.852f,-5.803f),"TERN",5.851f,.942f,navy);
 rail(a.sub(0,0,5.667f),61,cream,27);
 rail(a.sub(-26.12f,0,-5.667f),8.764f,cream,5);
 rail(a.sub(6.191f,0,-5.667f),48.62f,cream,24);
 flight(f.sub(-20,0,56),2.524f,1.728f,4.28f,steel,10,metal);
 for(int j=-1;j<=1;j+=2)bar(f,{-20+j*1.28f,1,56},{-20+j*1.28f,2.728f,60.24f},.116f,cream);
 for(int j=0;j<=10;j+=2)for(int k=-1;k<=1;k+=2)
  f.b(-20+k*1.28f,.1728f*j,56+.425f*j,.092f,1.031f,.093f,cream,metal);
 for(int k=0;k<2;k++){
  F t=level(a.sub(-24,k*3.6f,.8f),k+1);
  deck(t,12,7.14f,stone,4.469f,k?1.533f:0,4.36f);
  for(int j=0;j<4;j++)curtain(t.sub(0,0,0,j).sub(0,0,j%2?-5.96f:-3.48f),j%2?7:12,3.4f,2,k||j?0:2.18f,cream);
  if(k){
   for(int i=-1;i<=1;i++)desk(t.sub(i*2.229f-1,0,2.424f),i+9);
   seats(t.sub(-2.283f,0,-2.549f,2),6,navy);
  }else{
   flight(t.sub(4.469f,0,-2.18f),1.494f,3.6f,4.36f,slate,19);
   table(t.sub(-2.432f,0,.35f),oak);
   cabinet(t.sub(-2.794f,0,2.932f),4.614f,teal,6);
  }
 }
 F top=level(a.sub(-24,7.2f,.8f),3);deck(top,12.89f,7.942f,stone);
 top.b(-3,0,0,2.187f,3.384f,2.112f,red,metal);
 top.b(-3,3.384f,0,2.255f,1.309f,2.194f,ink,metal);
 flag(top.sub(3,0,0),6.237f,blue);
 for(int i=-2;i<=3;i++)for(int j=-1;j<=1;j+=2){
  U c=i%2?blue:ox;
  container(a.sub(i*6.239f+1,0,j*1.507f),j>0?c:verdigris,false);
  if((i+j)%3)container(level(a.sub(i*6.239f+1,2.6f,j*1.507f),1),i%2?amber:navy,false);
 }
}
static void docks(F f){
 f.b(0,-.125f,28,142,.158f,56,0x777977,2);
 for(int i=-8;i<=8;i++){
  f.b(i*8,-5.219f,55.677f,8,5.28f,.672f,ashlar,brick|post);
  f.b(i*8,.061f,55.605f,.643f,.54f,.636f,ink,metal);
  f.b(i*8,.601f,55.605f,.812f,.171f,.793f,amber,metal);
 }
 F wh=f.sub(-42,.11f,21);
 deck(wh,43,32,0x968e81);
 for(int j=-1;j<=1;j+=2){
  wh.b(j*21.31f,0,0,.387f,10,32,tile,brick|post);
  F end=wh.sub(0,0,15.831f*j,j==1?2:0);
  for(int i=-1;i<=1;i++){
   float x=i*14.333f;
   for(int k=-1;k<=1;k+=2)end.b(x+k*5.682f,0,0,2.969f,10,.338f,tile,brick|post);
   end.b(x,6.163f,0,8.42f,3.837f,.338f,tile,brick);
   for(int u=0;u<5;u++)end.b(x,5.496f+.262f*u,-.129f,8.39f,.241f,.149f,steel,metal);
  }
  panel(end.sub(0,7.385f,-.218f),"CROWN DOCKS",19,1.912f,navy);
  for(int k=-2;k<=2;k++){
   F rack=wh.sub(j*8.019f,0,k*5.36f);
   for(int u=-1;u<=1;u+=2)for(int b=-1;b<=1;b+=2)rack.b(u*1.346f,0,b*2.151f,.144f,6,.147f,blue,metal);
   for(int i=0;i<3;i++){
    rack.b(0,1.992f*i,0,2.82f,.127f,4.454f,amber,metal);
    for(int m=-1;m<=1;m++)rack.b(0,.127f+1.992f*i,m*1.452f,2.115f,1.4f,1.188f,accent(k+m+i+9),wood);
   }
   colonnette(wh.sub(j*20.655f,0,k*5.97f),10,.472f,iron,metal);
  }
 }
 vault(level(wh.sub(0,10,0),1),43.72f,5.456f,32.331f,slate);
 for(int i=-2;i<=2;i++){
  wh.b(0,9.653f,i*6.413f,42.77f,.347f,.273f,iron,metal);
  for(int j=-1;j<=1;j++)mount(wh.sub(j*12.7f,0,i*6.413f),9.653f,cream);
 }
 for(int j=0;j<3;j++)for(int i=0;i<6;i++){
  F a=f.sub(2+j*22,.033f,7+i*5.227f);
  container(a,i%2?ox:blue,true);
  if((j+i)%3)container(level(a.sub(0,2.6f,0),1),i%2?teal:amber,false);
 }
 gantry(f.sub(7,.033f,48));gantry(f.sub(48,.033f,48));coaster(f);
}

static void arcadeCab(F a,U c,int seed){
 FurnitureTag item(a.group);
 a.b(0,0,0,.782f,.927f,.757f,c,wood);
 a.b(0,.926f,.113f,.774f,1.115f,.532f,ink,wood);
 a.b(0,.886f,-.196f,.853f,.122f,.578f,slate,metal);
 a.b(0,1.102f,-.164f,.69f,.622f,.082f,navy,lit);
 a.b(0,1.823f,-.21f,.846f,.228f,.356f,c,lit);
 for(int j=-1;j<=1;j+=2)a.b(j*.402f,.98f,-.007f,.063f,1.064f,.803f,c,wood);
 for(int k=0;k<9;k++){
  float x=(k%3-1)*.17f;
  a.b(x,1.359f+k/3*.124f,-.214f,.125f,.064f,.029f,accent(seed+k),lit);
 }
 a.b(-.22f,1.008f,-.344f,.029f,.092f,.031f,brass,metal);
 a.b(-.22f,1.1f,-.344f,.079f,.081f,.084f,red,wood);
 a.b(0,.579f,-.392f,.186f,.237f,.043f,iron,metal);
 a.b(0,.724f,-.421f,.103f,.021f,.022f,gold,lit);
 for(int k=0;k<3;k++)a.b(.074f+.093f*k,1.008f,-.366f,.059f,.024f,.057f,k%2?gold:red,lit);
}
static void pier(F f){
 for(int i=0;i<22;i++){
  float z=i*5+2.5f,r=i>=9?13.42f:7.26f;
  f.b(0,-.375f,z,2*r,.375f,5,i%2?0xb38e66:0xb89169,wood);
  f.b(0,-.949f,z,2*r,.574f,.47f,teal,metal);
  for(int j=-1;j<=1;j+=2){
   f.b(j*(r-.588f),-10,z,.463f,9.051f,.469f,teal,metal|post);
   f.b(j*(r-.588f),-1.484f,z,.711f,.535f,.714f,brass,metal);
   rail(f.sub(j*(r-.122f),0,z,1),4.901f,chalk,5);
   if(i%2==1)lampPost(f.sub(j*(r-.731f),0,z),3.515f,verdigris);
   if(i<9&&!(i%2))bench(f.sub(j*(r-.818f),0,z,j<0?3:1));
  }
 }
 rail(f.sub(0,0,109.901f),26.43f,chalk,26);
 for(int j=-1;j<=1;j+=2){
  rail(f.sub(j*10.268f,0,45.13f),6.121f,chalk,6);
  colonnette(f.sub(j*5.18f,0,3.23f),6.35f,.668f,teal,metal);
  slope(f,j*5.18f,6.35f,3.23f,1.348f,2.56f,1.346f,.074f,.074f,red,metal);
  for(int k=0;k<5;k++)table(f.sub(j*(4.936f+1.52f*(k%2)),0,85.74f+k*3.25f),oak);
 }
 panel(f.sub(0,4.352f,3.211f),"ALEXANDRA PIER",10.91f,1.667f,teal);
 for(int i=0;i<29;i++)f.b((i-14)*.365f,5.893f,3.124f,.127f,.116f,.087f,cream,lamp);
 F a=level(f.sub(0,0,63),1);
 for(int j=-1;j<=1;j+=2){
  F end=a.sub(0,0,j*13,j>0?2:0);
  curtain(end,18,5,3,4.12f,ox);
  panel(end.sub(0,3.069f,-.2f),"AMUSEMENTS",13.817f,1.733f,red,gold);
  curtain(a.sub(j*9,0,0,j>0?3:1),26,5,4,3,ox);
  for(int k=-5;k<=5;k++){
   if(k)arcadeCab(a.sub(j*7.727f,0,2.14f*k,j>0?1:3),accent(k+5),k+7);
  }
  for(int k=-1;k<=1;k+=2){
   F b=a.sub(j*3.827f,0,k*6.071f);
   b.b(0,0,0,1.854f,.865f,3.772f,ox,wood);
   b.b(0,.865f,0,1.741f,.097f,3.661f,0x227953,wood);
   for(int u=-1;u<=1;u+=2){
    b.b(.89f*u,.865f,0,.126f,.155f,3.781f,oak,wood);
    b.b(0,.865f,u*1.834f,1.819f,.155f,.106f,oak,wood);
   }
   for(int u=0;u<10;u++)b.b((u%4-1.5f)*.159f,.962f,.326f+.123f*(u/4),.109f,.107f,.108f,accent(u),wood);
   mount(b.sub(0,0,.289f*k),4.752f,brass,true);
  }
 }
 for(int k=-4;k<=4;k++){
  float z=k*3.18f;
  a.b(0,4.752f,z,18,.249f,.168f,teal,metal);
  mount(a.sub(0,0,z),4.752f,cream);
 }
 vault(level(a.sub(0,5,0),2),18.75f,4.974f,26.98f,0x8d3939);
 for(int j=-1;j<=1;j+=2)for(int k=-1;k<=1;k+=2)flag(a.sub(j*8.975f,5,k*13.24f),5.437f,ox);
 F gazebo=level(f.sub(0,0,95),1);
 for(int i=0;i<4;i++){
  F e=gazebo.sub(0,0,0,i);
  colonnette(e.sub(-9,0,-9),4.684f,.318f,teal,metal);
  colonnette(e.sub(0,0,-9),4.684f,.318f,teal,metal);
  e.b(0,4.684f,-9,18.532f,.493f,.511f,cream,wood);
  for(int k=0;k<12;k++){
   float w=19.47f-1.517f*k;
   slope(e,0,5.177f+.371f*k,-w*.5f+.47f,w,.371f,1.11f,w-1.301f,.313f,k%2?teal:verdigris,metal);
  }
 }
 gazebo.b(0,9.629f,0,1.76f,.474f,1.76f,brass,metal);flag(gazebo.sub(0,10.103f,0),4.37f,blue);
}
static void luggage(F f,U c){
 f.b(0,.07f,0,.528f,.698f,.294f,c,wood);
 for(int j=-1;j<=1;j+=2){
  f.b(j*.164f,0,0,.101f,.108f,.109f,ink,metal);
  f.b(j*.097f,.768f,0,.026f,.229f,.026f,steel,metal);
 }
 f.b(0,.996f,0,.247f,.03f,.045f,ink,metal);
}
static void airport(F f){
 f.b(0,-.196f,43,183.79f,.143f,86,0x838586,2);
 F main=f.sub(0,0,39);
 deck(main,62,34,0xded7ca);
 for(int j=-1;j<=1;j+=2){
  curtain(main.sub(0,0,j*17,j>0?2:0),62,8,9,6,navy);
  curtain(main.sub(31*j,0,0,j>0?3:1),34,8,6,4,navy);
  if(j==1)for(int k=0;k<3;k++)vault(level(main.sub(-20.65f+k*20.65f,8,0),1),20.8f,3.43f,34.568f,0x96a6b5);
  for(int i=0;i<4;i++){
   float x=(4.9f+6.58f*i)*j;
   colonnette(main.sub(x,0,-21),5.311f,.433f,steel,metal);
   colonnette(main.sub(10.311f*j,0,i*10.26f-15.42f),8,.41f,steel,metal);
   F b=main.sub(x,0,-5.124f);
   till(b,2.733f,blue);
   b.b(0,0,1.796f,2.734f,2.401f,.218f,navy,metal);
   b.b(0,1.969f,1.796f,.115f,1.1f,.302f,iron,metal);
   char code[]={'A',char('1'+i+(j>0?4:0)),0};
   panel(b.sub(0,3,1.749f),code,2.697f,.895f,blue);
   b.b(2.092f,0,.481f,1.153f,.356f,2.787f,iron,metal);
   for(int n=0;n<13;n++)b.b(2.092f,.356f,-.773f+.206f*n,1.117f,.071f,.111f,steel,metal);
   luggage(b.sub(2.092f,.427f,-.474f),accent(i));
   seats(main.sub(x,0,7.471f),6,blue);
   seats(main.sub(x,0,8.112f,2),6,navy);
   luggage(main.sub(x+2.299f,0,7.127f),accent(i+9));
   mount(main.sub(x,0,-5.124f),8,cream);
   mount(main.sub(x,0,7.471f),8,cream);
  }
  panel(main.sub(j*17.612f,4.271f,16.825f),j>0?"GATES 1 TO 4":"ARRIVALS",9.233f,1.438f,navy);

  if(j==1)main.b(0,7.81f,-5.124f,62,.193f,.344f,steel,metal);
  if(j==1)main.b(0,7.81f,7.471f,62,.193f,.344f,steel,metal);
  if(j==1)for(int i=-1;i<=1;i++)main.b(0,7.807f,i*10.723f,62,.193f,.438f,steel,metal);
  F hangar=f.sub(j*63,0,42,2);
  deck(hangar,40,32,0xa8a7a4);
  for(int i=-1;i<=1;i+=2){
   hangar.b(i*19.798f,0,0,.404f,11,32,0x778a98,metal|post);
   hangar.b(i*17,0,-15.818f,6,11,.376f,steel,metal|post);
   for(int k=-4;k<=4;k++){
    hangar.b(i*20.014f,0,k*3.8f,.26f,11,.235f,iron,metal);
    hangar.b(i*19.511f,6,k*3.8f,.188f,2.76f,3.432f,glass,pane);
   }
   for(int k=0;k<4;k++)cabinet(hangar.sub(i*17.991f,0,k*5.168f,i>0?1:3),3.129f,blue,5);
  }
  hangar.b(0,0,15.806f,39.24f,11,.393f,steel,metal|post);
  hangar.b(0,9.125f,-15.812f,28,1.875f,.378f,blue,metal);
  panel(hangar.sub(0,9.467f,-16.065f),j>0?"HANGAR 1":"HANGAR 2",11.414f,1.293f,navy);
  vault(level(hangar.sub(0,11,0),1),40.525f,6.264f,33,0x8197a6);
  for(int i=-3;i<=3;i++){
   hangar.b(0,10.762f,i*5,40,.238f,.254f,iron,metal);
   for(int k=-1;k<=1;k+=2)mount(hangar.sub(k*11,0,i*5),10.762f,cream);
  }
  for(int i=0;i<3;i++)for(int k=0;k<=15;k++){
   float x=j*(39+k*3.047f),z=3.705f+8.047f*i;
   f.b(x,-.051f,z,.11f,.019f,5.03f,chalk,2);
   if(k<15)f.b(x+j*1.523f,-.051f,z+2.48f,3.047f,.019f,.12f,chalk,2);
  }
  for(int i=0;i<3;i++)lampPost(f.sub(j*(38.139f+23.266f*i),-.053f,14.267f),6.488f,navy);
  f.b(j*63,-.052f,72,.168f,.017f,28,0xecc147,2);
 }
 main.b(0,5.311f,-19.293f,63,.413f,5.317f,steel,metal);
 panel(main.sub(0,5.724f,-21.793f),"KINGSHAVEN AIRPORT",34.353f,2.18f,navy);
 F t=f.sub(24.376f,0,9.3f);
 tower(t,6,Flight);
 F a=level(t.sub(0,25.2f,0),6);
 for(int i=0;i<4;i++){
  F b=a.sub(0,0,0,i);
  b.b(0,-.787f,-5.642f,12.532f,.787f,1.323f,steel,metal);
  curtain(b.sub(0,0,-6.013f),12.036f,4.227f,3,0,navy);
  for(int k=-1;k<=1;k++)desk(b.sub(k*2.173f,0,-5.273f,2),i+k+8);
 }
 F roof=level(a.sub(0,4.427f,0),7);
 deck(roof,13.12f,13.12f,slate);
 roof.b(0,0,0,.41f,6.131f,.419f,iron,metal);
 roof.b(0,3.26f,0,6.21f,.867f,.327f,steel,metal);
 roof.b(0,6.131f,0,.404f,.473f,.405f,red,lamp);
}
