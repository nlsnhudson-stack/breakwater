// Waterloo and Borough High Street. Interior joinery attached to the
// existing parade walls, bars and benches, after the Retail stock pass.
namespace Parades {
constexpr U oakRed=0x783d28,rosewood=0x472821,bottleGreen=0x164139,
 gold=0xe4b565,parchment=0xf6e4b9,redHide=0x892f36,blueTile=0x1d4968;
struct View {const char* name;V eye,aim;};
constexpr View views[]={
 {"crown-bar",{662.27f,2.11f,311.24f},{659.78f,2.29f,304.39f}},
 {"crown-booths",{663.79f,2.02f,321.07f},{657.24f,1.97f,315.96f}},
 {"tickets-wall",{136.15f,2.05f,272.21f},{133.24f,2.43f,266.54f}},
 {"book-wall",{180.24f,2.01f,282.71f},{176.64f,1.99f,278.02f}},
 {"chemist-wall",{630.01f,2.09f,318.11f},{626.64f,2.14f,314.31f}}
};
static F room(int id,float x,float z,int turn=0){
 return F{{x,.34f,z},1,0,U(id*100),0}.sub(0,0,0,turn);
}
static void plaque(F f,const char* name,float w,float h,U c,U edge){
 int n=0;while(name[n])n++;
 f.b(0,0,-.043f,w,h,.086f,edge,wood);
 f.b(0,.052f,-.099f,w-.104f,h-.104f,.026f,c,lit);
 float t=mn(h*.57f,(w-.292f)*1.33f/n);
 f.text(name,0,.5f*(h-t),-.128f,t,cream);
 for(int s=-1;s<=1;s+=2)f.b(s*(w*.5f-.028f),h*.5f,-.094f,.025f,.025f,.016f,brass,metal);
}
static void raised(F f,float w,float h,U c){
 f.b(0,0,-.027f,w,h,.054f,c,wood);
 f.b(0,.071f,-.067f,w-.137f,h-.142f,.026f,tint(c,-16),wood);
 f.b(0,.103f,-.089f,w-.206f,h-.211f,.018f,tint(c,6),wood);
}
static void panelling(F f,float span,float height,U c){
 int count=1+int(span/.853f);
 f.b(0,0,-.065f,span,.131f,.13f,rosewood,wood);
 f.b(0,height-.117f,-.073f,span,.117f,.146f,c,wood);
 f.b(0,height,-.094f,span,.058f,.188f,oakRed,wood);
 f.b(0,height-.054f,-.1535f,span,.015f,.015f,gold,metal);
 for(int j=0;j<count;j++)
  raised(f.sub(((j+.5f)/count-.5f)*span,.131f,0),span/count-.004f,height-.248f,c);
}
static void pendant(F f,float y,U c){
 // A cord, brass gallery, stepped enamel shade and opal diffuser.
 f.b(0,4.167f,0,.288f,.113f,.288f,rosewood,wood);
 f.b(0,y+.447f,0,.039f,3.72f-y,.039f,ink,metal);
 f.b(0,y+.32f,0,.129f,.127f,.129f,gold,metal);
 for(int i=0;i<4;i++){
  float w=.757f-i*.14f;
  f.b(0,y+.096f+i*.056f,0,w,.056f,w,c,metal);
 }
 f.b(0,y+.062f,0,.794f,.034f,.794f,brass,metal);
 f.b(0,y,0,.683f,.062f,.683f,0xffe8b2,lamp);
}
static void spirit(F f,int i,bool optic=false){
 constexpr U bottles[]={0x255348,0x8e4d25,0x6e3633,0x276a63,0x2d4f6d,0xa8782e};
 U c=bottles[hash(i)%6],label=i%4==0?ox:parchment;
 float h=.212f+.013f*(i%4),y=optic?.141f:0;
 f.b(0,y,0,.143f,h,.133f,c,lit);
 f.b(0,y+.056f,-.072f,.11f,.121f,.011f,label,lit);
 f.b(0,y+.091f,-.082f,.073f,.026f,.009f,i%4==0?cream:ink,lit);
 if(optic){
  f.b(0,.088f,0,.105f,.053f,.11f,c,lit);
  f.b(0,.047f,0,.064f,.041f,.064f,c,lit);
  f.b(0,0,0,.098f,.047f,.093f,steel,metal);
  f.b(0,-.054f,0,.049f,.054f,.056f,brass,metal);
  f.b(0,-.092f,-.043f,.117f,.038f,.14f,steel,metal);
  f.b(0,.003f,.09325f,.063f,.04f,.0935f,iron,metal);
 }else{
  f.b(0,h,0,.109f,.044f,.105f,c,lit);
  f.b(0,h+.044f,0,.052f,.081f,.06f,c,lit);
  f.b(0,h+.125f,0,.063f,.043f,.067f,i%2?gold:ox,metal);
 }
}
static void backBar(F f,int side){
 f.b(0,0,-.46f,6.74f,1.014f,.92f,rosewood,wood);
 for(int i=-4;i<=4;i++){
  raised(f.sub(i*.737f,.042f,-.92f),.716f,.914f,oakRed);
  f.b(i*.737f+.227f,.767f,-1.04f,.053f,.044f,.044f,gold,metal);
 }
 f.b(0,1.014f,-.532f,6.88f,.121f,1.064f,walnut,wood);
 f.b(0,1.135f,-.087f,6.756f,2.71f,.174f,rosewood,wood);
 for(int j=-1;j<=1;j++){
  F bay=f.sub(j*2.207f,1.135f,-.174f);
  bay.b(0,0,-.023f,2.064f,2.494f,.046f,0x4f605c,metal);
  for(int k=0;k<3;k++){
   float h=.505f*k;
   if(k)bay.b(0,h-.07f,-.249f,2.083f,.07f,.406f,oakRed,wood);
   for(int i=-4;i<=4;i++)spirit(bay.sub(i*.217f,h,-.274f),40+side*7+j*5+k*11+i);
  }
  bay.b(0,1.487f,-.091f,2.08f,.163f,.09f,rosewood,wood);
  for(int i=-3;i<=3;i++)spirit(bay.sub(i*.253f,1.533f,-.276f),21+side*8+j*3+i,true);
  bay.b(0,2.011f,-.289f,2.08f,.034f,.36f,0xffe2a2,lamp);
  bay.b(0,2.045f,-.274f,2.099f,.068f,.456f,oakRed,wood);
  plaque(bay.sub(0,2.113f,-.046f),j==0?"THE CROWN":j<0?"WHISKY":"DRY GIN",2.036f,.47f,bottleGreen,brass);
 }
 for(int i=-2;i<2;i++){
  F g=f.sub((i+.5f)*2.207f,1.135f,-.174f);
  g.b(0,0,-.176f,.108f,2.61f,.352f,walnut,wood);
  for(int j=0;j<3;j++)g.b(0,.115f+j*1.115f,-.365f,.131f,.054f,.026f,brass,metal);
 }
 f.b(0,3.845f,-.3565f,6.847f,.13f,.713f,oakRed,wood);
 f.b(0,3.975f,-.382f,6.902f,.065f,.764f,gold,metal);
 f.b(0,4.04f,-.421f,6.963f,.1f,.842f,rosewood,wood);
}
static void boothBench(F f){
 // The padded back and exposed timber cap stay on the original seat.
 f.b(0,.55f,0,3.259f,.827f,.135f,walnut,wood);
 f.b(0,1.377f,0,3.264f,.063f,.203f,oakRed,wood);
 for(int i=-4;i<=4;i++){
  F cushion=f.sub(i*.351f,.55f,-.0675f);
  cushion.b(0,0,-.047f,.341f,.791f,.094f,redHide,lit);
  cushion.b(0,.354f,-.1075f,.048f,.045f,.027f,0x552128,lit);
  cushion.b(0,0,-.324f,.343f,.046f,.46f,0x7c2934,lit);
 }
}
static void framed(F f,U seed){
 // Small original London riverscapes on the lounge wall, in a gilt
 // slip and a hardwood frame. Warm and cool views alternate.
 f.b(0,0,-.046f,2.92f,1.757f,.092f,rosewood,wood);
 f.b(0,.063f,-.107f,2.794f,1.631f,.03f,gold,metal);
 f.b(0,.101f,-.136f,2.718f,1.555f,.028f,parchment,lit);
 f.b(0,.219f,-.165f,2.482f,1.319f,.03f,seed%2?0xd8996b:0x6794a9,lit);
 f.b(0,.219f,-.188f,2.482f,.369f,.016f,seed%2?0x475669:0x346179,lit);
 f.b(seed%2?-.68f:.69f,1.157f,-.188f,.27f,.267f,.016f,cream,lit);
 for(int j=-10;j<=10;j++){
  float x=.115f*j,h=.138f+.038f*(hash(seed+j)%7);
  f.b(x,.588f,-.191f,.115f,h,.022f,0x57464d,lit);
  if(j%2&&ab(j)!=5)f.b(x,.612f,-.209f,.04f,.077f,.014f,0xffd87b,lit);
  if(ab(j)!=5&&ab(j)!=4)f.b(x,.242f+.037f*(hash(seed+j+37)%8),-.214f,.093f,.021f,.036f,0x9ba7a6,lit);
 }
 if(seed%2){
  f.b(.581f,.58f,-.225f,.227f,.63f,.046f,ink,lit);
  f.b(.581f,1.045f,-.2545f,.132f,.132f,.013f,cream,lit);
  f.b(.581f,1.21f,-.225f,.122f,.196f,.044f,ink,lit);
  f.b(.581f,1.406f,-.225f,.033f,.111f,.044f,ink,lit);
 }else{
  for(int s=-1;s<=1;s+=2){
   f.b(s*.49f,.484f,-.232f,.186f,.608f,.06f,navy,lit);
   f.b(s*.49f,1.092f,-.232f,.116f,.123f,.06f,navy,lit);
  }
  f.b(0,.951f,-.229f,.794f,.077f,.054f,navy,lit);
 }
 f.b(0,.539f,seed%2?-.268f:-.282f,2.27f,.075f,.04f,ink,lit);
}
static void chalkboard(F f){
 f.b(0,0,-.061f,2.521f,2.225f,.122f,oakRed,wood);
 f.b(0,.075f,-.1395f,2.361f,2.075f,.035f,0x1d322b,lit);
 f.text("SUNDAY ROAST",0,1.721f,-.173f,.212f,gold);
 f.b(0,1.569f,-.173f,1.94f,.014f,.032f,cream,lit);
 f.text("ROAST BEEF",0,1.131f,-.173f,.153f,parchment);
 f.text("YORKSHIRES",0,.812f,-.173f,.153f,parchment);
 f.text("APPLE CRUMBLE",0,.363f,-.173f,.16f,parchment);
}
static void crown(){
 F wall=room(476,654.64f,315,3);
 panelling(wall,21.12f,1.203f,walnut);
 for(int j=-2;j<=2;j++){
  F p=wall.sub(j*4.138f,1.577f,0);
  if(j==1||j==-2)chalkboard(p);
  else framed(p,hash(j+88));
 }
 // A glazed return on the eastern side. Keep every window clear.
 F east=room(476,679.36f,315,1);
 panelling(east,21.12f,.494f,bottleGreen);
 for(int j=-1;j<=1;j++)plaque(east.sub(j*5.f,3.031f,0),j?(j>0?"ALES":"LAGER"):"THE CROWN",4.03f,.664f,bottleGreen,brass);
 for(int side=-1;side<=1;side+=2){
  float x=667+7.2f*side;
  backBar(room(476,667+7.73f*side,303.4f),side);
  for(int i=0;i<3;i++){
   float z=313.28f+i*5.06f;
   for(int j=-1;j<=1;j+=2)boothBench(room(476,x,z+j*1.708f,j>0?2:0));
   pendant(room(476,x,z),2.33f,bottleGreen);
   F carpet=room(476,x,z);
   for(int t=-1;t<=1;t+=2){
    carpet.b(t*1.1225f,0,0,1.675f,.012f,2.065f,0x813437,lit);
    carpet.b(0,0,t*.65875f,.57f,.012f,.7475f,0x813437,lit);
    carpet.b(t*1.832f,.012f,0,.061f,.007f,1.911f,gold,lit);
    carpet.b(0,.012f,t*.914f,3.542f,.007f,.053f,parchment,lit);
    for(int j=-9;j<=9;j++)carpet.b(j*.182f,.012f,t*.795f,.094f,.007f,.087f,bottleGreen,lit);
   }
  }
  F front=room(476,x,309.82f);
  for(int j=-4;j<=4;j++)raised(front.sub(j*.826f,.077f,0),.788f,.923f,bottleGreen);
  front.b(0,1.f,-.067f,7.47f,.041f,.026f,brass,metal);
  for(int j=-1;j<=1;j++){
   pendant(room(476,x+2.55f*j,309.16f),2.46f,ox);
   front.b(j*2.51f,.213f,-.118f,.106f,.097f,.04f,brass,metal);
  }
  front.b(0,.251f,-.1645f,7.498f,.057f,.053f,gold,metal);
 }
 // Ceiling beams align with the booth divisions and the bar return.
 for(int j=0;j<5;j++){
  F beam=room(476,667,306.67f+j*4.495f);
  beam.b(0,4.058f,0,24.72f,.222f,.223f,walnut,wood);
  beam.b(0,4.001f,0,24.72f,.057f,.277f,oakRed,wood);
 }
}
static void departures(F wall){
 wall.b(0,0,-.082f,6.778f,2.656f,.164f,iron,metal);
 wall.b(0,.074f,-.184f,6.612f,2.504f,.04f,0x111820,lit);
 plaque(wall.sub(0,2.737f,0),"DEPARTURES",6.81f,.596f,blueTile,steel);
 constexpr const char* dest[]={"WOKING","GUILDFORD","PORTSMOUTH","HAMPTON COURT","WINDSOR"};
 constexpr const char* time[]={"09 08","09 13","09 17","09 23","09 31"};
 constexpr const char* plat[]={"11","7","16","3","19"};
 for(int i=0;i<5;i++){
  float y=2.004f-i*.418f;
  wall.b(0,y-.063f,-.2145f,6.272f,.016f,.021f,slate,lit);
  wall.text(time[i],-2.365f,y,-.22f,.228f,0xffb436);
  wall.text(dest[i],.03f,y,-.22f,.224f,0xffb436);
  wall.text(plat[i],2.715f,y,-.22f,.224f,0xffb436);
  wall.b(-2.368f,y+.065f,-.217f,.03f,.032f,.026f,0xffb436,lit);
  wall.b(-2.368f,y+.155f,-.217f,.03f,.032f,.026f,0xffb436,lit);
 }
}
static void boardClock(F f){
 f.b(0,0,-.092f,2.31f,2.309f,.184f,navy,metal);
 f.b(0,.083f,-.202f,2.145f,2.144f,.036f,parchment,lit);
 for(int i=0;i<60;i++){
  float a=i*.104719755f,h=i%5?.032f:.109f;
  f.b(.932f*cosf(a),1.155f+.932f*sinf(a)-h*.5f,-.236f,h,h,.032f,navy,lit);
 }
 f.b(-.3215f,1.11f,-.249f,.562f,.09f,.058f,ink,metal);
 f.b(0,1.155f,-.249f,.081f,.844f,.058f,ink,metal);
 f.b(0,1.088f,-.304f,.139f,.134f,.052f,red,metal);
}
static void station(){
 departures(room(472,133.19f,266.4f).sub(0,.587f,0));
 departures(room(472,149.14f,266.4f).sub(0,.587f,0));
 F side=room(472,153.36f,278,1);
 panelling(side,21.21f,1.166f,blueTile);
 boardClock(side.sub(0,1.526f,0));
 for(int t=-1;t<=1;t+=2){
  framed(side.sub(t*4.14f,1.636f,0),t<0?1:2);
  plaque(side.sub(t*4.14f,3.433f,0),t<0?"CITY":"SOUTH BANK",2.913f,.44f,navy,steel);
  plaque(side.sub(t*8.207f,2.145f,0),t<0?"PLATFORMS":"WAY OUT",3.956f,.71f,navy,steel);
  for(int i=0;i<3;i++)pendant(room(472,141+t*7.2f,273.88f+i*3.06f),3.017f,navy);
 }
}
// Fitted wall bays have a common carcass and different merchandising.
// All stock is within the footprint of the cornice and base units.
static void bay(F f,const char* sign,bool chem,U seed){
 U frame=chem?0xe3e8e5:walnut,paint=chem?teal:0x64351e;
 f.b(0,0,-.254f,3.033f,.686f,.508f,frame,wood);
 for(int i=-1;i<=1;i++){
  raised(f.sub(i*.986f,.038f,-.508f),.969f,.595f,frame);
  f.b(i*.986f,.466f,-.624f,.097f,.043f,.036f,brass,metal);
 }
 f.b(0,.686f,-.3095f,3.066f,.105f,.619f,paint,wood);
 f.b(0,.791f,-.047f,3.031f,3.026f,.094f,paint,wood);
 for(int i=-1;i<=1;i+=2)f.b(i*1.464f,.791f,-.298f,.103f,3.026f,.408f,frame,wood);
 constexpr U jacket[]={0x672531,0x244665,0x355540,0x913b2e,0xc2964d,0x47324b,0xb2a187};
 for(int i=0;i<5;i++){
  float y=.791f+i*.477f;
  f.b(0,y,-.319f,2.825f,.056f,.45f,frame,wood);
  int n=chem?14:22;
  for(int j=0;j<n;j++){
   U pick=hash(seed+i*31+(chem?j/4:j));
   float h=.266f+.015f*(pick%8),w=2.76f/n-.009f;
   F g=f.sub((j-(n-1)*.5f)*2.76f/n,y+.056f,-.313f);
   U c=jacket[pick%7];
   g.b(0,0,0,w,h,.329f,chem?porcelain:c,lit);
   g.b(0,.54f*h,-.173f,w*.79f,.058f,.017f,chem?c:parchment,lit);
   g.b(0,.044f,-.173f,w*.9f,.018f,.017f,chem?teal:gold,lit);
   if(chem&&i%2)g.b(0,h,0,w*.53f,.046f,.09f,c,lit);
  }
 }
 f.b(0,3.172f,-.311f,2.825f,.061f,.434f,frame,wood);
 plaque(f.sub(0,3.242f,-.094f),sign,2.771f,.556f,paint,chem?steel:brass);
 f.b(0,3.817f,-.347f,3.043f,.087f,.694f,frame,wood);
 f.b(0,3.904f,-.369f,3.049f,.046f,.737f,paint,wood);
}
static void parade(bool pharmacy){
 constexpr const char* books[]={"BIOGRAPHY","TRAVEL","POETRY","ART","CRIME","FICTION","LOCAL HISTORY","SCIENCE","GARDENS","COOKERY"};
 constexpr const char* chem[]={"SKIN CARE","BABY","DENTAL","HAIR CARE","TRAVEL","SUN CARE","BATH","FIRST AID","BEAUTY","TOILETRIES"};
 int id=pharmacy?475:473;
 float x=pharmacy?640.f:190.f,z=pharmacy?315.f:278.f;
 for(int s=-1;s<=1;s+=2){
  for(int j=-1;j<=1;j++){
   if(s<0&&j==1)continue; // Leave the stair approach open.
   int n=(s<0?1:4)+j;
   bay(room(id,x+s*8.f+j*3.087f,z-11.6f),pharmacy?chem[n]:books[n],pharmacy,n);
  }
  if(s>0&&!pharmacy)continue;
  F wall=room(id,x+s*13.36f,z,s>0?1:3);
  for(int j=-2;j<=2;j++){
   int n=(j+8+(s>0?5:0))%10;
   bay(wall.sub(j*3.11f,0,0),pharmacy?chem[n]:books[n],pharmacy,n+13);
  }
 }
}
static void generate(int count){
 (void)count;
 int base=length;
 crown();station();parade(false);parade(true);
 logline("LONDON PARADES joinery and stock=%d",length-base);
}
} // namespace Parades
