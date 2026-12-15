// Interior stonework follows the actual London nave, aisle and crossing
// axes. All additions belong to the existing ground-floor structural group.
namespace Churches {
constexpr U bath=0xd7c5a7,pearl=0xf3ead3,shadow=0xa8977c,purbeck=0x414a48,
 bronze=0x957044,lapis=0x244664,vermilion=0x972d39,emerald=0x186556,
 gilt=0xe1b056,oakDark=0x522e24,wax=0xffeaac;
constexpr float tau=6.283185307f;
struct View {const char* name;V eye,aim;};
constexpr View views[]={
 {"abbey-nave",{-546.12f,2.19f,274.85f},{-502,9.71f,273.25f}},
 {"abbey-choir",{-485.51f,2.14f,273.62f},{-428,10.4f,274.07f}},
 {"abbey-west",{-502.74f,3.03f,275.13f},{-554,14.85f,274.13f}},
 {"abbey-aisle",{-531.46f,2.12f,256.86f},{-514.97f,6.51f,262.85f}},
 {"pauls-nave",{338.91f,2.51f,-155.17f},{341.16f,10.65f,-195.4f}},
 {"pauls-crossing",{341.51f,2.76f,-188.46f},{337.88f,14.6f,-225.65f}},
 {"pauls-dome",{339.55f,3.8f,-206.68f},{340,50,-211}},
 {"pauls-quire",{340.22f,2.63f,-235.91f},{340,8.84f,-267.42f}},
 {"pauls-aisle",{313.35f,2.44f,-161.58f},{319.43f,7.82f,-183.13f}}
};
static F abbey(float x,float z){return {{x,0,z},1,0,21300,0};}
static F pauls(float x,float z){return {{x,0,z},1,0,23100,0};}
// Stone voussoirs stepped between successive samples. Each joint
// continues into the next, including the steepest part at the spring.
static void rib(F f,float radius,float rise,float width,float depth,U colour,bool pointed,int n){
 float last=0;
 for(int i=0;i<n;i++){
  float u=float(i+1)/n;
  float y=rise*__builtin_sqrtf(u*((pointed?1.35f:2)-(pointed?.35f:1)*u));
  for(int s=-1;s<=1;s+=2){
   float x=s*radius*(1-u+.5f/n);
   f.b(x,last,0,radius/n+.004f,y-last+width,depth,tint(colour,i%5==0?-8:0));
  }
  last=y;
 }
}
static void ring(F f,float r,float thick,U c,int n,bool horizontal=false){
 for(int i=0;i<n;i++){
  float a=i*tau/n,b=(i+1)*tau/n;
  float x=r*cosf(a),z=r*sinf(a),X=r*cosf(b),Z=r*sinf(b);
  if(horizontal)f.b((x+X)*.5f,0,(z+Z)*.5f,ab(X-x)+thick,thick,ab(Z-z)+thick,c,metal);
  else f.b((x+X)*.5f,mn(z,Z)-thick*.5f,0,ab(X-x)+thick,ab(Z-z)+thick,thick,c,metal);
 }
}
static void lantern(F f,float drop,float r,int arms){
 // Bronze suspension, stepped baluster and individual candle sockets.
 f.b(0,0,0,.097f,drop,.097f,bronze,metal);
 for(int i=0;i<6;i++){
  float q=i==1||i==4?.43f:i==3?.28f:.2f;
  f.b(0,-.337f+i*.106f,0,q,.11f,q,i==4?gilt:bronze,metal);
 }
 ring(f,r,.103f,bronze,40,true);ring(f.sub(0,.102f,0),r,.04f,gilt,40,true);
 f.b(0,0,0,r*2,.093f,.087f,bronze,metal);
 f.b(0,0,0,.087f,.093f,r*2,bronze,metal);
 for(int i=0;i<arms;i++){
  float a=i*tau/arms;
  F g=f.sub(r*cosf(a),0,r*sinf(a));
  g.b(0,.127f,0,.237f,.086f,.237f,gilt,metal);
  g.b(0,.213f,0,.105f,.356f,.105f,pearl);
  g.b(0,.569f,0,.113f,.182f,.113f,wax,lamp);
  g.b(0,-.146f,0,.069f,.152f,.069f,gilt,metal);
 }
}
// Coloured lights bounded by lead and radial stone tracery. The thin
// inset is fitted to a solid end wall and does not cut a new entrance.
static void rose(F f,float r){
 constexpr U hue[]={0x993855,0x28508b,0x3d867d,0xcd8046,0x684e97,0x366a95};
 int n=22;
 float step=r/n;
 for(int j=-n;j<=n;j++)for(int k=-n;k<=n;k++){
  float d=__builtin_sqrtf(float(j*j+k*k))/n;if(d>1)continue;
  float angle=atan2f(float(j),float(k));
  int ray=int((angle+3.141593f)*12/tau);
  bool jewel=d<.12f||ab(d-.44f)<.033f||ab(d-.92f)<.027f;
  U c=jewel?0xffca68:hue[(ray+int(d*7))%6];
  f.b(j*step,(k-.5f)*step,0,step*.955f,step*.955f,.097f,c,jewel?lamp:lit);
 }
 constexpr float lead[]={.17f,.45f,.9f,1.f};
 for(float q:lead)ring(f.sub(0,0,-.125f),r*q,.18f,q>.5f?pearl:bronze,88);
 for(int i=0;i<12;i++){
  float a=i*tau/12;
  for(int j=3;j<19;j++){
   float q=j*r*.05f;
   f.b(q*cosf(a),q*sinf(a)-.148f,-.125f,.068f+r*.05f,.07f+r*.05f,.154f,purbeck);
  }
  ring(f.sub(.657f*r*cosf(a+.262f),.657f*r*sinf(a+.262f),-.15f),r*.152f,.102f,bath,26);
 }
 ring(f.sub(0,0,-.16f),r*1.062f,.414f,bath,100);
}
static void compound(F f,bool gothic,float half,float bottom,float top){
 // Wrap the flat faces of each original pier in grouped shafts with
 // contrasting fillets, bases and leaf-carved capitals.
 for(int k=0;k<4;k++){
  F g=f.sub(0,0,0,k).sub(0,bottom,-half);
  float H=top-bottom;
  for(int i=-2;i<=2;i++){
   float x=i*half*.365f,w=half*(i==0?.374f:.235f);
   U c=gothic?(i%2?pearl:purbeck):(i%2?bath:pearl);
   g.b(x,.34f,-w*.19f,w,H-1.02f,w*.42f,c);
   g.b(x,.34f,-w*.466f,w*.674f,H-1.02f,w*.145f,tint(c,10));
   g.b(x,.195f,-w*.292f,w+.08f,.145f,w*.613f,shadow);
   g.b(x,H-.695f,-w*.281f,w+.076f,.123f,w*.681f,gilt,metal);
   for(int s=-1;s<=1;s+=2){
    g.b(x+s*w*.289f,H-.572f,-w*.327f,w*.459f,.269f,w*.7f,bath);
    g.b(x+s*w*.33f,H-.422f,-w*.552f,w*.44f,.107f,w*.415f,gilt,metal);
   }
  }
  g.b(0,0,-.173f,2*half+.68f,.199f,.35f,purbeck);
  g.b(0,H-.305f,-.196f,2*half+.81f,.231f,.404f,bath);
  g.b(0,H-.074f,-.21f,2*half+.84f,.074f,.43f,gilt,metal);
  for(int j=1;j<=3;j++){
   g.b(0,H*j*.232f,-.138f,2*half+.57f,.082f,.287f,shadow);
   g.b(0,H*j*.232f+.078f,-.128f,2*half+.52f,.047f,.266f,pearl);
  }
 }
}
static void gothicBay(F f){
 // The open lower arcade, a pierced triforium, upper lancets and the
 // projecting string course run longitudinally between original piers.
 for(int side=-1;side<=1;side+=2){
  rib(f.sub(0,8.94f,side*.59f),3.98f,5.85f,.36f,.394f,bath,true,29);
  rib(f.sub(0,9.38f,side*.817f),4.02f,5.91f,.166f,.15f,shadow,true,29);
  rib(f.sub(0,8.88f,side*.822f),3.97f,5.84f,.109f,.132f,pearl,true,29);
 }
 for(int j=0;j<32;j++){
  float u=1-ab((j+.5f)/16-1);
  float y=9.22f+5.85f*__builtin_sqrtf(u*(1.35f-.35f*u));
  f.b((j-15.5f)*.251f,y,0,.255f,15.69f-y,1.174f,bath);
 }
 f.b(0,15.69f,0,8.08f,.271f,1.86f,pearl);
 f.b(0,15.96f,0,8.08f,.13f,1.97f,purbeck);
 f.b(0,16.09f,0,8.08f,.17f,1.79f,bath);
 for(int i=0;i<=6;i++){
  float x=(i-3)*1.326f;
  f.b(x,16.26f,0,.155f,1.813f,.38f,purbeck);
  f.b(x,17.94f,0,.276f,.164f,.56f,bath);
  if(i<6)rib(f.sub(x+.663f,18.09f,0),.665f,1.34f,.159f,.425f,bath,true,9);
 }
 f.b(0,19.54f,0,8.079f,.264f,1.73f,bath);
 f.b(0,19.80f,0,8.079f,.11f,1.83f,pearl);
 for(int i=-1;i<=1;i++){
  F q=f.sub(i*2.65f,19.91f,0);
  for(int s=-1;s<=1;s+=2)q.b(s*1.23f,0,0,.192f,3.808f,.49f,pearl);
  rib(q.sub(0,3.771f,0),1.26f,2.47f,.214f,.527f,bath,true,15);
  ring(q.sub(0,4.19f,0),.594f,.122f,gilt,28);
  q.b(0,0,0,.119f,3.67f,.264f,purbeck);
  for(int k=0;k<5;k++)for(int s=-1;s<=1;s+=2)
   q.b(s*.613f,k*.718f,0,1.052f,.677f,.063f,k%2?lapis:s<0?emerald:vermilion,lit);
 }
}
// The diagonal ribs track each bay from four springers to the boss.
static void web(F f){
 constexpr int n=32;
 for(int a=-1;a<=1;a+=2){
  float last=18.21f;
  for(int i=0;i<n;i++){
   float u=float(i+1)/n;
   float y=18.21f+10.51f*__builtin_sqrtf(u*(1.265f-.265f*u));
   float z=a*12.22f*(1-u+.5f/n);
   f.b(0,y+.32f,z,10.505f,.317f,12.22f/n+.012f,i%4?0xe4d7bd:0xd8c8ab);
   for(int s=-1;s<=1;s+=2){
    float x=s*5.25f*(1-u+.5f/n);
    f.b(x,last,z,.453f,y-last+.33f,.51f,shadow);
    f.b(x,last-.087f,z,.234f,y-last+.134f,.462f,pearl);
    f.b(s*5.25f,last-.06f,z,.391f,y-last+.397f,.483f,bath);
   }
   last=y;
  }
 }
 f.b(0,28.68f,0,10.53f,.382f,.28f,bath);
 f.b(0,28.46f,0,.69f,.273f,.688f,gilt,metal);
 ring(f.sub(0,28.51f,0),.453f,.117f,bronze,20,true);
}
static void carpet(F f,int n,float side,bool aisle,int skip=0){
 // Flat floor inlays leave stairs and the original centre paving free.
 for(int s=-1;s<=1;s+=2){
  if(s==skip)continue;
  F g=f.sub(s*side,0,0);
  for(int t=-1;t<=1;t+=2){
   g.b(.483f*t,0,0,.062f,.012f,n*.72f,gilt,metal);
   g.b(.57f*t,0,0,.107f,.012f,n*.72f,purbeck);
  }
  for(int i=0;i<n;i++){
   float z=(i-n*.5f+.5f)*.72f;
   g.b(0,0,z,.90f,.009f,.715f,aisle?0x782131:purbeck,lit);
   g.b(0,.009f,z,.407f,.005f,.407f,i%3?bath:gilt,lit);
   g.b(0,.014f,z,.238f,.005f,.234f,aisle?vermilion:lapis,lit);
   for(int t=-1;t<=1;t+=2)g.b(t*.327f,.009f,z,.093f,.005f,.219f,gilt,lit);
  }
 }
}
static void abbeyWork(){
 // The west bay belongs to the two solid western towers.
 for(int i=1;i<=12;i++){
  float x=-543+i*10.5f;
  for(int s=-1;s<=1;s+=2){
   // The quire backs lie tight against the piers. Begin the shafts
   // above the carved choir stalls rather than cutting into a seat.
   bool choir=x>=-493&&x<-450;
   compound(abbey(x,274+s*13),true,1.24f,choir?7.12f:.34f,9.41f);
   compound(abbey(x,274+s*13),true,1.24f,9.41f,17.51f);
   if(i==12)continue;
   gothicBay(abbey(x+5.25f,274+s*13));
   F wall=abbey(x+5.25f,274+s*24.22f).sub(0,0,0,s>0?0:2);
   // Gothic wall tomb panels below each window, with a framed tablet,
   // two slim pinnacles and a cross finial.
   wall.b(0,1.03f,-.065f,4.72f,.184f,.209f,shadow);
   wall.b(0,1.21f,-.039f,3.986f,2.382f,.142f,purbeck);
   wall.b(0,1.334f,-.129f,3.39f,2.096f,.057f,bath);
   for(int j=-1;j<=1;j+=2){
    wall.b(j*2.03f,1.206f,-.136f,.187f,2.66f,.218f,pearl);
    wall.b(j*2.03f,3.86f,-.136f,.279f,.164f,.294f,gilt,metal);
    wall.b(j*2.03f,4.024f,-.136f,.124f,.365f,.13f,pearl);
   }
   wall.b(0,3.56f,-.107f,4.09f,.115f,.195f,pearl);
   wall.b(0,2.69f,-.17f,.092f,.591f,.055f,bronze,metal);
   wall.b(0,3.052f,-.17f,.428f,.077f,.055f,bronze,metal);
   for(int j=0;j<6;j++)wall.b(0,1.64f+j*.171f,-.166f,j%2?1.217f:1.758f,.04f,.021f,shadow);
   // Secondary aisle vault between the side window and the nave.
   F side=abbey(x+5.25f,274+s*19);
   for(int j=-9;j<=9;j++){
    float y=15.8f+4.32f*__builtin_sqrtf(1-j*j*.011f);
    side.b(0,y,j*.562f,10.51f,.56f,.575f,0xe3d7bf);
    side.b(0,y-.19f,j*.562f,.29f,.21f,.598f,gilt,metal);
   }
   if(i%3==1)lantern(side.sub(0,7.2f,0),12.93f,.92f,8);
  }
  if(i==12)continue;
  F mid=abbey(x+5.25f,274);
  web(mid);
  if(i==1||i==3||i==7||i==10)lantern(mid.sub(0,11.44f,0),17.07f,2.25f,16);
 }
 rose(abbey(-553.311f,274).sub(0,20.81f,0,3),6.92f);
 rose(abbey(-406.689f,274).sub(0,21.33f,0,1),5.64f);
 for(int side=-1;side<=1;side+=2)
  carpet(abbey(-480,274+side*17.23f).sub(0,.392f,0,1),159,1.27f,false,side);
 carpet(abbey(-519.12f,274).sub(0,.4f,0,1),72,2.096f,true);
 carpet(abbey(-471.5f,274).sub(0,.4f,0,1),44,2.096f,true);
}
static void pew(F f,U seed,const V* books,int n){
 // Wood panelling on the existing western backs, with end mouldings,
 // seat pads and hymnals open to different pages.
 for(int j=-4;j<=4;j++){
  float x=j*1.095f;
  f.b(x,.062f,-.523f,1.018f,.491f,.046f,oakDark,wood);
  f.b(x,.128f,-.564f,.886f,.353f,.036f,0x854b2c,wood);
  f.b(x,.164f,-.594f,.736f,.276f,.025f,0x613926,wood);
  f.b(x,.211f,-.625f,.139f,.112f,.037f,gilt,metal);
  bool occupied=false;
  for(int k=0;k<n;k++)
   if(ab(books[k].x-f.o.x-x)<.805f&&ab(books[k].z-f.o.z)<.65f)occupied=true;
  if(occupied)continue;
  f.b(x,-.002f,.135f,1.055f,.051f,.533f,0x7d2633,wood);
  if(hash(seed+j)%4)continue;
  f.b(x,.049f,.135f,.432f,.062f,.32f,emerald,wood);
  for(int s=-1;s<=1;s+=2){
   f.b(x+.105f*s,.111f,.135f,.196f,.027f,.294f,cream,wood);
   for(int k=-2;k<=2;k++)f.b(x+.105f*s,.138f,.135f+k*.042f,.135f,.005f,.012f,ink,wood);
  }
 }
}
static void aisleVault(F f,bool choir){
 // Shallow transverse vault over a side aisle. A narrow central band
 // carries gilded rosettes, deeper blue and green at the east end.
 for(int j=-18;j<=18;j++){
  float x=j*.326f;
  float y=15.26f+6.713f*__builtin_sqrtf(1-j*j/347.f);
  f.b(x,y,0,.33f,25.025f-y,10.261f,pearl);
  for(int s=-1;s<=1;s+=2){
   f.b(x,y-.267f,s*4.94f,.332f,.28f,.37f,bath);
   f.b(x,y-.311f,s*4.69f,.328f,.33f,.152f,gilt,metal);
   f.b(x,y-.12f,s*3.91f,.329f,.137f,.945f,choir?lapis:shadow);
   f.b(x,y-.231f,s*3.91f,.234f,.121f,j%3?.24f:.56f,choir?gilt:pearl);
  }
 }
 ring(f.sub(0,21.41f,0),.878f,.219f,gilt,32,true);
 f.b(0,21.48f,0,1.722f,.53f,1.724f,bath);
 f.b(0,21.32f,0,.901f,.161f,.901f,choir?lapis:pearl);
 lantern(f.sub(0,8.198f,0),13.17f,1.24f,12);
}
static void mosaic(F f,float radius){
 // Concentric friezes on the inside face of the drum, kept clear
 // of the gallery at y=27. The inner skin follows the rising dome.
 for(int j=0;j<3;j++){
  float height=j?23.f-j*1.16f:1.f;
  ring(f.sub(0,height,0),radius,.61f,bronze,160,true);
  ring(f.sub(0,height+.58f,0),radius,.277f,gilt,160,true);
 }
 for(int i=0;i<144;i++){
  float a=tau*i/144;
  F bay=f.sub(radius*cosf(a),0,radius*sinf(a));
  bay.b(0,1.59f,0,.685f,19.3f,.685f,i%3?0xb49b70:0xe5d3ac);
  bay.b(0,2.04f,0,.801f,.912f,.801f,i%6?lapis:gilt,lit);
  if(i%6==0){
   bay.b(0,3.17f,0,1.27f,17.11f,1.27f,pearl);
   bay.b(0,3.09f,0,1.81f,.701f,1.81f,bronze,metal);
   bay.b(0,19.29f,0,1.681f,.58f,1.681f,gilt,metal);
  }
 }
 for(int k=0;k<24;k++){
  float a=k*tau/24;
  for(int i=0;i<30;i++){
   float t=(i+.5f)*1.57079633f/30;
   float r=radius*cosf(t),h=26.24f*sinf(t);
   F q=f.sub(r*cosf(a),22.91f+h, r*sinf(a));
   q.b(0,-.78f,0,.97f,1.596f,.97f,i%4?bath:gilt);
   if(k%2==0){
    float extent=.186f*r+.4f;
    F cell=f.sub(r*cosf(a+.131f),23.39f+h,r*sinf(a+.131f));
    cell.b(0,-.68f,0,extent,1.554f,extent,(k/2+i/6)%2?0x7b6352:0x53626c);
   }
  }
 }
 ring(f.sub(0,48.235f,0),2.12f,.67f,gilt,40,true);
}
static void chapel(F f){
 // The two side chapels terminate in round-headed niches, inset
 // marble panels and a narrow tessellated frieze beneath the sill.
 f.b(0,.74f,-.132f,9.76f,.53f,.287f,purbeck);
 for(int i=-2;i<=2;i++){
  F p=f.sub(i*1.918f,1.27f,-.093f);
  p.b(0,0,0,1.894f,2.827f,.194f,oakDark,wood);
  p.b(0,.3f,-.125f,1.558f,2.301f,.107f,0x89512f,wood);
  p.b(0,.407f,-.217f,1.358f,2.093f,.09f,0x64382b,wood);
  p.b(0,.851f,-.278f,.092f,1.213f,.039f,gilt,metal);
  p.b(0,1.592f,-.278f,.641f,.088f,.039f,gilt,metal);
 }
 f.b(0,4.091f,-.21f,9.94f,.307f,.436f,bath);
 f.b(0,4.388f,-.23f,10.02f,.084f,.477f,gilt,metal);
 for(int i=-15;i<=15;i++)for(int j=0;j<3;j++)
  f.b(i*.306f,4.47f+j*.293f,-.151f,.301f,.287f,.323f,
   (i+j)%3?((i+j)%2?lapis:emerald):gilt,lit);
 f.b(0,5.339f,-.251f,9.98f,.093f,.509f,pearl);
 for(int i=-1;i<=1;i++){
  F p=f.sub(i*3.13f,5.432f,-.078f);
  for(int a=-1;a<=1;a+=2){
   p.b(a*1.394f,0,0,.194f,4.83f,.17f,shadow);
   p.b(a*1.394f,4.697f,-.052f,.298f,.197f,.33f,gilt,metal);
  }
  rib(p.sub(0,4.892f,0),1.392f,1.83f,.244f,.226f,bath,false,16);
  for(int a=-3;a<=3;a++)for(int b=0;b<14;b++){
   U col=ab(a)+ab(b-8)<3?gilt:b%3==0?lapis:(a+b)%2?emerald:vermilion;
   p.b(a*.338f,.135f+b*.32f,.026f,.316f,.3f,.114f,col,lit);
  }
  ring(p.sub(0,5.423f,.027f),.763f,.106f,bronze,42);
 }
 rose(f.sub(0,16.024f,-.055f),2.98f);
}
static void paulsWork(int count){
 V books[128];int n=0;
 for(int i=0;i<count&&n<128;i++){
  const Box& b=boxes[i];
  if(b.group==23100&&b.flags==518&&ab(b.s.x-.461f)<.001f&&ab(b.s.y-.036f)<.001f)
   books[n++]=b.p;
 }
 for(int i=0;i<count;i++){
  const Box& b=boxes[i];
  if(b.group==23100&&ab(b.s.x-10.49f)<.001f&&ab(b.s.z-.98f)<.001f)
   pew(pauls(b.p.x,b.p.z).sub(0,b.p.y+b.s.y*.5f,0),hash(i),books,n);
 }
 for(int s=-1;s<=1;s+=2){
  chapel(pauls(340+s*24.55f,-270.245f));
  for(int j=-1;j<=1;j+=2){
   compound(pauls(340+s*15.37f,-211+j*15.37f),false,1.71f,2.149f,14.84f);
   for(int k=0;k<3;k++){
    float z=-211+j*(25.44f+k*10.25f);
    F pier=pauls(340+s*17.56f,z);
    compound(pier,false,1.045f,2.802f,14.84f);
    // The outer surface of the existing round arches.
    F arcade=pier.sub(0,0,-j*5.125f,1);
    for(int t=-1;t<=1;t+=2){
     rib(arcade.sub(0,15.44f,t*1.414f),4.12f,4.71f,.42f,.362f,shadow,false,22);
     rib(arcade.sub(0,15.61f,t*1.574f),4.20f,4.76f,.17f,.238f,pearl,false,22);
     arcade.b(0,19.86f,t*1.68f,.567f,1.06f,.442f,gilt,metal);
    }
    aisleVault(pauls(340+s*24.97f,z),j<0);
    // Below the tall original windows: balustrades, carved wall
    // panels, inlaid plaques and stone brackets.
    F wall=pauls(340+s*31.704f,z).sub(0,0,0,s>0?1:3);
    wall.b(0,1.08f,-.126f,6.402f,.231f,.266f,bath);
    wall.b(0,4.501f,-.186f,6.512f,.41f,.39f,shadow);
    for(int a=-2;a<=2;a++){
     F q=wall.sub(a*1.26f,1.307f,-.094f);
     q.b(0,0,0,1.195f,3.206f,.19f,shadow);
     q.b(0,.217f,-.129f,1.062f,2.783f,.094f,pearl);
     q.b(0,.371f,-.211f,.88f,2.383f,.087f,a%2?bath:purbeck);
     q.b(0,1.872f,-.28f,.237f,.279f,.066f,gilt,metal);
     for(int b=0;b<5;b++)q.b(0,.82f+.138f*b,-.273f,.61f-.048f*(b%3),.052f,.042f,pearl);
    }
   }
  }
  // Transept side walls, flanked by paired pilasters and circular
  // glazing. The north and south door axes remain clear.
  for(int t=-1;t<=1;t+=2){
   F end=pauls(340+s*43.5f,-211+t*18.87f).sub(0,0,0,t>0?0:2);
   rose(end.sub(0,15.83f,0),5.71f);
   for(int j=-1;j<=1;j+=2){
    F pilaster=end.sub(j*8.82f,0,-.28f);
    pilaster.b(0,.73f,0,1.063f,23.88f,.71f,bath);
    compound(pilaster,false,.531f,.73f,15.2f);
   }
   end.b(0,7.55f,-.238f,18.35f,.493f,.492f,shadow);
   end.b(0,8.04f,-.261f,18.67f,.153f,.531f,gilt,metal);
   end.b(0,22.971f,-.249f,19.83f,.273f,.552f,gilt,metal);
  }
 }
 mosaic(pauls(340,-211).sub(0,29.28f,0),15.77f);
 for(int j=-1;j<=1;j+=2){
  F arm=pauls(340+42*j,-211);
  carpet(arm.sub(0,.785f,0,1),25,11.54f,false);
  lantern(arm.sub(0,10.32f,0),14.71f,2.394f,16);
 }
 for(int j=-1;j<=1;j+=2){
  for(int k=0;k<3;k++){
   F center=pauls(340,-211+j*(30.32f+10.25f*k));
   lantern(center.sub(0,11.74f,0),12.853f,1.626f,12);
  }
 }
}
static void generate(int count){
 int start=length;
 abbeyWork();
 int middle=length;
 paulsWork(count);
 logline("LONDON CHURCHES abbey=%d pauls=%d total=%d",middle-start,length-middle,length-start);
}
} // namespace Churches
