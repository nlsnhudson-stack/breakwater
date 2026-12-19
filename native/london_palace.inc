// A 1930s neighbourhood cinema. Coordinates are measured from the kerb,
// with the entrance wall at 2.8 and two open doorways either side of the
// pay box. The first floor is a projection room over the foyer only.
namespace Regent {
constexpr U faience=0xe5d4ae, green=0x154343, jade=0x24736e, gilt=0xe5ae4d,
 bronze=0x875634, glow=0xffdd8e, ruby=0xad283a, redLight=0xff6249,
 velour=0x721c33, carpetRed=0x53202e, dark=0x171925, mauve=0x784555;

// Original travel posters in flush brass cases. The foyer artwork and
// the liner on the screen advertise the same evening performance.
static void poster(F f,int film){
 U c=film==0?0x135471:film==1?0x5e3157:0x8f3931;
 f.b(0,0,0,1.62f,2.33f,.15f,bronze,metal);
 f.b(0,.046f,-.078f,1.52f,2.24f,.051f,glow,lit);
 f.b(0,.119f,-.108f,1.39f,2.097f,.026f,c,wood);
 for(int j=-4;j<=4;j++){
  float w=.381f*__builtin_sqrtf(1-j*j*.047f);
  f.b(.243f,1.457f+j*.045f,-.127f,w,.046f,.016f,gilt,lit);
 }
 for(int j=-4;j<=4;j++){
  float h=.159f+.123f*(hash(14*j+film)%5);
  f.b(.142f*j,.693f,-.143f,.144f,h,.029f,dark,wood);
  for(int i=0;i<3&&i*.11f+.11f<h;i++)f.b(.142f*j,.727f+i*.11f,-.161f,.059f,.04f,.016f,glow,lit);
 }
 f.b(0,.64f,-.156f,1.337f,.06f,.033f,gilt,metal);
 f.text(film==0?"TIDE AT":film==1?"VELVET":"NORTH",0,.397f,-.163f,.199f,cream);
 f.text(film==0?"SEVEN":film==1?"TAXI":"WIND",0,.174f,-.163f,.195f,cream);
 f.text("REGENT",0,1.935f,-.139f,.147f,glow);
 f.b(0,2.31f,-.045f,1.76f,.095f,.313f,gilt,metal);
 f.b(0,2.292f,-.149f,1.56f,.036f,.083f,glow,lamp);
}
static void frontage(F f,F upper){
 // The apron is sheltered by a three-tier marquee. Recess the lamps
 // behind its fascia and leave the full width of both doors clear.
 f.b(0,-.116f,1.45f,15.9f,.115f,2.84f,0xcab89d,brick);
 for(int s=-1;s<=1;s+=2){
  f.b(3.07f*s,-.005f,1.68f,2.46f,.024f,2.72f,ruby,wood);
  for(int j=-1;j<=1;j++)f.b(3.07f*s+.53f*j,.018f,1.677f,.037f,.008f,2.706f,gilt,metal);
  f.b(7.37f*s,0,2.99f,6.1f,4.15f,.38f,green,brick);
  for(int j=0;j<4;j++)f.b(7.35f*s,.143f+j*.095f,2.783f,6.07f,.031f,.056f,j?jade:gilt,metal);
  for(int j=0;j<3;j++)poster(f.sub(s*(5.49f+1.842f*j),.57f,2.693f),s>0?j:2-j);
  f.b(4.35f*s,0,2.762f,.225f,3.36f,.538f,gilt,metal|post);
  f.b(10.123f*s,0,2.69f,.57f,4.18f,.702f,faience,brick|post);
  for(int j=0;j<4;j++)f.b(s*(9.942f+j*.128f),.283f,2.293f,.062f,3.72f,.119f,bronze,metal);
  // One leaf is fully open in each double entrance.
  f.b(4.076f*s,0,3.69f,.108f,2.54f,1.19f,glass,pane);
  for(int j=0;j<3;j++)f.b(4.076f*s,j*1.224f,3.69f,.147f,.099f,1.245f,gilt,metal);
  f.b(4.076f*s,0,4.273f,.152f,2.543f,.088f,bronze,metal);
  f.b(3.976f*s,.924f,3.84f,.074f,.082f,.59f,brass,metal);
  f.b(3.054f*s,2.553f,3,2.658f,.667f,.236f,glass,pane);
  for(int j=-3;j<=3;j++)f.b(3.06f*s+j*.411f,2.553f,2.858f,.046f,.67f,.076f,brass,metal);
  f.b(3.054f*s,2.52f,2.973f,2.688f,.085f,.392f,gilt,metal);
 }
 f.b(0,3.21f,2.99f,9.12f,.942f,.38f,green,brick);
 f.b(0,3.228f,1.923f,16.87f,.251f,3.124f,green,metal);
 f.b(0,3.449f,1.867f,17.351f,.145f,3.277f,gilt,metal);
 f.b(0,3.589f,1.806f,17.699f,1.334f,3.103f,ruby,metal);
 f.b(0,3.643f,.225f,16.73f,1.205f,.105f,0xffe7bd,lit);
 f.text("TIDE AT SEVEN",0,4.092f,.155f,.613f,dark,.93f,metal);
 f.text("DAILY    3    6    9",0,3.768f,.155f,.239f,ruby,.93f,metal);
 for(int j=-22;j<=22;j++){
  for(int k=0;k<3;k++)f.b(j*.368f,3.167f,.683f+.969f*k,.108f,.069f,.106f,glow,lamp);
  if(ab(j)>14)f.b(.382f*j,4.193f,.133f,.101f,.1f,.059f,redLight,lamp);
 }
 f.b(0,4.918f,1.789f,17.99f,.141f,3.411f,gilt,metal);
 f.b(0,5.057f,1.88f,17.28f,.106f,3.168f,green,metal);

 // Faience wings, fluted piers and a stepped sign tower.
 upper.b(0,4.15f,2.991f,20.83f,6.33f,.383f,faience,brick);
 for(int s=-1;s<=1;s+=2){
  F wing=upper.sub(7.1f*s,5.28f,2.691f);
  wing.b(0,0,0,4.89f,4.46f,.23f,jade,brick);
  for(int i=-3;i<=3;i++){
   wing.b(i*.644f,.157f,-.132f,.517f,4.172f,.112f,0x659392,pane);
   for(int j=0;j<9;j++)wing.b(i*.644f,.31f+j*.463f,-.211f,.511f,.042f,.071f,green,metal);
  }
  for(int q=-1;q<=1;q+=2){
   F pier=upper.sub(7.1f*s+q*2.86f,4.15f,2.585f);
   pier.b(0,0,0,.843f,6.87f,.662f,faience,brick|post);
   for(int i=-1;i<=1;i++)pier.b(i*.21f,.51f,-.361f,.073f,6.11f,.08f,gilt,metal);
   pier.b(0,6.72f,0,1.032f,.233f,.84f,gilt,metal);
  }
 }
 upper.b(0,9.793f,2.683f,20.91f,.182f,.619f,green,metal);
 upper.b(0,10.401f,2.857f,21.16f,.227f,.761f,bronze,metal);
 for(int k=0;k<4;k++){
  float w=8.02f-1.42f*k,h=5.796f+1.272f*k;
  upper.b(0,5.164f,2.844f-.293f*k,w,h,1.378f,faience,brick);
  upper.b(0,5.164f+h,2.826f-.293f*k,w+.134f,.185f,1.477f,gilt,metal);
  for(int s=-1;s<=1;s+=2)upper.b(s*(w*.5f-.239f),5.387f,2.099f-.293f*k,.143f,h-.422f,.162f,jade,metal);
 }
 upper.b(0,5.279f,1.133f,2.923f,9.377f,.406f,green,metal);
 for(int s=-1;s<=1;s+=2){
  upper.b(1.21f*s,5.499f,.874f,.083f,8.996f,.137f,redLight,lamp);
  for(int i=0;i<3;i++)upper.b(0,12.941f+i*.197f,.856f,1.94f-i*.391f,.077f,.116f,gilt,metal);
 }
 const char* letters[]={"R","E","G","E","N","T"};
 for(int i=0;i<6;i++)upper.text(letters[i],0,11.61f-i*1.178f,.898f,1.015f,glow,1.39f,lamp);
 upper.b(0,13.69f,.909f,1.246f,.594f,.079f,ruby,metal);
 upper.text("1936",0,13.829f,.852f,.289f,cream);
}
static void foyer(F f,int id){
 // Cashier booth with a low transaction slot, copper roof and side exit.
 F box=f.sub(0,0,2.51f);
 box.b(0,0,0,3.53f,1.091f,.589f,green,wood);
 box.b(0,1.09f,0,3.698f,.127f,.968f,gilt,metal);
 box.b(0,1.419f,0,3.43f,1.072f,.085f,glass,pane);
 for(int j=-2;j<=2;j++)box.b(j*.852f,1.217f,0,.076f,1.424f,.132f,bronze,metal);
 for(int s=-1;s<=1;s+=2){
  box.b(s*1.699f,0,.722f,.172f,1.21f,1.426f,green,wood);
  box.b(s*1.699f,1.21f,.724f,.079f,1.34f,1.417f,glass,pane);
 }
 box.b(0,2.491f,.364f,3.669f,.759f,1.518f,ruby,metal);
 box.text("TICKETS",0,2.674f,-.414f,.353f,glow,.97f,lamp);
 seat(box.sub(0,0,1.078f,2),velour);
 for(int i=-1;i<=1;i++)box.b(i*.321f,1.218f,0,.238f,.066f,.161f,i?cream:jade,wood);
 // Confectionery bar on the right, reached from either entrance.
 F bar=f.sub(7.49f,0,6.19f,1);
 till(bar,4.72f,ruby);
 for(int s=-1;s<=1;s+=2){
  F pop=bar.sub(1.441f*s,1.071f,0);
  pop.b(0,0,0,.917f,.113f,.673f,green,metal);
  pop.b(0,.112f,0,.829f,.801f,.637f,glass,pane);
  pop.b(0,.914f,0,.958f,.172f,.725f,ruby,metal);
  for(int j=-3;j<=3;j++)pop.b(j*.107f,.117f,0,.113f,.314f+.037f*(j%3),.638f,glow,wood);
 }
 for(int j=0;j<4;j++){
  F shelf=bar.sub(0,.689f+.391f*j,2.159f);
  shelf.b(0,0,0,4.62f,.063f,.416f,gilt,metal);
  for(int i=-9;i<=9;i++){
   shelf.b(i*.23f,.061f,0,.192f,.293f,.231f,accent(i/3+5*j+id),wood);
   shelf.b(i*.23f,.132f,-.121f,.169f,.087f,.033f,cream,wood);
  }
 }
 bar.b(0,2.309f,2.031f,4.86f,.743f,.289f,green,metal);
 bar.text("SWEET BAR",0,2.492f,1.864f,.409f,glow);
 for(int s=-1;s<=1;s+=2){
  carpet(f.sub(s*3.091f,0,6.21f),2.411f,6.123f,carpetRed);
  mount(f.sub(s*4.174f,0,6.02f),4.15f,gilt,true);
  F door=f.sub(3.104f*s,0,9.39f);
  door.b(0,2.726f,0,2.44f,1.427f,.306f,velour,brick);
  door.text("STALLS",0,3.108f,-.182f,.321f,glow);
  for(int j=-1;j<=1;j+=2)door.b(1.231f*j,0,-.152f,.135f,2.788f,.258f,gilt,metal);
  f.b(s*7.296f,0,9.39f,6.057f,4.16f,.308f,velour,brick);
  pot(f.sub(s*5.873f,0,8.477f),.712f,gilt,id+s);
 }
 f.b(0,0,9.39f,3.811f,4.16f,.306f,velour,brick);
 poster(f.sub(0,.53f,9.14f),0);
 sofa(f.sub(-6.62f,0,6.08f,1),4,velour);
 // Projection-room stair. Rise from the rear of the foyer, behind the
 // sofa, and step off into the open front landing at the top.
 for(int i=0;i<24;i++){
  float y=i*.181f;
  f.b(-9.17f,y,8.377f-.194f*i,1.531f,.181f,.198f,walnut,wood);
  f.b(-8.453f,y+.181f,8.377f-.194f*i,.069f,.898f,.064f,bronze,metal);
  f.b(-8.453f,y+1.072f,8.377f-.194f*i,.089f,.083f,.198f,gilt,metal);
 }
}
static void projection(F u){
 u.b(1.048f,4.15f,6.186f,18.292f,.194f,6.72f,walnut,wood);
 u.b(-9.128f,4.15f,3.298f,2.061f,.194f,.939f,walnut,wood);
 u.b(-9.128f,4.15f,9.027f,2.061f,.194f,1.038f,walnut,wood);
 u.b(0,4.344f,9.39f,20.396f,1.15f,.304f,slate,brick);
 u.b(0,6.347f,9.39f,20.396f,2.747f,.304f,slate,brick);
 for(int s=-1;s<=1;s+=2){
  u.b(s*6.238f,5.494f,9.39f,7.882f,.854f,.304f,slate,brick);
  F rig=u.sub(s*1.66f,4.344f,8.014f);
  rig.b(0,0,0,.716f,1.121f,.787f,iron,metal);
  rig.b(0,1.12f,0,.768f,.814f,1.35f,green,metal);
  rig.b(0,1.416f,.941f,.329f,.345f,.646f,bronze,metal);
  for(int k=-1;k<=1;k+=2){
   F reel=rig.sub(0,2.135f,k*.473f);
   for(int i=-5;i<=5;i++)reel.b(0,i*.071f,0,.181f,.072f,.767f*__builtin_sqrtf(1-i*i*.032f),steel,metal);
   reel.b(0,-.098f,0,.271f,.195f,.205f,iron,metal);
  }
  mount(u.sub(5*s,4.344f,6),4.74f,steel);
 }
 u.b(0,5.494f,9.39f,2.134f,.854f,.304f,slate,brick);
 desk(u.sub(6.41f,4.344f,7.632f),23);
 bookcase(u.sub(-4.78f,4.344f,8.899f),3.978f,4);
}
static void feature(F f){
 // A liner heads out past a moonlit harbour. The film frame uses
 // emissive colours on the same cuttable surface as the silver screen.
 f.b(0,0,0,13.96f,6.3f,.324f,dark,wood);
 f.b(0,.17f,-.177f,13.56f,5.961f,.058f,0x214775,lit);
 for(int i=-14;i<=14;i++){
  float w=2.83f*__builtin_sqrtf(1-i*i*.00461f);
  f.b(3.67f,3.883f+i*.102f,-.221f,w,.103f,.027f,0xffc871,lit);
 }
 f.b(0,.18f,-.22f,13.546f,1.578f,.046f,0x127580,lit);
 for(int j=0;j<40;j++){
  float x=.012f*(hash(j)%937)-5.59f;
  f.b(x,.286f+.047f*(hash(99*j)%28),-.252f,.27f+.14f*(j%5),.055f,.027f,x>2?glow:0x52a5a3,lit);
 }
 for(int i=0;i<7;i++)f.b(-.18f,1.61f+i*.11f,-.274f,6.34f+i*.413f,.114f,.046f,i<2?ruby:ink,lit);
 for(int j=0;j<3;j++){
  f.b(-.474f,2.378f+.299f*j,-.272f,6.87f-j*.765f,.303f,.042f,cream,lit);
  for(int i=-9+j;i<=9-j;i++)f.b(.332f*i-.474f,2.481f+.299f*j,-.301f,.211f,.144f,.027f,navy,lit);
  f.b(j*1.24f-1.82f,3.269f,-.275f,.68f,.822f,.043f,redLight,lit);
  f.b(j*1.24f-1.82f,4.071f,-.275f,.68f,.232f,.043f,ink,lit);
 }
 f.text("TIDE AT SEVEN",-1.694f,4.801f,-.251f,.805f,cream);
}
static void auditorium(F f){
 // A stepped rake in three banks. Flat aisles line up with both foyer
 // doors, and the cross-aisles at each end span the whole auditorium.
 for(int j=0;j<9;j++){
  float z=12.32f+1.201f*j,rise=(8-j)*.089f;
  for(int s=-1;s<=1;s++){
   float x=s*6.462f;
   int count=s?7:5;
   f.b(x,-.056f,z,count*.677f+.136f,rise+.065f,1.201f,carpetRed,wood);
   for(int i=0;i<count;i++){
    F a=f.sub(x+(i-count/2)*.677f,rise+.009f,z);
    FurnitureTag item(a.group);
    U c=tint(velour,int(hash(i+11*j+23*s)%15)-2);
    a.b(0,0,0,.397f,.378f,.436f,iron,metal);
    a.b(0,.378f,0,.574f,.133f,.552f,c,wood);
    a.b(0,.327f,-.293f,.58f,.624f,.149f,c,wood);
    a.b(0,.944f,-.293f,.512f,.089f,.141f,ruby,wood);
    for(int k=-1;k<=1;k+=2)a.b(k*.284f,.564f,0,.084f,.097f,.571f,bronze,wood);
   }
  }
 }
 f.b(0,0,25.309f,17.28f,.34f,2.46f,dark,wood);
 feature(f.sub(0,1.185f,25.982f));
 for(int s=-1;s<=1;s+=2){
  for(int i=0;i<10;i++){
   float x=s*(6.948f+.29f*i);
   f.b(x,.34f,25.098f+.185f*(i%2),.308f,8.63f,.483f,i%2?velour:ruby,wood);
   f.b(x,2.195f,25.038f+.185f*(i%2),.32f,.177f,.643f,gilt,metal);
  }
  for(int i=0;i<5;i++){
   F lampion=f.sub(s*9.848f,0,11.31f+i*2.787f);
   lampion.b(0,0,0,.53f,9.07f,.434f,gilt,metal);
   lampion.b(-.311f*s,2.64f,0,.28f,1.731f,.318f,glow,lamp);
   lampion.b(-.311f*s,2.519f,0,.341f,.136f,.471f,green,metal);
   f.b(3.879f*s,.013f,11.42f+i*2.753f,.091f,.032f,.57f,glow,lamp);
  }
 }
 for(int k=-16;k<=16;k++){
  float h=.804f+.208f*cosf(.571f*k);
  f.b(k*.419f,9.09f-h,25.071f,.427f,h,.504f,velour,wood);
  f.b(k*.419f,9.032f-h,25.071f,.427f,.069f,.539f,gilt,metal);
 }
}
}
static void picturePalace(F f,int id){
 F upper=f,roof=f;upper.group+=1;roof.group+=2;
 f.b(0,-.18f,14.832f,20.84f,.18f,24.064f,0xb99675,brick);
 f.b(0,0,18.11f,20.337f,.012f,17.102f,Regent::carpetRed,wood);
 for(int j=0;j<2;j++){
  F shell=j?upper:f;
  float y=j?4.15f:0,h=j?4.94f:4.15f;
  for(int s=-1;s<=1;s+=2)shell.b(s*10.287f,y,14.81f,.418f,h,23.993f,Regent::faience,brick|post);
  shell.b(0,y,26.613f,20.41f,h,.384f,0x915440,brick);
 }
 Regent::frontage(f,upper);Regent::foyer(f,id);Regent::projection(upper);
 Regent::auditorium(f);
 for(int k=0;k<6;k++)roof.b(0,9.09f,4.804f+4*k,21.054f,.277f,4.002f,slate,metal);
 for(int s=-1;s<=1;s+=2){
  roof.b(10.224f*s,9.361f,14.88f,.349f,.522f,23.83f,Regent::faience,brick);
  roof.b(10.224f*s,9.881f,14.88f,.416f,.109f,23.83f,stone,brick);
  for(int k=0;k<3;k++){
   F vent=roof.sub(5.312f*s,9.367f,8.414f+6.47f*k);
   vent.b(0,0,0,2.406f,.727f,1.881f,steel,metal);
   for(int i=-4;i<=4;i++)vent.b(i*.225f,.721f,0,.153f,.051f,1.562f,iron,metal);
  }
 }
 roof.b(0,9.36f,26.574f,20.52f,.524f,.335f,Regent::faience,brick);
}
