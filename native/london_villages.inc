// Inside HighStreet. The surveyed head of each lane is on an original
// London road edge. +Z in the local frame points INTO its residential loop.
// The approach, public space and all rear gardens must still fit after
// Yards and Outskirts have issued their plots.
namespace LondonVillages {
namespace K=MerseyKit;
struct Place {
 const char* name;int x,z,turn,approach,half,depth;
 bool drive;int anchor,other;
};
constexpr Place places[]={
 {"ALDER CROSS",1906,2959,2,27,36,62,true,K::Corner,K::Chips},
 {"BRIAR COURT",1796,2661,2,34,22,96,false,K::TeaRoom,K::Charity},
 {"FURZE WALK",1973,2229,2,26,24,48,false,K::Greggs,K::Cottage},
 {"BARNETT END",2116,2003,1,34,22,96,true,K::Local,K::Agent},
 {"GROVE GREEN",2760,1936,0,27,36,78,true,K::Bistro,K::Corner},
 {"FERRY YARD",2996,1553,1,64,36,48,false,K::Chips,K::TownHouse},
 {"MILL SQUARE",-1816,2941,3,52,36,78,true,K::Local,K::Greggs},
 {"LOMBARD WALK",-2652,2066,0,19,30,48,false,K::Corner,K::Charity},
 {"LIME MARKET",-2828,1547,2,20,36,96,true,K::Tesco,K::Agent},
 {"VALE GREEN",-2302,1799,0,31,36,62,true,K::Practice,K::Bistro},
 {"ASH PLACE",-3182,1654,3,28,30,62,false,K::TeaRoom,K::ThreeBed},
 {"OXLEY FOLD",2761,-2635,0,25,24,96,false,K::Charity,K::Bistro},
 {"BIRCH CROSS",2653,-2242,1,24,36,62,true,K::Greggs,K::Local},
 {"CEDAR YARD",3422,-2175,3,22,22,62,false,K::Corner,K::Cottage},
 {"HOLLY END",-3570,-2142,1,19,24,48,false,K::Chips,K::TwoBed},
 {"HEATH MARKET",-2242,-2661,0,23,36,62,true,K::Bistro,K::Charity},
 {"CHALK COURT",-2073,-2973,0,29,36,48,false,K::Practice,K::TeaRoom},
 {"HILL WALK",-1458,-3035,2,29,24,62,false,K::Agent,K::Greggs},
 {"ELDER GREEN",-568,-3027,2,72,36,62,false,K::Local,K::ThreeBed},
 {"WEST MEWS",-3252,-427,1,38,22,48,false,K::Bistro,K::TownHouse},
 {"THORN YARD",-3215,-1664,1,27,24,62,false,K::TeaRoom,K::Corner}
};
constexpr int count=sizeof(places)/sizeof(*places);
struct View {const char* name;V eye,aim;};
static View views[count];
static int centres,plots,homes,shops;
static F entry(const Place& p){
 return F{{p.x+.5f,0,p.z+.5f},1,0,0,0}.sub(0,0,0,p.turn);
}
// A four-sided village clock. Coursed stone, gilded hands and minute
// markers, a leaded cap and a small weather vane above the finial.
static void clockTower(F f,U colour){
 for(int i=0;i<3;i++)f.b(0,.151f*i,0,2.94f-i*.39f,.151f,2.94f-i*.39f,stone,brick);
 for(int i=0;i<12;i++)f.b(0,.453f+i*.31f,0,1.51f,.31f,1.51f,tint(0x98503a,(i%3)*6),brick);
 f.b(0,4.173f,0,2.14f,.235f,2.14f,stone,brick);
 f.b(0,4.408f,0,1.94f,1.94f,1.94f,colour,metal);
 for(int face=0;face<4;face++){
  F dial=f.sub(0,5.378f,0,face).sub(0,0,-.97f);
  for(int i=-8;i<=8;i++){
   float r=__builtin_sqrtf(.85f*.85f-i*i*.01f);
   dial.b(0,i*.1f-.05f,-.029f,2*r,.101f,.07f,cream,lit);
  }
  for(int i=0;i<12;i++){
   float t=i*.5235988f;
   dial.b(.724f*sinf(t),.724f*cosf(t)-.055f,-.077f,.064f,.11f,.031f,iron,metal);
  }
  dial.b(-.235f,-.042f,-.113f,.55f,.084f,.05f,iron,metal);
  dial.b(0,0,-.113f,.068f,.643f,.048f,iron,metal);
  dial.b(0,-.063f,-.146f,.129f,.129f,.03f,brass,metal);
 }
 for(int i=0;i<12;i++)f.b(0,6.348f+i*.128f,0,2.43f-i*.194f,.13f,2.43f-i*.194f,slate,metal);
 f.b(0,7.883f,0,.079f,1.036f,.079f,brass,metal);
 f.b(0,8.455f,0,1.13f,.066f,.055f,brass,metal);
 f.b(.413f,8.344f,0,.276f,.265f,.064f,brass,metal);
}
static void produce(F f,int n){
 U cloth=n&1?0x396755:0x963f31;
 for(int side=-1;side<=1;side+=2){
  for(int end=-1;end<=1;end+=2)f.b(1.63f*side,0,.74f*end,.09f,2.35f,.09f,oak,wood);
  f.b(0,2.284f,.74f*side,3.38f,.097f,.1f,walnut,wood);
 }
 for(int i=-5;i<=5;i++){
  f.b(.328f*i,2.376f,0,.328f,.114f,2.09f,i%2?cream:cloth,wood);
  f.b(.328f*i,2.199f,-1.013f,.328f,.177f,.064f,i%2?cream:cloth,wood);
 }
 f.b(0,0,0,3.18f,.83f,1.36f,cloth,wood);
 f.b(0,.83f,0,3.31f,.099f,1.46f,oak,wood);
 for(int i=-1;i<=1;i++){
  F tray=f.sub(i*1.039f,.929f,0);
  tray.b(0,0,0,.94f,.12f,1.17f,walnut,wood);
  for(int j=-2;j<=2;j++)for(int k=-2;k<=2;k++){
   U skin=i<0?0x9ab148:i?0xd57832:0xa73224;
   tray.b(.17f*j,.116f,.207f*k,.162f,.16f,.178f,tint(skin,int(hash(k+j*13+n)%31)-15),leaf);
  }
 }
}
// An open iron bandstand with an approach on each side. The raised
// boards, corner castings and roof are physical parts of this pavilion.
static void bandstand(F f,U colour){
 for(int i=0;i<3;i++){
  float w=7.8f-.64f*i;
  f.b(0,.142f*i,0,w,.142f,w,i<2?stone:oak,i<2?brick:wood);
 }
 for(int i=0;i<4;i++){
  F wall=f.sub(0,.426f,0,i);
  wall.b(2.94f,0,2.94f,.19f,3.41f,.19f,colour,metal);
  wall.b(2.94f,0,2.94f,.34f,.541f,.34f,iron,metal);
  for(int k=0;k<3;k++)wall.b(2.94f,2.96f+k*.143f,2.94f,.29f+.119f*k,.143f,.29f+.119f*k,brass,metal);
  wall.b(0,3.35f,2.94f,6.19f,.226f,.26f,colour,metal);
  for(int side=-1;side<=1;side+=2){
   for(int j=0;j<9;j++){
    wall.b(side*(1.17f+.194f*j),0,2.94f,.054f,.984f,.054f,colour,metal);
    wall.b(side*(1.17f+.194f*j),.653f,2.94f,.094f,.092f,.094f,brass,metal);
   }
   wall.b(side*2,.946f,2.94f,1.84f,.087f,.09f,walnut,wood);
  }
  for(int j=-11;j<=11;j++)wall.b(j*.281f,3.067f,2.99f,.178f,.308f,.119f,j%2?colour:cream,metal);
 }
 for(int j=0;j<17;j++){
  float w=7.17f-.382f*j;
  f.b(0,3.997f+.121f*j,0,w,.123f,w,tint(colour,2*(j%4)),metal);
 }
 f.b(0,6.05f,0,.114f,1.102f,.114f,brass,metal);
 f.b(0,7.106f,0,.266f,.277f,.266f,brass,metal);
}
// Each run is wholly within a surveyed square or the grass between two
// existing door paths. It borrows that strip's fixture, preserving all
// building and street owner numbers.
static void boundary(F f,float span,U seed,bool leafy){
 U c=(seed%3==0)?0x9c624b:(seed%3==1)?0x98523c:0xab8661;
 f.b(0,0,0,span,.326f,.39f,c,brick);
 f.b(0,.326f,0,span+.045f,.081f,.459f,stone);
 for(int s=-1;s<=1;s+=2){
  F pier=f.sub(s*(span*.5f-.222f),0,0);
  pier.b(0,0,0,.45f,.851f,.47f,c,brick);
  pier.b(0,.851f,0,.538f,.083f,.535f,cream);
 }
 if(leafy){
  int n=int(span/.544f);
  float w=(span-.881f)/n;
  for(int i=0;i<n;i++){
   U v=hash(seed+i*83);
   float h=.477f+.038f*(v%6);
   F a=f.sub((i+.5f-n*.5f)*w,.404f,0);
   a.b(0,0,0,w+.004f,h,.593f,tint(0x416434,int(v%23)-10),leaf);
   a.b(.037f,h-.02f,.048f,w*.811f,.121f,.388f,tint(0x598040,int(v%17)),leaf);
   if(!(i%3))a.b(-.117f,h-.091f,-.31f,.128f,.145f,.096f,v%2?0xe9c08a:0xda7174,leaf);
  }
 }else{
  f.b(0,.738f,0,span-.412f,.055f,.086f,iron,metal);
  int n=int((span-.96f)/.21f);
  for(int j=0;j<n;j++){
   F bar=f.sub((j+.5f-n*.5f)*(span-.96f)/n,.401f,0);
   bar.b(0,0,0,.037f,.444f,.037f,iron,metal);
   bar.b(0,.417f,0,.061f,.078f,.061f,iron,metal);
  }
 }
}
static void lime(F f,U seed){
 // High lifted crowns leave a long view beneath the trees.
 U bark=seed%2?0x635144:0x726049;
 U greens[]={0x66883d,0x527038,0x557f46,0x7f9036,0x496e38};
 U c=greens[seed%5];
 float top=3.74f+.164f*(seed%6);
 f.b(0,0,0,1.33f,.067f,1.325f,iron,metal);
 for(int j=-4;j<=4;j++)f.b(j*.132f,.061f,0,.042f,.015f,1.282f,steel,metal);
 f.b(0,.07f,0,.431f,top,.401f,bark,wood);
 for(int j=0;j<4;j++){
  F arm=f.sub(0,top-1.57f+.132f*j,0,j);
  arm.b(.612f,0,0,1.191f,.232f,.268f,bark,wood);
  arm.b(1.11f,.17f,0,.227f,1.262f,.248f,bark,wood);
  arm.b(1.212f,1.126f,0,1.411f,1.754f,2.041f,tint(c,4*j-16),leaf);
  arm.b(1.431f,1.667f,.186f,1.435f,1.03f,2.104f,tint(c,4*j-12),leaf);
  arm.b(.979f,2.744f,0,1.483f,.871f,1.758f,tint(c,3*j+3),leaf);
  arm.b(1.134f,2.903f,.61f,.853f,.483f,1.668f,tint(c,6*j),leaf);
 }
 f.b(0,top,0,2.455f,2.697f,2.491f,tint(c,14),leaf);
 f.b(-.143f,top+2.689f,.092f,1.489f,.529f,1.694f,tint(c,22),leaf);
}
static void sunshade(F f,U cloth){
 // Timber parasol behind the two chairs; striped square canopy and valance.
 f.b(0,0,0,.431f,.078f,.431f,slate,metal);
 f.b(0,.077f,0,.074f,2.922f,.074f,oak,wood);
 for(int i=0;i<6;i++){
  float width=2.761f-i*.414f;
  for(int j=-3;j<=3;j++)
   f.b(width*j/7,2.24f+i*.104f,0,width/7+.003f,.109f,width,j%2?cream:cloth,wood);
 }
 for(int s=-1;s<=1;s+=2)for(int j=-3;j<=3;j++)
  f.b(.395f*j,2.057f,s*1.349f,.394f,.184f,.065f,j%2?cream:cloth,wood);
 f.b(0,2.858f,0,.135f,.133f,.135f,brass,metal);
}
static void waterGarden(F f){
 // Chalk Court's stepped stone basin and copper cascade.
 for(int j=0;j<3;j++){
  float w=3.821f-.206f*j;
  f.b(0,j*.117f,0,w,.119f,w,j==1?0xad9c81:stone);
 }
 f.b(0,.352f,0,3.234f,.134f,3.234f,0x418698,pane);
 for(int j=0;j<4;j++){
  F a=f.sub(0,0,0,j);
  a.b(1.652f,.339f,.102f,.206f,.245f,3.305f,stone);
  a.b(1.652f,.581f,.102f,.254f,.071f,3.324f,cream);
  for(int k=0;k<3;k++){
   float rise=1.039f+.525f*k,w=.93f-.279f*k;
   a.b(w,.485f+.525f*k,.052f,.057f,rise-.482f-.525f*k,.143f,0x94c8ce,pane);
  }
 }
 f.b(0,.479f,0,.529f,1.826f,.519f,0x487264,metal);
 for(int k=0;k<3;k++){
  float w=1.879f-.556f*k;
  f.b(0,.931f+k*.525f,0,w,.094f,w,0x49796a,metal);
  f.b(0,1.021f+k*.525f,0,w-.14f,.02f,w-.14f,0x6898a3,pane);
 }
 f.b(0,2.29f,0,.317f,.274f,.312f,brass,metal);
}
static void squareEdges(F f,const Place& p,int id,int hand){
 // Leave the middle of the rear edge open towards the playing fields
 // and breaks in the wall for the two cross paths.
 int n=p.half>=30?3:2;
 float step=(p.half-3.51f)/n;
 for(int s=-1;s<=1;s+=2){
  U seed=hash(412*id+s);
  for(int i=0;i<n;i++){
   float x=s*(2.523f+step*(i+.5f));
   boundary(f.sub(x,0,6.413f),step-1.187f,seed+i,(id+i)%3!=0);
  }
  // Towers, stalls, arbour and playground all fit between these two
  // rows of trees. The roadway is clear to x = +/-8.75 m.
  lime(f.sub(s*9.77f,0,4.926f),seed);
  Courts::bench(f.sub(s*9.771f,0,3.407f),id%2?teal:oak);
  if(s==hand&&id%4==0){
   for(int end=-1;end<=1;end+=2){
    F border=f.sub(s*13,0,3.369f*end);
    Courts::bench(border.sub(0,0,0,end<0?2:0),id==16?teal:oak);
    for(int q=-1;q<=1;q+=2)Courts::bed(border.sub(q*1.962f,0,0),seed+q+end);
   }
  }
  if(p.half>=30){
   lime(f.sub(s*18.319f,0,-4.108f),seed+50);
   boundary(f.sub(s*18.44f,0,.627f,1),3.79f,seed+1,id%3!=0);
   Courts::bench(f.sub(s*17.411f,0,.625f,s>0?1:3),oak);
   if(s==hand&&p.half>=36){
    for(int end=-1;end<=1;end+=2){
     lime(f.sub(30.26f*s,0,end*3.509f),seed+end*3);
     Greens::planter(f.sub(21.67f*s,0,end*2.162f,1),seed+end,false);
    }

   }
  }
  if(p.half>=24){
   F bed=f.sub(s*(p.half-3.f),0,-3.49f);
   Greens::planter(bed,seed,false);
   Courts::bench(bed.sub(0,0,-.93f,2),oak);
  }
  if(id%4!=1)lantern(f.sub(s*9.511f,0,-4.149f));
  else Courts::bed(f.sub(s*9.921f,0,-4.131f),seed);
 }
}
// Between two paths, place a short front boundary and a return of
// clipped hedge. The path, not the plot centre, determines the opening.
static void grassBorder(F lawn,float half,float door,bool house,float width,int id){
 float clear=house?1.092f:1.816f;
 for(int s=-1;s<=1;s+=2){
  float begin=door+s*clear,end=s*(half-.229f),span=s*(end-begin);
  if(span<1.7f)continue;
  float c=(begin+end)*.5f;
  boundary(lawn.sub(c,0,.765f-width*.5f),span,id+s,true);
  if(width>10&&span>3.2f){
   F garden=lawn.sub(c,0,2.463f-width*.5f);
   if(id%3==0)Greens::planter(garden,id,false);
   else if(id%3==1)Courts::bench(garden,teal);
   else lime(garden,id);
  }
 }
}


static void square(F a,const Place& p,int index){
 // The entrance lane opens onto a paved turning square. Occupy its
 // flanks, never the centre of the turning head or the route to it.

 F f=a.sub(0,.174f,p.depth-7.f);
 f.b(0,-.217f,0,2*p.half-2.f,.214f,13.9f,0xb2a697);
 f.b(0,-.198f,0,17.5f,.199f,11.85f,p.drive?0x706964:0xbcae98,p.drive?2:0);
 int hand=index%2?1:-1;
 squareEdges(f,p,index,hand);
 F focus=f.sub(hand*13,0,0).item();
 if(index%4==0){
  if(index==16)waterGarden(focus);
  else clockTower(focus,index%8?0x455478:teal);
 }
 if(index%4==1){
  Greens::arbour(focus.sub(0,0,2),index);
  Greens::chess(focus.sub(0,0,-1.37f),index);
  Greens::exchange(focus.sub(2.3f,0,1),index);
 }
 if(index%4==2){
  produce(focus.sub(0,0,2),index);
  produce(focus.sub(0,0,-2),index+1);
 }
 if(index%4==3){
  Courts::tree(focus,index);
  Courts::bench(focus.sub(0,0,-1.61f),oak);
  Courts::bed(focus.sub(0,0,2.2f),index);
 }
 F opposite=f.sub(-13*hand,0,0).item();
 if(index%3==0)Courts::cycles(opposite.sub(0,0,2.9f));
 else if(index%3==1)produce(opposite.sub(0,0,2.7f),index);
 else Greens::arbour(opposite.sub(0,0,2.4f),index);
 Greens::letterbox(opposite.sub(1.3f,0,-2.7f),index);
 Greens::news(opposite.sub(-1.26f,0,-2.7f),index);
 for(int s=-1;s<=1;s+=2){
  Courts::tree(f.sub(s*(p.half-3.f),0,2.5f),index+s);
  Courts::bench(f.sub(s*(p.half-3.f),0,.81f),teal);
 }
 if(p.half>=36){
  F common=f.sub(-hand*(p.half-11.f),0,0).item();
  if(index%3==0)bandstand(common,index%2?ox:teal);
  else if(index%3==1)Courts::play(common,index%2?red:teal);
  else{
   produce(common.sub(0,0,2.2f),index);
   Greens::fountain(common.sub(0,0,-2.3f));
   for(int s=-1;s<=1;s+=2)Greens::planter(common.sub(s*3.78f,0,-1.4f,1),index+s,false);
  }
  for(int j=-1;j<=1;j++){
   F cafe=f.sub(hand*(p.half-10.f),0,3.36f*j);
   table(cafe,oak,index%2);
   if(index==0||index==4||index==9||index==18)
    sunshade(cafe.sub(-hand*.848f,0,0),index==0?ox:index==9?navy:teal);
  }
 }
}

// A shared surface for pedestrian courts and a kerbed street for the
// wider drives. The existing carriageway is never resurfaced.
static void street(F f,const Place& p,int index){
 float wide=p.drive?4.2f:2.4f;
 for(int j=0;j<p.approach;j+=5){
  float d=mn(5,p.approach-j);
  f.b(0,-.041f,j+.5f*d,wide,.204f,d,p.drive?0x666268:0xbdaa8b,p.drive?2:0);
 }
 F a=f.sub(0,0,p.approach);
 float run=p.depth-14.f;
 int bays=int(run/4)+1;
 float step=run/bays;
 for(int i=0;i<bays;i++){
  F q=a.sub(0,0,(i+.5f)*step);
  q.b(0,-.041f,0,5.26f,.203f,step,p.drive?0x57575b:0xa89479,p.drive?2:0);
  for(int s=-1;s<=1;s+=2){
   q.b(2.66f*s,-.04f,0,.14f,.224f,step,stone);
   q.b(3.56f*s,-.04f,0,1.68f,.215f,step,tint(0xb7aea1,i%2?5:-3));
   if((i+index)%6==3&&p.drive)q.b(2.44f*s,.162f,0,.235f,.009f,.616f,iron,metal);
  }
 }
 if(!p.drive)for(int s=-1;s<=1;s+=2){
  a.b(1.65f*s,.162f,.82f,.184f,.83f,.184f,iron,metal);
  a.b(1.65f*s,.901f,.82f,.201f,.054f,.199f,cream,metal);
 }
 Outskirts::nameplate(a.sub(-3.52f,.175f,.42f),p.name);
 for(int s=-1;s<=1;s+=2){
  // Alternate which side opens onto the green. The side facing it
  // keeps a tight building line. Each doorway gets its own paved path.
  bool green=p.half>=30&&s==(index%2?-1:1);
  float front=green?p.half-18.1f:p.half==22?4.42f:5.62f;
  if(front>4.42f)a.b(s*(4.4f+front)*.5f,-.044f,run*.5f,front-4.4f,.179f,run,
                      green?0x758d4e:0xc1b5a2,green?1:0);
  float cursor=1.44f;
  for(int j=0;j<10;j++){
   constexpr int row[][6]={
    {K::ThreeBed,K::TwoBed,K::TownHouse,K::TownHouse,K::TwoBed,K::ThreeBed},
    {K::Paired,K::Villa,K::ThreeBed,K::Paired,K::Bungalow,K::Cottage},
    {K::Cottage,K::TwoBed,K::Cottage,K::Villa,K::Paired,K::TwoBed},
    {K::TownHouse,K::ThreeBed,K::Paired,K::ThreeBed,K::TownHouse,K::Villa}
   };
   int t=row[(index+(s>0?1:0))%4][(j+index)%6];
   if(j==(index%2&&run>44?1:0))t=s>0?p.anchor:p.other;
   if(run>60&&j==4&&s<0)t=index%3?K::Corner:K::Chips;
   int id=93600+plots;
   auto lot=K::plot(t,id,true);
   float r=lot.half(),half=r+.53f;
   if(cursor+2*half>run-.39f)break;
   float z=cursor+half;
   F b=a.sub(s*front,.175f,z,s>0?1:3).owner(id);
   // The approach is a street fixture; the issued building has its own
   // wall, roof and window materials and must enter the frontage index.
   b.kind=0;
   // First box is the foundation, used by London's facade survey.
   b.b(0,-.22f,6.57f,2*half,.22f,13.14f,0xb7ad9e);
   if(lot.house())b.b(0,-.22f,15.19f,2*half,.22f,4.1f,0x768c4f,1);
   if(t==K::Bistro){
    constexpr const char* names[]={"THE LARDER","THE OLIVE","THE POT","THE VINE","THE PANTRY"};
    lot.p.title=names[index%5];lot.p.band=index%2?ox:teal;
   }
   K::construct(b,lot);
   plots++;if(lot.house())homes++;else shops++;
   float gate=lot.house()?r-1.256f:0;
   if(front>4.42f){
    float d=front-4.37f;
    b.b(gate,-.043f,-d*.5f,lot.house()?1.61f:3.05f,.044f,d+.03f,0xb9ab98);
   }
   if(green){
    F lawn=a.sub(s*(4.4f+front)*.5f,.135f,z+s*2.07f,s>0?1:3).item();
    grassBorder(lawn.sub(2.07f,0,0),half,gate,lot.house(),front-4.4f,index*31+j);
    if((index+j)%3==0)Courts::tree(lawn,index*31+j);
    else if((index+j)%3==1)Greens::planter(lawn,index+j,false);
    else Courts::bench(lawn,oak);
   }
   if(j%3==1)lantern(a.sub(2.99f*s,.175f,cursor+.3f).item());
   cursor+=2*half+((j%3==2&&index%2)?1.77f:.17f);
  }
  if(run-cursor>5)Courts::tree(a.sub(s*6.8f,0,(cursor+run)*.5f),index+41);
 }
 square(a.item(),p,index);
}
static void generate(int n){
 centres=plots=homes=shops=0;
 // Outskirts owns 93000 onwards. Never issue overlapping owners even
 // if another close is added later. Fewer than 20 plots per centre.
 if(Outskirts::houses>600||Infill::plots>1000)return;
 int first=length;
 Yards::survey(n);
 bool blocked[count]={},road[count]={};
 for(int r=0;r<n;r++){
  const Box& b=boxes[r];V p=b.p,h=ext(b);
  float top=p.y+h.y;
  if((b.flags&16384)||top<-.005f||p.y-h.y>16)continue;
  if(!b.group&&b.flags==1&&b.rgb==0x7a9451&&ab(top)<.001f){
   Infill::mark(p.x,p.z,h.x,h.z,1);continue;
  }
  // Also protect eaves above the yard survey's six-metre slice.
  if(top>.34f)Infill::mark(p.x,p.z,h.x+.31f,h.z+.31f,255);
  bool tar=!b.group&&(b.flags&255)==2&&p.y<.26f&&p.y>-.32f;
  if(!tar&&(top<=.34f||p.y-h.y>4.3f))continue;
  if(ab(p.x)+h.x<400||ab(p.z)+h.z<300)continue;
  for(int i=0;i<count;i++){
   auto& s=places[i];
   if(blocked[i]||ab(p.x-s.x)>h.x+80||ab(p.z-s.z)>h.z+80)continue;
   F f=entry(s);
   if(tar){
    if(ab(p.x-f.o.x)<=h.x+.5f&&ab(p.z-f.o.z)<=h.z+.5f)road[i]=true;
    continue;
   }
   float w=s.drive?2.39f:1.45f,d=s.approach*.5f;
   V m=f.at(0,0,d);
   if(ab(m.x-p.x)<h.x+(f.dx?w:d)&&ab(m.z-p.z)<h.z+(f.dx?d:w))blocked[i]=true;
  }
 }
 for(int i=0;i<count;i++){
  auto& p=places[i];F f=entry(p);
  F area=f.sub(0,0,p.approach+p.depth*.5f);
  if(blocked[i]||!road[i]||!Outskirts::available(area,p.half,p.depth*.5f)){
   logline("LONDON VILLAGE held %s blocked=%d road=%d",p.name,blocked[i],road[i]);continue;
  }
  if(plots+20>400||fixture>=169960||length-first>420000||length+50000>=londonCapacity)break;
  Outskirts::reserve(area,p.half,p.depth*.5f);
  Outskirts::reserve(f.sub(0,0,p.approach*.5f),p.drive?2.1f:1.2f,p.approach*.5f);
  int before=plots;
  street(f.item(),p,i);
  // Mix road-level views, the approach to the square and a few wider
  // views across the older houses so the new streets can be inspected.
  F squareEnd=f.sub(0,0,p.approach+p.depth-7.f);
  V eye=f.at(.45f,2.18f,p.approach+1.f),aim=f.at(3.75f,3.45f,p.approach+22.f);
  if(i==16){
   eye=squareEnd.at(-4.12f,2.038f,-3.838f);aim=squareEnd.at(-13.74f,1.371f,.895f);
  }else if(i==0){
   eye=squareEnd.at(-5.13f,2.307f,-3.788f);aim=squareEnd.at(-14.611f,2.625f,.76f);
  }else if(i==4||i==12){
   eye=squareEnd.at(-18.74f,2.386f,3.989f);aim=squareEnd.at(-7.1f,3.038f,-1.322f);
  }else if(i%4==0){
   eye=squareEnd.at(3.5f,2.35f,-2.2f);aim=squareEnd.at(-13,3.4f,0);
  }else if(i%4==2){
   eye=squareEnd.at(-2,3.25f,3.6f);aim=squareEnd.at(-11,1.78f,-3.61f);
  }else if(i%5==0){
   eye=f.at(-18,28,p.approach-14.f);aim=f.at(0,1,p.approach+p.depth*.6f);
  }
  views[centres++]={p.name,eye,aim};
  logline("LONDON VILLAGE %s x=%d z=%d plots=%d",p.name,p.x,p.z,plots-before);
 }
 for(int r=0;r<sourceCount;r++)if(boxes[r].flags&16384){
  V p=boxes[r].p;
  if(Infill::plan[Infill::scan(p.z)*Infill::width+Infill::scan(p.x)]==254)londonBuried[r/8]|=1<<(r%8);
 }
 dealloc(Infill::plan);Infill::plan=nullptr;
 logline("LONDON VILLAGE last fixture=%d",fixture);
 if(length-first>470000)fail("London village rows");
 logline("LONDON VILLAGES centres=%d plots=%d homes=%d shops=%d rows=%d",centres,plots,homes,shops,length-first);
}
}
