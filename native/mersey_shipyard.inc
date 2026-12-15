// Kingshaven's offshore vessels share the exact panel and local-axis
// convention of Passage. Positive X is forward and Z is starboard.
// Deck heights are the top of the floor. Each ship room is built in 3D.
namespace MarineKit {
using Passage::Craft;
using Passage::Part;
constexpr int first=Passage::nShips;
constexpr float length[]={4.8f,5,16.7f,14.65f,9.5f,22,71,60};
constexpr float beam[]={1.46f,1.47f,4.35f,3.75f,3.53f,5.3f,12.06f,10.03f};
constexpr float height[]={1.72f,2.03f,5.77f,6.44f,6.71f,7.13f,29,20};
constexpr float mass[]={.68f,.76f,1.52f,1.91f,2.1f,3.1f,9,8};
constexpr int limit=22000;
static Part parts[2][limit];
static Craft ocean[2];
static void build(int type);
static const Craft& craft(int v){
 if(v<first)return Passage::boats[v];
 if(!ocean[v-first].count)build(v-first+6);
 return ocean[v-first];
}
static const Part& panel(int v,int j){
 return v<first?Passage::panels[Passage::boats[v].first+j]:parts[v-first][j];
}
static V bridge(int type){return type==6?V{37,20.12f,0}:V{-30,15.92f,0};}
constexpr U white=0xf6f2df,cream=0xe7debf,blue=0x123552,red=0xad4131,ochre=0xe2a645,
 grey=0x56606a,slate=0x263545,iron=0x34414b,teak=0xac7647,walnut=0x673f2b,brass=0xd9ae5f,
 aqua=0x178889,sea=0x336075,ink=0x132434,glass=0x7da7b6,lampGlass=0xffdb92;
struct Yard {
 int k;
 void box(float x,float y,float z,float l,float h,float w,U c,U mat=4){
  auto& a=ocean[k];
  if(a.count>=limit||l<=0||w<=0||h<=0)fail("Ocean ship panel budget");
  parts[k][a.count++]={{x,y+h*.5f,z},{l,h,w},c,mat};
 }
 void rail(float x,float y,float z,float l){
  int n=1+int(l/2.7f);
  for(int i=0;i<=n;i++)box(x+l*(float(i)/n-.5f),y,z,.075f,1.03f,.075f,white);
  for(int i=1;i<=3;i++)box(x,y+i*.33f,z,l,.056f,.068f,i==3?teak:white);
 }
 void seat(float x,float y,float z,int d,U c,float w=.58f){
  box(x,y,z,.45f,.38f,w*.91f,walnut,6);
  box(x,y+.38f,z,.58f,.16f,w,c,6);
  box(x-d*.27f,y+.52f,z,.13f,.54f,w,c,6);
 }
 void mess(float x,float y,float z,U c){
  box(x,y,z,.27f,.73f,.45f,iron);
  box(x,y+.72f,z,1.35f,.091f,1.9f,teak,6);
  for(int s=-1;s<=1;s+=2)for(int j=-1;j<=1;j+=2){
   seat(x+s*1.01f,y,z+j*.49f,-s,c);
   box(x+s*.4f,y+.811f,z+j*.46f,.31f,.026f,.31f,white,7);
   box(x+s*.24f,y+.815f,z+j*.7f,.10f,.14f,.10f,glass,5);
  }
  box(x,y+.82f,z,.16f,.29f,.16f,brass);
  box(x,y+1.08f,z,.29f,.19f,.29f,lampGlass,lamp);
 }
 void bunk(float x,float y,float z,int s,int i){
  U cloth=i%3==0?0x317575:i%3==1?0xa94f46:0x415780;
  box(x,y,z,1.65f,.38f,2.13f,walnut,6);
  box(x,y+.38f,z,1.73f,.24f,2.1f,white,6);
  box(x,y+.62f,z+s*.24f,1.78f,.10f,1.59f,cream,6);
  box(x,y+.67f,z+s*.73f,1.8f,.082f,.44f,cloth,6);
  box(x,y,z-s*1.11f,1.95f,1.24f,.12f,cloth,6);
  for(int j=-1;j<=1;j+=2){
   box(x+j*.41f,y+.62f,z-s*.77f,.71f,.17f,.42f,white,6);
   box(x+j*1.24f,y,z-s*.83f,.52f,.67f,.53f,teak,6);
   box(x+j*1.24f,y+.67f,z-s*.83f,.083f,.31f,.083f,brass);
   box(x+j*1.24f,y+.93f,z-s*.83f,.32f,.25f,.32f,lampGlass,lamp);
  }
 }
 void wheelhouse(float x,float y,float w,float depth){
  box(x,y-.21f,0,depth,.21f,w*2,grey);
  box(x,y+3.01f,0,depth+.63f,.22f,w*2+.55f,white);
  for(int side=-1;side<=1;side+=2){
   float a=x+side*.494f*depth;
   box(a,y+2.46f,0,.14f,.55f,2*w,white);
   for(int i=-4;i<=4;i++){
    if(i||side==1){
     box(a,y,i*w*2/9,.15f,1.07f,2*w/9,white);
     box(a,y+1.07f,i*w*2/9,.10f,1.39f,2*w/9,glass,5);
    }
    box(a,y+1.05f,(i+.5f)*w*2/9,.19f,1.46f,.092f,blue);
   }
   box(x,y,side*w,depth,.99f,.16f,white);
   box(x,y+.99f,side*w,depth,1.52f,.11f,glass,5);
   box(x,y+2.51f,side*w,depth,.5f,.15f,white);
   box(x,y+2.78f,side*2.16f,2.2f,.11f,.33f,lampGlass,lamp);
   box(x+1,y+3.24f,side*(w-.24f),.36f,.21f,.22f,side<0?0xff3834:0x47efa1,lamp);
  }
  for(int i=-3;i<=3;i++){
   float z=i*1.9f,a=x+depth*.5f-1.61f;
   box(a,y,z,1,.89f,1.82f,ink);
   box(a,y+.88f,z,1.21f,.11f,1.86f,teak,6);
   box(a+.18f,y+.99f,z,.17f,.51f,1.24f,slate);
   box(a+.082f,y+1.06f,z,.035f,.36f,1.07f,i%2?0x429787:0x527599,7);
   for(int k=-2;k<=2;k++){
    box(a+.061f,y+1.23f+.043f*k,z+.22f+.035f*k,.009f,.014f,.26f-.031f*k,0x9adccd,lamp);
    for(int h=-2;h<=2;h++)if(k*k+h*h<=5&&k*k+h*h>=3)
     box(a+.061f,y+1.24f+.058f*k,z-.24f+h*.058f,.009f,.035f,.041f,0x95d4aa,lamp);
   }
   box(a+.061f,y+1.24f,z-.24f,.011f,.023f,.13f,ochre,lamp);
   for(int b=-3;b<=3;b++)box(a-.29f,y+1,z+.173f*b,.13f,.06f,.083f,b%2?ochre:grey);
   if(i%2==0)seat(a-2.3f,y,z,1,blue);
  }
 }
 void shell(int count,float width,float y,U paint){
  // Longitudinal strakes narrow towards the keel. The deck edge follows
  // stations along an asymmetric bow and a nearly square transom.
  for(int i=0;i<count;i++){
   float x=2*i-count+1;
   float q=clamp((x/count-.63f)/.37f,0,1),aft=clamp((-x/count-.83f)/.17f,0,1);
   float w=width*(1-.944f*q*q-.18f*aft*aft);
   box(x,y-.29f,0,2,.29f,2*w,k?grey:teak,k?4:6);
   box(x,-3.32f,0,2,.25f,1.29f*w,red);
   for(int s=-1;s<=1;s+=2){
    float e=s*(w-.23f);
    box(x,-3.17f,e*.74f,2,1.31f,.40f*w,red);
    box(x,-1.86f,e*.90f,2,2.29f,.19f*w+.34f,red);
    box(x,.43f,e,2,y-.72f,.51f,paint);
    box(x,y-.73f,e+s*.27f,2,.19f,.12f,k?ochre:brass);
    if(!k&&i%2&&q<.88f){
     box(x,y-2.17f,e+s*.27f,.68f,.56f,.08f,white);
     box(x,y-2.12f,e+s*.32f,.55f,.46f,.06f,i%5?ink:lampGlass,i%5?7:lamp);
    }
    if(q>.01f||aft>.01f)box(x,y,e,2,.97f,.19f,k?red:white);
   }
   if(!i||i==count-1)box(x,-3.13f,0,.26f,y+3.82f,w*1.85f,paint);
  }
 }
 void liner();
 void merchant();
};
void Yard::liner(){
 shell(71,11.93f,4.8f,blue);
 for(int s=-1;s<=1;s+=2){
  rail(-7,4.8f,s*11.74f,102);
  // Suspended orange lifeboats in pairs of white davits.
  for(int j=-4;j<=3;j++){
   float x=j*10.f;
   box(x,8.68f,s*10.79f,6.76f,.51f,1.23f,white);
   box(x,9.19f,s*10.79f,7.58f,.79f,1.85f,0xf86619);
   box(x,9.98f,s*10.79f,5.58f,.41f,1.45f,cream);
   for(int b=-1;b<=1;b+=2){
    box(x+b*3.5f,8.19f,s*9.52f,.19f,2.96f,.29f,white);
    box(x+b*3.5f,10.94f,s*10.29f,.2f,.23f,1.76f,white);
   }
  }
 }
 for(int d=0;d<4;d++){
  float y=4.8f+d*3.4f,w=d==1?9.3f:9.99f;
  int n=8-d/2;
  box(-3,y-.18f,0,12*n+6,.18f,2*w,d<2?0x93624a:0x98543f,6);
  for(int s=-1;s<=1;s+=2){
   float end=-3+s*(n*6+3);
   for(int b=-1;b<=1;b+=2)box(end,y,b*(w*.5f+.61f),.14f,3.25f,w-1.22f,white);
   box(end,y+2.4f,0,.16f,.85f,2.47f,teak,6);
   for(int j=-n;j<n;j++){
    float x=j*6.f,z=s*w;
    box(x,y,z,6,.93f,.15f,white);
    box(x,y+2.59f,z,6,.74f,.15f,white);
    box(x-2.8f,y+.93f,z,.41f,1.66f,.19f,white);
    for(int i=-1;i<=1;i++){
     box(x+i*1.81f+.14f,y+.93f,z,1.76f,1.66f,.075f,glass,5);
     box(x+i*1.81f-.765f,y+.93f,z,.064f,1.66f,.1f,ink);
    }
    if(d>1){
     box(x,y-.18f,s*10.87f,6,.18f,1.86f,cream);
     rail(x,y,s*11.7f,6);
     box(x-2.99f,y,s*10.81f,.08f,1.96f,1.66f,white);
    }
    box(x,y+3.11f,s*5.57f,1.41f,.09f,.47f,lampGlass,lamp);
    if(d<2){
     if(d==1&&j>=-5&&j<=-2){
      // Saloon bar, brass foot rail, backlit shelves, stools and bottles.
      box(x,y,s*6.91f,6,1.1f,.88f,walnut,6);
      box(x,y+1.1f,s*6.91f,6,.11f,1.03f,brass);
      box(x,y+.21f,s*6.36f,6,.09f,.07f,brass);
      for(int i=0;i<5;i++){
       box(x+i*1.1f-2.2f,y,s*5.87f,.14f,.75f,.14f,brass);
       box(x+i*1.1f-2.2f,y+.75f,s*5.87f,.5f,.13f,.5f,blue,6);
      }
      for(int k=0;k<3;k++){
       box(x,y+1+k*.61f,s*8.84f,6,.13f,.44f,teak,6);
       for(int i=0;i<17;i++){
        float a=x+i*.324f-2.65f,h=1.13f+k*.61f,b=s*8.84f;
        U c=i%4==0?0x905124:i%3?0x155342:0x984441;
        box(a,y+h,b,.16f,.28f+(i%3)*.065f,.16f,c,7);
        box(a,y+h+.28f+(i%3)*.065f,b,.064f,.11f,.064f,c,7);
        box(a,y+h+.092f,b-s*.083f,.12f,.09f,.009f,cream,7);
       }
      }
     }else{
      mess(x,y,s*4.13f,d?blue:red);
      if(d)seat(x+1.3f,y,s*7.62f,-1,aqua,2.22f);
      else mess(x,y,s*8,blue);
     }
     if(j%2)box(x-2.92f,y,s*2.43f,.37f,3.23f,.37f,white);
    }else{
     // A real doorway from the centre passage into each suite.
     box(x-2.96f,y,s*5.76f,.12f,3.24f,8.42f,cream,6);
     box(x-1.8f,y,s*1.56f,2.4f,3.24f,.14f,cream,6);
     box(x+1.8f,y,s*1.56f,2.4f,3.24f,.14f,cream,6);
     box(x,y+2.31f,s*1.56f,1.2f,.93f,.15f,teak,6);
     box(x+.99f,y+1.49f,s*1.467f,.51f,.26f,.035f,brass);
     bunk(x-1.2f,y,s*4.3f,s,j+8+d);
     box(x+2.16f,y,s*3,.97f,2.42f,2.47f,teak,6);
     box(x+1.64f,y+1,s*2.9f,.064f,.33f,.059f,brass);
     box(x+2.42f,y+.72f,s*6.01f,.81f,.1f,2.6f,walnut,6);
     box(x+2.76f,y+1.08f,s*6.04f,.08f,.77f,1.27f,ink,7);
     box(x+2.7f,y+1.15f,s*6.04f,.04f,.63f,1.1f,sea,7);
     seat(x+1.6f,y,s*6,1,aqua);
     box(x,y+.012f,s*7.92f,4.5f,.016f,1.85f,0x435c70,6);
     seat(x-1.97f,y,s*7.94f,1,blue,1.65f);
    }
   }
  }
  for(int j=-n;j<n;j++)box(6*j,y+3.096f,0,.54f,.08f,.52f,lampGlass,lamp);
 }
 // Lido with tiled surround, loungers and a pair of raked exhaust stacks.
 box(-2,18.19f,0,99,.21f,21.2f,white);
 box(-28,18.41f,0,14,.085f,6,0x2089ac,7);
 for(int i=-7;i<=7;i++)box(-28+i*.88f,18.498f,.24f*sinf(i*4),.037f,.009f,5,0x85cbd0,5);
 for(int i=-1;i<=1;i+=2){
  box(-28+7.1f*i,18.4f,0,.29f,.24f,6.6f,sea);
  for(int side=-1;side<=1;side+=2){
   box(-34+.32f*i,18.4f,3.23f*side,.068f,.87f,.068f,white);
   box(-34+.32f*i,19.24f,3.23f*side,.068f,.068f,.91f,white);
  }
 }
 // Forecastle mooring winches, bollards, vent casings and trimming at the stern.
 for(int side=-1;side<=1;side+=2){
  box(52,4.8f,side*4.2f,3.2f,.49f,2.8f,slate);
  for(int k=-2;k<=2;k++)box(52+k*.43f,5.29f,side*4.2f,.41f,1.2f-.075f*ab(k),1.61f,grey);
  for(int j=0;j<4;j++){
   float x=53+j*2.2f;
   box(x,4.81f,side*6.68f,.63f,.68f,.64f,iron);
   box(x,5.47f,side*6.68f,.87f,.12f,.89f,slate);
   seat(-55-j*2.48f,4.8f,side*4.7f,1,white,2.4f);
  }
  for(int j=-5;j<=5;j++)for(int k=2;k<=3;k++){
   float x=j*6.f,z=side*10.78f,y=4.8f+3.4f*k;
   box(x,y,z,.093f,.68f,.093f,white);
   box(x,y+.68f,z,.59f,.048f,.59f,teak,6);
   for(int i=-1;i<=1;i+=2)seat(x+.72f*i,y,z,-i,j%2?blue:aqua);
  }
 }
 for(int s=-1;s<=1;s+=2){
  rail(-2,18.4f,10.34f*s,98);
  box(-28,18.4f,s*3.14f,14,.24f,.32f,sea);
  for(int j=-11;j<7;j++){
   float x=j*3.65f;
   box(x,18.4f,s*7.44f,1,.31f,2.31f,teak,6);
   box(x,18.71f,s*7.44f,.97f,.13f,2.21f,j%2?white:aqua,6);
   box(x,18.84f,s*8.24f,.97f,.39f,.37f,white,6);
  }
 }
 for(int j=0;j<2;j++){
  float x=j*17-11;
  box(x,18.4f,0,9,2.4f,6.8f,white);
  for(int i=0;i<8;i++)box(x-.16f*i,20.8f+.84f*i,0,5.9f,.84f,4.71f,i>5?ink:i==4?cream:red);
  for(int s=-1;s<=1;s+=2)for(int i=-4;i<=4;i++)box(x+i*.63f,19.3f,s*3.42f,.49f,.73f,.06f,blue);
 }
 wheelhouse(36,18.4f,9.33f,12);
 box(32,21.63f,0,.24f,7.1f,.28f,white);
 for(int j=0;j<3;j++)box(32,23+1.74f*j,0,.32f,.23f,7-1.3f*j,grey);
 box(32,28.73f,0,.25f,.25f,.28f,lampGlass,lamp);
}
void Yard::merchant(){
 shell(60,9.92f,4,0x255653);
 constexpr U paint[]={0x216777,0x923e27,0xc9b680,0x486b44,0xaf4839,0x356384,0x96753d,0x612e30};
 for(int s=-1;s<=1;s+=2)rail(-5.5f,4,s*9.76f,83);
 // Keep a walkable centreline and two narrow outboard catwalks.
 for(int j=0;j<5;j++)for(int s=-1;s<=1;s+=2)for(int i=0;i<3;i++)for(int k=0;k<2+((i+j)%3!=0);k++){
  float x=-15+12.49f*j,y=4+k*2.59f,z=s*(2.27f+i*2.52f);
  U c=paint[(i*13+j*71+k*19+s+1)%8];
  box(x,y,z,12.18f,2.58f,2.42f,c);
  for(int d=-1;d<=1;d+=2){
   box(x+d*6.1f,y+.07f,z,.062f,2.41f,2.22f,c);
   for(int b=-1;b<=1;b+=2)box(x+d*6.14f,y+.13f,z+b*.31f,.074f,2.31f,.058f,cream);
   for(int b=-1;b<=1;b+=2)box(x,y+1.19f+1.19f*b,z+d*1.21f,12.2f,.095f,.11f,iron);
  }
  if(i==2||i==0)for(int b=-14;b<=14;b++)box(x+b*.408f,y+.11f,z+s*(i==2?1.23f:-1.23f),.104f,2.34f,.056f,c);
 }
 for(int j=0;j<3;j++){
  float y=4+j*3.4f;
  box(-36,y+3.18f,0,21,.22f,16.3f,white);
  for(int s=-1;s<=1;s+=2){
   box(-36,y,s*7,20,1.25f,.19f,white);
   box(-36,y+2.28f,s*7,20,.9f,.19f,white);
   rail(-36,y+3.4f,s*7.95f,20);
   for(int b=-4;b<=4;b++){
    box(-36+2.2f*b,y+1.25f,s*7,1.16f,1.03f,.14f,glass,5);
    box(-35+2.2f*b,y+1.25f,s*7,.98f,1.03f,.18f,white);
   }
   for(int b=-1;b<=1;b+=2)box(-36+b*10,y,s*4.14f,.13f,3.18f,5.88f,white);
   for(int b=-1;b<=1;b+=2){
    float x=-36+b*4.68f;
    if(j==0){
     box(x,y,s*4.78f,6.24f,1.83f,2.61f,sea);
     for(int a=-3;a<=3;a++){
      box(x+a*.81f,y+1.83f,s*4.78f,.62f,.66f,1.96f,grey);
      box(x+a*.81f,y+.32f,s*3.37f,.34f,.91f,.22f,brass);
     }
     box(x,y+2.7f,s*4.78f,7,.3f,.3f,red);
    }else if(j==1)mess(x,y,s*4.5f,blue);
    else{
     box(x,y,s*1.56f,6.67f,3.2f,.16f,cream,6);
     bunk(x,y,s*4.1f,s,b+2);
     box(x+3,y,s*4.2f,1.22f,2.07f,2.28f,grey);
    }
    box(x,y+3.04f,s*4.83f,3,.092f,.27f,lampGlass,lamp);
   }
   box(-43,y+3.4f,s*4.81f,3,2.88f,2.29f,red);
  }
 }
 wheelhouse(-31,14.2f,8.15f,9);
 box(-41,14.2f,0,5,3.89f,4,blue);
 box(-41,18,0,5,.87f,4,ink);
 box(-34,17.43f,0,.16f,2.31f,.21f,white);
 box(-34,19.5f,0,.27f,.16f,4.34f,white);
 for(int s=-1;s<=1;s+=2){
  box(45,4,s*5.2f,1.21f,10.83f,1.23f,ochre);
  box(38.27f,14.22f,s*5.2f,15.58f,.75f,.92f,ochre);
  box(31,12.75f,s*5.2f,.12f,1.49f,.12f,iron);
  box(31,12.49f,s*5.2f,.64f,.27f,.61f,grey);
 }
}
static void build(int type){
 int k=type-6;auto& a=ocean[k];a={0,U(type),0,0};
 if(k)Yard{k}.merchant();else Yard{k}.liner();
 logline("HAVEN OCEAN type=%d panels=%d",type,int(a.count));
}
}
