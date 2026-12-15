// Inside HighStreet, after london_landmarks.inc. The local front of a
// wall fitting is -Z. Heights start at the top face of the baked slab.
// Use the shell's group even for the tiny painted strokes and pendants.
namespace Royal {
using Landmarks::gild;
using Landmarks::ivory;
using Landmarks::vellum;
using Landmarks::mahogany;
using Landmarks::frame;
constexpr U claret=0x852339, jade=0x256152, sapphire=0x335b80, ochre=0xb67845,
            giltShadow=0x936535, ebony=0x30222b, pearl=0xfff2d9;
static F at(int id,int l,float x,float z,int turn=0){
 return F{{x,.34f+5*l,z},1,0,U(id*100+l),0}.sub(0,0,0,turn);
}

// Savonnerie borders with repeating lozenges and corner blocks.
static void runner(F f,float w,float d,U colour,bool stonework=false){
 U edge=stonework?ebony:gild;
 f.b(0,0,0,w,.015f,d,colour,wood);
 for(int s=-1;s<=1;s+=2){
  for(int k=0;k<3;k++){
   float inset=.085f+.119f*k,b=k==1?.136f:.032f;
   f.b(0,.015f,s*(d*.5f-inset),w-inset*2+b,.008f,b,k==1?edge:ivory,wood);
   f.b(s*(w*.5f-inset),.015f,0,b,.008f,d-inset*2-b,k==1?edge:ivory,wood);
  }
  for(int j=-4;j<=4;j++){
   f.b(j*(w-.91f)*.114f,.023f,s*(d*.5f-.204f),.084f,.006f,.09f,ivory,wood);
   f.b(s*(w*.5f-.204f),.023f,j*(d-.91f)*.114f,.09f,.006f,.084f,ivory,wood);
  }
  for(int t=-1;t<=1;t+=2){
   F knot=f.sub(s*(w*.5f-.58f),.015f,t*(d*.5f-.58f));
   knot.b(0,0,0,.41f,.009f,.41f,edge,wood);
   knot.b(0,.009f,0,.31f,.006f,.31f,colour,wood);
   knot.b(0,.015f,0,.12f,.005f,.12f,ivory,wood);
  }
 }
 for(int i=-5;i<=5;i++){
  float p=.115f*(6-ab(i));
  f.b(i*.144f,.015f,0,.145f,.008f,p*2,edge,wood);
  if(i>-5&&i<5)f.b(i*.144f,.023f,0,.145f,.006f,p*2-.22f,stonework?ivory:tint(colour,20),wood);
 }
}
// Stepped plaster, painted reveals and gilded beads below the deck.
// A lantern is a luminous false light, never a hole into the next room.
static void coffer(F f,float w,float d,U colour,bool lantern=false){
 f.b(0,4.59f,0,w,.07f,d,ivory);
 f.b(0,4.552f,0,w-.53f,.038f,d-.53f,colour,wood);
 f.b(0,4.51f,0,w-.85f,.042f,d-.85f,lantern?0xfceccc:0xf5e6cc,lit);
 for(int s=-1;s<=1;s+=2){
  for(int j=0;j<3;j++){
   float v=.114f+.215f*j,t=j==0?.177f:.062f;
   f.b(0,4.351f+j*.047f,s*(d*.5f-v),w-2*v+t,.239f-.047f*j,t,j==1?gild:chalk,j==1?metal:0);
   f.b(s*(w*.5f-v),4.351f+j*.047f,0,t,.239f-.047f*j,d-2*v-t,j==1?gild:chalk,j==1?metal:0);
  }
  for(int t=-1;t<=1;t+=2){
   F p=f.sub(s*(w*.5f-.525f),4.317f,t*(d*.5f-.525f));
   p.b(0,0,0,.51f,.193f,.51f,gild,metal);
   p.b(0,-.05f,0,.337f,.05f,.337f,ivory);
  }
 }
 if(lantern){
  for(int i=-2;i<=2;i++)f.b(i*(w-1)*.167f,4.403f,0,.064f,.107f,d-1,giltShadow,metal);
  for(int i=-1;i<=1;i++)f.b(0,4.382f,i*(d-1)*.25f,w-1,.128f,.056f,giltShadow,metal);
 }else{
  f.b(0,4.455f,0,2.55f,.055f,2.55f,colour,wood);
  f.b(0,4.397f,0,2.24f,.058f,2.24f,gild,metal);
  f.b(0,4.342f,0,2.09f,.055f,2.09f,ivory);
  // Gold rosettes set out on the plaster field around each light.
  for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2){
   if(d<5)continue;
   F rose=f.sub(i*w*.314f,4.381f,j*d*.297f);
   for(int k=-3;k<=3;k++)
    rose.b(k*.168f,.032f,0,.17f,.097f,1.446f-.32f*ab(k),colour,wood);
   rose.b(0,-.007f,0,.67f,.039f,.66f,gild,metal);
   rose.b(0,-.052f,0,.481f,.045f,.47f,ivory);
   rose.b(0,-.115f,0,.249f,.063f,.237f,gild,metal);
  }
 }
}
// Expand the baked brass squares into lustres. At new locations add a
// suspension and a central bowl as well.
static void lustre(F f,bool existing){
 if(!existing){
  f.b(0,3.68f,0,.114f,.697f,.114f,brass,metal);
  f.b(0,3.5f,0,.69f,.181f,.69f,ivory);
  f.b(0,3.37f,0,.478f,.13f,.478f,gild,metal);
  f.b(0,3.08f,0,.23f,.29f,.23f,ember,lamp);
 }
 for(int i=0;i<16;i++){
  float a=i*.39269908f,x=cosf(a),z=sinf(a),drop=i%2?.265f:.428f;
  f.b(x*1.186f,3.689f,z*1.186f,.494f,.051f,.494f,gild,metal);
  f.b(x*1.19f,3.686f-drop,z*1.19f,.054f,drop,.054f,glass,pane);
  f.b(x*1.19f,3.55f-drop,z*1.19f,.102f,.136f,.102f,pearl,lit);
  if(i%2==0){
   if(!existing&&(i==0||i==4))f.b(0,3.69f,0,ab(x)*2.42f+.058f,.055f,ab(z)*2.42f+.058f,brass,metal);
   f.b(x*1.29f,3.755f,z*1.29f,.079f,.214f,.079f,ivory);
   f.b(x*1.29f,3.969f,z*1.29f,.102f,.122f,.102f,ember,lamp);
  }
 }
}
static void drape(F f,float w,U c,bool blind){
 f.b(0,4.046f,0,w,.23f,.296f,c,wood);
 f.b(0,4.276f,0,w+.069f,.118f,.362f,gild,metal);
 f.b(0,4.394f,0,w,.266f,.241f,ivory);
 f.b(0,4.011f,-.113f,w,.035f,.118f,gild,metal);
 if(blind){
  f.b(0,3.225f,0,w-.55f,.79f,.065f,0xe8d5ad,wood);
  f.b(0,3.158f,0,w-.48f,.067f,.109f,brass,metal);
 }
 for(int s=-1;s<=1;s+=2){
  for(int i=0;i<7;i++){
   float x=s*(w*.5f-.084f-.119f*i),v=i%2?-.095f:-.028f;
   f.b(x,.069f,v,.122f,3.977f,.143f,tint(c,i%2?13:-16),wood);
   f.b(x,.103f,v-.081f,.122f,.045f,.034f,gild,metal);
   f.b(x-s*.847f,3.58f+.061f*i,0,.128f,.47f-.061f*i,.124f,tint(c,i%2?4:-12),wood);
  }
  f.b(s*(w*.5f-.437f),1.42f,-.047f,.919f,.127f,.33f,gild,metal);
  f.b(s*(w*.5f-.834f),1.045f,-.195f,.053f,.42f,.052f,gild,metal);
  f.b(s*(w*.5f-.834f),.907f,-.195f,.122f,.153f,.107f,brass,metal);
 }
}
static void settee(F f,U damask){
 frame(f,2.256f,.846f,.405f,brass);
 f.b(0,.401f,.329f,2.081f,.776f,.176f,gild,metal);
 f.b(0,.493f,.277f,1.967f,.616f,.132f,damask,wood);
 f.b(0,1.136f,.329f,1.366f,.121f,.154f,brass,metal);
 for(int i=-1;i<=1;i++){
  f.b(i*.645f,.407f,-.061f,.629f,.161f,.681f,damask,wood);
  f.b(i*.645f,.461f,-.407f,.619f,.016f,.026f,gild,metal);
  for(int j=-1;j<=1;j++)for(int k=0;k<2;k++)
   f.b(i*.645f+.182f*j,.701f+.209f*k,.196f,.035f,.036f,.038f,gild,metal);
 }
 for(int s=-1;s<=1;s+=2){
  f.b(1.05f*s,.399f,-.297f,.109f,.394f,.124f,gild,metal);
  f.b(1.05f*s,.727f,0,.159f,.104f,.878f,brass,metal);
  f.b(1.05f*s,.822f,0,.166f,.091f,.621f,damask,wood);
  f.b(.706f*s,.566f,.042f,.409f,.41f,.242f,ivory);
  f.b(.706f*s,.616f,-.082f,.309f,.31f,.022f,0xbb8a50,wood);
  f.b(.706f*s,.693f,-.097f,.152f,.151f,.017f,damask,wood);
 }
}
static void tea(F f){
 frame(f,1.411f,.784f,.61f,mahogany);
 f.b(0,.61f,0,1.326f,.028f,.721f,ivory);
 for(int s=-1;s<=1;s+=2){
  f.b(s*.418f,.638f,-.156f,.228f,.019f,.213f,steel,metal);
  mug(f.sub(s*.418f,.658f,-.156f),ivory);
  f.b(s*.418f,.638f,.177f,.235f,.012f,.161f,accent(s+3),wood);
  f.b(s*.418f,.651f,.177f,.209f,.004f,.134f,vellum,wood);
 }
 pot(f.sub(0,.638f,.01f),.298f,0x467287,367);
}


// Small relief pictures. Each layer projects towards the visitor. The
// galleries on the reverse of the long partitions have independent hangs.
static void canvas(F f,int subject,U seed){
 U sky[]={0x849ab1,0xc38163,0x7b9b91,0x887788,0xddb578};
 U ground[]={0x392530,0x193338,0x543433,0x34313c};
 U field=subject<2?ground[seed%4]:sky[seed%5];
 f.b(0,0,0,3.76f,2.51f,.105f,ebony,wood);
 f.b(0,.045f,-.075f,3.66f,2.42f,.065f,brass,metal);
 f.b(0,.121f,-.12f,3.51f,2.27f,.042f,giltShadow,wood);
 f.b(0,.176f,-.151f,3.39f,2.16f,.029f,gild,metal);
 f.b(0,.216f,-.173f,3.31f,2.08f,.022f,field,wood);
 for(int s=-1;s<=1;s+=2)for(int j=-1;j<=1;j+=2){
  f.b(s*1.754f,1.186f+j*1.121f,-.136f,.143f,.143f,.102f,ivory);
  f.b(s*1.754f,1.214f+j*1.121f,-.209f,.087f,.087f,.05f,gild,metal);
 }
 F q=f.sub(0,.217f,-.192f);
 if(subject==0){
  // Velvet, ermine, a sash and a powdered wig against a heavy curtain.
  U coat=seed%2?0x334b6c:0x8d2e34,skin=seed%3?0xe0a47a:0xad684d;
  for(int i=0;i<7;i++)q.b(-1.57f+i*.119f,.43f+.166f*i,0,.12f,1.64f-.166f*i,.019f,tint(claret,(i%3)*12-28),wood);
  q.b(0,.83f,0,.318f,.493f,.021f,skin,wood);
  for(int i=-6;i<=6;i++){
   float h=1.027f-.011f*i*i;
   q.b(i*.126f,0,-.022f,.127f,h,.031f,tint(coat,(i+6)%4*6),wood);
   q.b(i*.126f,h-.18f,-.044f,.127f,.182f,.019f,pearl,wood);
   if(i%2==0)q.b(i*.126f,h-.11f,-.059f,.04f,.052f,.017f,ebony,wood);
  }
  for(int j=0;j<10;j++)q.b(-.48f+j*.092f,j*.084f,-.079f,.209f,.085f,.023f,0xd8ad50,wood);
  for(int j=-4;j<=4;j++){
   q.b(0,1.513f+j*.097f,0,.89f-.024f*j*j,.099f,.027f,0xb9a997,wood);
   q.b(.074f,1.443f+j*.069f,-.032f,.513f-.013f*j*j,.071f,.04f,skin,wood);
  }
  for(int s=-1;s<=1;s+=2){
   for(int i=0;i<6;i++)q.b(s*(.364f+.036f*(i%2)),1.06f+i*.119f,-.037f,.145f,.123f,.032f,i%2?ivory:stone,wood);
   q.b(.091f+s*.108f,1.498f,-.059f,.071f,.041f,.022f,ebony,wood);
  }
  q.b(.126f,1.326f,-.059f,.135f,.038f,.023f,claret,wood);
  q.b(.406f,.667f,-.104f,.17f,.166f,.038f,gild,metal);
  q.b(.406f,.702f,-.134f,.093f,.091f,.027f,jade,wood);
 }else if(subject==1){
  // Still life with a blue-and-white pot, pears and loose roses.
  q.b(0,0,0,3.302f,.358f,.023f,0x784028,wood);
  q.b(0,.292f,-.021f,3.302f,.062f,.021f,ochre,wood);
  for(int i=0;i<9;i++)q.b(-.248f,.271f+.077f*i,-.035f,.75f-.019f*(i-4)*(i-4),.078f,.032f,i%3?ivory:sapphire,wood);
  for(int j=-3;j<=3;j++){
   float x=-.24f+j*.239f,y=1.63f-j*j*.052f+.167f*(j%2);
   U petal=(j+3+seed)%3==0?pearl:(j%2?0xd86356:0xeab346);
   q.b(x,.94f,-.031f,.033f,y-.94f,.028f,0x77974b,wood);
   q.b(x-.113f,y-.17f,-.062f,.321f,.098f,.032f,0x527340,wood);
   q.b(x,y,-.088f,.346f,.19f,.029f,petal,wood);
   q.b(x,y-.075f,-.11f,.192f,.337f,.032f,petal,wood);
   q.b(x,y+.036f,-.137f,.092f,.103f,.026f,ochre,wood);
  }
  for(int i=0;i<3;i++){
   q.b(.493f+i*.336f,.231f,-.049f,.319f,.251f,.03f,i%2?0xba5131:0xe5be51,wood);
   q.b(.506f+i*.336f,.464f,-.046f,.108f,.086f,.032f,0x798d31,wood);
  }
 }else{
  bool sea=subject==2;
  U shore=sea?0x34566b:0x586039;
  q.b(0,0,0,3.302f,.886f,.019f,shore,wood);
  float sun=seed%2?.92f:-.98f;
  for(int j=-4;j<=4;j++)q.b(sun,1.634f+.045f*j,-.022f,.427f-.016f*j*j,.046f,.024f,ivory,wood);
  for(int i=-10;i<=10;i++){
   float h=.045f*(hash(seed+i)%6)+.027f*ab(i);
   q.b(i*.157f,.83f,-.022f,.159f,h+.071f,.021f,sea?0x464959:0x304536,wood);
   q.b(i*.148f,.055f+.109f*(hash(seed+i*7)%6),-.044f,.286f,.033f,.026f,tint(shore,32),wood);
  }
  if(sea){
   q.b(0,.368f,-.066f,1.51f,.167f,.021f,ebony,wood);
   q.b(0,.264f,-.071f,1.16f,.11f,.025f,walnut,wood);
   for(int j=0;j<2;j++){
    float x=j*.69f-.313f;
    q.b(x,.493f,-.084f,.043f,1.251f-j*.29f,.026f,mahogany,wood);
    for(int i=0;i<8;i++)
     q.b(x-.304f+i*.036f,.612f+.131f*i-j*.037f*i,-.102f,.551f-.068f*i,.134f,.021f,j?vellum:pearl,wood);
   }
  }else{
   q.b(0,.604f,-.062f,1.599f,.528f,.032f,0xe1c598,wood);
   for(int i=0;i<5;i++)q.b(0,1.129f+i*.065f,-.071f,1.891f-i*.19f,.067f,.02f,0x995131,wood);
   for(int i=-2;i<=2;i++)q.b(i*.306f,i?.838f:.603f,-.102f,.137f,i?.203f:.432f,.023f,ebony,wood);
   for(int s=-1;s<=1;s+=2){
    q.b(1.295f*s,.292f,-.105f,.105f,.866f,.031f,mahogany,wood);
    for(int i=-3;i<=3;i++)q.b(1.295f*s,.93f+.129f*i,-.129f,.627f-.037f*i*i,.133f,.031f,0x253b28,wood);
   }
  }
 }
 f.b(0,-.199f,-.041f,.69f,.151f,.093f,gild,metal);
 for(int k=0;k<2;k++)f.b(0,-.168f+.054f*k,-.097f,k?.536f:.327f,.018f,.023f,ebony,wood);
}
static void pilaster(F f,U c){
 f.b(0,0,0,.556f,.256f,.459f,stone);
 f.b(0,.256f,0,.486f,.371f,.417f,ivory);
 f.b(0,.627f,0,.502f,.113f,.443f,gild,metal);
 f.b(0,.74f,0,.36f,3.014f,.344f,c);
 for(int j=-1;j<=1;j++)f.b(.104f*j,.79f,-.18f,.042f,2.914f,.036f,ivory);
 f.b(0,3.754f,0,.439f,.127f,.412f,gild,metal);
 f.b(0,3.881f,0,.522f,.235f,.484f,ivory);
 f.b(0,4.116f,0,.677f,.16f,.65f,brass,metal);
 f.b(0,4.276f,0,.788f,.384f,.719f,ivory);
}
static void sconce(F f){
 f.b(0,1.833f,0,.21f,.635f,.128f,brass,metal);
 f.b(0,2.04f,-.21f,.074f,.073f,.339f,gild,metal);
 f.b(0,2.04f,-.35f,.587f,.074f,.071f,gild,metal);
 for(int i=-1;i<=1;i++){
  f.b(i*.253f,2.101f,-.35f,.084f,.213f,.091f,pearl);
  f.b(i*.253f,2.314f,-.35f,.116f,.129f,.129f,ember,lamp);
  f.b(i*.253f,1.906f,-.35f,.053f,.136f,.057f,glass,pane);
 }
}
static void panel(F f,float w,U c){
 f.b(0,0,0,w,4.66f,.081f,c,wood);
 f.b(0,0,-.078f,w,.699f,.105f,0xeee0c6);
 f.b(0,.699f,-.097f,w,.087f,.15f,gild,metal);
 f.b(0,.072f,-.127f,w,.116f,.096f,giltShadow,wood);
 f.b(0,3.931f,-.097f,w,.101f,.153f,gild,metal);
 f.b(0,4.032f,-.084f,w,.359f,.161f,ivory);
 f.b(0,4.391f,-.115f,w,.269f,.274f,stone);
 for(int s=-1;s<=1;s+=2){
  f.b(0,2.307f+s*1.426f,-.048f,w-.63f,.041f,.038f,brass,metal);
  f.b(s*(w*.5f-.332f),.917f,-.048f,.042f,2.82f,.038f,brass,metal);
 }
}
static void urn(F f,U c){
 for(int i=0;i<12;i++){
  float d=i<2?.402f:i<8?.59f-.023f*(i-5)*(i-5):i==11?.426f:.309f;
  f.b(0,i*.079f,0,d,.079f,d,i%5==1?gild:i%3?c:ivory,i%5==1?metal:wood);
 }
 for(int s=-1;s<=1;s+=2){
  f.b(s*.348f,.408f,0,.065f,.348f,.068f,brass,metal);
  for(int j=0;j<2;j++)f.b(s*.269f,.406f+j*.306f,0,.201f,.056f,.074f,gild,metal);
 }
 f.b(0,.948f,0,.097f,.101f,.097f,gild,metal);
}
static void hearth(F f,U c){
 f.b(0,0,-.51f,3.98f,.103f,1.023f,stone);
 f.b(0,.103f,-.22f,3.68f,1.242f,.443f,ivory);
 f.b(0,.103f,-.448f,2.286f,1.075f,.095f,ink,metal);
 for(int s=-1;s<=1;s+=2){
  f.b(1.451f*s,.103f,-.464f,.481f,1.242f,.469f,stone);
  for(int j=-1;j<=1;j++)f.b(s*1.451f+j*.127f,.19f,-.702f,.059f,1.051f,.054f,gild,metal);
  urn(f.sub(s*1.414f,1.568f,-.433f),c);
 }
 f.b(0,1.345f,-.423f,3.861f,.08f,.851f,gild,metal);
 f.b(0,1.425f,-.445f,4.028f,.143f,.938f,ivory);
 f.b(0,.156f,-.694f,1.86f,.153f,.376f,ebony,wood);
 for(int i=-6;i<=6;i++){
  f.b(i*.135f,.305f,-.649f,.139f,.14f+.05f*((i+6)*5%7),.144f,i%2?0xf38a44:0xe85825,lamp);
  f.b(i*.135f,.104f,-.877f,.042f,.337f,.047f,iron,metal);
 }
 f.b(0,.414f,-.878f,1.77f,.057f,.054f,brass,metal);
 f.b(0,1.568f,-.176f,1.958f,2.168f,.212f,gild,metal);
 f.b(0,1.699f,-.292f,1.71f,1.896f,.061f,0xa9b9b6,lit);
 for(int s=-1;s<=1;s+=2)f.b(.604f*s,1.699f,-.334f,.031f,1.896f,.023f,brass,metal);
}

// Personal and working furniture for the suites.
static void bureau(F f,U c,bool reception){
 float w=reception?3.48f:2.48f;
 frame(f,w,1.12f,.823f,mahogany);
 f.b(0,.823f,0,w-.14f,.021f,.993f,gild,metal);
 f.b(0,.844f,0,w-.199f,.013f,.934f,c,wood);
 for(int s=-1;s<=1;s+=2){
  F side=f.sub(s*(w*.5f-.37f),.137f,0);
  side.b(0,0,0,.511f,.548f,.921f,walnut,wood);
  for(int j=0;j<3;j++){
   side.b(0,j*.178f,-.461f,.47f,.169f,.054f,ochre,wood);
   side.b(0,j*.178f+.071f,-.499f,.131f,.043f,.053f,gild,metal);
  }
 }
 seat(f.sub(0,0,-.947f),c);
 Landmarks::folio(f.sub(0,.857f,-.17f),claret);
 Landmarks::lampStand(f.sub(.803f,.857f,-.133f),c);
 for(int i=0;i<4;i++){
  F book=f.sub(-.809f+i*.022f,.857f+i*.076f,.031f);
  book.b(0,0,0,.396f,.076f,.488f,i%2?navy:claret,wood);
  book.b(.009f,.012f,-.245f,.34f,.053f,.017f,vellum,wood);
 }
 if(reception){
  f.b(0,.058f,.493f,w-.191f,.621f,.11f,c,wood);
  f.b(0,.205f,.56f,1.66f,.392f,.053f,gild,metal);
  f.b(0,.233f,.592f,1.609f,.335f,.018f,ebony,wood);
  f.sub(0,0,0,2).text("INFORMATION",0,.322f,-.61f,.156f,pearl);
 }else{
  for(int j=0;j<7;j++)
   f.b(0,.857f+j*.065f,.482f-j*j*.009f,w-.142f,.066f,.069f,j%3?walnut:ochre,wood);
  f.b(0,1.312f,.305f,w-.04f,.047f,.525f,gild,metal);
  for(int s=-1;s<=1;s+=2)f.b(s*(w*.5f-.084f),.857f,.311f,.084f,.456f,.472f,walnut,wood);
 }
}
static void stand(F f,U c,int style){
 f.b(0,0,0,.927f,.126f,.927f,stone);
 f.b(0,.126f,0,.816f,.124f,.816f,brass,metal);
 f.b(0,.25f,0,.675f,.901f,.675f,c,wood);
 for(int s=-1;s<=1;s+=2){
  f.b(.341f*s,.282f,0,.036f,.821f,.566f,ivory);
  f.b(0,.282f,.341f*s,.566f,.821f,.036f,ivory);
 }
 f.b(0,1.151f,0,.771f,.063f,.771f,gild,metal);
 f.b(0,1.214f,0,.929f,.114f,.929f,ivory);
 F a=f.sub(0,1.328f,0);
 if(style==0)urn(a,c);
 else if(style==1)pot(a,.718f,c,81);
 else{
  // Carved bust and turned socle.
  a.b(0,0,0,.501f,.093f,.451f,stone);
  a.b(0,.093f,0,.398f,.147f,.347f,ivory);
  a.b(0,.24f,0,.686f,.196f,.406f,chalk);
  a.b(0,.436f,0,.872f,.198f,.405f,ivory);
  a.b(0,.634f,0,.339f,.211f,.294f,stone);
  a.b(.024f,.811f,-.062f,.452f,.53f,.414f,ivory);
  a.b(.034f,.923f,-.296f,.082f,.126f,.061f,pearl);
  a.b(0,1.253f,0,.531f,.203f,.512f,chalk);
  for(int s=-1;s<=1;s+=2)for(int j=0;j<5;j++)
   a.b(s*(.241f-j*.014f),.989f+j*.091f,.081f,.115f,.11f,.265f,stone);
 }
}
static void cabinet(F f,U c,int seed){
 frame(f,3.39f,1.189f,.901f,mahogany);
 f.b(0,.901f,0,3.312f,.032f,1.114f,c,wood);
 for(int s=-1;s<=1;s+=2){
  for(int t=-1;t<=1;t+=2)
   f.b(1.602f*s,.933f,.507f*t,.036f,.462f,.036f,gild,metal);
  f.b(s*1.602f,1.395f,0,.051f,.049f,1.047f,gild,metal);
  f.b(0,1.395f,s*.507f,3.179f,.049f,.046f,gild,metal);
  f.b(s*1.602f,.933f,0,.012f,.462f,.981f,glass,pane);
  Landmarks::folio(f.sub(s*.919f,.933f,0,s<0?2:0),accent(seed+s));
 }
 f.b(0,1.399f,0,3.15f,.021f,.978f,glass,pane);
 for(int k=-1;k<=1;k++){
  f.b(0,.933f+.049f*(k+1),.033f*k,.454f,.049f,.586f,k?claret:jade,wood);
  f.b(0,.943f+.049f*(k+1),.033f*k-.294f,.401f,.029f,.013f,ivory,wood);
 }
}
// The outer 11-metre sections of the east/west partitions are bare in
// the source, unlike their inner sections which already have landscapes.
static void endBay(F f,U c,int type,U seed){
 panel(f,9.86f,c);
 for(int s=-1;s<=1;s+=2){
  pilaster(f.sub(s*4.661f,0,-.196f),stone);
  sconce(f.sub(s*3.657f,0,-.122f));
 }
 if(type==0)hearth(f.sub(0,0,-.144f),c);
 else if(type==1){
  Landmarks::archive(f.sub(0,0,-.649f),seed);
  for(int s=-1;s<=1;s+=2)urn(f.sub(1.329f*s,2.49f,-.649f),c);
 }else canvas(f.sub(0,1.11f,-.102f),type-2,seed);
}
static void salon(F f,U c,int style){
 runner(f,10.53f,9.46f,c);
 for(int s=-1;s<=1;s+=2){
  F row=f.sub(3.842f*s,.015f,0,s>0?1:3);
  settee(row,style==1?ivory:tint(c,19));
  for(int t=-1;t<=1;t+=2){
   F table=row.sub(t*1.78f,0,0);
   frame(table,.707f,.707f,.684f,brass);
   pot(table.sub(0,.684f,0),.432f,c,79+t*2);
  }
  if(style==0)tea(row.sub(0,0,-1.347f));
 }
 if(style==1)bureau(f.sub(0,.015f,2.749f),c,false);
 if(style==2)cabinet(f.sub(0,.015f,2.623f),c,13);
 if(style!=0)tea(f.sub(0,.015f,-2.266f));
}
static void hall(int l,int s,U c){
 // Keep the axial runner, side entrances and central flight uncovered.
 for(int j=-1;j<=1;j+=2){
  float z=105+j*4.3f;
  F f=at(216,l,-869+s*18,z);
  coffer(f,13.62f,5.384f,c);
  lustre(f,true);
  endBay(at(216,l,-869+s*21,105+7.691f*j,j>0?2:0),c,j<0?2+(l%3):5,47+l+s+j);
  F r=at(216,l,-869+s*11,z,j<0?0:2);
  runner(r,10.249f,4.263f,c);
  if(j<0&&l==0)bureau(r.sub(0,.015f,0,2),c,true);
  else if(j>0&&l>1)cabinet(r.sub(0,.015f,0),c,l);
  else{
   settee(r.sub(0,.015f,.82f),c);
   tea(r.sub(0,.015f,-.641f));
  }
  for(int k=-1;k<=1;k+=2)stand(r.sub(k*3.529f,.015f,0),c,(l+j+4)%3);
  if(j<0){
   F a=f.sub(s*2.144f,0,0);
   runner(a,7.062f,4.377f,c);
   if(l%2)bureau(a.sub(0,.015f,0),c,false);
   else cabinet(a.sub(0,.015f,0),c,l);
  }
 }
}
static void palace(int l){
 U silks[]={claret,jade,sapphire,0x9f593d};
 float centres[]={47,64,85,125,146,163};
 float depths[]={12,13,19,19,13,12};
 U schemes[]={sapphire,jade,claret,jade,sapphire,ochre,
              ochre,sapphire,claret,sapphire,ochre,claret,
              claret,ochre,sapphire,0xb59364,claret,jade,
              jade,claret,ochre,claret,jade,sapphire};
 for(int i=0;i<6;i++){
  float z=centres[i],d=depths[i];
  U c=schemes[l*6+i];
  F centre=at(216,l,-869,z);
  if(i!=3||l!=0)coffer(centre,21.74f,d-1.253f,c);
  lustre(centre,true);
  for(int s=-1;s<=1;s+=2){
   // Shallow colour behind the existing gold-framed central pictures.
   for(int t=-1;t<=1;t+=2){
    float edge=z+t*(d*.5f+(i==0||i==5?2:2.5f));
    if((i==0&&t<0)||(i==5&&t>0)||(i==2&&l==1)||(i==3&&l==2))continue;
    F wall=at(216,l,-869+s*7.5f,edge-t*.222f,t>0?2:0);
    for(int j=-1;j<=1;j+=2){
     wall.b(j*3.144f,.758f,0,1.633f,3.203f,.049f,c,wood);
     wall.b(j*3.144f,.951f,-.032f,1.511f,2.803f,.041f,gild,metal);
     wall.b(j*3.144f,1.005f,-.064f,1.414f,2.693f,.028f,c,wood);
     sconce(wall.sub(3.147f*j,0,-.112f));
    }
   }
   F side=at(216,l,-869+18*s,z+(i==2?.1f:i==3?-.1f:0));
   coffer(side,11.94f,d+1.043f,c);
   lustre(side,true);
   if(i==2&&l<2){
    // Leave the original gilded piano and its bench in place.
    F music=at(216,l,-869+17*s,89.4f);
    salon(music,l==0&&s<0?0xad4a46:c,0);
    Landmarks::sideboard(music.sub(0,.015f,-3.723f,2),33+s);
    for(int k=-1;k<=1;k+=2)stand(music.sub(k*3.707f,.015f,3.568f),c,0);
   }else if(i==3&&l<3){
    salon(side,c,(l+1)%3);
    for(int j=-1;j<=1;j+=2){
     F annex=side.sub(0,0,7.687f*j,j<0?2:0);
     runner(annex,9.871f,4.462f,c);
     if(l==1)Landmarks::sideboard(annex.sub(0,.015f,0),i+j);
     else if(j<0)bureau(annex.sub(0,.015f,0),c,false);
     else cabinet(annex.sub(0,.015f,0),c,i);
     for(int k=-1;k<=1;k+=2)stand(annex.sub(3.749f*k,.015f,0),c,l%3);
    }
   }else{
    // The private floors have display tables at x +/-21. Place a
    // dressing or reading area between those tables and the central rug.
    F nook=at(216,l,-869+15.39f*s,z,s>0?1:3);
    runner(nook,5.757f,4.416f,c);
    if(l>=2||i==1)bureau(nook.sub(0,.015f,0,2),c,false);
    else{
     settee(nook.sub(0,.015f,.768f),c);
     tea(nook.sub(0,.015f,-.806f));
    }
    if(i==2||i==3){
     for(int j=-1;j<=1;j+=2){
      F r=side.sub(0,0,j*7.064f,j<0?2:0);
      if(i==2&&j==1)continue;
      if(i==2){
       settee(r.sub(-s*3.959f,0,0),c);
       stand(r.sub(s*3.709f,0,0),c,l%2);
      }else{
       runner(r,9.63f,4.367f,c);
       settee(r.sub(0,.015f,.649f),c);
       tea(r.sub(0,.015f,-.685f));
      }
     }
    }
   }
  }
 }
 for(int s=-1;s<=1;s+=2){
  hall(l,s,silks[l]);
  for(int i=0;i<6;i++){
   float z=i==0?55:i==1?73:i==2?97:i==3?113:i==4?137:155;
   for(int t=-1;t<=1;t+=2){
    if((i==2&&t==1)||(i==3&&t==-1))continue;
    int room=i+(t>0?1:0);
    if(room>3)--room;
    int style=(i+l+3+s+t)%6;
    if((i==5&&t==1)||(i==1&&t==1))style=2+l%4;
    endBay(at(216,l,-869+s*21,z+.31f*t,t>0?0:2),schemes[l*6+room],style,37*i+11*l+s+t+77);
   }
  }
  for(int j=-1;j<=1;j+=2){
   F wall=at(216,l,-869+s*21,j<0?38.984f:171.016f,j<0?0:2);
   endBay(wall,silks[(l+2)%4],j<0?3:5,43+s+l);
   F inner=at(216,l,-869+s*7.42f,j<0?38.984f:171.016f,j<0?0:2);
   endBay(inner,silks[(l+2)%4],l%2?0:2,87+l+s);
  }
  // Curtains terminate before the projecting columns and central gate.
  float bays[]={43.101f,49.704f,59.27f,66.434f,77.043f,83.57f,92.772f,99.406f,
                110.594f,117.228f,126.43f,132.957f,143.566f,150.73f,160.296f,166.899f};
  for(int i=0;i<16;i++){
   if(s>0&&(i==1||i==14||(l==3&&i>=6&&i<=9)))continue;
   drape(at(216,l,-869+26.91f*s,bays[i],s>0?1:3),i==7||i==8?3.229f:i==6||i==9?5.786f:5.535f,silks[(i/2+l)%4],false);
  }
 }
}

static void wing(int id,int l){
 float z=id==219?48.58f:161.42f;
 U colours[]={0x954434,jade,0x48658a,0xa2734e,sapphire,claret,0x387263,0x69364c};
 U c=colours[l+(id==219?0:4)];
 for(int s=-1;s<=1;s+=2){
  for(int t=-1;t<=1;t+=2){
   F bay=at(id,l,-822+s*12,z+t*5.52f);
   coffer(bay,9.845f,7.966f,c);
   lustre(bay,true);
   float x=s<0?-834.122f:-809.878f;
   drape(at(id,l,x,z+t*9.404f,t<0?0:2),8.266f,c,false);
   // Dress the four corners of the existing carpet. Level 2 is a
   // bedroom floor, so the reading lamps stand beside the bed heads.
   F table=bay.sub(s*3.566f,.068f,t*2.435f);
   frame(table,.782f,.782f,.721f,mahogany);
   if(l==2||id==220)Landmarks::lampStand(table.sub(0,.721f,0),c);
   else pot(table.sub(0,.721f,0),.577f,c,47+l);
   F other=bay.sub(-s*3.556f,.068f,-t*2.557f);
   if(id==219&&l!=2)stand(other,c,0);
   else pot(other,.85f,c,53);
  }
  // The central exterior doors line up with x -822. The open stair
  // occupies -827.7 .. -824.7 up to 4.4 m on either side of the axis.
  F passage=at(id,l,s<0?-834:-814.36f,z);
  runner(passage,s<0?11.013f:16.924f,2.919f,c);
  coffer(passage,s<0?11.91f:17.63f,3.074f,c);
  lustre(passage,false);
  F parlour=at(id,l,-818.744f,z+s*5.215f,s>0?2:0);
  runner(parlour,4.198f,6.832f,c);
  coffer(parlour,5.785f,7.539f,c);
  if(l==2||(l==3&&s>0))bureau(parlour.sub(0,.015f,0),c,false);
  else if(id==219&&s>0)cabinet(parlour.sub(0,.015f,0),c,7+l);
  else{
   settee(parlour.sub(0,.015f,1.459f),tint(c,22));
   tea(parlour.sub(0,.015f,-.175f));
  }
  for(int t=-1;t<=1;t+=2){
   F a=at(id,l,t<0?-838.081f:-805.919f,z+s*2.638f,t<0?3:1);
   pot(a.sub(0,.068f,0),.81f,c,67+l);
  }
  drape(at(id,l,-818.402f,z+s*9.389f,s<0?0:2),3.062f,c,false);
 }
}
static void hang(F f,float w,U colour,int subject,int seed){
 panel(f,w,colour);
 canvas(f.sub(0,1.096f,-.114f),subject,seed);
 f.b(0,3.796f,-.338f,.064f,.144f,.581f,brass,metal);
 f.b(0,3.768f,-.601f,2.442f,.117f,.18f,giltShadow,metal);
 f.b(0,3.731f,-.599f,2.32f,.037f,.151f,ember,lamp);
 f.b(2.295f,1.257f,-.067f,.387f,.291f,.043f,pearl,wood);
 for(int i=0;i<5;i++)f.b(2.281f,1.302f+i*.042f,-.097f,i==4?.202f:.288f,.013f,.02f,ebony,wood);
}
static void exhibition(int l,int s,int t,bool outer){
 // Slots are bounded by the actual breaks at x +/- 4.5, 49.5 and 54.5.
 float x=-475+s*(outer?70.5f:27.f),w=outer?29.271f:43.726f;
 int bays=outer?4:6;
 U walls[]={0x712439,0x2c544d,0x35486b,0x815144,0x4a3948,0x416875};
 U c=walls[(l*2+(t>0?1:0)+(s>0?3:0)+(outer?2:0))%6];
 F wall=at(224,l,x,-302+t*10.539f,t>0?0:2);
 float step=w/bays;
 for(int i=0;i<bays;i++){
  float offset=(i+.5f)*step-.5f*w;
  hang(wall.sub(offset,0,0),step,c,(l+(outer?1:0)+(i%2)+(t>0?2:0))%4,90+l*19+s+t+i*3);
  if(i)pilaster(wall.sub(offset-step*.5f,0,-.269f),stone);
  F ceiling=wall.sub(offset,0,-7.612f);
  coffer(ceiling,step-.053f,11.825f,c,true);
  // Oak parquet inlaid with a darker ladder border either side of
  // the display aisle, between the viewing rail and the benches.
  for(int j=-1;j<=1;j+=2){
   F strip=wall.sub(offset,0,-7.528f-j*3.856f);
   for(int k=-4;k<=4;k++){
    F tile=strip.sub(k*(step/9),0,0);
    tile.b(0,0,0,step/9-.016f,.009f,.427f,(k+i)%2?oak:0xa76e46,wood);
    tile.b(0,.009f,0,.176f,.004f,.171f,ebony,wood);
   }
   strip.b(0,0,-.244f,step,.012f,.045f,walnut,wood);
   strip.b(0,0,.244f,step,.012f,.045f,walnut,wood);
  }
  // Short blind above the real glazing leaves the sill and view visible.
  F window=wall.sub(offset,0,-13.864f,2);
  drape(window,step-.173f,c,true);
 }
 for(int j=-1;j<=1;j+=2){
  // Wall to wall marquetry and the central aisle edging. No raised
  // carpet underneath the baked benches or visitor barriers.
  F lane=wall.sub(0,0,-7.528f-4.328f*j);
  for(int i=-1;i<=1;i++){
   lane.b(0,0,i*.164f,w,.012f,i?.049f:.182f,i?giltShadow:mahogany,wood);
  }
  for(int i=-8;i<=8;i++)lane.b(i*(w-.52f)/16,.012f,0,.124f,.005f,.128f,gild,metal);
  if(t!=j)continue;
  F centre=at(224,l,x,-302+j*2.71f);
  float trim=outer?w:40.884f;
  centre.b(0,0,0,trim,.014f,.242f,mahogany,wood);
  centre.b(0,.014f,0,trim,.006f,.098f,gild,metal);
  // Gold beads and pendant drops between the existing central lights.
  for(int i=-2;i<=2;i++){
   F a=centre.sub(i*(outer?6.4f:9.f),0,0);
   a.b(0,4.339f,0,.631f,.215f,.631f,ivory);
   a.b(0,4.283f,0,.475f,.056f,.475f,gild,metal);
   a.b(0,4.028f,0,.074f,.255f,.074f,brass,metal);
   a.b(0,3.962f,0,.458f,.066f,.458f,gild,metal);
   a.b(0,3.839f,0,.319f,.123f,.319f,ember,lamp);
  }
  if(!outer)for(int k=-1;k<=1;k+=2){
   F plinth=wall.sub(k*17.538f,0,-7.573f);
   stand(plinth,c,(l+t+3)%3);
  }
 }
 F centre=wall.sub(0,0,-7.483f);
 runner(centre,outer?5.492f:8.14f,4.881f,0xcdb590,true);
 if((s+t+l+5)%3==0){
  stand(centre.sub(0,.015f,0),c,2);
 }else if(l==2&&!outer){
  bureau(centre.sub(0,.015f,0),c,false);
 }else cabinet(centre.sub(0,.015f,0),c,53+l);
}
static void gallery(int l){
 U colours[]={claret,jade,sapphire};
 U c=colours[l];
 for(int t=-1;t<=1;t+=2){
  for(int s=-1;s<=1;s+=2){
   exhibition(l,s,t,true);
   exhibition(l,s,t,false);
   F arch=at(224,l,-475+s*52,-302+t*10.2f);
   arch.b(0,3.992f,0,4.256f,.668f,.72f,stone);
   arch.b(0,3.888f,0,4.245f,.104f,.843f,gild,metal);
   arch.b(0,3.772f,0,4.244f,.116f,.692f,ivory);
   for(int k=-1;k<=1;k+=2)
    arch.b(k*1.872f,3.423f,0,.505f,.349f,.631f,ivory);
   runner(at(224,l,-475+s*52,-302+t*17.829f),3.293f,11.691f,c);
   coffer(at(224,l,-475+s*52,-302+t*18),5.216f,12.754f,c);
   F r=at(224,l,-475+s*5.373f,-302+t*16.922f,s>0?1:3);
   if(t>0)r=r.sub(0,.018f,0); // raised chequered mosaic
   else runner(r,7.584f,3.772f,c);
   if(l==0&&t>0)bureau(r.sub(0,.015f,0,2),c,true);
   else if(t<0&&l==1)cabinet(r.sub(0,.015f,0),c,17);
   else settee(r.sub(0,.015f,0),c);
   for(int i=-1;i<=1;i+=2)stand(r.sub(i*2.617f,.015f,0),c,l?2:1);
  }
  F entrance=at(224,l,-475,-302+t*17.592f);
  coffer(entrance,9.78f,12.638f,c,true);
  if(t<0)runner(entrance,5.568f,14.059f,0xe6d9bc,true);
  // Portal across the central break above the clear route.
  F portal=at(224,l,-475,-302+t*10.2f,t>0?0:2);
  portal.b(0,3.664f,0,8.176f,.996f,.626f,ivory);
  portal.b(0,3.539f,0,8.18f,.125f,.699f,gild,metal);
  portal.b(0,3.768f,-.326f,5.082f,.729f,.084f,c,wood);
  portal.text(l==0?"PAINTINGS":l==1?"PORTRAITS":"STUDIES",0,3.923f,-.387f,.387f,pearl);
 }
}
static void generate(int count){
 int first=length;
 (void)count;
 for(int l=0;l<4;l++){
  palace(l);
  wing(219,l);
  wing(220,l);
  if(l<3)gallery(l);
 }
 logline("LONDON ROYAL owners=4 storeys=15 rows=%d",length-first);
}
struct View {const char* name; V eye,aim;};
static constexpr View views[]={
 {"palace-music",{-881.8f,2.03f,82.83f},{-887,1.93f,89.98f}},
 {"palace-hall",{-894,2.18f,105},{-878,2.17f,102}},
 {"palace-library",{-883,2.13f,114.59f},{-888,1.94f,126}},
 {"palace-suite",{-883,17.11f,153.67f},{-873,17.32f,162}},
 {"palace-north",{-821.97f,2.11f,40.04f},{-814.84f,1.94f,48.92f}},
 {"palace-south",{-821.94f,12.07f,169.5f},{-833.05f,12.31f,161.65f}},
 {"gallery-entry",{-475,2.14f,-277.65f},{-477.6f,2.26f,-292}},
 {"gallery-salon",{-527,7.07f,-322.47f},{-512.5f,7.45f,-314.47f}}
};
} // namespace Royal
