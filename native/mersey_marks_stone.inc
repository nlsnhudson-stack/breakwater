// Climbable stair towers, centred on their footprint. Same stair location
// on every landing. The open flight ends clear of the rear wall.
enum TowerStyle {Watch,Light,Time,Flight};
static constexpr float rise=4.2f;
static void tower(F base,int floors,TowerStyle style){
 for(int k=0;k<floors;k++){
  F f=level(base.sub(0,k*rise,0),k);
  U c=style==Light?(k%2?0xbd3327:porcelain):style==Watch?tint(ashlar,4*k):style==Time?tile:0xaea99c;
  U trim=style==Flight?iron:style==Light?chalk:buff;
  U mat=style==Flight||style==Light?0:brick;
  deck(f,9.8f,9.8f,style==Watch?oak:stone,3.08f,k?1.82f:0,5.6f);
  flight(f.sub(3.08f,0,-2.8f),1.76f,rise,5.6f,style==Watch?oak:slate,22,style==Watch?wood:0);
  f.b(2.146f,0,0,.117f,4,5.6f,c,mat);
  for(int s=0;s<4;s++){
   F wall=f.sub(0,0,0,s).sub(0,0,-4.68f);
   bool door=!k&&!s;
   float r=door?1.26f:style==Watch?.32f:.81f;
   float w=s%2?8.92f:9.8f;
   for(int j=-1;j<=1;j+=2){
    wall.b(j*(w*.25f+.5f*r),0,0,w*.5f-r,4,.44f,c,mat|post);
    if(style==Time||style==Watch){
     wall.b(j*4.379f,0,-.235f,.407f,4.2f,.191f,trim);
     for(int i=0;i<4;i++)wall.b(j*4.632f,.057f+i*1.03f,-.243f,.707f,.457f,.213f,stone);
    }
   }
   if(!door){
    wall.b(0,0,0,2*r,1.048f,.44f,c,mat);
    wall.b(0,1.048f,0,2*r,1.983f,.083f,glass,pane);
    wall.b(0,.982f,-.15f,2*r+.23f,.122f,.458f,trim);
    wall.b(0,2.415f,-.065f,2*r,.087f,.086f,iron,metal);
    if(style!=Watch)wall.b(0,1.048f,-.067f,.074f,2,.088f,iron,metal);
   }
   wall.b(0,3.031f,0,2*r,.969f,.44f,c,mat);
   wall.b(0,3.94f,-.14f,9.942f,.26f,.384f,style==Light?c:trim);
  }
  mount(f.sub(-1.297f,0,0),4,style==Watch?brass:chalk,true);
  if(style==Watch){
   if(k==1){bed(f.sub(-2.783f,0,1.637f,2),1.53f,ox);cabinet(f.sub(-2.97f,0,-3.831f,2),2.02f,oak,3);}
   else {table(f.sub(-1.18f,0,1.629f,1),oak,1);print(f.sub(-4.417f,1.3f,-2.065f,1),1.52f,1.267f,k+8);}
  }else if(style==Light){
   if(k==0){
    kitchen(f.sub(-.938f,0,-5.7f),3.4f,teal,false);
    f.b(-1.826f,0,4.36f,4.44f,2.56f,.22f,stone);
    f.b(-3.57f,.714f,3.13f,.818f,.13f,.711f,steel,metal);
   }
   if(k==1)bed(f.sub(-2.47f,0,1.804f,2),1.61f,navy);
   if(k==2)sofa(f.sub(-3.775f,0,0,3),3,teal);
   if(k>=3)desk(f.sub(-2.775f,0,-1.528f,3),k);
   if(k)cabinet(f.sub(-2.096f,0,4.128f),2.82f,oak,4);
   if(k)print(f.sub(-2.51f,1.224f,4.424f),1.81f,1.423f,8+k);
  }else if(style==Time){
   // Pendulum shaft and suspended weights in the open side of each landing.
   for(int j=0;j<3;j++){
    float x=-3.01f+j*1.02f;
    f.b(x,0,-1.56f,.092f,rise,.094f,brass,metal);
    if(k==j+1)f.b(x,.68f,-1.56f,.516f,1.21f,.556f,brass,metal);
   }
   rail(f.sub(-2.414f,0,-.662f),3.36f,iron,6);
   if(!k)till(f.sub(-2.731f,0,1.5f),2.89f,teal);
   else bench(f.sub(-2,0,3.712f));
  }else{
   desk(f.sub(-2.71f,0,2.391f),k);
   if(k%2)cabinet(f.sub(-4.101f,0,-1.957f,3),2.307f,navy,4);
   else seats(f.sub(-2.59f,0,-3.631f,2),4,blue);
  }
 }
 F roof=level(base.sub(0,floors*rise,0),floors);
 deck(roof,10.19f,10.19f,slate,3.08f,1.82f,5.6f);
 rail(roof.sub(2.14f,0,0,1),5.65f,iron,7);
}
static void merlons(F f,float w,int n){
 f.b(0,0,0,w,.316f,.627f,buff,brick);
 for(int i=0;i<n;i++){
  float x=w*((i+.5f)/n-.5f);
  f.b(x,.316f,0,.57f*w/n,.821f,.583f,ashlar,brick);
  f.b(x,1.137f,0,.62f*w/n,.087f,.617f,stone);
 }
}
static void rampart(F f,float w){
 f.b(0,0,0,w,6,.94f,ashlar,brick|post);
 f.b(0,0,-.517f,w,.605f,.343f,buff,brick);
 f.b(0,5.933f,0,w,.287f,1.441f,buff);
 merlons(f.sub(0,6.22f,-.39f),w,int(w/1.54f));
 int n=int(w/3.75f);
 for(int j=0;j<n;j++){
  float x=(j+.5f)*w/n-w*.5f;
  f.b(x,0,-.54f,.632f,5.675f,.536f,tint(ashlar,-12),brick);
  f.b(x,5.655f,-.52f,.884f,.281f,.618f,stone);
 }
}
static void castle(F f){
 f.b(0,-.187f,25,43,.18f,38,0x9f927c);
 for(int j=-1;j<=1;j+=2){
  for(int k=0;k<2;k++){
   F t=f.sub(22*j,0,k?45:6,k?0:2);
   tower(t,k?4:3,Watch);
   F a=level(t.sub(0,(k?4:3)*rise,0),k?4:3);
   for(int s=0;s<4;s++)merlons(a.sub(0,0,0,s).sub(0,0,-4.769f),9.6f,6);
   if(!k)flag(a.sub(-2,0,0),5.03f,ox);
  }
  rampart(f.sub(j*22,0,25.5f,j>0?3:1),29.2f);
  rampart(f.sub(j*10.05f,0,6),14.1f);
  F a=f.sub(j*4.57f,0,6);
  a.b(0,0,0,2.97f,9,3.71f,0x807468,brick|post);
  a.b(0,.138f,-1.905f,1.377f,4.874f,.117f,ox,wood);
  a.b(0,1.88f,-1.99f,.192f,2.527f,.085f,brass,metal);
  a.b(0,3.47f,-1.99f,1,.204f,.085f,brass,metal);
  // Folded-back oak gates with iron straps.
  f.b(j*2.956f,0,6.018f,.212f,4.029f,3.27f,walnut,wood);
  for(int b=0;b<4;b++)f.b(j*2.825f,.47f+b*1.064f,6,.078f,.141f,3.269f,iron,metal);
  lampPost(f.sub(j*4.08f,0,2.668f),2.172f,iron);
 }
 rampart(f.sub(0,0,45,2),34.2f);
 arch(f.sub(0,4.2f,6),6.17f,2.51f,3.68f,ashlar,4.8f);
 merlons(f.sub(0,9,4.621f),12.12f,8);
 for(int i=-5;i<=5;i++)f.b(i*.478f,5.34f+1.277f*(1-i*i*.04f),6,.125f,1.25f,.113f,iron,metal);
 // Great hall, chamber above and rooftop walk.
 for(int k=0;k<2;k++){
  F a=level(f.sub(0,k*5.4f,31),k);
  deck(a,21,19,k?oak:stone,8.43f,k?2.047f:0,7.52f);
  flight(a.sub(8.43f,0,-3.76f),1.963f,5.4f,7.52f,oak,28,wood);
  for(int s=0;s<4;s++){
   F wall=a.sub(0,0,0,s).sub(0,0,s%2?-10.193f:-9.194f);
   float w=(s%2?17.8f:21)/3;
   for(int i=-1;i<=1;i++){
    F b=wall.sub(i*w,0,0);
    bool gate=!k&&!s&&!i;
    float r=gate?1.961f:1.107f;
    for(int j=-1;j<=1;j+=2)b.b(j*(w*.25f+r*.5f),0,0,w*.5f-r,5.2f,.61f,buff,brick|post);
    if(!gate){
     b.b(0,0,0,2*r,1.26f,.61f,buff,brick);
     b.b(0,1.26f,0,2*r,2.44f,.114f,glass,pane);
     b.b(0,1.26f,-.116f,.159f,2.44f,.234f,stone);
     b.b(0,2.861f,-.113f,2*r,.142f,.244f,stone);
    }
    b.b(0,3.7f,0,2*r,1.5f,.61f,buff,brick);
    b.b(0,3.68f,-.318f,2*r+.426f,.274f,.226f,stone);
    b.b(0,5.064f,-.327f,w,.336f,.327f,ashlar);
   }
  }
  for(int j=-1;j<=1;j+=2){
   mount(a.sub(j*3.654f,0,-1.63f),5.2f,brass,true);
   if(!k){
    for(int i=-2;i<=2;i++)table(a.sub(j*4.52f,0,i*1.193f,1),oak,1);
    a.b(j*5.54f,0,8.371f,.711f,4.606f,.632f,walnut,wood);
   }else{
    bed(a.sub(-6.326f,0,j*4.895f,3),2.38f,j>0?ox:teal);
    bookcase(a.sub(3.41f,0,j*8.632f,j>0?0:2),2.312f,j+5,4);
    table(a.sub(j*2.219f,0,-1.16f),oak);
   }
  }
  carpet(a.sub(0,0,-1.95f),4.27f,13.77f,ox);
  if(!k){
   a.b(0,0,7.397f,8,.182f,2.83f,walnut,wood);
   for(int i=-2;i<=2;i++)seat(a.sub(i*1.42f,.182f,7.98f,2),ox);
   a.b(0,.182f,6.888f,6.47f,.856f,.884f,oak,wood);
   for(int i=-2;i<=2;i++)mug(a.sub(i*1.42f,1.038f,6.91f),brass);
  }
 }
 F top=level(f.sub(0,10.8f,31),2);
 deck(top,21,19,slate,8.43f,2.047f,7.52f);
 for(int s=0;s<4;s++)merlons(top.sub(0,0,0,s).sub(0,0,s%2?-10.18f:-9.19f),s%2?18:21,12);
 flag(top,10.317f,red);
 F well=f.sub(-11.41f,0,15.44f);
 for(int j=-1;j<=1;j+=2){
  well.b(0,0,j*1.23f,2.811f,.884f,.388f,ashlar,brick);
  well.b(j*1.203f,0,0,.404f,.884f,2.074f,ashlar,brick);
  well.b(j*1.206f,.884f,0,.181f,1.746f,.185f,oak,wood);
 }
 well.b(0,2.48f,0,2.782f,.14f,.156f,walnut,wood);
 well.b(0,.44f,0,.042f,2.106f,.046f,oak,wood);
 well.b(0,.407f,0,.415f,.417f,.403f,walnut,wood);
}
static void lighthouse(F f){
 F t=f.sub(0,0,22);
 tower(t,6,Light);
 F a=level(t.sub(0,rise*6,0),6);
 for(int s=0;s<4;s++){
  F w=a.sub(0,0,0,s);
  rail(w.sub(0,0,-5.879f),11.76f,iron,14);
  w.b(0,-.298f,-5.554f,12.053f,.298f,1.049f,red,metal);
  w.b(0,0,-2.024f,4.15f,3.702f,.113f,glass,pane);
  for(int k=-1;k<=1;k++)w.b(k*2,0,-2,.168f,3.711f,.187f,ink,metal|post);
 }
 a.b(0,0,0,2.371f,.803f,2.371f,brass,metal);
 for(int k=0;k<9;k++)a.b(0,.803f+.251f*k,0,1.702f+(k%2)*.305f,.251f,1.702f+(k%2)*.305f,k%2?gold:cream,k%2?lit:lamp);
 a.b(0,3.703f,0,5.112f,.318f,5.112f,ink,metal);
 slope(a,0,4.021f,0,5.051f,2.137f,5.051f,.722f,.722f,red,metal);
 a.b(0,6.158f,0,.127f,2.319f,.127f,iron,metal);
 panel(f.sub(0,3.21f,17.038f),"WEST POINT",4.317f,.631f,navy);
 for(int j=-1;j<=1;j+=2){
  bench(f.sub(j*8.112f,-.088f,18.32f,j>0?1:3));
  lampPost(f.sub(j*3.76f,-.088f,9.082f),3.717f,teal);
 }
}
static void exchange(F f){
 F t=f.sub(0,0,23);
 tower(t,6,Time);
 F b=level(t.sub(0,rise*6,0),6);
 for(int s=0;s<4;s++){
  F w=b.sub(0,0,0,s);
  w.b(0,0,-4.624f,9.735f,8,.36f,tile,brick|post);
  w.b(0,.146f,-4.883f,9.78f,.612f,.317f,stone);
  w.b(0,7.29f,-4.861f,10.53f,.644f,.424f,buff);
  face(w.sub(0,4.03f,-4.88f),2.897f);
  for(int j=-1;j<=1;j+=2)colonnette(w.sub(j*4.036f,0,-4.948f),8,.543f,stone);
 }
 // Real drive shaft, adjoining wheels and winding bench inside the chamber.
 b.b(0,0,0,.38f,7.97f,.38f,iron,metal);
 for(int j=0;j<3;j++){
  b.b(0,j+1.308f,0,2.217f,.133f,2.217f,brass,metal);
  for(int i=0;i<10;i++)b.b((i-4.5f)*.223f,1.28f+j,-1.146f,.105f,.192f,.244f,brass,metal);
 }
 b.b(0,4.07f,0,9.272f,.204f,.205f,iron,metal);
 b.b(0,4.07f,0,.205f,.204f,9.272f,iron,metal);
 cabinet(b.sub(-3.874f,0,1.54f,3),2.73f,oak,3);
 b=level(b.sub(0,8,0),7);deck(b,10.918f,10.918f,slate);
 slope(b,0,0,0,10.74f,5.41f,10.74f,4.348f,4.348f,verdigris,metal);
 b.b(0,5.41f,0,3.816f,3.06f,3.816f,iron,metal);
 for(int s=0;s<4;s++){
  F a=b.sub(0,0,0,s);
  for(int i=0;i<7;i++)a.b(0,5.64f+i*.388f,-1.94f,3.612f,.202f,.137f,brass,metal);
 }
 slope(b,0,8.47f,0,4.93f,6.83f,4.93f,.247f,.247f,verdigris,metal);
 b.b(0,15.3f,0,.297f,2.033f,.297f,gold,metal);
 for(int j=-1;j<=1;j+=2){
  bench(f.sub(j*9.614f,-.088f,23,j>0?1:3));
  lampPost(f.sub(j*6.941f,-.088f,15),4.55f,iron);
  lampPost(f.sub(j*6.941f,-.088f,31),4.55f,iron);
 }
 panel(t.sub(0,3.122f,-4.952f),"EXCHANGE",4.4f,.682f,teal);
}

// A cruciform west front in pale stone, with a high clerestory and two
// independently climbable bell towers flanking the nave.
static void cathedral(F f){
 F nave=f.sub(0,0,26);
 deck(nave,29,44,0xa6937e);
 constexpr U jewel[]={0xbd3552,0x3058bc,0xe3a84b,0x1a867d};
 for(int j=-1;j<=1;j+=2){
  F t=f.sub(19.41f*j,0,9.134f);
  tower(t,6,Watch);
  F a=level(t.sub(0,25.2f,0),6);
  for(int s=0;s<4;s++){
   F w=a.sub(0,0,0,s);
   for(int k=-1;k<=1;k++)colonnette(w.sub(k*4.27f,0,-4.349f),6.81f,.847f,stone,brick);
   for(int k=-1;k<=1;k+=2)arch(w.sub(2.13f*k,4.727f,-4.349f),3.45f,1.384f,.83f,buff,2.08f);
   w.b(0,6.732f,-4.751f,10.7f,.436f,1.147f,stone);
   slope(w,4.821f,7.168f,-4.815f,1.377f,5.09f,1.377f,.093f,.093f,buff,brick);
  }
  a.b(0,4.29f,0,1.594f,1.67f,1.594f,brass,metal);
  a.b(0,4,0,2.17f,.293f,2.17f,brass,metal);
  a.b(0,5.94f,0,.319f,.94f,.319f,iron,metal);
  F sp=level(a.sub(0,7,0),7);deck(sp,9.92f,9.92f,slate);
  // A hollow rising spire. Thin overlapping courses keep the central void.
  for(int i=0;i<26;i++){
   float w=9.83f-i*.366f;
   for(int s=0;s<4;s++)slope(sp.sub(0,0,0,s),0,i*.883f,-w*.5f+.213f,w,.883f,.44f,w-.353f,.158f,verdigris,metal);
  }
  sp.b(0,22.958f,0,.312f,2.813f,.312f,brass,metal);
  sp.b(0,24.52f,0,1.696f,.254f,.326f,brass,metal);
  for(int i=0;i<8;i++){
   float z=6.75f+i*5.5f;
   F side=f.sub(j*14.27f,0,z,j>0?3:1);
   side.b(0,0,0,5.5f,2.13f,.46f,buff,brick);
   for(int k=-1;k<=1;k+=2){
    side.b(2.184f*k,0,0,1.134f,9.4f,.46f,stone,brick|post);
    side.b(2.388f*k,0,-.551f,.568f,7.45f,.961f,buff,brick);
    slope(side,k*2.388f,7.45f,-.551f,.686f,.761f,1.061f,.58f,.153f,stone);
   }
   for(int u=-1;u<=1;u++){
    side.b(u*1.077f,2.13f,0,1.08f,4.954f,.093f,jewel[(i+u+1)%4],pane);
    side.b(u*1.077f,4.225f,-.037f,.222f,.221f,.146f,gold,lit);
   }
   for(int k=-1;k<=1;k+=2)side.b(k*.544f,2.13f,0,.148f,5.78f,.238f,stone);
   side.b(0,5.432f,0,3.242f,.146f,.186f,iron,metal);
   arch(side.sub(0,7.081f,0),3.24f,1.65f,.46f,stone,2.319f);
   side.b(0,7.073f,0,3.24f,1.74f,.087f,glass,pane);
   F col=f.sub(j*7,0,z,j>0?3:1);
   colonnette(col.sub(-2.75f,0,0),11,.96f,buff,brick);
   arch(col.sub(0,7.872f,0),4.55f,2.584f,.982f,buff,3.128f);
   col.b(0,10.986f,0,5.5f,.632f,.82f,buff,brick);
   col.b(0,11.618f,0,5.5f,4.882f,.092f,glass,pane);
   col.b(-2.75f,11.618f,0,1.278f,4.882f,.722f,stone,brick|post);
   col.b(0,11.618f,0,.166f,4.882f,.242f,stone);
   col.b(0,16.429f,0,5.5f,.55f,.887f,stone);
   mount(col.sub(0,0,-3.246f),9.4f,brass,true);
  }
  f.b(j*10.766f,9.4f,26,7.889f,.308f,44.187f,slate,metal);
  for(int i=0;i<13;i++){
   F b=f.sub(4.054f*j,0,10.2f+i*1.72f);
   b.b(0,.428f,0,4.479f,.102f,.549f,oak,wood);
   b.b(0,.514f,-.222f,4.432f,.503f,.106f,walnut,wood);
   for(int k=-1;k<=1;k+=2)b.b(k*2.194f,0,0,.123f,1.054f,.61f,walnut,wood);
   b.b(0,.634f,-.329f,4.411f,.077f,.16f,oak,wood);
   for(int k=-1;k<=1;k++)b.b(k*1.382f,.711f,-.332f,.218f,.065f,.146f,(k+i)%2?ox:navy,wood);
  }
  for(int i=0;i<5;i++)bench(f.sub(j*5.743f,0,34.46f+i*2.215f,j>0?1:3));
 }
 vault(level(f.sub(0,16.979f,26),1),15.12f,6.237f,44.67f,slate);
 for(int i=0;i<2;i++){
  F end=f.sub(0,0,i?47.74f:4.262f,i*2);
  for(int j=-1;j<=1;j+=2){
   end.b(j*10.72f,0,0,7.556f,9.4f,.535f,buff,brick|post);
   end.b(j*4.96f,0,0,4.057f,16.979f,.535f,stone,brick|post);
   colonnette(end.sub(j*3.661f,0,-.538f),16.979f,1.035f,buff,brick);
  }
  if(i)end.b(0,0,0,5.887f,7.182f,.53f,buff,brick);
  else arch(end.sub(0,4.2f,0),5.887f,2.181f,.533f,buff,2.982f);
  end.b(0,7.182f,0,5.889f,9.797f,.128f,0x1e3953,pane);
  end.b(0,7.182f,0,5.889f,.911f,.648f,buff,brick);
  end.b(0,15.16f,0,5.889f,1.819f,.646f,buff,brick);
  for(int k=0;k<32;k++){
   float u=k*tau/32;
   end.b(3.287f*sinf(u),11.23f+3.287f*cosf(u),-.395f,.72f,.742f,.34f,stone);
   if(k%2)continue;
   for(int m=0;m<4;m++){
    float r=.752f+.593f*m;
    end.b(r*sinf(u),11.432f+r*cosf(u),-.283f,.465f,.499f,.482f,jewel[(m+k/2)%4],lit);
   }
  }
 }
 F altar=f.sub(0,0,40);
 carpet(f.sub(0,0,19.5f),3.265f,31,0x852e3b);
 altar.b(0,0,0,8,.173f,7.122f,stone);
 altar.b(0,.173f,0,4.16f,.978f,1.417f,buff,brick);
 altar.b(0,1.151f,0,4.536f,.14f,1.691f,chalk);
 altar.b(0,1.291f,.396f,.179f,2.271f,.158f,brass,metal);
 altar.b(0,2.605f,.396f,1.427f,.168f,.161f,brass,metal);
 for(int j=-1;j<=1;j+=2){
  for(int i=0;i<3;i++){
   altar.b((1.083f+i*.394f)*j,1.291f,-.162f,.101f,.654f,.103f,cream,wood);
   altar.b((1.083f+i*.394f)*j,1.945f,-.162f,.084f,.132f,.087f,gold,lamp);
  }
 }
 altar.b(0,0,6.085f,11,2.772f,1.482f,walnut,wood);
 for(int i=-20;i<=20;i++){
  float h=2.293f+.242f*ab(i);
  altar.b(i*.256f,2.772f,6.085f,.204f,h,.311f,i%3?brass:steel,metal);
  altar.b(i*.256f,3.37f,5.895f,.155f,.286f,.072f,iron,metal);
 }
}
