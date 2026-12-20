// Inside MarineKit::Yard. Heights are measured from the model waterline.
// These are ordinary vessel parts, so every shelf, lamp and dial follows
// the same cuts, heel and deck collision tests as its mounting surface.
static constexpr U porcelain=0xf2eee1,warm=0xffefc9,navy=0x20324a,
 mossGreen=0x35665f,ruby=0x993936,tan=0xcca677,chrome=0xb3bdb7;
void cup(float x,float y,float z,U hue){
 box(x,y,z,.127f,.144f,.127f,hue,7);
 box(x,y+.144f,z,.105f,.008f,.105f,0x512d19,7);
 box(x+.082f,y+.033f,z,.058f,.091f,.047f,hue,7);
}
void journal(float x,float y,float z,U colour){
 box(x,y,z,.36f,.052f,.48f,cream,6);
 box(x-.168f,y,z,.046f,.068f,.481f,colour,6);
 box(x,y+.052f,z,.36f,.018f,.481f,colour,6);
 box(x+.041f,y+.07f,z-.069f,.187f,.004f,.064f,brass,7);
}
// A landscape in a stepped frame. Mount the outer edge on an X wall.
void picture(float x,float y,float z,int s,U frame,int seed){
 box(x,y,z,.084f,1.14f,1.92f,frame,6);
 box(x+s*.048f,y+.058f,z,.034f,1.024f,1.81f,cream,6);
 box(x+s*.071f,y+.129f,z,.022f,.894f,1.67f,seed%2?0xadced4:0xe4b792,7);
 box(x+s*.087f,y+.137f,z,.023f,.39f,1.66f,sea,7);
 box(x+s*.088f,y+.729f,z-.414f,.022f,.161f,.161f,0xffde9e,7);
 for(int j=-3;j<=3;j++){
  float t=.074f*(4-ab(j));
  box(x+s*.104f,y+.396f,z+j*.115f+.293f,.022f,t,.122f,seed%2?mossGreen:slate,7);
 }
}
void lampStrip(float x,float y,float z,float l,U housing){
 box(x,y-.075f,z,l,.075f,.33f,housing);
 box(x,y-.124f,z,l-.12f,.049f,.224f,warm,7);
}
void roundDial(float x,float y,float z,float r,int side,U dial,U tick){
 for(int j=-4;j<=4;j++){
  float width=2*r*__builtin_sqrtf(1-j*j/20.25f);
  box(x,y+(j-.5f)*r*.221f,z,.077f,r*.224f,width,dial,7);
 }
 for(int j=0;j<12;j++){
  float t=.5235988f*j;
  box(x+side*.04f,y+r*.809f*sinf(t)-.012f,z+r*.809f*cosf(t),.03f,.024f,.023f,tick,7);
 }
 box(x+side*.05f,y-.016f,z+r*.273f,.024f,.028f,.614f*r,ruby,7);
 box(x+side*.05f,y,z,.026f,.56f*r,.023f,tick,7);
}
void bridgeRoom(float x,float y,float w,float depth){
 float a=x+depth*.5f-1.61f;
 for(int s=-1;s<=1;s+=2){
  float z=s*2.97f;
  box(x,y+2.889f,s*2.16f,1.887f,.127f,.24f,iron);
  // Overhead repeaters with compass tape and annunciators.
  box(a-.63f,y+2.48f,z,1.07f,.53f,4.81f,slate);
  box(a-1.19f,y+2.53f,z,.06f,.331f,4.64f,ink);
  for(int j=-12;j<=12;j++){
   float b=z+j*.175f;
   box(a-1.226f,y+2.582f,b,.025f,j%3?.066f:.128f,.034f,0x7bf4bb,lamp);
   if(!(j%3))box(a-1.226f,y+2.752f,b,.029f,.041f,.083f,cream,7);
  }
  roundDial(a-1.22f,y+2.719f,z+s*2.162f,.188f,-1,cream,ink);
  lampStrip(x,y+3.01f,s*4.8f,2.91f,iron);
  for(int i=1;i<=3;i++){
   float b=s*i*1.9f;
   // Instrument stack faces, breaker rows, twin engine controls.
   box(a-.507f,y+.16f,b,.053f,.628f,1.69f,0x394956);
   box(a-.536f,y+.217f,b,.026f,.492f,1.496f,ink);
   for(int j=-3;j<=3;j++){
    box(a-.556f,y+.49f,b+j*.19f,.057f,.122f,.09f,j==1?ruby:grey);
    box(a-.551f,y+.327f,b+j*.19f,.032f,.044f,.105f,j%3?chrome:0x9eee8b,7);
   }
   for(int d=-1;d<=1;d+=2){
    box(a-.31f,y+.99f,b+d*.626f,.068f,.32f,.049f,chrome);
    box(a-.31f,y+1.293f,b+d*.626f,.133f,.077f,.147f,d>0?red:ink);
   }
  }
  box(a-2.58f,y,s*1.65f,3.86f,.028f,3.29f,navy,6);
  box(a-2.58f,y+.028f,s*3.21f,3.86f,.01f,.068f,ochre,7);
  for(int i=-3;i<=3;i++)box(x+i*1.12f,y+2.89f,s*(w-.44f),.87f,.116f,.32f,slate);
 }
}
// Framed doors, brass catches, ceiling coves, bed runners and a
// recessed seascape on the partition opposite the writing desk.
void cabinTrim(float x,float y,int s,bool period,int id){
 float z=s*2.55f,a=period?.76f:.8f;
 U trim=period?brass:walnut;
 // A packing bench, strapped case and personal effects in every cabin.
 float bag=x+.42f,bay=s*(period?10.18f:7.89f);
 if(!period)box(bag,y,bay,1.16f,.43f,.66f,walnut,6);
 float base=y+(period?.56f:.43f);
 box(bag,base,bay,.93f,.32f,.56f,id%3?tan:navy,6);
 for(int i=-1;i<=1;i+=2)box(bag+i*.32f,base,bay,.055f,.33f,.57f,trim,6);
 box(bag,base+.13f,bay-s*.31f,.24f,.064f,.08f,brass);
 if(period)journal(x+2.14f,y+1.044f,s*5.83f,id%2?ruby:navy);
 for(int d=-1;d<=1;d+=2){
  if(!period)box(x+d*a,y,z,.097f,2.31f,.259f,trim,6);
  box(x+d*1.81f,y+.08f,z-s*.091f,2.24f,.122f,.068f,trim,6);
  box(x+d*1.81f,y+2.976f,z-s*.097f,2.24f,.114f,.086f,trim,6);
 }
 box(x,y+2.31f,z,a*2+.12f,.104f,.257f,trim,6);
 float plaque=x+1.02f,face=z-s*.124f;
 box(plaque,y+1.47f,face,.57f,.322f,.047f,navy);
 for(int i=0;i<3;i++)box(plaque+(i-1)*.129f,y+1.56f,face-s*.031f,.066f,.12f,.026f,(id+i)%3?cream:brass,7);
 if(s>0)box(x-.015f,y+2.985f,0,5.95f,.239f,.49f,trim,6);
 if(s>0)box(x,y+2.943f,0,4.86f,.045f,.139f,warm,7);
 float bz=period?6.11f:4.3f;
 picture(x-2.86f,y+1.29f,s*bz,1,trim,id);
 box(x-1.17f,y+.751f,s*(bz+.765f),1.72f,.025f,.036f,brass,6);
 box(x-1.17f,y+.751f,s*(bz+.901f),1.72f,.025f,.036f,brass,6);
 float door=x+(period?1.709f:1.64f);
 box(door,y+.041f,s*3.75f,.052f,2.25f,1.996f,period?walnut:0x825138,6);
 for(int d=-1;d<=1;d+=2){
  box(door-.034f,y+.108f,s*(3.75f+d*.48f),.047f,2.096f,.893f,teak,6);
  box(door-.086f,y+.96f,s*(3.75f+d*.105f),.086f,.267f,.049f,brass);
 }
 if(!period){
  // Fluted bed surround and full-length cabin curtains.
  box(x-1.39f,y+.97f,s*3.115f,2.14f,1.16f,.096f,walnut,6);
  for(int i=-4;i<=4;i++)box(x-1.39f+i*.229f,y+1.24f,s*3.184f,.196f,.713f,.067f,id%2?mossGreen:0xa8755b,6);
  box(x-1.39f,y+2.13f,s*3.12f,2.197f,.063f,.117f,warm,7);
  for(int j=0;j<4;j++)box(x-2.67f+j*.173f,y+.14f,s*(9.716f+.082f*(j%2)),.182f,3.04f,.155f,id%2?0x6b8a9c:tan,6);
  journal(x+2.46f,y+.82f,s*6.66f,navy);
  cup(x+2.4f,y+.82f,s*5.31f,porcelain);
 }else{
  box(x-1.12f,y+1.23f,s*4.995f,2.04f,.82f,.12f,walnut,6);
  box(x-1.12f,y+1.34f,s*5.064f,1.92f,.61f,.063f,0x792e36,6);
  for(int j=-2;j<=2;j++){
   float a=x-1.12f+.371f*j;
   box(a,y+.129f,s*4.897f,.32f,1.76f,.11f,walnut,6);
   box(a,y+.291f,s*4.832f,.235f,1.49f,.042f,teak,6);
  }
  box(x-1.12f,y+1.911f,s*4.912f,2.066f,.078f,.177f,brass);
  cup(x+2.13f,y+1.044f,s*7.448f,cream);
 }
}

// Cove lighting, suspended shades and a coffered ceiling in the dining room.
void ceilingBay(float x,float y,bool period){
 U wood=period?walnut:navy;
 for(int s=-1;s<=1;s+=2){
  float z=s*(period?2.12f:2.43f);
  box(x,y+3.012f,z,6,.179f,.35f,wood,6);
  box(x,y+2.98f,z,6,.043f,.206f,brass);
  box(x,y+2.995f,z-.198f*s,6,.075f,.068f,warm,7);
  box(x-2.92f,y+2.918f,z*1.94f,.239f,.272f,9.52f,wood,6);
  for(int j=-1;j<=1;j+=2){
   float a=x+j*1.302f;
   box(a,y+2.656f,z,.044f,.33f,.044f,brass);
   box(a,y+2.46f,z,.283f,.207f,.283f,warm,7);
   box(a,y+2.434f,z,.304f,.053f,.304f,brass);
  }
 }
}
// Inlaid parquet with a banquette perimeter and a small piano stage.
void ballroom(float x,float y,int s,int bay,bool period){
 U upholstery=period?ruby:navy;
 for(int i=0;i<8;i++)
  box(x-2.625f+i*.75f,y,s*5.26f,.747f,.035f,4.58f,i%2?0xc28c54:0xb67e4a,6);
 for(int i=-1;i<=1;i+=2)box(x,y+.035f,s*(5.26f+i*2.19f),6,.009f,.055f,brass);
 if(bay==1&&s>0){
  box(x,y,8.18f,5.5f,.17f,1.92f,walnut,6);
  box(x,y+.17f,8.52f,2.38f,1.26f,.63f,ink,6);
  box(x,y+.86f,8.04f,2.37f,.14f,.43f,walnut,6);
  for(int i=0;i<32;i++){
   float a=x+(i-15.5f)*.068f;
   box(a,y+1,8.04f,.065f,.031f,.4f,cream,6);
   if(i%7!=2&&i%7!=6)box(a+.033f,y+1.031f,8.12f,.04f,.045f,.23f,ink,6);
  }
  box(x,y+.17f,7.53f,.96f,.48f,.45f,upholstery,6);
 }else{
  box(x,y,s*8.49f,5.36f,.48f,.84f,upholstery,6);
  box(x,y+.48f,s*8.84f,5.36f,.67f,.2f,upholstery,6);
  for(int i=-1;i<=1;i++){
   float a=x+i*1.78f;
   box(a,y,s*7.58f,.14f,.65f,.14f,brass);
   box(a,y+.65f,s*7.58f,.75f,.07f,.71f,walnut,6);
   cup(a,y+.72f,s*7.58f,cream);
  }
 }
}
void modernRooms(){
 bridgeRoom(36,18.4f,9.33f,12);
 for(int j=-7;j<=6;j++){
  float x=6.f*j;
  ceilingBay(x,4.8f,false);
  // Partition-mounted desk brackets behind the television.
  for(int s=-1;s<=1;s+=2){
   for(int d=0;d<=1;d++){
    float y=11.6f+d*3.4f;
    cabinTrim(x,y,s,false,j+7+d);
    box(x+2.853f,y,s*6.04f,.291f,1.705f,.658f,walnut,6);
   }
   box(x,4.8f,s*.756f,6,.023f,1.512f,navy,6);
   box(x,4.823f,s*1.4f,6,.013f,.061f,tan,6);
   if(j%2){
    box(x-2.92f,4.8f,s*2.43f,.508f,.241f,.508f,walnut,6);
    box(x-2.92f,5.04f,s*2.43f,.48f,.06f,.48f,brass);
    box(x-2.92f,7.57f,s*2.43f,.523f,.25f,.523f,brass);
   }
   if(j>=-5&&j<=-2){
    // Mirrored brass beer taps, padded fronts and suspended bottle lights.
    float z=s*6.887f;
    box(x,8.2f,s*8.893f,6,.996f,.451f,walnut,6);
    for(int i=-1;i<=1;i+=2)box(x+i*2.914f,8.2f,s*8.84f,.164f,3.21f,.47f,brass);
    box(x,10.967f,z,6,.461f,1.813f,navy,6);
    box(x,10.912f,z,6,.055f,1.821f,brass);
    for(int d=-2;d<=2;d++){
     float a=x+d*1.1f;
     box(a,8.419f,s*6.427f,.079f,.063f,.173f,brass);
     box(a,8.55f,s*6.442f,1.017f,.625f,.08f,mossGreen,6);
     box(a,10.56f,z,.039f,.361f,.039f,brass);
     box(a,10.344f,z,.285f,.251f,.285f,warm,7);
     if(d%2){cup(a,9.41f,z,porcelain);continue;}
     box(a,9.41f,z,.119f,.432f,.119f,brass);
     box(a,9.77f,z,.519f,.114f,.15f,brass);
     for(int i=-1;i<=1;i+=2){
      box(a+i*.185f,9.723f,z,.078f,.111f,.31f,chrome);
      box(a+i*.185f,9.884f,z,.095f,.19f,.095f,i>0?ruby:ink,6);
     }
    }
   }
  }
 }
 for(int s=-1;s<=1;s+=2)for(int i=-13;i<=13;i++){
  box(-28+i*.509f,18.637f,s*3.14f,.493f,.03f,.322f,i%3?porcelain:aqua,7);
 }
}
void machinery(float x,int s){
 // Cylinder jackets, oil lines and return manifold on the inboard faces.
 for(int i=-3;i<=3;i++){
  float a=x+i*.81f;
  box(a,5.342f,s*3.407f,.585f,.344f,.149f,iron);
  box(a,5.43f,s*3.32f,.317f,.133f,.047f,chrome);
  box(a,5.451f,s*3.289f,.245f,.079f,.027f,ink);
  box(a,5.731f,s*3.622f,.133f,.512f,.131f,ochre);
  box(a,6.2f,s*3.799f,.145f,.115f,.487f,ochre);
  box(a,6.47f,s*4.78f,.245f,.31f,.249f,red);
  for(int d=-1;d<=1;d+=2){
   box(a,4.844f+d*.31f,s*3.32f,.382f,.063f,.151f,iron);
   box(a+d*.19f,4.181f,s*3.402f,.149f,.107f,.163f,chrome);
  }
 }
 for(int i=0;i<3;i++){
  float z=s*(3.08f+i*.235f);
  box(x,6.733f,z,8.19f,.139f,.139f,i==0?sea:i==1?ochre:red);
  for(int j=-2;j<=2;j++)box(x+j*1.82f,6.68f,z,.098f,.501f,.19f,chrome);
 }
 for(int j=-1;j<=1;j+=2){
  float a=x+j*3.17f;
  box(a,4.61f,s*4.794f,.2f,1.19f,1.81f,slate);
  roundDial(a+j*.124f,5.44f,s*4.52f,.219f,j,cream,ink);
  for(int i=-3;i<=3;i++)box(a+j*.121f,4.85f,s*4.794f+i*.21f,.09f,.176f,.132f,i==2?red:grey);
 }
 box(x,4.f,s*3.016f,6.4f,.029f,.127f,ochre);
 for(int i=-7;i<=7;i++)box(x+i*.402f,4.029f,s*3.016f,.179f,.009f,.128f,ink);
}
void workRooms(){
 bridgeRoom(-31,14.2f,8.15f,9);
 for(int s=-1;s<=1;s+=2){
  for(int d=-1;d<=1;d+=2){
   float x=-36+4.68f*d;
   machinery(x,s);
   for(int j=0;j<3;j++)box(x,7.129f+3.4f*j,s*4.83f,2.98f,.063f,.265f,iron);
   for(int i=0;i<3;i++)lampStrip(x,7.18f+i*3.4f,s*1.858f,3.88f,grey);
   // Crew galley, steel refrigerator doors and trays.
   box(x,7.4f,s*6.598f,5.77f,.977f,.616f,sea);
   box(x,8.377f,s*6.598f,5.81f,.106f,.662f,chrome);
   for(int j=-3;j<=3;j++){
    float a=x+j*.768f;
    box(a,7.509f,s*6.26f,.726f,.793f,.069f,cream,6);
    box(a+.203f,8.014f,s*6.177f,.141f,.043f,.117f,iron);
    if(j<0){
     box(a,8.483f,s*6.612f,.632f,.221f,.423f,slate);
     box(a,8.699f,s*6.612f,.644f,.047f,.437f,chrome);
     box(a,8.746f,s*6.612f,.131f,.067f,.09f,ink);
    }else cup(a,8.483f,s*6.625f,j%2?navy:porcelain);
   }
   journal(x-.368f,8.211f,s*4.5f,navy);
   // Berth lights, fabric headboards, private steel lockers with vents.
   box(x,11.78f,s*2.99f,1.981f,.847f,.119f,navy,6);
   lampStrip(x,12.65f,s*2.99f,1.83f,iron);
   box(x,10.8f,s*5.61f,3.73f,.024f,.849f,sea,6);
   for(int j=-1;j<=1;j+=2){
    float z=s*(4.2f+j*.55f);
    box(x+2.345f,10.85f,z,.102f,1.94f,1.056f,0x7d939b);
    box(x+2.233f,11.72f,z-s*j*.342f,.134f,.246f,.062f,chrome);
    for(int i=0;i<5;i++)box(x+2.279f,12.31f+i*.066f,z,.046f,.031f,.527f,slate);
   }
   picture(-36+9.899f*d,8.56f,s*3.32f,-d,teak,s+d+1);
   roundDial(-36+9.902f*d,9.33f,s*5.31f,.35f,-d,cream,ink);
  }
  // Container end doors carry identification plates and twist locks.
  for(int j=0;j<=4;j+=4)for(int i=0;i<3;i++)for(int h=0;h<2+((i+j)%3!=0);h++){
   int d=j?1:-1;
   float a=-15+12.49f*j+d*6.15f,y=4+h*2.59f,z=s*(2.27f+i*2.52f);
   box(a,y+1.733f,z+.72f,.081f,.489f,.562f,navy);
   for(int b=-2;b<=2;b++)box(a+d*.055f,y+2.034f,z+.72f+.091f*b,.04f,.143f,.063f,b?cream:ochre,7);
   box(a+d*.055f,y+1.821f,z+.72f,.04f,.087f,.45f,cream,7);
   for(int k=-1;k<=1;k+=2){
    box(a,y+.733f,z+k*.523f,.109f,.066f,.549f,chrome);
    for(int n=0;n<=2;n++)box(a,y+.244f+n*.981f,z+k*1.01f,.093f,.161f,.233f,iron);
   }
  }
  for(int i=-3;i<=6;i++)box(i*6+1,4.f,s*.837f,5.51f,.023f,.073f,ochre);
 }
}

void trawlerRooms(){
 box(6.908f,2.38f,0,.263f,.266f,.29f,blue);
 // Watchkeeper's log, mug of tea and a steel flask.
 lampStrip(1.12f,4.123f,0,2.12f,iron);
 journal(.864f,2.219f,-1.195f,navy);
 cup(1.312f,2.219f,-1.06f,porcelain);
 box(.84f,2.219f,-1.725f,.19f,.354f,.19f,chrome);
 box(.84f,2.573f,-1.725f,.158f,.103f,.158f,ruby);
 roundDial(2.798f,3.257f,-1.346f,.299f,-1,cream,ink);
 // Sink and mixer tap, locker faces and canister labels.
 box(.65f,2.503f,1.79f,.579f,.008f,.418f,iron);
 box(.65f,2.511f,1.964f,.056f,.258f,.056f,chrome);
 box(.65f,2.767f,1.86f,.056f,.054f,.251f,chrome);
 for(int i=0;i<5;i++){
  float x=1.38f+i*.215f;
  box(x,2.773f,1.904f,.171f,.044f,.183f,chrome);
  box(x,2.564f,1.811f,.134f,.08f,.013f,cream,7);
  x=-.381f+i*.653f;
  box(x,1.529f,1.438f,.603f,.743f,.053f,blue);
  box(x,2.105f,1.386f,.241f,.046f,.059f,chrome);
 }
 for(int s=-1;s<=1;s+=2){
  // Fish, crate lips and punched tally tags.
  for(int j=0;j<5;j++){
   float x=-5.91f+j*.937f;
   box(x,1.45f,s*3.093f,.404f,.042f,.419f,iron);
   box(x,1.806f,s*1.503f,.875f,.124f,.072f,aqua);
   box(x,1.572f,s*1.476f,.447f,.15f,.032f,cream,7);
   for(int i=-2;i<=2;i++){
    float a=x+i*.147f;
    box(a,1.984f,s*1.841f,.049f,.011f,.047f,ink,7);
    box(a,1.985f,s*1.927f,.104f,.019f,.037f,chrome);
    box(x+i*.069f,1.61f,s*1.456f,.037f,.066f,.017f,navy,7);
   }
  }
  for(int i=0;i<12;i++){
   float t=i*.5235988f;
   box(-8.71f+.635f*cosf(t),2.531f+.635f*sinf(t),s*.809f,.089f,.089f,.142f,iron);
  }
  lampStrip(-12.38f,6.792f,s*1.12f,.582f,iron);
  box(6.48f,2.373f,s*1.12f,.222f,.026f,.917f,slate);
  // Keypads and paired access panels under the wheel.
  box(6.399f,1.561f,s*.891f,.073f,.607f,1.591f,slate);
  box(6.352f,1.616f,s*.891f,.036f,.505f,1.453f,sea);
  for(int j=-3;j<=3;j++){
   box(6.311f,1.872f,s*(.891f+j*.185f),.061f,.142f,.111f,j==1?ruby:ink);
   box(6.319f,1.769f,s*(.891f+j*.185f),.057f,.07f,.139f,chrome);
  }
  // Compass repeater and radio handset, windscreen wipers.
  box(6.94f,3.674f,s*1.219f,.758f,.453f,1.199f,navy);
  roundDial(6.53f,3.896f,s*1.433f,.176f,-1,cream,ink);
  for(int j=0;j<3;j++){
   box(6.53f,3.749f+.127f*j,s*.89f,.07f,.058f,.356f,j?grey:0x6de4ac,7);
   box(7.738f,2.478f,s*(.12f+.861f*j),.037f,.831f,.048f,ink);
  }
  box(7.761f,2.318f,s*1.14f,.097f,.103f,2.102f,blue);
 }
}
void periodRooms(){
 for(int j=-9;j<=6;j++)for(int s=-1;s<=1;s+=2)cabinTrim(6*j+3,4.8f,s,true,j+9);
 for(int j=-7;j<=5;j++){
  float x=j*6+3;
  ceilingBay(x,8.2f,true);
  for(int s=-1;s<=1;s+=2){
   for(int i=-2;i<=2;i++){
    float a=x+i*1.168f;
    for(int d=0;d<=1;d++){
     float y=8.232f+d*3.4f;
     box(a,y,s*1.032f,.242f,.012f,.049f,tan,6);
     box(a,y,s*1.032f,.049f,.013f,.242f,tan,6);
    }
   }
   if(j%3){
    float z=s*4.37f;
    journal(x-.502f,12.412f,z+.568f,j%2?ruby:mossGreen);
    cup(x+.496f,12.412f,z-.496f,porcelain);
    for(int i=-3;i<=3;i++)box(x+.166f,12.448f,z+.178f+i*.045f,.192f,.006f,.011f,ink,7);
   }
   if(j%3==0){
    // Bookshelves also face the aft approach through the gallery.
    float b=s*5.09f;
    picture(x-2.465f,12.619f,b,-1,brass,j);
    for(int row=0;row<2;row++){
     float h=11.749f+.428f*row;
     box(x-2.57f,h,b,.314f,.062f,3.64f,teak,6);
     for(int i=0;i<14;i++){
      U colours[]={ruby,navy,mossGreen,walnut,teak};
      float z=b+(i-6.5f)*.253f;
      box(x-2.592f,h+.061f,z,.29f,.337f-.024f*((i+row)%4),.221f,colours[(i*3+row)%5],6);
      box(x-2.737f,h+.23f,z,.017f,.041f,.198f,tan,6);
     }
    }
   }
   // Outside promenade, hooded lamps and turned rails between the bays.
   float z=s*7.748f;
   box(x,14.441f,z,.46f,.273f,.366f,walnut,6);
   box(x,14.205f,z,.335f,.238f,.286f,warm,7);
   box(x,14.162f,z,.371f,.056f,.33f,brass);
   box(x-2.954f,12.581f,s*10.72f,.194f,.074f,.194f,brass);
   box(x-2.954f,14.191f,s*10.72f,.231f,.088f,.231f,brass);
  }
 }
 for(int s=-1;s<=1;s+=2){
  // Brass-framed marine clock and barometer, brass chart dividers and log.
  box(40.96f,20.657f,s*1.266f,.61f,.639f,.741f,walnut,6);
  roundDial(40.632f,20.972f,s*1.266f,.281f,-1,cream,iron);
  journal(33.52f,19.49f,s*6.605f,ruby);
  for(int j=-1;j<=1;j+=2)box(35.646f,19.49f,s*5.892f+j*.064f,.055f,.061f,1.128f,brass);
  for(int j=0;j<4;j++){
   float x=-31+18*j;
   box(x,16.371f,s*3.097f,6.953f,.127f,.142f,brass);
   for(int i=-4;i<=4;i++)for(int v=0;v<4;v++)
    box(x+i*.72f,15.618f+v*.169f,s*3.119f,.48f,.043f,.044f,grey);
  }
 }
}
#include "liner_service.inc"
void furnish(){
 if(k==0||k==3)serviceDeck(k==3);
 if(k==0)modernRooms();
 else if(k==1)workRooms();
 else if(k==2)trawlerRooms();
 else periodRooms();
}
