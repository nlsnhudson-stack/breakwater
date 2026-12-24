// The same box, material, wheel and panel emitters as the Bell cars. There
// is no decorative second mesh left behind when a door or axle comes away.
void Builder::cityWindows(){
 using namespace Cars06;
 int d=design(t.kind);
 float l=t.l,w=t.w,b=t.belt,h=t.roof;
 bool bus=Cars06::bus(t.kind),coach=d==CoachBus,open=d==Convertible;
 bool crew=d==FireEngine,freight=d==Lorry;
 float cap=open?h-.028f:bus?h-.45f:crew||freight?2.44f:mn(2.055f,h-.145f);
 float gap=cap-b,z=w-(open?.105f:.057f);
 float split=t.seat-(crew?1.59f:.616f);
 float back=-l+.11f,centre=(split+back)*.5f,length=split-back;
 if(!open){
  float front=t.peak;
  box(Roof,(front+back)*.5f,h-.085f,0,front-back+.12f,.168f,2*z+.061f,freight?alloy:0u);
  box(Roof,t.peak,(cap+h)*.5f,0,.139f,h-cap,2*z+.073f,bus?black:0u);
  if(bus)text(Roof,coach?"COAST LINK":"51 CENTRAL",t.peak+.082f,h-.226f,0,.048f,amber);
 }
 for(int j=0;j<6;j++){
  float y=b+gap*(j+.5f)/6,x=t.screen+(t.peak-t.screen)*(j+.5f)/6;
  box(Windshield,x,y,0,.027f,gap/6,2*z-.04f,glass,8,(t.peak-t.screen)/gap);
  for(int s=-1;s<=1;s+=2){
   box(Roof,x,y,s*z,.081f+(t.screen-t.peak)/6,gap/6,.085f,trim,3);
   if(!open)box(s<0?PaneL:PaneR,(split+x)*.5f,y,s*z,x-split,gap/6,.026f,glass,8);
  }
 }
 if(open){
  box(Roof,t.peak,cap,0,.092f,.062f,2*z+.083f,trim,3);
  box(Boot,-.86f,b+.054f,0,.49f,.123f,1.62f,0x262530,3);
  for(int s=-1;s<=1;s+=2){
   float mid=s*.408f;
   for(int j=-1;j<=1;j+=2)box(Cabin,-.41f,b+.093f,mid+.132f*j,.071f,.32f,.052f,alloy,4);
   box(Cabin,-.41f,b+.25f,mid,.071f,.056f,.314f,alloy,4);
   box(DoorL+(s>0),.13f,b+.013f,s*z,1.41f,.045f,.09f,alloy,4);
  }
  return;
 }
 for(int s=-1;s<=1;s+=2){
  int panel=s>0?RearR:RearL,door=s>0?DoorR:DoorL,pane=s>0?BackR:BackL;
  box(door,split,.5f*(h+b),s*z,.095f,h-b,.12f,trim,3);
  box(Roof,.5f*(split+t.peak),.5f*(cap+h),s*z,t.peak-split,h-cap,.124f);
  if(crew)box(door,split+1.03f,.5f*(cap+b),s*z,.083f,gap,.12f,black,3);
  if(bus||d==Minibus||d==Motorhome||d==IceCream){
   float sill=b+(coach?.21f:bus?.026f:.117f);
   float ceiling=d==Motorhome?h-.44f:d==IceCream?h-.474f:bus?cap:h-.354f;
   int windows=bus?9:d==Minibus?4:d==Motorhome?3:1;
   float pitch=length/windows;
   box(panel,centre,.5f*(b+sill),s*z,length,sill-b,.122f);
   box(Roof,centre,.5f*(h+ceiling),s*z,length,h-ceiling,.127f);
   for(int j=0;j<windows;j++){
    float x=back+(j+.5f)*pitch;
    bool blank=(d==Motorhome&&j==1)||(d==IceCream&&s>0);
    box(panel,x-.5f*pitch,.5f*(sill+ceiling),s*z,.123f,ceiling-sill,.126f,bus?trim:0u);
    if(blank)box(panel,x,.5f*(sill+ceiling),s*z,pitch,ceiling-sill,.108f);
    else if(d!=IceCream)box(pane+4*int(bus&&j>=5),x,.5f*(sill+ceiling),s*z,pitch-.12f,ceiling-sill,.026f,glass,8);
    if(bus){
     box(panel,x,ceiling-.147f,s*z,pitch,.032f,.059f,trim,3);
     box(panel,x,ceiling-.017f,s*z,pitch,.075f,.135f,trim,3);
    }
   }
   if(bus){
    box(panel,centre,b-.19f,s*w,length,.28f,.051f,coach?0x214472:0xefe5cf);
    text(panel,coach?"COAST LINK":mapMode||opt("--studio-fleet")?"LONDON BUS":"HAVEN CITY",centre,b-.19f,s*(w+.042f),.04f,coach?white:0x176060,s);
    if(s<0)for(int i=0;i<2;i++){
     float x=split+.33f+.58f*i;
     box(door,x,1.34f,-w,.572f,2.058f,.085f,trim,3);
     box(door,x,1.457f,-w-.051f,.465f,1.623f,.023f,0x335664,4);
     box(door,x,1.15f,-w-.071f,.475f,.043f,.028f,amber,5);
    }
    if(coach)for(int j=0;j<4;j++){
     float x=j*1.46f-2.35f;
     box(panel,x,.727f,s*w,1.434f,.714f,.056f,0xeae0c3);
     box(panel,x,.948f,s*(w+.039f),.158f,.05f,.034f,trim,3);
    }
   }
   if(d==Minibus)box(panel,centre,b+.02f,s*w,length,.093f,.038f,0xf9a22c);
   if(d==Motorhome){
    box(panel,centre,b-.141f,s*w,length,.191f,.042f,0x236578);
    box(panel,centre,b-.307f,s*w,length,.062f,.044f,0xcf9b56);
    if(s<0){
     box(panel,centre,1.41f,-w,.987f,2.098f,.085f,trim,3);
     box(panel,centre,1.41f,-w-.016f,.914f,2.015f,.089f);
     box(panel,centre,1.99f,-w-.067f,.61f,.58f,.023f,0x374962,4);
     box(panel,centre+.31f,1.21f,-w-.08f,.084f,.16f,.071f,steel,4);
    }
   }
   if(d==IceCream){
    box(panel,centre,.925f,s*w,length,.26f,.045f,0x29b7b8);
    text(panel,"ICE CREAM",centre,h-.235f,s*(w+.03f),.067f,0xc12654,s);
    for(int j=0;j<17;j++)box(panel,back+(j+.5f)*pitch/17,2.041f,s*(w+.054f),pitch/17,.129f,.231f,j%2?white:0xe43468);
    if(s>0){
     box(panel,centre,1.636f,w,.829f,.687f,.05f,0x225b64);
     text(panel,"99",centre,1.646f,w+.039f,.074f,white,s);
     for(int j=-1;j<=1;j+=2){
      float x=centre+.941f*j;
      for(int r=0;r<5;r++)box(panel,x,1.356f+.071f*r,w,.073f*(r+1),.071f,.037f,0xdb9f55);
      box(panel,x,1.78f,w,.464f,.147f,.045f,j==1?0xe35b88:0x2eab9c);
      box(panel,x,1.886f,w,.298f,.102f,.049f,white);
     }
    }else{
     box(panel,centre,1.24f,-w,length,.087f,.37f,white,4);
     for(int j=-2;j<=2;j++){
      box(Cabin,centre+.342f*j,1.371f,-w+.254f,.23f,.227f,.28f,j%2?0xe97097:0x976142);
      box(Cabin,centre+.342f*j,1.49f,-w+.254f,.258f,.026f,.31f,white,3);
     }
    }
   }
  }else{
   box(panel,centre,.5f*(b+h),s*z,length,h-b,.114f,freight?0xe2e7e8:0u);
   if(d==Van){
    box(panel,centre,1.609f,s*w,length-.36f,.592f,.028f,0xc6c8c3);
    box(panel,centre,1.148f,s*w,length,.062f,.049f,steel,4);
    box(panel,split-.215f,1.32f,s*w,.187f,.057f,.073f,trim,3);
   }
   if(d==Delivery||freight){
    box(panel,centre,1.89f,s*w,length-.32f,freight?1.34f:.97f,.042f,freight?0x204677:0x243143);
    box(panel,centre,1.544f,s*(w+.03f),length-.32f,.054f,.031f,amber);
    text(panel,freight?"NORTH HAUL":"POST RUN",centre,1.98f,s*(w+.038f),freight?.129f:.079f,white,s);
    if(freight)for(int j=0;j<22;j++)box(panel,back+(j+.5f)*length/22,3.14f,s*w,.046f,.996f,.054f,alloy,4);
    if(s>0)for(int j=0;j<3;j++){
     box(Cabin,back+1.12f+j*.952f,.716f,.376f,.925f,.773f,.915f,0x96663f,3);
     box(Cabin,back+1.12f+j*.952f,.727f,.376f,.131f,.778f,.929f,0xf0c179,3);
    }
   }
   if(crew){
    for(int j=0;j<3;j++){
     float width=length/3,x=back+(j+.5f)*width;
     box(panel,x,1.881f,s*w,width-.092f,1.626f,.068f,steel,4);
     for(int n=0;n<14;n++)box(panel,x,1.157f+.108f*n,s*(w+.04f),width-.143f,.093f,.045f,alloy,4);
     box(panel,x,1.211f,s*(w+.081f),.451f,.067f,.066f,black,3);
    }
   }
  }
  if(bus||d==Minibus||d==Motorhome){
   box(Boot,-l+.067f,.5f*(cap+h),s*w*.47f,.116f,h-cap,.976f*w);
   box(RearGlass,-l+.077f,.5f*(cap+b),s*w*.456f,.022f,cap-b,.902f*w,glass,8);
  }else{
   box(Boot,-l+.062f,.5f*(h+b),s*w*.46f,.104f,h-b,.902f*w,freight?0xc7ccd3:0u);
   box(Boot,-l-.014f,.5f*(h+b),s*w*.173f,.048f,h-b,.051f,steel,4);
   box(Boot,-l-.038f,b+.091f,s*w*.173f,.077f,.057f,.27f,black,3);
  }
 }
}
void Builder::cityDetails(){
 using namespace Cars06;
 int d=design(t.kind);
 float w=t.w,h=t.roof,l=t.l,b=t.belt;
 if(d==Hatch||d==Saloon||d==Sports||d==Supercar){
  for(int s=-1;s<=1;s+=2){
   int door=s<0?DoorL:DoorR;
   if(d==Hatch){
    box(door,.076f,.433f,w*s,1.549f,.105f,.065f,trim,3);
    box(Boot,-l-.036f,.943f,.708f*s,.118f,.34f,.133f,red,2);
   }else if(d==Saloon){
    box(door,.25f,b-.045f,s*w,1.402f,.04f,.043f,alloy,4);
    box(RearL+(s>0),-1.32f,b-.045f,s*w,1.713f,.04f,.043f,alloy,4);
    box(Boot,-l-.022f,.807f,.52f*s,.079f,.082f,.704f,red,2);
   }else if(d==Supercar){
    box(door,-.496f,.501f,w*s,.514f,.373f,.081f,trim,3);
    for(int j=-1;j<=1;j++)box(door,-.472f,.517f+.098f*j,s*(w+.049f),.46f,.023f,.074f,steel,4);
    box(Bonnet,1.907f,.679f,.182f*s,.86f,.051f,.168f,black,3);
    box(Roof,-.19f,h,.182f*s,.979f,.026f,.168f,black,3);
    box(Boot,-2.111f,b+.256f,.953f*s,.419f,.189f,.043f,trim,3);
   }else box(door,-.061f,.262f,w*s,1.838f,.063f,.091f,trim,3);
  }
 }
 if(d==Classic||d==Taxi||d==FourByFour||d==SUV||d==Pickup||d==Estate){
  for(int s=-1;s<=1;s+=2){
   int side=s>0;
   if(d==Classic||d==Taxi){
    box(DoorL+side,.247f,b-.071f,w*s,1.36f,.04f,.047f,alloy,4);
    box(RearL+side,-1.26f,b-.071f,w*s,1.676f,.04f,.047f,alloy,4);
    if(s>0)box(Boot,-l-.053f,.413f,0,.12f,.108f,1.772f,alloy,4);
    if(d==Classic)for(int j=-1;j<=1;j+=2){
     float x=j>0?t.front:-t.rear,z=(t.track+.133f)*s;
     for(int i=0;i<20;i++){
      float a=.314159f*i;
      box(Wheel+2*(j<0)+side,x+.242f*cosf(a),t.radius+.242f*sinf(a),z,.081f,.081f,.018f,0xeee6cf,3);
     }
    }
   }else if(d==Estate){
    box(Roof,-.593f,h+.142f,.733f*s,.099f,.186f,.111f,trim,3);
    for(int j=-1;j<=1;j+=2)box(Roof,-.622f+j*.675f,h+.121f,0,.088f,.063f,1.568f,steel,4);
   }else{
    box(DoorL+side,.031f,.333f,s*w,1.978f,.109f,.189f,steel,4);
    box(Engine,l+.114f,.454f,.686f*s,.123f,.14f,.239f,white,1);
    if(d==Pickup)box(RearL+side,-1.493f,b+.098f,.836f*s,1.711f,.072f,.085f,alloy,4);
    if(d==SUV||d==FourByFour){
     box(Roof,-.511f,h+.091f,.693f*s,2.197f,.062f,.074f,black,3);
     box(RearL+side,-.934f,.569f,s*w,.132f,.224f,.05f,trim,3);
    }
   }
  }
  if(d==FourByFour){
   for(int i=-4;i<=4;i++)box(Boot,-l-.104f,1.105f+.09f*i,0,.214f,.091f,.81f*__builtin_sqrtf(1-i*i/20.25f),rubber,3);
   box(Boot,-l-.221f,1.105f,0,.042f,.421f,.413f,alloy,4);
   box(Boot,-l-.249f,1.105f,0,.04f,.185f,.199f,steel,4);
  }
 }
 if(d==Ambulance||d==FireEngine){
  bool ambulance=d==Ambulance;
  U mark=ambulance?0x12774f:0xd43329;
  float x=t.peak-.351f;
  box(Roof,x,h+.056f,0,.321f,.102f,1.856f,trim,3);
  for(int s=-1;s<=1;s+=2){
   box(Roof,x,h+.13f,.665f*s,.329f,.125f,.56f,0x2785ff,s<0?11:12);
   box(Roof,-l+.204f,h+.077f,.79f*s,.26f,.161f,.291f,0x2785ff,s>0?11:12);
   for(int j=0;j<14;j++)for(int row=0;row<2;row++){
    float xx=(j-6.5f)*(l-.11f)/7;
    box(xx>t.seat-.67f?DoorL+(s>0):RearL+(s>0),xx,b-.34f+.137f*row,(w+.014f)*s,(l-.14f)/7,.137f,.039f,(j+row)%2?mark:0xe6f325);
   }
   for(int j=0;j<7;j++)box(Boot,-l-.018f,.67f+.095f*j,(.149f+.127f*j)*s,.061f,.184f,.198f,j%2?red:0xe5ed23,5);
   if(ambulance){
    text(RearL+(s>0),"AMBULANCE",-1.054f,2.235f,s*(w+.028f),.082f,mark,s);
    box(RearL+(s>0),-.853f,1.623f,s*w,.585f,.187f,.056f,mark);
    box(RearL+(s>0),-.853f,1.623f,s*w,.187f,.585f,.056f,mark);
   }else{
    box(Roof,-.358f,h+.135f,.478f*s,6.266f,.163f,.079f,alloy,4);
    box(Roof,-.751f,h+.289f,.347f*s,5.262f,.128f,.073f,steel,4);
    text(DoorL+(s>0),"FIRE",2.703f,1.17f,s*(w+.057f),.04f,white,s);
   }
  }
  if(ambulance){
   box(Cabin,-1.64f,.704f,-.273f,2.108f,.277f,.755f,alloy,4);
   box(Cabin,-1.64f,.923f,-.273f,2.138f,.216f,.76f,0x3c9090,3);
   box(Cabin,-.855f,1.06f,-.273f,.491f,.107f,.572f,white,3);
   for(int j=0;j<4;j++)box(Cabin,-.68f-j*.586f,1.736f,.835f,.563f,.763f,.36f,0xe2e6da,3);
  }else for(int j=0;j<17;j++)box(Roof,-3.32f+.367f*j,h+.155f,0,.063f,.073f,.942f,alloy,4);
  text(Roof,ambulance?"AMBULANCE":"FIRE",t.peak+.085f,(h+(ambulance?2.055f:2.44f))*.5f,0,ambulance?.049f:.081f,ambulance?mark:white);
 }
 if(d==Van||d==Minibus||d==Delivery||d==Lorry){
  for(int s=-1;s<=1;s+=2){
   box(Roof,t.peak+.087f,h-.174f,.83f*s,.04f,.084f,.157f,amber,5);
   if(d==Lorry){
    box(Floor,.323f,.447f,s*.912f,3.911f,.151f,.077f,alloy,4);
    box(DoorL+(s>0),3.006f,.643f,s*w,.762f,.522f,.102f,trim,3);
    for(int j=0;j<3;j++)box(DoorL+(s>0),3.006f,.427f+.186f*j,s*(w+.067f),.703f,.048f,.091f,alloy,4);
   }
  }
 }
 if(d==Motorhome){
  box(Roof,2.602f,2.615f,0,1.558f,.585f,2.096f);
  box(Roof,3.386f,2.628f,0,.048f,.299f,1.437f,0x3a5057,4);
  box(Cabin,-2.466f,.739f,0,1.538f,.471f,1.966f,0x437e8c,3);
  box(Cabin,-2.861f,1.f,.471f,.588f,.152f,.761f,white,3);
  box(Cabin,-.375f,.929f,.712f,1.905f,.937f,.504f,0xa67d57,3);
  box(Cabin,-.375f,1.411f,.712f,1.964f,.076f,.51f,white,3);
 }
 if(d==IceCream){
  box(Roof,-.733f,h+.19f,0,1.57f,.37f,.426f,0xf1f0dc);
  text(Roof,"ICES",.064f,h+.189f,0,.026f,0xca2656);
  for(int s=-1;s<=1;s+=2)text(Roof,"SUNDAE",-.73f,h+.19f,.225f*s,.052f,0xca2656,s);
  box(Cabin,-.827f,.791f,.121f,2.651f,.972f,.827f,white,4);
 }
 if(Cars06::bus(t.kind)){
  box(Roof,-1.93f,h+.074f,0,2.892f,.155f,1.32f,0xd1d5d6);
  for(int j=0;j<13;j++)box(Roof,-3.162f+j*.205f,h+.157f,0,.105f,.026f,1.161f,steel,4);
 }
}

// The drawbar and mover form one drivable tandem-axle caravan. Glazing,
// dinette, wardrobe, rooflight and the outer skin have separate ownership.
void Builder::caravan(){
 float w=t.w,h=t.roof;
 wheels();
 box(Floor,-.286f,.409f,0,4.79f,.171f,2*w-.202f,steel,4);
 box(Cabin,-.29f,.517f,0,4.76f,.062f,2*w-.155f,0xa27954,3);
 box(Roof,-.301f,h-.092f,0,4.56f,.172f,2*w-.078f);
 box(Roof,-.267f,h+.019f,0,.862f,.102f,.68f,alloy,4);
 box(Roof,-.267f,h+.076f,0,.782f,.023f,.595f,0x548298,4);
 for(int s=-1;s<=1;s+=2){
  int zone=RearL+(s>0),door=DoorL+(s>0);
  float z=s*(w-.065f);
  box(Boot,-2.676f,1.42f,.524f*s,.133f,2.172f,1.079f);
  box(Boot,-2.766f,.638f,.849f*s,.064f,.178f,.302f,red,2);
  box(Boot,-2.78f,.493f,.849f*s,.061f,.075f,.264f,amber,5);
  box(zone,-.327f,.995f,z,4.691f,.659f,.131f);
  box(zone,-.327f,2.25f,z,4.691f,.456f,.131f);
  for(int j=0;j<3;j++){
   float x=-1.885f+j*1.534f;
   box(zone,x-.713f,1.656f,z,.151f,.794f,.137f);
   box(zone,x,1.656f,z,1.46f,.781f,.106f,trim,3);
   box(zone,x,1.656f,w*s,1.339f,.647f,.02f,0x385165,4);
   box(zone,x,1.656f,w*s,1.303f,.036f,.036f,alloy,4);
  }
  box(zone,-.33f,1.124f,w*s,4.61f,.14f,.041f,0x137579);
  box(zone,-.33f,.995f,w*s,4.61f,.04f,.041f,0xd3953c);
  box(door,1.918f,1.575f,z,.183f,1.885f,.153f);
  box(Engine,2.047f,.899f,.481f*s,.187f,.93f,.993f);
  for(int j=0;j<8;j++){
   float x=2.167f-j*.03f,y=1.396f+.143f*j;
   box(Roof,x,y,z,.15f,.153f,.161f);
   if(s>0&&j>=5)box(Roof,x,y,0,.146f,.15f,2.005f);
   else if(s==1)box(Windshield,x,y,0,.029f,.144f,1.991f,glass,8,-.21f);
  }
  for(int j=0;j<8;j++)box(Floor,2.124f+j*.092f,.392f,(.511f-j*.066f)*s,.119f,.106f,.103f,alloy,4);
  box(Cabin,1.057f,.731f,.681f*s,1.745f,.373f,.533f,0x508381,3);
  box(Cabin,1.047f,1.034f,.914f*s,1.705f,.474f,.103f,0x508381,3);
 }
 box(DoorL,-.466f,1.373f,-w-.041f,.843f,1.957f,.098f,trim,3);
 box(DoorL,-.466f,1.373f,-w-.063f,.782f,1.881f,.092f);
 box(DoorL,-.466f,1.894f,-w-.124f,.462f,.484f,.024f,0x405464,4);
 box(DoorL,-.744f,1.168f,-w-.119f,.126f,.064f,.054f,black,3);
 box(Cabin,1.054f,.821f,0,.083f,.619f,.083f,steel,4);
 box(Cabin,1.054f,1.097f,0,1.091f,.056f,.612f,0xdec595,3);
 box(Cabin,-2.244f,1.24f,.261f,.706f,1.392f,1.316f,0x99683d,3);
 box(Engine,2.313f,.594f,0,.501f,.416f,.773f,alloy,4,0,EngineMetal);
 box(Bonnet,2.317f,.824f,0,.54f,.067f,.817f);
 box(Floor,2.82f,.394f,0,.221f,.145f,.198f,steel,4);
}
void Builder::tractor(){
 wheels();
 box(Floor,0,.591f,0,3.887f,.376f,1.275f,trim,3);
 box(Engine,1.232f,.999f,0,1.55f,.774f,1.207f,0u,0,0,EngineMetal);
 box(Bonnet,1.155f,1.418f,0,1.719f,.212f,1.278f);
 box(Engine,2.03f,1.041f,0,.083f,.653f,1.105f,black,3);
 for(int i=0;i<8;i++)box(Engine,2.08f,.798f+i*.068f,0,.057f,.022f,1.052f,steel,4);
 box(Boot,-1.758f,.926f,0,.37f,.594f,1.176f,trim,3);
 box(Boot,-1.924f,.443f,0,.409f,.123f,.274f,alloy,4);
 box(Roof,-.414f,2.608f,0,2.004f,.198f,1.876f);
 box(Roof,-.414f,2.729f,0,1.638f,.097f,1.691f,0xf0e9d6);
 box(Roof,-.81f,2.866f,.687f,.14f,.187f,.146f,amber,5);
 for(int s=-1;s<=1;s+=2){
  int wing=RearL+(s>0),door=DoorL+(s>0);
  box(wing,-1.086f,1.564f,.882f*s,1.558f,.136f,.507f);
  box(wing,-1.813f,1.471f,.916f*s,.134f,.148f,.288f,red,2);
  box(Engine,2.071f,1.255f,.443f*s,.109f,.142f,.185f,white,1);
  box(Roof,.421f,1.778f,.762f*s,.111f,1.611f,.105f,trim,3);
  box(Roof,-1.293f,1.969f,.762f*s,.105f,1.173f,.105f,trim,3);
  box(door,-.401f,1.132f,.705f*s,1.628f,.695f,.105f);
  box(PaneL+(s>0),-.436f,1.997f,.762f*s,1.624f,1.079f,.026f,glass,8);
  for(int i=0;i<3;i++)box(door,.08f,.417f+.231f*i,.837f*s,.694f,.079f,.407f,alloy,4);
  for(int j=0;j<2;j++)for(int i=0;i<18;i++){
   float r=j?.731f:t.radius,a=i*.349066f;
   box(Wheel+2*j+(s>0),(j?-t.rear:t.front)+r*.942f*cosf(a),r+r*.942f*sinf(a),t.track*s,r*.263f,r*.203f,j?.402f:.31f,black,3);
  }
 }
 box(Windshield,.469f,2.019f,0,.03f,1.013f,1.427f,glass,8);
 box(RearGlass,-1.309f,1.996f,0,.031f,1.066f,1.416f,glass,8);
 box(Cabin,-.537f,1.24f,0,.755f,.213f,.797f,0x443c34,3);
 box(Cabin,-.851f,1.606f,0,.159f,.69f,.813f,0x443c34,3);
 box(Cabin,.077f,1.54f,0,.102f,.76f,.122f,trim,3);
 box(Cabin,.077f,1.871f,0,.39f,.063f,.428f,trim,3);
 box(Engine,.708f,1.939f,-.554f,.162f,1.589f,.163f,trim,3);
 box(Engine,.675f,2.715f,-.554f,.213f,.082f,.179f,steel,4);
}
void Builder::cycle(){
 using namespace Cars06;
 int d=design(t.kind);
 bool pedal=d==Bicycle,scoot=d==Scooter;
 float r=t.radius,b=t.belt;
 // Wheels are single centred assemblies. The alternate pair of tyre
 // probes measures the shoulder of each tyre on uneven ground.
 for(int j=0;j<2;j++){
  float x=j?-t.rear:t.front;
  axle[2*j]={x,r,0};
  int zone=Wheel+2*j;
  float width=pedal?.044f:scoot?.122f:j?.201f:.149f;
  for(int n=0;n<32;n++){
   float a=n*.19634954f;
   box(zone,x+.936f*r*cosf(a),r+.936f*r*sinf(a),0,r*(pedal?.22f:.27f),r*(pedal?.22f:.27f),width,rubber,3);
   if(!(n%2))box(zone,x+.807f*r*cosf(a),r+.807f*r*sinf(a),0,r*.316f,r*.316f,width*.96f,alloy,4);
  }
  for(int n=0;n<(pedal?7:9);n++){
   float a=n*(pedal?.897598f:.698132f);
   for(int q=1;q<6;q++){
    float radius=r*q*.142f;
    box(zone,x+radius*cosf(a),r+radius*sinf(a),0,.066f,.066f,pedal?.014f:.053f,pedal?steel:alloy,4);
   }
  }
  box(zone,x,r,0,.126f,.132f,width+.054f,steel,4);
 }
 auto tube=[&](int zone,float x,float y,float xx,float yy,float w,U ink=0){
  for(int n=0;n<14;n++){
   float f=n/13.f;
   box(zone,x+(xx-x)*f,y+(yy-y)*f,0,w,w,w,ink,ink==alloy?4:0);
  }
 };
 tube(Floor,-t.rear,r,-.063f,.335f,pedal?.057f:.109f,steel);
 tube(Floor,-.063f,.332f,.371f,scoot?.419f:.821f,pedal?.058f:.153f);
 tube(Bonnet,t.front,r,.392f,1.033f,pedal?.068f:.097f,alloy);
 tube(RearL,-t.rear,r,-.171f,.779f,.072f);
 tube(RearR,-.171f,.779f,-.067f,.333f,.069f);
 if(!scoot)tube(Engine,-.165f,.768f,.394f,.78f,pedal?.056f:.121f);
 box(Cabin,-.187f,b,0,pedal?.261f:.675f,.098f,pedal?.163f:.359f,trim,3);
 box(Roof,.391f,1.057f,0,.099f,.067f,2*t.w,alloy,4);
 for(int s=-1;s<=1;s+=2){
  box(Roof,.362f,1.063f,s*(t.w-.063f),.085f,.082f,.147f,trim,3);
  box(DoorL+(s>0),-.072f,.32f,s*.184f,.145f,.054f,.113f,trim,3);
  if(!pedal)box(RearL+(s>0),-.443f,.363f,s*.178f,.671f,.119f,.111f,alloy,4);
 }
 box(Boot,-.649f,b-.098f,0,.288f,.09f,pedal?.063f:.273f,red,2);
 box(Bonnet,.526f,1.012f,0,.142f,pedal?.063f:.151f,pedal?.089f:.228f,white,1);
 if(pedal){
  box(Engine,-.062f,.323f,0,.178f,.182f,.076f,steel,4);
  box(Cabin,-.539f,.739f,0,.406f,.041f,.216f,steel,4);
 }else{
  box(Engine,scoot?-.284f:.096f,.51f,0,.539f,.332f,.349f,steel,4,0,EngineMetal);
  if(scoot){
   box(Bonnet,.407f,.695f,0,.153f,.611f,.528f);
   box(Boot,-.339f,.596f,0,.749f,.319f,.473f);
   box(Floor,.164f,.325f,0,.654f,.073f,.459f,black,3);
  }else{
   for(int j=0;j<4;j++)box(Engine,.089f,.412f+j*.073f,0,.478f,.043f,.403f,alloy,4);
   box(Bonnet,.219f,.817f,0,.54f,.318f,.427f);
   box(Bonnet,.544f,.846f,0,.312f,.234f,.463f);
   box(Windshield,.468f,1.134f,0,.023f,.295f,.418f,glass,8,-.657f);
  }
 }
}
