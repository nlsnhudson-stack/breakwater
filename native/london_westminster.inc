// Inside HighStreet, after london_landmarks.inc. Coordinates are relative to
// the finish of the original slab. Local +z is into the wall, away from the
// reader. All of these parts inherit the load group of the room they dress.
namespace Westminster {
constexpr U claret=0x87263b, pine=0x174c39, azure=0x254669, damask=0x69233b,
 dark=0x42271e, chestnut=0x804530, honey=0xb57a42, gold=0xe4b860,
 alabaster=0xf6e3bd, freestone=0xd8ba86, lead=0x2b3742, enamel=0x153965;

static void portcullis(F f,U c){
 f.b(0,.234f,.048f,.046f,.322f,.117f,c,metal);
 for(int j=-2;j<=2;j++){
  f.b(j*.13f,.07f,0,.04f,.57f,.048f,c,metal);
  f.b(j*.13f,.032f,0,.077f,.071f,.054f,c,metal);
  f.b(j*.13f,.646f,0,.072f,j%2?.085f:.14f,.056f,c,metal);
 }
 for(int j=0;j<4;j++)f.b(0,.189f+.146f*j,-.012f,.69f,.039f,.059f,c,metal);
 f.b(0,.584f,-.027f,.79f,.075f,.061f,c,metal);
}
// Projecting rib, gold fillet and carved square bosses. Stretching one
// long ceiling panel over the rooms would cross the transverse partitions.
static void rib(F f,float span,U c){
 f.b(0,4.46f,0,span,.2f,.288f,c,wood);
 f.b(0,4.425f,0,span,.035f,.104f,honey,wood);
 for(int i=-1;i<=1;i++){
  F b=f.sub(span*.387f*i,4.42f,0);
  b.b(0,-.08f,0,.54f,.173f,.54f,dark,wood);
  b.b(0,-.124f,0,.43f,.048f,.43f,gold,metal);
  b.b(0,-.176f,0,.261f,.056f,.261f,c,wood);
 }
}
static void electrolier(F f,U c,int arms){
 f.b(0,4.3f,0,.62f,.36f,.62f,dark,wood);
 f.b(0,4.24f,0,.52f,.07f,.52f,gold,metal);
 f.b(0,3.22f,0,.089f,1.03f,.089f,brass,metal);
 f.b(0,3.12f,0,.34f,.36f,.34f,c,metal);
 f.b(0,3.05f,0,.246f,.08f,.246f,gold,metal);
 for(int i=0;i<arms;i++){
  F a=f.sub(0,0,0,i);
  a.b(0,3.215f,.54f,.06f,.069f,1.06f,brass,metal);
  for(int j=0;j<2;j++){
   F t=a.sub(0,3.28f,.597f+.452f*j);
   t.b(0,0,0,.248f,.091f,.248f,gold,metal);
   t.b(0,.091f,0,.18f,.308f,.18f,ember,lamp);
   t.b(0,.399f,0,.213f,.052f,.213f,c,metal);
   t.b(0,.451f,0,.061f,.098f,.061f,gold,metal);
  }
 }
}
static void runner(F f,float w,float d,U c){
 f.b(0,0,0,w,.017f,d,c,wood);
 for(int s=-1;s<=1;s+=2){
  f.b(s*(w*.5f-.21f),.017f,0,.226f,.007f,d-.23f,dark,wood);
  f.b(s*(w*.5f-.21f),.024f,0,.069f,.005f,d-.23f,gold,metal);
  f.b(0,.017f,s*(d*.5f-.21f),w-.64f,.009f,.088f,gold,metal);
 }
}
static void settle(F f,U c){
 for(int s=-1;s<=1;s+=2){
  f.b(s*1.401f,0,0,.163f,.702f,.83f,dark,wood);
  f.b(s*1.401f,.702f,0,.176f,.067f,.856f,honey,wood);
  f.b(s*1.401f,.413f,.337f,.131f,.72f,.134f,chestnut,wood);
  f.b(s*1.401f,1.133f,.337f,.153f,.092f,.151f,gold,metal);
 }
 f.b(0,.239f,0,2.75f,.153f,.764f,chestnut,wood);
 f.b(0,.392f,.33f,2.761f,.686f,.122f,dark,wood);
 for(int i=-1;i<=1;i++){
  f.b(.88f*i,.392f,-.075f,.866f,.149f,.702f,c,wood);
  f.b(.88f*i,.541f,.218f,.866f,.476f,.131f,c,wood);
  f.b(.88f*i,.78f,.147f,.048f,.047f,.019f,brass,metal);
 }
}
static void plaque(F f,const char* name,U c,float w,float h){
 f.b(0,0,0,w,.62f,.105f,dark,wood);
 f.b(0,.091f,.091f,w-.28f,.424f,.144f,dark,wood);
 f.b(0,.039f,-.068f,w-.089f,.542f,.04f,gold,metal);
 f.b(0,.07f,-.094f,w-.157f,.48f,.021f,c,wood);
 f.text(name,0,.31f-h*.5f,-.12f,h,alabaster,.82f,metal);
}
// Four-panel oak dado below a stepped arch with twin shafts. The cloth
// field is recessed behind the front moulding, so it can carry artwork.
static void bay(F f,float w,U c){
 f.b(0,0,0,w,4.66f,.124f,dark,wood);
 f.b(0,.07f,-.083f,w,.154f,.131f,chestnut,wood);
 f.b(0,1.058f,-.08f,w,.142f,.171f,honey,wood);
 f.b(0,1.196f,-.082f,w,.035f,.178f,gold,metal);
 f.b(0,4.1f,-.12f,w,.283f,.239f,chestnut,wood);
 f.b(0,4.048f,-.137f,w,.052f,.285f,gold,metal);
 for(int j=0;j<4;j++){
  float x=(j-1.5f)*(w-.26f)*.25f;
  f.b(x,.264f,-.069f,w*.25f-.144f,.746f,.052f,chestnut,wood);
  f.b(x,.337f,-.099f,w*.25f-.276f,.58f,.02f,walnut,wood);
 }
 f.b(0,1.263f,-.082f,w-.295f,2.764f,.055f,c,wood);
 for(int s=-1;s<=1;s+=2){
  f.b(s*(w*.5f-.096f),.174f,-.178f,.168f,3.963f,.232f,chestnut,wood);
  f.b(s*(w*.5f-.181f),1.231f,-.22f,.047f,2.378f,.14f,honey,wood);
  for(int j=0;j<5;j++){
   float a=(w-.405f)*.1f;
   f.b(s*(4.5f-j)*a,3.5f+.106f*j,-.141f,a+.002f,.545f-j*.106f,.104f,walnut,wood);
   f.b(s*(4.5f-j)*a,3.465f+.106f*j,-.188f,a+.004f,.061f,.079f,gold,metal);
  }
 }
}
// Gilt-framed figure studies with a halo, robe folds, ermine, a window
// and a tessellated border. Colour and pose change between niches.
static void mosaic(F f,int k){
 U c=k%4==0?claret:k%4==1?azure:k%4==2?pine:0x713a71;
 f.b(0,0,.019f,1.71f,2.12f,.123f,gold,metal);
 f.b(0,.064f,-.051f,1.581f,1.992f,.03f,0x462317,wood);
 f.b(0,.124f,-.078f,1.469f,1.87f,.031f,0xb68845,wood);
 for(int s=-1;s<=1;s+=2){
  for(int i=0;i<10;i++)f.b(.68f*s,.145f+i*.184f,-.107f,.086f,.117f,.03f,(i+k)%2?c:cream,wood);
  f.b(.494f*s,.642f,-.109f,.198f,1.036f,.038f,azure,wood);
  f.b(.494f*s,.623f,-.132f,.034f,1.088f,.023f,gold,metal);
 }
 float x=k%2?.066f:-.066f;
 f.b(x,1.303f,-.115f,.489f,.482f,.044f,gold,metal);
 f.b(x,1.394f,-.148f,.591f,.295f,.035f,gold,metal);
 f.b(x,1.26f,-.177f,.322f,.422f,.055f,dark,wood);
 f.b(1.42f*x,1.291f,-.217f,.223f,.296f,.038f,0xeaba8e,wood);
 f.b(1.42f*x,1.22f,-.196f,.173f,.132f,.034f,0xb07b54,wood);
 for(int i=0;i<5;i++)f.b(0,.14f+.224f*i,-.147f,1.04f-.091f*i,.225f,.09f,c,wood);
 for(int j=-2;j<=2;j++)f.b(j*.139f,.157f,-.206f,.048f,1.05f-.122f*ab(float(j)),.035f,tint(c,24),wood);
 f.b(0,1.111f,-.224f,.705f,.118f,.038f,alabaster,wood);
 f.b(0,1.026f,-.252f,.103f,.146f,.043f,gold,metal);
 f.b(-x*5,.245f,-.253f,.042f,1.25f,.051f,gold,metal);
 f.b(-x*5,1.474f,-.255f,.104f,.112f,.077f,cream,wood);
 f.b(-x*5,.836f,-.279f,.135f,.106f,.063f,0xeaba8e,wood);
}

// Long book presses around the end libraries. Block-bound volumes are
// grouped in sets with spine bands and occasional gaps for box files.
static void press(F f,int seed,U c){
 f.b(0,0,0,2.433f,3.83f,.133f,dark,wood);
 f.b(0,0,-.263f,2.411f,.585f,.51f,walnut,wood);
 for(int s=-1;s<=1;s+=2){
  f.b(1.151f*s,.56f,-.261f,.124f,3.291f,.449f,chestnut,wood);
  f.b(1.151f*s,.612f,-.493f,.056f,3.194f,.034f,honey,wood);
  f.b(.566f*s,.098f,-.526f,1.034f,.393f,.074f,chestnut,wood);
  f.b(.566f*s,.281f,-.594f,.21f,.058f,.076f,brass,metal);
 }
 for(int j=0;j<7;j++){
  f.b(0,.583f+.515f*j,-.28f,2.27f,.074f,.466f,honey,wood);
  if(j==6)continue;
  for(int i=0;i<8;i++){
   U k=hash(seed+j*13+i);
   float h=.306f+.017f*(k%8);
   F b=f.sub((i-3.5f)*.271f,.657f+j*.515f,-.298f);
   U cover=k%4==0?c:k%4==1?0x643021:k%4==2?0x274456:0x673341;
   b.b(0,0,0,.257f,h,.342f,cover,wood);
   b.b(0,h-.094f,-.176f,.235f,.031f,.021f,k%5?gold:cream,wood);
   if(k%3==1)b.b(0,.045f,-.176f,.235f,.02f,.021f,gold,metal);
  }
 }
 f.b(0,3.817f,-.234f,2.497f,.149f,.61f,chestnut,wood);
 f.b(0,3.966f,-.234f,2.524f,.042f,.63f,gold,metal);
}
static void consultation(F f,U c,int mode){
 Landmarks::frame(f,3.51f,1.39f,.782f,walnut);
 f.b(0,.782f,0,3.248f,.012f,1.189f,c,wood);
 for(int s=-1;s<=1;s+=2){
  seat(f.sub(.85f*s,0,-.994f),c);
  seat(f.sub(.85f*s,0,1.004f,2),c);
  F top=f.sub(.85f*s,.794f,0);
  if(mode==0){
   Landmarks::folio(top.sub(0,0,-.265f),chestnut);
   Landmarks::lampStand(top.sub(0,0,.113f),c);
   mug(top.sub(.473f,0,-.271f),cream);
   books(top.sub(.281f,0,.408f),7,.093f,14+s);
  }else if(mode==1){
   for(int j=-1;j<=1;j+=2){
    F place=top.sub(0,0,.361f*j);
    place.b(0,0,0,.387f,.032f,.335f,alabaster);
    place.b(0,.032f,0,.271f,.029f,.218f,honey,wood);
    place.b(.255f,0,0,.026f,.022f,.297f,steel,metal);
    mug(place.sub(-.431f,0,0),cream);
   }
  }else{
   monitor(top.sub(0,0,.132f),.781f,s);
   top.b(.41f,0,-.128f,.139f,.042f,.178f,ink,metal);
   top.b(-.478f,0,-.132f,.282f,.036f,.34f,cream,wood);
  }
 }
 if(mode==1){
  f.b(0,.794f,0,.237f,.289f,.237f,porcelain);
  f.b(0,1.083f,0,.139f,.054f,.139f,brass,metal);
  f.b(.143f,.895f,0,.105f,.106f,.075f,porcelain);
 }
}
static void library(F f,bool lords){
 U c=lords?claret:pine;
 // The room opens into the division walkway. The centre line to the
 // rear chamber door stays open between the two banks of tables.
 for(int j=-6;j<=6;j++){
  F b=f.sub(4.4f*j,0,13.568f);
  if(b.o.z>388&&b.o.x<-290)continue;
  bay(b,4.4f,c);
  if(!j){
   plaque(b.sub(0,2.705f,-.175f),lords?"LORDS LIBRARY":"COMMONS LIBRARY",c,3.92f,.288f);
   portcullis(b.sub(0,1.627f,-.145f),gold);
  }else if(ab(float(j))==3||ab(float(j))==6)mosaic(b.sub(0,1.294f,-.159f),j+6);
  else press(b.sub(0,0,-.226f),173+j,c);
 }
 runner(f,4.32f,27.69f,c);
 for(int s=-1;s<=1;s+=2){
  F row=f.sub(7.55f*s,0,0);
  runner(row,8.41f,22.9f,lords?damask:0x224039);
  for(int j=-1;j<=1;j++){
   F d=row.sub(0,0,j*7.34f);
   consultation(d.sub(0,.017f,0),c,0);
   electrolier(d,c,4);
   for(int i=-1;i<=1;i+=2){
    float x=3.543f*i;
    for(int k=-2;k<=2;k++){
     d.b(x,.018f,1.351f*k,.334f,.006f,.332f,gold,wood);
     d.b(x,.024f,1.351f*k,.215f,.005f,.215f,dark,wood);
    }
   }
  }
  // Return screens separate the baked reading desks and galleries.
  for(int j=-1;j<=1;j+=2){
   F p=f.sub(s*13.1f,0,7.351f*j,s);
   for(int i=-1;i<=1;i++){
    F q=p.sub(i*2.92f,0,0);
    bay(q,2.92f,c);
    press(q.sub(0,0,-.201f),91+i+5*j,c);
    F back=q.sub(0,0,.158f,2);
    bay(back,2.92f,c);
    if(i)mosaic(back.sub(0,1.35f,-.163f),i+4+j);
    else settle(back.sub(0,0,-.62f),c);
   }
  }
  // Extend seating around the existing four side desks.
  for(int j=0;j<2;j++){
   F desk=f.sub((18+6*j)*s,0,0);
   runner(desk,5.49f,5.02f,c);
   for(int i=-1;i<=1;i+=2)seat(desk.sub(.821f*i,.017f,lords?-1.02f:1.02f,lords?0:2),c);
   electrolier(desk,c,4);
  }
  consultation(f.sub(20.52f*s,0,-8.12f),c,0);
  settle(f.sub(25.11f*s,0,-7.7f,s),c);
  for(int i=-2;i<=2;i++){
   bool shortBay=lords&&s>0&&i>0;
   float span=shortBay?15.61f:27.5f;
   rib(f.sub(span*.5f*s,0,i*5.41f),span,walnut);
  }
  for(int i=0;i<4;i++){
   bool shortBay=lords&&s>0&&i>=2;
   rib(f.sub((3.35f+i*6.19f)*s,0,shortBay?-3.907f:0,1),shortBay?19.042f:26.853f,walnut);
  }
 }
}
// Chamber walls already have panelling, gilded columns, a gallery clock
// and flanking benches. Add miniature heraldic panels and reading lights
// within the existing bays, leaving the narrow central aisle untouched.
static void chamber(F f,bool lords){
 U c=lords?claret:pine;
 for(int s=-1;s<=1;s+=2){
  for(int j=0;j<10;j++){
   F a=f.sub(14.114f*s,0,(j-4.5f)*3.51f,s);
   if(lords){
    for(int t=-1;t<=1;t+=2){
     a.b(t*.603f,1.331f,.132f,.804f,.971f,.126f,azure,wood);
     portcullis(a.sub(t*.603f,1.413f,.055f),gold);
    }
   }else{
    for(int t=-1;t<=1;t+=2){
     a.b(t*.578f,1.498f,.15f,.08f,1.651f,.118f,honey,wood);
     a.b(t*.578f,2.982f,.069f,.152f,.173f,.112f,gold,metal);
    }
    portcullis(a.sub(0,1.791f,.163f),gold);
   }
  }
  if(!lords)for(int j=-1;j<=1;j+=2){
   F end=f.sub(0,0,19.401f*j,j>0?0:2);
   for(int i=0;i<5;i++){
    F p=end.sub(s*(4.12f+i*2.32f),0,0);
    p.b(0,1.338f,.103f,1.26f,1.823f,.16f,pine,wood);
    portcullis(p.sub(0,1.939f,.012f),gold);
    for(int t=-1;t<=1;t+=2)p.b(t*.601f,1.349f,.019f,.038f,1.786f,.056f,brass,metal);
   }
  }
  // Ornamental rings over the debating floor, aligned to the ceiling grid.
  for(int j=-2;j<=2;j++)electrolier(f.sub(s*4.612f,0,j*7.02f),c,4);
 }
}
static void division(F f,bool lords){
 U c=lords?claret:pine;
 for(int s=-1;s<=1;s+=2){
  F walk=f.sub(19.328f*s,0,0);
  runner(walk,4.273f,39.7f,c);
  for(int i=-4;i<=4;i++){
   F q=f.sub(s*15.194f,0,i*4.384f,-s);
   bay(q,4.384f,c);
   if(i%2)mosaic(q.sub(0,1.324f,-.158f),4+i);
   else{
    portcullis(q.sub(0,2.229f,-.151f),gold);
    settle(q.sub(0,0,-.82f),c);
   }
   float span=walk.o.x<-290&&walk.o.z>249&&walk.o.z<260&&i>=1?6.26f:12.477f;
   rib(walk.sub(s*(span*.5f-4.01f),0,i*4.384f),span,walnut);
   if(i%2)electrolier(walk.sub(0,0,i*4.384f),c,4);
  }
  for(int i=-2;i<=2;i++){
   F p=f.sub(26.82f*s,0,i*7.445f);
   if(p.o.x<-298&&p.o.z>252&&p.o.z<275)continue;
   electrolier(p,c,4);
  }
  for(int j=-1;j<=1;j+=2){
   F end=f.sub(s*8.672f,0,20.392f*j,j>0?2:0);
   for(int i=-1;i<=1;i++){
    F b=end.sub(i*3.65f,0,0);
    bay(b,3.65f,c);
    if(i)mosaic(b.sub(0,1.335f,-.154f),4+i+j);
    else{
     plaque(b.sub(0,2.504f,-.158f),lords?"LORDS":"COMMONS",c,3.045f,.34f);
     settle(b.sub(0,0,-.667f),c);
    }
   }
  }
 }
}

// Annunciator and order papers in the two anterooms. The narrow
// writing shelf stops short of the carpet linking each House to the lobby.
static void orders(F f,bool lords){
 U c=lords?claret:pine;
 for(int s=-1;s<=1;s+=2){
  F b=f.sub(s*9.479f,0,0);
  b.b(0,0,0,5.091f,3.487f,.256f,walnut,wood);
  b.b(0,.177f,-.147f,4.816f,3.162f,.084f,gold,metal);
  b.b(0,.255f,-.203f,4.623f,2.992f,.054f,c,wood);
  plaque(b.sub(0,2.625f,-.281f),s<0?"ORDER PAPER":"DIVISIONS",dark,4.513f,.265f);
  for(int j=-2;j<=2;j++){
   F p=b.sub(j*.858f,1.425f,-.259f);
   p.b(0,0,0,.717f,1.016f,.066f,j%2?alabaster:chalk,wood);
   p.b(0,.848f,-.045f,.331f,.057f,.031f,ink,wood);
   for(int i=0;i<9;i++)p.b(0,.101f+.079f*i,-.045f,.283f+.045f*(hash(24*j+i)%7),.019f,.031f,lead,wood);
   p.b(0,.977f,-.058f,.063f,.068f,.047f,brass,metal);
  }
  b.b(0,1.129f,-.439f,5.154f,.093f,.834f,chestnut,wood);
  b.b(0,1.099f,-.815f,5.175f,.061f,.102f,gold,metal);
  for(int j=-1;j<=1;j++)Landmarks::folio(b.sub(1.223f*j,1.222f,-.586f),navy);
  for(int j=-1;j<=1;j+=2){
   b.b(j*2.312f,.026f,-.419f,.163f,1.174f,.429f,chestnut,wood);
   b.b(j*2.312f,3.388f,-.227f,.074f,.075f,.526f,brass,metal);
   b.b(j*2.312f,3.327f,-.477f,.401f,.084f,.133f,ember,lamp);
  }
  settle(b.sub(s*4.05f,0,-1.922f,-s),c);
  electrolier(b.sub(0,0,-2.516f),c,4);
  rib(b.sub(0,0,-2.516f),10.337f,walnut);
 }
}
// Coloured encaustic paving. The stair only occupies z=294.3..297.3.
// Leave an unbroken strip from each exterior door through the crossing.
static void pavement(F f,int n,U c){
 f.b(0,0,0,2*n+.08f,.011f,2*n+.08f,dark,wood);
 for(int i=0;i<n;i++)for(int j=0;j<n;j++){
  F b=f.sub(1-n+i*2,.011f,1-n+j*2);
  b.b(0,0,0,1.966f,.012f,1.966f,(i+j)%2?freestone:alabaster,wood);
  b.b(0,.012f,0,.731f,.008f,.731f,c,wood);
  b.b(0,.02f,0,.286f,.006f,.286f,gold,metal);
  for(int k=0;k<4;k++){
   F a=b.sub(0,0,0,k);
   a.b(0,.012f,.512f,.22f,.007f,.296f,c,wood);
   a.b(.867f,.012f,.867f,.171f,.008f,.171f,walnut,wood);
  }
 }
}
static void counter(F f,const char* title,U c,int level){
 // Backboard with pigeonholes, sorting ledge and bronze grille.
 bay(f,6.178f,c);
 plaque(f.sub(0,3.224f,-.293f),title,c,4.296f,.295f);
 f.b(0,.33f,-.333f,5.146f,2.661f,.359f,dark,wood);
 for(int j=0;j<=6;j++)f.b(0,.33f+.44f*j,-.531f,5.263f,.058f,.483f,honey,wood);
 for(int i=-5;i<=5;i++){
  f.b(i*.518f,.33f,-.531f,.064f,2.64f,.48f,walnut,wood);
  if(i==5)continue;
  for(int j=0;j<6;j++){
   U k=hash(i+15*j+level);
   if(k%4==0)continue;
   F q=f.sub(.518f*(i+.5f),.388f+.44f*j,-.605f);
   q.b(0,0,0,.389f,.11f+.04f*(k%6),.335f,k%2?alabaster:0xb18e6d,wood);
   q.b(0,.045f,-.176f,.214f,.048f,.024f,cream,wood);
  }
 }
 F b=f.sub(0,0,-2.672f);
 b.b(0,0,0,5.613f,.974f,.719f,chestnut,wood);
 b.b(0,.974f,0,5.859f,.118f,.972f,dark,wood);
 b.b(0,1.092f,0,5.872f,.027f,.994f,brass,metal);
 for(int j=-2;j<=2;j++){
  b.b(j*1.095f,.173f,-.374f,.914f,.666f,.061f,dark,wood);
  b.b(j*1.095f,.225f,-.414f,.803f,.56f,.043f,c,wood);
  if(!(j%2)){
   Landmarks::lampStand(b.sub(j*1.095f,1.119f,0),c);
   b.b(j*1.095f,1.119f,.221f,.055f,1.223f,.054f,brass,metal);
  }else Landmarks::folio(b.sub(j*1.095f,1.119f,-.083f),navy);
 }
 b.b(0,2.336f,.221f,4.53f,.093f,.107f,brass,metal);
 for(int i=-10;i<=10;i++)b.b(i*.213f,2.054f,.221f,.029f,.284f,.036f,brass,metal);
}
static void lobby(F f,int level){
 pavement(f.sub(0,0,-2.56f),4,azure);
 electrolier(f.sub(0,0,-2.56f),azure,4);
 for(int s=-1;s<=1;s+=2){
  pavement(f.sub(s*10.58f,0,0),4,s<0?pine:damask);
  pavement(f.sub(s*22.606f,0,0),5,azure);
  for(int i=-1;i<=1;i+=2){
   U c=i>0?pine:claret;
   F pier=f.sub(15.38f*s,0,7.31f*i);
   // Dress the four baked piers, including a different saint per pier.
   F face=pier.sub(0,0,0,s);
   face.b(0,.435f,-.629f,1.55f,3.391f,.109f,freestone,wood);
   face.b(0,.569f,-.707f,1.842f,3.104f,.132f,dark,wood);
   if(!level)mosaic(face.sub(0,1.241f,-.82f),(s+1)+(i+1)/2);
   else{
    face.b(0,1.123f,-.802f,1.618f,2.338f,.074f,c,wood);
    portcullis(face.sub(0,1.831f,-.867f),gold);
   }
   for(int j=-1;j<=1;j+=2){
    face.b(j*.879f,.4f,-.727f,.111f,3.481f,.215f,honey,wood);
    face.b(j*.879f,3.588f,-.739f,.196f,.207f,.242f,gold,metal);
   }
   for(int j=0;j<5;j++)pier.b(-s*(1.004f+.332f*j),3.648f+.165f*j,0,.348f,1.012f-.165f*j,.763f,freestone,wood);
   if(!level){
    F station=f.sub(s*22.534f,0,i*9.167f,i>0?0:2);
    counter(station,i>0?(s>0?"POST OFFICE":"VISITORS"):(s>0?"HANSARD":"MESSENGERS"),c,level);
    for(int j=-1;j<=1;j+=2)settle(station.sub(j*4.993f,0,-.413f),c);
   }else{
    F rest=f.sub(21.917f*s,0,i*10.715f,i>0?0:2);
    for(int j=-1;j<=1;j++){
     F a=rest.sub(j*3.465f,0,0);
     bay(a,3.465f,c);
     if(j==0&&i>0)press(a.sub(0,0,-.207f),level*73,c);
     else{
      mosaic(a.sub(0,1.332f,-.152f),level+2+j);
      settle(a.sub(0,0,-.715f),c);
     }
    }
    consultation(rest.sub(0,0,-4.036f),c,(level+i+1)%3);
   }
   electrolier(f.sub(s*22.41f,0,i*6.93f),c,4);
   rib(f.sub(15*s,0,i*8.335f),29.9f,walnut);
  }
  for(int i=0;i<4;i++){
   F b=f.sub(s*(7.675f+i*6.27f),0,0,1);
   rib(b,16.49f,walnut);
   if(i%2==0)electrolier(b,azure,4);
  }
  if(!level){
   F door=f.sub(30.612f*s,0,0,s);
   plaque(door.sub(0,3.374f,0),"CENTRAL LOBBY",azure,5.104f,.338f);
   door.b(0,3.953f,.208f,6.392f,.459f,.575f,freestone,wood);
   for(int j=-1;j<=1;j+=2){
    door.b(j*3.036f,0,-.199f,.418f,4.151f,.242f,chestnut,wood);
    door.b(j*3.036f,2.364f,-.313f,.185f,.677f,.185f,ember,lamp);
    door.b(j*3.036f,2.285f,-.313f,.247f,.079f,.244f,gold,metal);
   }
  }
 }
}
// Existing committee, reading, gallery and dining layouts vary by floor.
// Follow those tables, not just the colour of the House corridor.
static void suite(F f,int level,int side,bool outer,bool lords){
 bool east=side>0;
 int use=level==1?(east?(outer?0:1):(outer?2:0)):
         level==2?(east?(outer?2:0):(outer?3:2)):
         level==3?(east?(outer?3:2):(outer?1:3)):
                   (east&&!outer?3:1);
 U c=use==2?azure:lords?claret:pine;
 for(int t=-1;t<=1;t+=2){
  F end=f.sub(0,0,18.13f*t,t>0?0:2);
  // The baked transverse walls have large blank cloth panels between
  // existing pilasters at 7m centres. Keep their bases and capitals.
  for(int i=-1;i<=1;i+=2){
   F panel=end.sub(i*3.505f,0,-.078f);
   panel.b(0,1.55f,.094f,5.986f,2.179f,.147f,walnut,wood);
   panel.b(0,1.466f,0,6.075f,2.388f,.104f,walnut,wood);
   panel.b(0,1.546f,-.065f,5.941f,2.223f,.052f,gold,metal);
   panel.b(0,1.614f,-.103f,5.798f,2.093f,.052f,c,wood);
   for(int j=-1;j<=1;j++){
    F a=panel.sub(j*1.862f,0,-.166f);
    if(!j)portcullis(a.sub(0,2.254f,0),gold);
    else{
     a.b(0,1.791f,0,1.385f,1.704f,.093f,honey,wood);
     a.b(0,1.885f,-.063f,1.219f,1.511f,.058f,dark,wood);
     for(int k=-2;k<=2;k++)a.b(k*.201f,2.013f,-.111f,.086f,1.217f-ab(float(k))*.173f,.069f,chestnut,wood);
    }
   }
  }
  if(use==1||use==0){
   for(int i=-1;i<=1;i+=2){
    F q=end.sub(5.25f*i,0,-.258f);
    if(use==1)press(q,431+level*8+i,c);
    else settle(q.sub(0,0,-.508f),c);
   }
  }else if(use==2){
   mosaic(end.sub(-3.46f,1.578f,-.312f),level+1);
   mosaic(end.sub(3.46f,1.578f,-.312f),level+3);
   settle(end.sub(0,0,-.939f),c);
  }else{
   F dresser=end.sub(0,0,-.935f);
   Landmarks::frame(dresser,5.687f,1.16f,.938f,walnut);
   for(int j=-3;j<=3;j++){
    F q=dresser.sub(j*.744f,.938f,0);
    if(j%2){
     for(int k=0;k<5;k++)q.b(0,.049f*k,0,.401f,.049f,.369f,k%2?cream:porcelain);
    }else{
     q.b(0,0,0,.361f,.484f,.341f,steel,metal);
     q.b(0,.484f,0,.399f,.093f,.391f,brass,metal);
     q.b(0,.128f,-.231f,.081f,.065f,.146f,brass,metal);
     mug(q.sub(.264f,0,-.242f),cream);
    }
   }
  }
  // Inner room wall and outside corridor face share one partition.
  F wall=f.sub(-11.735f*side,0,t*10.22f,-side);
  for(int i=-1;i<=1;i++){
   F p=wall.sub(i*5.323f,0,0);
   bay(p,5.321f,c);
   if(i==0&&use==0)plaque(p.sub(0,2.4f,-.164f),lords?"COMMITTEE":"EVIDENCE",c,4.067f,.348f);
   else if(i==0&&use==1)press(p.sub(0,0,-.21f),221+t,c);
   else mosaic(p.sub(0,1.334f,-.153f),level+i+3);
   if(i&&use!=1)settle(p.sub(0,0,-.731f),c);
   F passage=p.sub(0,0,.531f,2);
   bay(passage,5.321f,c);
   if(i)portcullis(passage.sub(0,2.175f,-.14f),gold);
   else{
    mosaic(passage.sub(0,1.313f,-.163f),level+3+t);
    settle(passage.sub(0,0,-.689f),c);
   }
  }
  for(int j=0;j<3;j++){
   float d=t*(3.625f+5.747f*j);
   bool west=f.o.x<-290&&ab(f.o.z-d-264)<9;
   rib(f.sub(west?4.591f:0,0,d),west?13.711f:21.267f,walnut);
   for(int i=-1;i<=1;i+=2){
    if(west&&i<0)continue;
    F a=f.sub(4.88f*i,0,d);
    a.b(0,4.328f,0,2.056f,.117f,.503f,brass,metal);
    a.b(0,4.275f,0,1.882f,.054f,.411f,ember,lamp);
   }
  }
  if(use==2)consultation(f.sub(0,.042f,t*5.05f),c,level==3?2:0);
  // Floor accents sit on the existing eighteen-metre-wide approach.
  for(int j=-3;j<=3;j++){
   F tile=f.sub(j*1.55f,.042f,t*13.645f);
   if(tile.o.x<-298&&ab(tile.o.z-264)<9)continue;
   tile.b(0,0,0,.442f,.009f,.442f,gold,wood);
   tile.b(0,.009f,0,.265f,.005f,.265f,c,wood);
  }
 }
}

static void windows(F f,int level){
 for(int s=-1;s<=1;s+=2)for(int j=-12;j<=12;j++){
  if(!j&&!level)continue;
  float z=300+j*7.64f;
  // No blind glass set into the neighbouring solid towers.
  if(s>0&&(ab(z-230)<9||ab(z-280)<9||ab(z-330)<9||ab(z-380)<9))continue;
  if(s<0&&(ab(z-264)<11||z>385))continue;
  F win=f.sub(31.475f*s,0,300-z,s);
  win.b(0,.944f,0,5.896f,.154f,.358f,freestone,wood);
  win.b(0,3.108f,0,5.891f,.119f,.198f,honey,wood);
  for(int i=-2;i<=2;i++){
   win.b(i*1.144f,1.093f,0,.102f,3.129f,.183f,freestone,wood);
   win.b(i*1.144f,3.152f,-.071f,.183f,.19f,.087f,gold,metal);
   if(i==2)continue;
   F p=win.sub((i+.5f)*1.144f,3.235f,0);
   p.b(0,-.027f,0,.127f,.928f,.083f,brass,metal);
   for(int k=-1;k<=1;k+=2){
    p.b(k*.312f,.415f,0,.467f,.129f,.112f,honey,wood);
    p.b(k*.34f,.491f,0,.145f,.292f,.115f,j<0?pine:claret,pane);
   }
  }
 }
}
static void corridors(F f,int level,int wing){
 F a=f.sub(0,0,-wing*50,wing>0?2:0);
 U c=wing>0?claret:pine;
 for(int i=-6;i<=6;i++)rib(a.sub(0,0,i*6.173f),11.494f,walnut);
 for(int i=-2;i<=2;i++)rib(a.sub(i*2.312f,0,0,1),78.62f,walnut);
 for(int j=-12;j<=12;j++){
  F q=a.sub(0,.049f,3.061f*j);
  for(int i=-1;i<=1;i+=2){
   q.b(i*2.855f,0,0,.329f,.01f,.329f,gold,wood);
   q.b(i*2.855f,.01f,0,.195f,.007f,.195f,dark,wood);
  }
 }
 F back=a.sub(0,0,44.568f);
 for(int i=-5;i<=5;i++){
  F q=back.sub(i*5.251f,0,0);
  if(q.o.z>389&&q.o.x<-290)continue;
  bay(q,5.251f,c);
  if(i){
   mosaic(q.sub(0,1.343f,-.17f),6+i+level);
   if(i%2)settle(q.sub(0,0,-.701f),c);
  }else{
   plaque(q.sub(0,2.512f,-.156f),wing>0?"HOUSE OF LORDS":"HOUSE OF COMMONS",c,4.727f,.311f);
   portcullis(q.sub(0,1.456f,-.155f),gold);
  }
 }
 for(int s=-1;s<=1;s+=2){
  for(int j=0;j<3;j++){
   F b=a.sub(s*(6+j*8),0,41.869f);
   if(b.o.z>389&&b.o.x<-290)continue;
   electrolier(b,c,4);
  }
  for(int j=0;j<2;j++){
   bool outer=j!=0;
   F room=f.sub(s*18,0,-wing*(outer?69.5f:29.5f));
   suite(room,level,s,outer,wing>0);
  }
 }
}
// Clock teaching cases. The original three trains remain at the foot and
// head of the stair. The landings in between show their individual parts.
static void mechanism(F f,int k){
 f.b(0,0,0,3.036f,3.794f,.192f,enamel,metal);
 f.b(0,.076f,-.143f,2.891f,3.566f,.104f,lead,metal);
 f.b(0,.122f,-.215f,2.774f,3.48f,.066f,0x305475,metal);
 for(int i=-1;i<=1;i+=2){
  f.b(i*1.483f,0,-.125f,.098f,3.891f,.307f,brass,metal);
  f.b(i*1.483f,3.884f,-.125f,.193f,.171f,.356f,gold,metal);
 }
 f.b(0,3.691f,-.124f,3.177f,.139f,.4f,gold,metal);
 if(k%4==0){
  // Pendulum and pair of hanging weights.
  for(int i=-1;i<=1;i++){
   F b=f.sub(i*.684f,0,-.323f);
   float h=.476f+(i+1)*.414f;
   b.b(0,h,0,.065f,3.362f-h,.079f,gold,metal);
   b.b(0,h,0,.388f,.692f,.314f,brass,metal);
   b.b(0,h+.062f,0,.402f,.124f,.33f,steel,metal);
   Landmarks::wheel(b.sub(0,3.117f,0),.232f,brass,false);
  }
 }else if(k%4==1){
  Landmarks::wheel(f.sub(-.339f,1.774f,-.41f),.771f,gold,true);
  Landmarks::wheel(f.sub(.735f,2.689f,-.41f),.453f,brass,true);
  Landmarks::wheel(f.sub(.664f,.891f,-.41f),.389f,steel,true);
  for(int i=-1;i<=1;i++)f.b(.64f*i,.328f,-.282f,.045f,3.231f,.066f,steel,metal);
 }else if(k%4==2){
  // Blue chapter ring, opal field and raised hour markers.
  for(int j=-10;j<=10;j++){
   float r=1.164f*cosf(j*.114f);
   f.b(0,1.864f+.107f*j,-.283f,2*r,.109f,.082f,alabaster,lamp);
  }
  for(int j=0;j<60;j++){
   float a=j*.104719755f;
   f.b(.954f*sinf(a),1.89f+.954f*cosf(a)-(j%5?.025f:.077f),-.338f,
    j%5?.031f:.109f,j%5?.054f:.154f,.045f,enamel,metal);
  }
  f.b(0,1.871f,-.383f,.081f,.846f,.05f,enamel,metal);
  f.b(.287f,1.847f,-.38f,.596f,.092f,.058f,enamel,metal);
  f.b(0,1.808f,-.368f,.177f,.167f,.208f,gold,metal);
 }else{
  // Sectional bell model with a hanging clapper.
  f.b(0,.784f,-.339f,.086f,2.517f,.13f,iron,metal);
  f.b(0,.638f,-.339f,.286f,.347f,.234f,iron,metal);
  f.b(0,3.162f,-.368f,1.945f,.193f,.341f,dark,wood);
  for(int j=0;j<9;j++){
   float width=.943f+.015f*j*j;
   f.b(0,2.925f-.227f*j,-.372f,width,.229f,.223f,j%3?0xa07544:brass,metal);
  }
 }
}
static const char* exhibit(int l){
 switch(l){
  case 0:return "ELIZABETH TOWER";
  case 1:return "TIMEKEEPERS";
  case 2:return "CLOCK DIALS";
  case 3:return "BELL FOUNDRY";
  case 4:return "PENDULUM";
  case 5:return "GOING TRAIN";
  case 6:return "OPAL GLASS";
  case 7:return "WESTMINSTER CHIMES";
  case 8:return "WINDING ROOM";
  case 9:return "ESCAPEMENT";
  case 10:return "DIAL ROOM";
  default:return "GREAT CLOCK";
 }
}
static void tower(F f,int l){
 U c=l<4?enamel:l<8?0x25554e:0x49384a;
 // No cross member or pendant enters the stair opening or its approaches.
 for(int j=-2;j<=2;j++){
  rib(f.sub(3.581f,0,j*3.553f),12.258f,lead);
  rib(f.sub(-7.531f,0,j*3.553f),3.443f,lead);
 }
 for(int i=0;i<3;i++)rib(f.sub(.071f+3.746f*i,0,0,1),17.841f,lead);
 for(int i=-1;i<=1;i+=2){
  electrolier(f.sub(1.107f,0,i*4.176f),c,4);
  electrolier(f.sub(6.671f,0,i*4.176f),c,4);
 }
 runner(f,3.854f,17.012f,c);
 if(!l){
  // Clock display at (-255,185.8) faces the visitor coming up from +z.
  F b=f.sub(5,0,6.482f);
  b.b(0,0,0,5.005f,4.66f,.179f,enamel,metal);
  for(int i=-4;i<=4;i++)b.b(.583f*i,.093f,-.114f,.048f,4.331f,.062f,brass,metal);
  plaque(b.sub(0,2.803f,-.205f),exhibit(l),enamel,4.582f,.324f);
  plaque(b.sub(0,2.187f,-.205f),"LONDON  1859",enamel,3.061f,.225f);
  for(int s=-1;s<=1;s+=2){
   F p=b.sub(2.312f*s,0,-.689f);
   p.b(0,0,0,.311f,2.03f,.289f,walnut,wood);
   p.b(0,2.03f,0,.411f,.096f,.393f,brass,metal);
   p.b(0,2.126f,0,.276f,.49f,.247f,ember,lamp);
   p.b(0,2.616f,0,.347f,.087f,.337f,brass,metal);
  }
  runner(f.sub(5,0,5.142f),5.924f,3.137f,enamel);
  mechanism(f.sub(5.47f,0,-6.514f,2),2);
  settle(f.sub(5.451f,0,-5.121f,2),c);
  for(int s=-1;s<=1;s+=2){
   F q=f.sub(-4.432f,0,s*7.163f,s>0?0:2);
   mechanism(q,s>0?1:3);
  }
  return;
 }
 for(int s=-1;s<=1;s+=2){
  // Decorative interior glazing on the baked dark panes. Retain clear
  // views at eye height below the coloured transom.
  F w=f.sub(8.991f*s,0,0,s);
  for(int j=-3;j<=3;j++){
   w.b(j*2.415f,0,0,.149f,3.985f,.226f,freestone,wood);
   w.b(j*2.415f,3.297f,0,.263f,.278f,.312f,gold,metal);
   if(j==3)continue;
   F p=w.sub(j*2.415f+1.208f,0,0);
   p.b(0,3.108f,0,2.282f,.133f,.218f,honey,wood);
   for(int i=-2;i<=2;i++)p.b(i*.425f,3.238f,0,.331f,.612f,.094f,i%2?c:brass,pane);
   p.b(0,.725f,0,2.281f,.131f,.26f,freestone,wood);
  }
  F wall=f.sub(0,0,8.838f*s,s>0?0:2);
  for(int j=-1;j<=1;j++){
   F q=wall.sub(j*4.707f,0,0);
   bay(q,4.701f,c);
   if(!j){
    plaque(q.sub(0,2.426f,-.192f),s>0?exhibit(l):l==11?"BELFRY":"TOWER STAIRS",c,4.329f,.263f);
    portcullis(q.sub(0,1.456f,-.144f),gold);
   }else if(j*s>0)mechanism(q.sub(0,0,-.394f),l+(s<0?2:0));
   else if(l%3==1)press(q.sub(0,0,-.221f),115+l,c);
   else mosaic(q.sub(0,1.316f,-.151f),l);
  }
  // Complete the two baked timber benches with leather pads, turned
  // brass arms and individual buttoned backrests.
  F bench=f.sub(4.42f,0,s*5.36f,s>0?0:2);
  for(int i=-2;i<=2;i++){
   bench.b(.787f*i,.65f,-.084f,.766f,.105f,.923f,c,wood);
   bench.b(.787f*i,.761f,.339f,.757f,.476f,.112f,c,wood);
   bench.b(.787f*i,.992f,.274f,.049f,.048f,.024f,brass,metal);
  }
  for(int j=-1;j<=1;j+=2){
   bench.b(1.998f*j,.65f,-.344f,.064f,.352f,.066f,brass,metal);
   bench.b(1.998f*j,1.002f,0,.094f,.075f,.796f,dark,wood);
  }
 }
 // Shallow instrument sideboard against the east glass. A full clear
 // strip along the stair side links the upper and lower landings.
 F shop=f.sub(8.246f,0,0,1);
 Landmarks::frame(shop,4.327f,.883f,.87f,dark);
 for(int j=-2;j<=2;j++){
  F q=shop.sub(j*.818f,.87f,0);
  if(l%3==1&&j%2)Landmarks::folio(q,claret);
  else if(l%3==2&&j%2)Landmarks::lampStand(q,c);
  else{
   q.b(0,0,0,.606f,.054f,.611f,brass,metal);
   q.b(0,.054f,0,.499f,.096f,.49f,lead,metal);
   Landmarks::wheel(q.sub(0,.368f,0),.213f,gold,j!=0);
  }
 }
}

static void belfry(F f){
 // The roof landing still belongs to 20311. Never span the stair void
 // or the space below the clapper. The five bells are in the base bake.
 for(int s=-1;s<=1;s+=2){
  F w=f.sub(0,0,8.981f*s,s>0?0:2);
  for(int j=-3;j<=3;j++){
   F q=w.sub(j*2.332f,0,0);
   q.b(0,0,0,.212f,10.898f,.232f,lead,metal);
   for(int h=0;h<5;h++)q.b(0,.36f+h*2.475f,0,.318f,.11f,.336f,brass,metal);
   if(j==3)continue;
   for(int k=0;k<13;k++)q.b(1.166f,3.136f+k*.54f,0,2.203f,.235f,.21f,k%2?dark:walnut,wood);
  }
  w.b(0,1.029f,0,14.171f,.139f,.319f,walnut,wood);
  w.b(0,2.495f,0,14.171f,.139f,.319f,walnut,wood);
  plaque(w.sub(0,1.873f,-.205f),s>0?"QUARTER BELLS":"BIG BEN",enamel,4.17f,.314f);
  for(int j=-1;j<=1;j+=2){
   F post=f.sub(j*6.45f,0,s*6.6f);
   for(int h=0;h<6;h++){
    post.b(0,.441f+1.938f*h,0,.806f,.124f,.795f,brass,metal);
    post.b(0,.565f+1.938f*h,0,.658f,.148f,.659f,lead,metal);
   }
   F cable=f.sub(j*4.81f,0,s*4.66f);
   cable.b(-.994f,0,.637f,.072f,10.169f,.072f,brass,metal);
   cable.b(-.751f,9.85f,.637f,.599f,.238f,.176f,iron,metal);
   Landmarks::wheel(cable.sub(-.75f,9.898f,.523f),.366f,gold,false);
  }
  F wall=f.sub(s*8.796f,0,0,s);
  for(int j=-2;j<=2;j++){
   F q=wall.sub(j*3.21f,0,0);
   q.b(0,0,0,.209f,11.21f,.241f,lead,metal);
   q.b(0,2.313f,-.141f,.249f,.507f,.211f,ember,lamp);
   q.b(0,2.82f,-.147f,.334f,.165f,.344f,brass,metal);
   for(int h=0;h<6;h++)q.b(0,3.23f+h*1.37f,0,3.21f,.14f,.183f,dark,wood);
  }
  runner(f.sub(0,0,6.818f*s),11.226f,2.719f,lead);
 }
}
// Keep large spans in independently cuttable pieces, even on the long
// corridor runners. No keys are allocated for trim or fixed furnishings.
static void splitSpans(int start){
 int stop=length;
 for(int i=start;i<stop;i++){
  Box b=out[i];
  int nx=1+int(b.s.x/6.5f),nz=1+int(b.s.z/6.5f),ny=1+int(b.s.y/4.87f);
  if(nx*ny*nz==1)continue;
  V size={b.s.x/nx,b.s.y/ny,b.s.z/nz};
  for(int x=0;x<nx;x++)for(int y=0;y<ny;y++)for(int z=0;z<nz;z++){
   Box part=b;
   part.p=b.p+V{size.x*(x+.5f-.5f*nx),size.y*(y+.5f-.5f*ny),size.z*(z+.5f-.5f*nz)};
   part.s=size;
   if(!x&&!y&&!z)out[i]=part;
   else F{part.p,1,0,b.group,0}.b(0,-size.y*.5f,0,size.x,size.y,size.z,b.rgb,b.flags);
  }
 }
}
static void generate(int count){
 if(count<=0||!out)return;
 int start=length;
 for(int level=0;level<5;level++){
  F f={{-277,.34f+level*5,300},1,0,U(20400+level),0};
  windows(f,level);
  lobby(f,level);
  for(int wing=-1;wing<=1;wing+=2){
   if(level)corridors(f,level,wing);
   else{
    F a=f.sub(0,0,-wing*46,wing>0?2:0);
    chamber(a,wing>0);
    division(a,wing>0);
    orders(f.sub(0,0,-wing*18.063f,wing>0?2:0),wing>0);
    library(f.sub(0,0,-wing*81,wing>0?2:0),wing>0);
   }
  }
 }
 for(int level=0;level<12;level++){
  F f={{-260,.34f+level*5,191},1,0,U(20300+level),0};
  tower(f,level);
  if(level==11)belfry(f.sub(0,5,0));
 }
 splitSpans(start);
 logline("WESTMINSTER rows=%d",length-start);
}
struct View {const char* name; V eye,aim;};
static constexpr View views[]={
 {"central-lobby",{-306,2,300},{-284,2.45f,297}},
 {"commons-library",{-280,2,231.5f},{-284,2.24f,208}},
 {"lords-chamber",{-277,2,327.4f},{-277,2.12f,359}},
 {"division",{-257.7f,2,274.9f},{-260,2.15f,253}},
 {"committee",{-284.2f,7.02f,270.5f},{-297,7.55f,276}},
 {"peers-gallery",{-270.1f,17.02f,329.5f},{-260,17.48f,320}},
 {"clock-exhibit",{-259,2,192},{-255,2,185.8f}},
 {"belfry",{-265.1f,62.06f,184.9f},{-258.29f,65.67f,191}}
};
}
