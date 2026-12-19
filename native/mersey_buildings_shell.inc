// The near and distant passes share positions, slab elevations and apertures.
// Small fittings, sash hardware and the contents are authored at close range.
static void thinElevation(F f,float r,float h,U c,int count,bool sleek=false){
 float pitch=2*r/count,b=sleek?.193f:.617f,low=sleek?.33f:.724f;
 float high=sleek?h-.264f:mn(h-.38f,2.386f);
 f.b(0,0,.151f,2*r,low,.284f,c,brick);
 f.b(0,high,.151f,2*r,h-high,.284f,c,brick);
 for(int j=0;j<=count;j++){
  float x=j*pitch-r;
  float w=j&&j<count?b:b*.5f;
  f.b(x+(j==0?w*.5f:j==count?-w*.5f:0),0,.16f,w,h,.32f,c,brick|post);
  if(j<count)f.b(x+pitch*.5f,low,.157f,pitch-b,high-low,.082f,sleek?0x638597:glass,pane);
 }
}
static void houseFace(F f,const Plot& a,float h){
 int t=a.t,n=a.n;float r=a.half(),x=r-1.256f;
 U c=a.p.clay;
 const float start=-r+.573f+.021f*(n%12),end=x-1.238f;
 int bays=t==Cottage||t==TwoBed||t==ThreeBed?1:t==Manor?3:2;
 float pitch=(end-start)/bays,prev=-r;
 for(int i=0;i<bays;i++){
  float mid=start+(i+.5f)*pitch,w=mn(3.167f,pitch*(.701f+.014f*((n+i)%7)));
  float left=mid-.5f*w;
  f.b((prev+left)*.5f,0,.16f,left-prev,h,.32f,tint(c,int(hash(i+n)%15)-7),brick|post);
  F b=f.sub(mid,0,0);
  float low=t==Cottage?.868f:t==Bungalow?.565f:.61f+.035f*(n%5);
  bool bay=!i&&t!=Cottage&&t!=Manor&&(n%3||t==Paired);
  if(a.rich)window(b,w,low,2.324f-low,h,c,a.trim,n+11*i,bay);
  else{
   b.b(0,0,.16f,w,low,.32f,c,brick);
   b.b(0,2.324f,.16f,w,h-2.324f,.32f,c,brick);
   b.b(0,low,.141f,w,2.324f-low,.062f,glass,pane);
   b.b(0,low-.09f,-.026f,w+.143f,.123f,.267f,stone);
  }
  prev=mid+.5f*w;
 }
 f.b((prev+x-.65f)*.5f,0,.16f,x-.65f-prev,h,.32f,c,brick|post);
 f.b((x+.65f+r)*.5f,0,.16f,r-.65f-x,h,.32f,c,brick|post);
 if(a.rich){
  frontDoor(f.sub(x,0,0),h,c,a.trim,n);
  dressHouse(f,t==Paired?Semi:t==Villa?Detached:t==TownHouse?Townhouse:Terrace,r,0,n,c,a.trim);
 }else{
  f.b(x,2.194f,.16f,1.3f,h-2.194f,.32f,c,brick);
  f.b(x+.571f,0,.651f,.079f,2.191f,1.175f,accent(n),wood);
  f.b(x,2.281f,-.45f,1.881f,.149f,1.082f,a.trim,wood);
 }
 if(t==Manor||t==Farmhouse){
  for(int j=-1;j<=1;j+=2)for(int i=0;i<6;i++){
   float w=i%2?.324f:.468f;
   f.b(j*(r-w*.5f),.042f+.466f*i,-.042f,w,.406f,.091f,stone);
  }
 }
 if(t==Manor){
  for(int i=-1;i<=1;i+=2){
   F col=f.sub(x+i*.94f,0,-1.341f);
   col.b(0,0,0,.325f,2.687f,.335f,stone);
   for(int j=0;j<2;j++)col.b(0,j*2.364f,0,.469f,.316f,.457f,chalk);
  }
  f.b(x,2.682f,-.861f,2.432f,.211f,1.846f,stone);
 }
}
static void wear(F f,const Plot& a){
 // Courses under the old downpipe, patched pointing and soot streaks.
 int n=a.n;float r=a.half();
 U c=a.p.clay;
 f.b(-r+.212f,0,-.137f,.115f,a.height(),.131f,iron,metal);
 f.b(0,a.height()-.24f,-.116f,2*r,.132f,.223f,iron,metal);
 for(int i=0;i<3;i++)f.b(-r+.211f,.652f+i*(a.height()-.982f)*.491f,-.101f,.174f,.071f,.261f,steel,metal);
 for(int i=0;i<5+n%7;i++){
  U k=hash(n+i);
  f.b(-r+.079f+.043f*i,0,-.009f,.044f,.278f+.012f*(k%92),.024f,tint(c,-19-int(k%23)),brick);
 }
 for(int i=0;i<5+n%9;i++){
  float x=-r+.394f+float(hash(n*7+i)%459)*.01f;
  f.b(x,.073f+.106f*(i%4),-.025f,.218f,.083f,.055f,tint(c,int(hash(i+n)%52)-33),brick);
 }
 if(n%7==2||n%11==1){
  F tag=f.sub(-r-.029f,0,3.384f,1);
  for(int j=0;j<6;j++)tag.b(.085f*(j%2),.666f+j*.119f,0,1.624f-.061f*(j%3),.13f,.068f,teal,wood);
  tag.text(n%2?"K9":"YARD",0,.85f,-.061f,.381f,n%3?cream:0xe39231,1.042f,wood);
  for(int i=0;i<9;i++){
   float h=.061f+.017f*(hash(n+i)%13);
   tag.b(-.669f+.171f*i,.672f-h,-.027f,.031f,h,.031f,teal,wood);
  }
 }
}
static void yard(F f,const Plot& a){
 int n=a.n;float r=a.half(),w=2*r-2.444f;
 F rail=f.sub(-1.222f,0,-2.284f);
 bool hedge=n%4==0;
 {PropTag wall(15);rail.b(0,0,0,w,.413f,.219f,tint(a.p.clay,-14),brick);}
 rail.b(0,.413f,0,w,.089f,.285f,stone);
 for(int j=-1;j<=1;j+=2){
  rail.b(j*(w*.5f-.162f),0,0,.324f,.776f,.33f,a.p.clay,brick);
  rail.b(j*(w*.5f-.162f),.777f,0,.399f,.087f,.406f,stone);
 }
 if(hedge){PropTag greenery(13);rail.b(0,.502f,0,w-.347f,.61f+.039f*(n%8),.547f,0x426438,leaf);}
 else{
  rail.b(0,.872f,0,w-.141f,.068f,.082f,iron,metal);
  if(a.rich)for(float x=-w*.5f+.411f;x<w*.5f-.38f;x+=n%2?.188f:.244f)
   rail.b(x,.501f,0,n%2?.033f:.147f,.442f,n%2?.037f:.059f,n%2?iron:a.trim,n%2?metal:wood);
 }
 // Vary the gate paint, enamel number and flags independently of the
 // roof and brick recipe. Use the actual street sequence for numbering.
 int address=int(f.group/100);
 U finish=hash(address*971);
 f.b(r-1.256f,-.058f,-1.312f,1.463f,.067f,2.625f,tint(0xaea696,int(finish%27)-14));
 if(a.rich){
  float edge=w*.5f-.162f;
  char number[8];sprintf(number,"%d",1+(address-70000)%147);
  rail.b(edge,.421f,-.174f,.29f,.173f,.035f,finish%4==0?ox:finish%3?navy:teal,metal);
  rail.text(number,edge,.466f,-.194f,.084f,chalk,.82f,metal);
  for(int i=0;i<4;i++)f.b(r-1.256f,.009f,-.33f-i*.65f,1.44f,.01f,.636f,tint(0xada495,int(hash(finish+i)%27)-13));
 }
 if(!a.rich)return;
 wear(f,a);
 if(a.works()){
  PropTag stage(21);
  // Independent roofers' staging leaves the full entrance path free.
  F a1=f.sub(-1.338f,0,-1.242f);
  float span=2*r-2.985f,h=a.height();
  for(int i=0;i<4;i++)for(int j=-1;j<=1;j+=2){
   float x=(i-1.5f)*span/3;
   a1.b(x,0,j*.427f,.069f,h+1.085f,.072f,steel,metal);
   a1.b(x,0,j*.427f,.187f,.064f,.174f,walnut,wood);
   a1.b(x,.597f,j*.427f,.088f,.417f,.089f,0xefab34,wood);
  }
  for(int i=1;i<=a.p.floors;i++){
   float y=i*storey;
   for(int j=-2;j<=2;j++)a1.b(0,y-.097f,j*.187f,span+.179f,.097f,.183f,tint(oak,j*6),wood);
   for(int j=0;j<2;j++)a1.b(0,y+.483f+j*.469f,-.433f,span+.148f,.059f,.071f,steel,metal);
  }
  for(int j=-1;j<=1;j+=2)a1.b(-1.013f+j*.242f,0,-.485f,.05f,h+.722f,.052f,steel,metal);
  for(int i=1;i*.302f<h+.721f;i++)a1.b(-1.013f,i*.302f,-.482f,.523f,.037f,.048f,steel,metal);
  for(int i=0;i<6;i++)a1.b(.59f,h+i*.047f,0,.69f,.047f,.462f,tint(slate,i%2*8));
  a1.b(1.354f,h,0,.547f,.291f,.391f,red,metal);
 }else{
  refuse(f.sub(-r+.724f,0,-1.457f),true,n%2?0x345342:slate);
  if(n%3)pot(f.sub(r-2.576f,0,-1.331f),.407f,0xb76146,n|1);
 }
 if(a.shortYard){
  // Short paved return against a public passage. Plant the two ends
  // of the low wall rather than fencing across a neighbour's doorway.
  F court=f.sub(0,0,11.09f);
  court.b(0,-.09f,0,2*r,.092f,1.18f,0xac9e89);
  court.b(0,0,.58f,2*r-.14f,.694f,.174f,a.p.clay,brick);
  court.b(0,.694f,.58f,2*r-.07f,.083f,.227f,stone);
  for(int s=-1;s<=1;s+=2)pot(court.sub(s*(r-.53f),0,0),.54f,0x995134,n+s);
  return;
 }
 F back=f.sub(0,0,12.35f);
 for(int side=-1;side<=1;side+=2){
  PropTag fencing(14);F fence=back.sub(side*(r-.11f),0,0);
  for(int j=-1;j<=1;j++)fence.b(0,0,j*1.743f,.139f,1.481f,.139f,walnut,wood);
  for(int j=0;j<4;j++)fence.b(0,.093f+.337f*j,0,.064f,.323f,3.529f,tint(oak,-18+j*4),wood);
 }
 back.b(0,0,1.771f,2*r-.163f,.88f,.124f,0x875f45,wood);
 if(n%3==0){
  for(int j=-1;j<=1;j+=2)back.b(j*2.109f,0,0,.066f,1.846f,.064f,steel,metal);
  back.b(0,1.817f,0,4.226f,.027f,.031f,iron,metal);
  for(int j=-2;j<=2;j++)back.b(j*.668f,.942f,0,.574f,.881f,.029f,accent(n+j),wood);
 }else{
  bench(back.sub(-r+1.887f,0,.694f,2));
  for(int j=0;j<3;j++)pot(back.sub(r-.768f,0,-.726f+j*.781f),.565f,0x945536,n+j);
 }
}
static void storeFace(F f,const Plot& a,float h){
 int t=a.t;float r=a.half();U c=a.p.clay,band=a.p.band;
 if(a.rich&&(t==Local||t==Greggs||t==Tesco||t==Chips)){
  shopfront(f,t==Local?Pub:t==Greggs?Bakery:t==Tesco?Market:Chippy,r,h,c);return;
 }
 bool civic=a.tower()||t==Pier||t==Terminal;
 U edge=t==Bistro?brass:t==Shell?red:chalk;
 float top=t==Terminal&&a.rich?3.61f:h;
 for(int j=-1;j<=1;j+=2){
  float w=r-1.821f,x=j*(1.286f+w*.5f);
  f.b(j*(r-.2675f),0,.16f,.535f,h,.32f,c,brick|post);
  f.b(j*1.131f,0,.16f,.31f,h,.32f,c,brick|post);
  f.b(x,0,.16f,w,.462f,.32f,band,wood);
  f.b(x,.462f,.155f,w,2.168f,.084f,glass,pane);
  f.b(x,2.63f,.16f,w,top-2.63f,.32f,c,brick);
  f.b(x,.385f,-.05f,w,.104f,.237f,edge,metal);
  if(a.rich){
   for(int i=-1;i<=1;i++)f.b(x+i*w*.25f,.461f,.089f,.053f,2.172f,.147f,band,metal);
   f.b(x,2.123f,.083f,w,.061f,.139f,band,metal);
   f.b(j*1.131f,0,-.044f,.319f,2.715f,.147f,band,metal);
   f.b(j*1.131f,0,-.101f,.417f,.344f,.192f,edge,metal);
   f.b(j*.921f,0,.566f,.042f,2.274f,1.008f,glass,pane);
   f.b(j*.901f,0,1.051f,.075f,2.274f,.072f,steel,metal);
   f.b(j*.817f,.779f,.947f,.062f,.619f,.073f,brass,metal);
   if(t==TeaRoom||t==Bistro||t==Corner)shade(f.sub(x,0,0),w,band);
  }
 }
 f.b(0,2.63f,.16f,1.952f,top-2.63f,.32f,c,brick);
 f.b(0,2.232f,.138f,1.952f,.401f,.085f,glass,pane);
 f.b(0,2.193f,.077f,1.952f,.078f,.167f,band,metal);
 f.b(0,2.639f,-.049f,2*r,.841f,.479f,band,metal);
 f.b(0,3.461f,-.09f,2*r,.113f,.582f,edge,metal);
 if(a.rich)f.text(a.p.title,0,2.856f,-.316f,.434f,t==Shell?red:edge,1.378f);
 if(civic){
  f.b(0,2.442f,-.81f,4.434f,.158f,1.616f,band,metal);
  f.b(0,2.393f,-1.591f,4.337f,.079f,.068f,edge,lamp);
 }
 if(a.tower()){
  for(int j=-1;j<=1;j+=2){
   f.b(j*(r-.241f),0,-.189f,.457f,h,.458f,t==Tower?0xa76a51:steel,metal);
   f.b(j*1.199f,0,-.844f,.213f,2.447f,.262f,t==Sky?brass:steel,metal);
   f.b(j*1.199f,0,-.844f,.336f,.517f,.384f,iron);
  }
  f.b(0,2.639f,-.265f,r*.814f,.083f,.12f,brass,metal);
 }
 if(t==Currys){
  for(int k=-5;k<=5;k++){
   f.b(k*1.081f,3.788f,-.083f,.884f,.946f,.192f,iron,metal);
   f.b(k*1.081f,3.864f,-.174f,.742f,.787f,.106f,0x596c76,pane);
  }
 }
 if(a.rich&&t==Terminal){
  // Glazed gate hall above the entrance, canopy trusses and kerb markers.
  f.b(0,3.609f,.097f,2*r-.316f,1.502f,.126f,0x3b647d,pane);
  for(int k=-5;k<=5;k++){
   f.b(k*(r-.226f)*.2f,3.531f,-.136f,.11f,1.448f,.202f,steel,metal);
   f.b(k*(r-.226f)*.2f,4.826f,-.716f,.123f,.147f,1.57f,steel,metal);
  }
  f.b(0,4.965f,-.712f,2*r,.156f,1.62f,steel,metal);
  f.b(0,4.883f,-1.523f,2*r,.134f,.087f,cream,lamp);
  for(int j=-1;j<=1;j+=2){
   for(int i=0;i<3;i++){
    float x=j*(2.41f+i*1.524f);
    f.b(x,0,-1.163f,.192f,.841f,.185f,steel,metal);
    f.b(x,.673f,-1.163f,.199f,.103f,.194f,0xf3c340,metal);
   }
   f.b(j*4.136f,1.348f,-.237f,2.702f,.533f,.083f,band,metal);
   f.text(j>0?"GATES":"CHECK IN",j*4.136f,1.491f,-.303f,.23f,chalk,1.169f);
  }
 }
 if(t==Pier){
  for(int j=-1;j<=1;j+=2){
   F blade=f.sub(j*(r-.428f),0,-.217f);
   blade.b(0,0,0,.614f,5.794f,.382f,band,metal);
   blade.b(0,.373f,-.221f,.171f,5.181f,.133f,0xffc55c,lit);
   if(a.rich)for(int i=0;i<12;i++)blade.b(0,.584f+i*.391f,-.329f,.207f,.217f,.127f,cream,lamp);
  }
  f.b(0,3.625f,-.191f,8.522f,.821f,.517f,navy,metal);
  if(a.rich)f.text("AMUSEMENTS",0,3.827f,-.481f,.407f,0xffc65a,1.324f);
 }
}
static void bayDoors(F f,const Plot& a,float h){
 bool twin=a.t==Garage||a.t==Fire;
 float r=a.half(),w=twin?4.414f:5.862f,open=mn(h-1.138f,4.258f);
 U c=a.p.clay,band=a.p.band;
 float prev=-r;
 for(int j=0;j<(twin?2:1);j++){
  float x=twin?(j?3.2f:-3.2f):0,end=x-.5f*w;
  f.b((prev+end)*.5f,0,.16f,end-prev,h,.32f,c,brick|post);
  f.b(x,open,.16f,w,h-open,.32f,c,brick);
  for(int k=-1;k<=1;k+=2)f.b(x+k*w*.5f,0,-.061f,.154f,open,.162f,band,metal);
  f.b(x,open-.11f,-.116f,w+.264f,.287f,.394f,band,metal);
  if(a.rich)for(int k=0;k<5;k++)f.b(x,open-.046f+.063f*k,-.319f,w+.264f,.027f,.037f,steel,metal);
  prev=x+.5f*w;
 }
 f.b((r+prev)*.5f,0,.16f,r-prev,h,.32f,c,brick|post);
 f.b(0,h-1.007f,-.056f,2*r,.931f,.333f,band,metal);
 if(a.rich&&a.t!=Barn)f.text(a.p.title,0,h-.754f,-.249f,.465f,chalk,1.478f);
 if(a.rich&&(a.t==Factory||a.t==Warehouse)){
  for(int j=-1;j<=1;j+=2){
   F panel=f.sub(j*4.754f,0,-.062f);
   panel.b(0,2.569f,0,2.626f,1.632f,.154f,iron,metal);
   panel.b(0,2.669f,-.089f,2.46f,1.433f,.044f,0x7892a0,pane);
   for(int k=-1;k<=1;k++)panel.b(k*.603f,2.633f,-.129f,.053f,1.513f,.051f,steel,metal);
   panel.b(0,3.416f,-.131f,2.467f,.053f,.054f,steel,metal);
   panel.b(0,2.514f,-.071f,2.817f,.086f,.287f,stone);
   panel.b(0,4.454f,-.131f,.616f,.143f,.236f,cream,lamp);
   panel.b(j*1.368f,0,-.052f,.158f,4.98f,.249f,iron,metal);
   for(int i=0;i<6;i++)panel.b(-j*1.487f,.259f*i,-.145f,.263f,.259f,.294f,i%2?iron:0xffc53a,metal);
   if(a.t==Factory){
    panel.b(0,.366f,-.105f,1.846f,1.282f,.254f,slate,metal);
    for(int i=0;i<7;i++)panel.b(0,.458f+.169f*i,-.24f,1.597f,.069f,.093f,steel,metal);
   }else{
    panel.b(0,.631f,-.029f,1.272f,1.266f,.117f,band,metal);
    panel.text("09",0,.862f,-.123f,.713f,cream,1.023f);
   }
  }
 }
 if(a.t==Barn)for(int j=-1;j<=1;j+=2){
  f.b(j*4.409f,0,-.237f,2.782f,open,.134f,walnut,wood);
  for(int k=-4;k<=4;k++)f.b(j*4.409f+.294f*k,0,-.317f,.056f,open,.033f,tint(walnut,11),wood);
  for(int k=0;k<3;k++)f.b(j*5.587f,.292f+k*1.419f,-.396f,.386f,.073f,.083f,iron,metal);
  f.b(j*5.911f,0,-.111f,.239f,h,.248f,oak,wood);
  for(int k=0;k<3;k++)f.b(j*4.409f,.271f+k*1.481f,-.337f,2.738f,.149f,.091f,oak,wood);
 }
}
static void upperFace(F f,const Plot& a,int level,float h){
 int n=a.n+level*17,t=a.t;float r=a.half();
 U c=tint(a.p.clay,int(hash(n)%17)-8);
 if(a.tower()){officeFace(f,a,r,h,level,true);return;}
 if(t==Council||t==DelBoy||t==Apartments){residences(f,a,level,h,c);return;}
 if(t==Hospital){
  courses(f,r,h,c,4,2.387f,.752f,2.618f,chalk,true,true);
  f.b(0,h-.111f,-.055f,2*r,.173f,.237f,stone);
  for(int j=-1;j<=1;j+=2)f.b(j*r*.5f,-.18f,-.077f,.402f,h+.18f,.221f,stone);
  return;
 }
 bool oriel=(t==Paired||t==Villa||t==Local||t==TeaRoom||t==Hotel||t==Bistro)&&a.n%4!=0;
 if(a.rich&&oriel)orielStorey(f,a,h,c,n);
 else if(a.rich)upstairs(f,r,h,c,t==Lofts?iron:a.trim,n);
 else thinElevation(f,r,h,c,2);
 if(a.house()&&a.rich)dressHouse(f,t==TownHouse||t==Manor?Townhouse:t==Villa?Detached:t==Paired?Semi:Terrace,r,level,n,c,a.trim);
 if(t==Lofts)for(int j=-2;j<=2;j++){
  float x=j*(r*.5f-.051f);
  f.b(x,-.18f,-.123f,.183f,storey,.264f,iron,metal);
  f.b(x,h-.33f,-.156f,.388f,.26f,.302f,iron,metal);
 }
 if(t==Hotel||t==Practice||t==Police||t==Fire||t==School){
  for(int j=-1;j<=1;j+=2)f.b(j*(r-.184f),-.18f,-.017f,.366f,storey,.163f,t==School?0xb9784f:pointing(a));
  f.b(0,h-.177f,-.124f,2*r,.193f,.272f,pointing(a));
 }
}
static void envelope(F f,const Plot& a,int level,float h){
 int t=a.t;float r=a.half();U c=a.p.clay;
 if(level)upperFace(f,a,level,h);
 else if(a.house())houseFace(f,a,h);
 else if(a.shed())bayDoors(f,a,h);
 else if(t==Church)churchDoor(f,a,h);
 else if(courtEntry(t))entrance(f,a,h);
 else{
  storeFace(f,a,h);
  if(t>=Corner&&t<=Agent)finishShop(f,a);
 }
 yardFace(f.sub(0,0,depth,2),a,level,h);
 for(int j=-1;j<=1;j+=2){
  F side=f.sub(j*r,0,5.25f,j<0?1:3);
  if(t==Church)lancets(side,h,c,a.rich);
  else if(a.tower())officeFace(side,a,4.93f,h,level,false);
  else if(t==Hospital||t==Terminal||t==Hotel||t==School||t==Lofts||t==Warehouse||t==Factory){
   bool mill=t==Warehouse||t==Factory;
   laneLights(side,4.93f,h,c,t==Lofts||mill?iron:a.trim,3,mill?2.062f:1.54f,a.n+level,mill||t==Terminal);
  }else if(t==Apartments||t==Council||t==DelBoy){
   laneLights(side,4.93f,h,c,iron,2,t==DelBoy?1.054f:1.439f,a.n+level);
   side.b(-3.749f*j,-.18f,-.018f,.681f,h+.18f,.077f,t==DelBoy?0x914534:tint(c,-33),brick);
  }else ginnel(side,a,j,level,h,c);
  if(a.shed())for(int k=-1;k<=1;k++)side.b(k*3.949f,0,.019f,.217f,h,.159f,tint(c,-33),brick);
 }
}
static void skyline(F f,const Plot& a){
 float r=a.half();int t=a.t,n=a.n;
 if(a.pitched()){
  if(a.rich)periodRoof(f,a);
  else{
   slope(f,0,0,5.25f,r*2+.147f,2.265f,11.051f,2*r,.369f,n%3?slate:0x88523d);
   if(a.house())f.b(r-1.254f,1.987f,5.25f,.768f,1.296f,.617f,a.p.clay,brick);
  }
 }else{
  if(t==Garage||t==Warehouse||t==Factory||t==Terminal||t==Currys)ridgeHall(f,a);
  else if(t==Shell||t==Tesco){
   slope(f,0,0,5.25f,r*2,1.443f,10.91f,2*r-3.273f,.271f,slate);
   f.b(0,1.441f,5.25f,2*r-3.215f,.146f,.335f,0x8c503d,brick);
   if(t==Tesco){
    steppedFront(f,4.89f,a.p.clay,stone,3);
    for(int j=-1;j<=1;j+=2)f.b(j*(r-.245f),-.171f,-.143f,.461f,.956f,.422f,a.p.clay,brick);
   }
  }else if(a.rich)modernRoof(f,r,Office);
  else f.b(0,0,5.25f,r*2,.387f,10.499f,steel,metal);
  if(a.tower())pinnacle(f,a);
  if(t==DelBoy||t==Apartments||t==Hospital){
   bool old=t==DelBoy;
   F head=f.sub(old?-r+1.543f:1.686f,0,old?2.736f:5.386f);
   float w=old?2.831f:4.804f,h=old?3.541f:2.282f;
   head.b(0,0,0,w,h,4.773f,old?0x914534:a.p.band,old?brick:metal);
   head.b(0,h,0,w+.216f,.207f,4.918f,stone);
   for(int k=0;k<5;k++)head.b(0,h-.943f+.138f*k,-2.409f,w-.824f,.077f,.089f,steel,metal);
   if(old){
    head.b(0,h+.189f,0,.117f,3.822f,.117f,steel,metal);
    head.b(0,h+4.011f,0,.167f,.187f,.167f,red,lamp);
    for(int k=0;k<4;k++)head.b(0,h+.366f+.714f*k,0,1.18f,.087f,.072f,steel,metal);
   }else if(t==Apartments){
    f.b(0,.58f,.685f,2*r-.631f,.081f,.113f,iron,metal);
    f.b(0,1.166f,.685f,2*r-.631f,.081f,.113f,iron,metal);
    for(int k=-4;k<=4;k++)f.b(k*(r-.394f)*.25f,0,.685f,.073f,1.224f,.079f,iron,metal);
   }else steppedFront(f,5.224f,a.p.clay,stone,3);
  }
  if(t==Pier){
   steppedFront(f,8.271f,a.p.clay,0xf2d291,3);
   for(int j=-1;j<=1;j+=2){
    F turret=f.sub(j*(r-.967f),0,.618f);
    turret.b(0,0,0,1.66f,1.452f,1.801f,a.p.band,metal);
    turret.b(0,1.455f,0,1.896f,.182f,1.902f,cream);
    slope(turret,0,1.637f,0,1.976f,1.617f,2.17f,.265f,.31f,teal,metal);
    turret.b(0,3.254f,0,.096f,.964f,.096f,brass,metal);
    turret.b(j*.252f,3.869f,0,.503f,.328f,.046f,red,wood);
   }
  }
  if(t==Factory)for(int i=0;i<2;i++){
   float h=8.432f+i*3.036f;
   F stack=f.sub(3.347f+i*1.481f,0,8.376f);
   slope(stack,0,0,0,1.192f,h,1.192f,.769f,.769f,0x86402f,brick);
   for(int j=0;j<3;j++)stack.b(0,h-1.796f+j*.634f,0,.912f,.234f,.912f,j==2?ink:stone,brick);
   stack.b(0,h,0,.96f,.206f,.961f,iron,metal);
  }
 }
 if(t==Church)clockTower(f.sub(0,0,2.26f));
 if(t==Rail){
  F clock=f.sub(0,0,.913f);
  clock.b(0,0,0,2.581f,2.481f,1.887f,a.p.clay,brick);
  clock.b(0,.17f,-.993f,2.073f,2.072f,.161f,iron,metal);
  clock.b(0,.296f,-1.088f,1.826f,1.826f,.052f,cream,lit);
  for(int k=0;k<12;k++){
   float u=k*.523599f;
   clock.b(.797f*sinf(u),1.153f+.798f*cosf(u),-1.136f,.068f,.091f,.053f,iron,metal);
  }
  clock.b(0,1.192f,-1.137f,.064f,.736f,.049f,iron,metal);
  clock.b(.226f,1.192f,-1.137f,.476f,.066f,.049f,iron,metal);
  slope(clock,0,2.481f,0,2.896f,1.234f,2.26f,.196f,.199f,teal,metal);
 }
}
