// The people of a Studio map: one jointed, rounded body for everyone in the
// street, on the trains and aboard the ships. It is modelled once at start in
// three weights of mesh. A frame only sends thirteen joints and a wardrobe for
// each person in view. x points the way they face, y up, z to their right.
namespace Figures {
enum Slot:U {Skin,Hair,Top,Bottom,Shoe,Trim,White,Iris,Shirt,Prop,Lip,Hat,slots};
enum Bone:U {Pelvis,Chest,Head,ArmL,ArmR,ForeL,ForeR,ThighL,ThighR,ShinL,ShinR,FootL,FootR,bones};
// What is worn over the body is drawn on by the shader where it can be.
enum Wear:U {Jacket=1,Tie=2,HiVis=4,Apron=8,Zip=16,Hood=32,Stripes=64,Check=128,Tunic=256,Badge=512,Stubble=1024,Glasses=2048,Lipstick=4096,Coat=8192,Whites=16384,Vest=32768,Overalls=65536};
enum Piece {Torso,LongSleeve,ShortSleeve,Hands,HeadShape,Trousers,Shorts,Skirt,Tail,Shoes,
 Crop,Side,Long,Bun,Curls,Fringe,Beard,PonyTail,
 Cap,Beanie,HardHat,Peaked,Helmet,ChefHat,SunHat,FireHelmet,Bag,Rucksack,Phone,Cup,Broom,Clip,Shopping,Specs,LifeVest,HoodUp,Fall,pieces};
constexpr int levels=3,most=640;
struct Vert {V p,n;U code,index;float w;};
struct Range {int first,count;};
static Vert* verts;static U* order;static int nv,ni,rooms,roomi;
static Range parts[levels][pieces];static int level;
constexpr V rest[bones]={{0,.96f,0},{0,1.10f,0},{-.006f,1.475f,0},{-.01f,1.405f,-.182f},{-.01f,1.405f,.182f},{-.014f,1.13f,-.215f},{-.014f,1.13f,.215f},
 {0,.925f,-.088f},{0,.925f,.088f},{.004f,.50f,-.096f},{.004f,.50f,.096f},{-.012f,.085f,-.098f},{-.012f,.085f,.098f}};
struct Ring {V c;float f,b,s;U a=0,o=0;float w=0;float tilt=0,power=2.3f;};
static float power(float v,float e){return v<0?-powf(-v,e):powf(v,e);}
static int put(V p,U slot,U a,U b,float w){
 if(nv>=rooms)fail("figure mesh room");
 verts[nv]={p,{},a|(b<<8)|(slot<<16),0,w};return nv++;
}
static void tri(int a,int b,int c){if(ni+3>roomi)fail("figure index room");order[ni++]=U(a);order[ni++]=U(b);order[ni++]=U(c);}
// Smooth normals over one grid, seam included.
static void smooth(int from,int rows,int cols){
 for(int j=0;j<rows;j++)for(int i=0;i<=cols;i++){
  auto at=[&](int r,int c){r=r<0?0:r>=rows?rows-1:r;c=(c+cols)%cols;return verts[from+r*(cols+1)+c].p;};
  V along=at(j+1,i)-at(j-1,i),round=at(j,i+1)-at(j,i-1);
  if(dot(round,round)<1e-10f){along={};round={};for(int k=0;k<cols;k++)round+=at(j,k)*(1.f/cols);V other={};int q=j?j-1:j+1;for(int k=0;k<cols;k++)other+=at(q,k)*(1.f/cols);verts[from+j*(cols+1)+i].n=norm(round-other);continue;}
  V n=cross(along,round);verts[from+j*(cols+1)+i].n=dot(n,n)>1e-14f?norm(n):V{0,1,0};
 }
}
static void skinGrid(int from,int rows,int cols){
 for(int j=0;j+1<rows;j++)for(int i=0;i<cols;i++){int a=from+j*(cols+1)+i,b=a+1,c=a+cols+1,d=c+1;tri(a,c,b);tri(b,c,d);}
 smooth(from,rows,cols);
}
// A soft tube through rings laid level (or tipped by `tilt`), going up or down.
static void loft(const Ring* r,int n,int cols,U slot){
 const int from=nv;const bool down=r[n-1].c.y<r[0].c.y;
 for(int j=0;j<n;j++)for(int i=0;i<=cols;i++){
  float t=6.2831853f*(down?-i:i)/cols,c=cosf(t),s=sinf(t),e=2/r[j].power,x=power(c,e),z=power(s,e);x*=x>0?r[j].f:r[j].b;z*=r[j].s;
  put(r[j].c+V{x,x*r[j].tilt,z},slot,r[j].a,r[j].o,r[j].w);
 }
 skinGrid(from,n,cols);
}
static void ball(V c,V h,int cols,U slot,U bone){
 const int rows=cols/2+1,from=nv;
 for(int j=0;j<rows;j++)for(int i=0;i<=cols;i++){float a=6.2831853f*i/cols,b=3.14159265f*j/(rows-1);put(c+V{h.x*sinf(b)*cosf(a),-h.y*cosf(b),h.z*sinf(b)*sinf(a)},slot,bone,bone,0);}
 skinGrid(from,rows,cols);
}
// A bar between two points with rounded ends.
static void rod(V a,V b,float ra,float rb,int cols,U slot,U bone){
 V d=norm(b-a),x=norm(cross(ab(d.y)>.9f?V{1,0,0}:V{0,1,0},d)),y=cross(d,x);const float l=len(b-a);const int from=nv;
 const float s[6][2]={{-.6f*ra,0},{-.3f*ra,.75f*ra},{.25f*ra,ra},{l-.25f*rb,rb},{l+.3f*rb,.75f*rb},{l+.6f*rb,0}};
 for(auto& q:s)for(int i=0;i<=cols;i++){float t=-6.2831853f*i/cols;put(a+d*q[0]+(x*cosf(t)+y*sinf(t))*q[1],slot,bone,bone,0);}
 skinGrid(from,6,cols);
}
static void slab(V c,V h,U slot,U bone,float tip=0){
 // A flat thing with slightly rounded sides.
 Ring r[6]={{{0,-h.y,0},0,0,0},{{0,-h.y,0},h.x*.9f,h.x*.9f,h.z*.96f},{{0,-h.y*.94f,0},h.x,h.x,h.z},{{0,h.y*.94f,0},h.x,h.x,h.z},{{0,h.y,0},h.x*.9f,h.x*.9f,h.z*.96f},{{0,h.y,0},0,0,0}};
 for(auto& q:r){q.c.x+=q.c.y*tip;q.c+=c;q.a=q.o=bone;q.power=7;}loft(r,6,12,slot);
}
// The skull: distance out at a height, front, back and side.
struct Skull {float y,x,f,b,s;};
constexpr Skull skull[]={{1.40f,-.022f,.060f,.060f,.064f},{1.46f,-.014f,.052f,.054f,.056f},{1.492f,-.002f,.056f,.056f,.055f},{1.503f,.012f,.066f,.062f,.050f},{1.516f,.018f,.076f,.070f,.050f},{1.535f,.014f,.084f,.078f,.057f},{1.56f,.009f,.086f,.087f,.0645f},
 {1.59f,.005f,.087f,.094f,.071f},{1.62f,.003f,.085f,.099f,.0745f},{1.65f,.002f,.089f,.102f,.0765f},{1.68f,.0f,.086f,.100f,.0755f},{1.705f,-.003f,.077f,.092f,.069f},{1.725f,-.006f,.063f,.078f,.058f},{1.74f,-.009f,.043f,.056f,.041f},{1.7485f,-.012f,.02f,.026f,.02f},{1.7505f,-.013f,0,0,0}};
static V headAt(float y,float t,float out=0){
 constexpr int n=sizeof skull/sizeof*skull;int k=0;while(k+2<n&&skull[k+1].y<y)++k;
 auto &a=skull[k],&b=skull[k+1];const float u=clamp((y-a.y)/(b.y-a.y),0,1),c=cosf(t),s=sinf(t);auto m=[&](float p,float q){return p+(q-p)*u;};
 const float f=m(a.f,b.f),g=m(a.b,b.b),e=m(a.s,b.s);
 return {m(a.x,b.x)+power(c,.92f)*((c>0?f:g)+out),y,power(s,.92f)*(e+out)};
}
// Hair lies on the skull from the hairline up. `line` says how low it comes.
template<class L> static void hair(L&& line,float thick,int cols,int rows,U slot,float wave=0,float lift=1){
 const int from=nv;
 for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){
  const float t=6.2831853f*i/cols,low=line(t),u=j/float(rows),y=low+(1.7505f-low)*sinf(u*1.5708f),full=j?mn(1,.55f+u*2.2f):.02f;
  const float bump=wave*(sinf(t*9+j*2.1f)+.7f*sinf(t*5-j*3.3f));V p=headAt(y,t,(thick+bump)*full);p.y+=thick*lift*u*(j?1:0)+bump*u;
  if(j==rows)p={-.013f,1.7505f+thick*lift,0};put(p,slot,Head,Head,0);
 }
 skinGrid(from,rows+1,cols);
}
static float bell(float x,float c,float w){x=(x-c)/w;return powf(2.7182818f,-x*x);}
// How far the hairline drops, by the angle from straight ahead.
static float around(float t){if(t<0)t+=6.2831853f;return t>3.14159265f?6.2831853f-t:t;}
static void limb(const Ring* r,int n,int cols,U slot){for(int s=0;s<2;s++){Ring q[20];for(int i=0;i<n;i++){q[i]=r[i];if(!s)q[i].c.z=-q[i].c.z;else{q[i].a+=q[i].a>Head;q[i].o+=q[i].o>Head;}}loft(q,n,cols,slot);}}
static void model(int l){
 level=l;const int big=l==0?20:l==1?12:7,mid=l==0?14:l==1?9:6,small=l==0?10:l==1?6:4;const bool fine=l==0,some=l<2;
 auto piece=[&](Piece k,auto&& make){const int a=ni;make();parts[l][k]={a,ni-a};};
 piece(Torso,[&]{
  Ring r[]={{{0,.925f,0},.108f,.112f,.166f,Pelvis,Pelvis,0},{{0,.945f,0},.118f,.120f,.173f,Pelvis,Pelvis,0},{{0,1.00f,0},.117f,.112f,.168f,Pelvis,Chest,.15f},{{0,1.07f,0},.114f,.101f,.157f,Pelvis,Chest,.5f},{{0,1.13f,0},.115f,.099f,.153f,Pelvis,Chest,.85f},
   {{.002f,1.20f,0},.121f,.106f,.160f,Chest,Chest,0},{{.003f,1.28f,0},.127f,.114f,.172f,Chest,Chest,0},{{0,1.345f,0},.120f,.117f,.182f,Chest,Chest,0},{{-.006f,1.392f,0},.104f,.110f,.172f,Chest,Chest,0},{{-.012f,1.426f,0},.083f,.092f,.134f,Chest,Chest,0},{{-.017f,1.446f,0},.069f,.075f,.095f,Chest,Chest,0},{{-.019f,1.464f,0},.064f,.067f,.073f,Chest,Chest,0},{{-.018f,1.466f,0},.055f,.058f,.063f,Chest,Chest,0}};
  loft(r,13,big,Top);});
 const Ring arm[]={{{-.01f,1.424f,.138f},.02f,.02f,.02f,ArmL,Chest,.6f},{{-.01f,1.421f,.150f},.040f,.040f,.034f,ArmL,Chest,.5f},{{-.01f,1.403f,.172f},.054f,.055f,.046f,ArmL,Chest,.25f},{{-.01f,1.365f,.190f},.0570f,.0575f,.049f,ArmL,ArmL,0},{{-.011f,1.30f,.201f},.053f,.053f,.047f,ArmL,ArmL,0},
  {{-.013f,1.20f,.211f},.049f,.049f,.044f,ArmL,ForeL,.05f},{{-.014f,1.15f,.214f},.046f,.047f,.043f,ArmL,ForeL,.3f},{{-.014f,1.11f,.216f},.046f,.047f,.043f,ArmL,ForeL,.7f},{{-.013f,1.06f,.218f},.046f,.045f,.042f,ForeL,ForeL,0},{{-.012f,.97f,.221f},.041f,.040f,.038f,ForeL,ForeL,0},{{-.012f,.895f,.223f},.037f,.036f,.034f,ForeL,ForeL,0},{{-.012f,.882f,.223f},.036f,.035f,.033f,ForeL,ForeL,0},{{-.012f,.884f,.223f},.025f,.024f,.021f,ForeL,ForeL,0}};
 piece(LongSleeve,[&]{limb(arm,13,mid,Top);});
 piece(ShortSleeve,[&]{Ring r[7];for(int i=0;i<5;i++)r[i]=arm[i];r[5]={{-.012f,1.235f,.209f},.058f,.058f,.052f,ArmL,ArmL,0};r[6]={{-.012f,1.238f,.209f},.040f,.040f,.036f,ArmL,ArmL,0};limb(r,7,mid,Top);
  Ring b[8];for(int i=0;i<7;i++){b[i]=arm[i+4];b[i].f*=.80f;b[i].b*=.80f;b[i].s*=.80f;}b[7]={{-.012f,.88f,.223f},.022f,.022f,.019f,ForeL,ForeL,0};limb(b,8,mid,Skin);});
 piece(Hands,[&]{
  Ring r[]={{{-.012f,.905f,.223f},.022f,.021f,.018f,ForeL,ForeL,0},{{-.010f,.872f,.223f},.028f,.026f,.0165f,ForeL,ForeL,0},{{-.004f,.836f,.222f},.036f,.034f,.0175f,ForeL,ForeL,0},{{.0f,.80f,.220f},.037f,.035f,.0155f,ForeL,ForeL,0},{{.004f,.765f,.215f},.034f,.032f,.0135f,ForeL,ForeL,0},{{.007f,.735f,.208f},.028f,.026f,.0115f,ForeL,ForeL,0},{{.009f,.722f,.204f},.012f,.012f,.006f,ForeL,ForeL,0},{{.009f,.721f,.204f},0,0,0,ForeL,ForeL,0}};
  limb(r,8,small,Skin);if(some)for(int s=-1;s<2;s+=2)rod({.020f,.848f,s*.214f},{.044f,.796f,s*.205f},.0125f,.0095f,small,Skin,s<0?ForeL:ForeR);});
 piece(HeadShape,[&]{
  constexpr int n=sizeof skull/sizeof*skull;Ring r[n];int k=0;
  for(int i=0;i<n;i++){if(l==2&&(i==1||i==3||i==5||i==7||i==9||i==11||i==13))continue;auto& q=skull[i];r[k++]={{q.x,q.y,0},q.f,q.b,q.s,i<2?U(Chest):U(Head),Head,i<2?(i?.6f:.15f):0,0,2.17f};}
  loft(r,k,big,Skin);if(!some)return;
  // Nose, ears, eyes under brows, and a mouth.
  Ring nose[]={{{.083f,1.640f,0},.004f,.02f,.0085f,Head,Head,0},{{.086f,1.625f,0},.009f,.02f,.0085f,Head,Head,0},{{.092f,1.600f,0},.0135f,.02f,.0115f,Head,Head,0},{{.095f,1.588f,0},.016f,.02f,.0160f,Head,Head,0},{{.092f,1.579f,0},.012f,.02f,.0130f,Head,Head,0},{{.088f,1.577f,0},0,.01f,0,Head,Head,0}};
  loft(nose,6,fine?10:6,Skin);
  for(int s=-1;s<2;s+=2){
   ball({-.004f,1.606f,s*.078f},{.0165f,.027f,.0085f},fine?10:6,Skin,Head);
   ball({.0700f,1.6215f,s*.0305f},{.0125f,.0083f,.0150f},fine?10:6,White,Head);ball({.0777f,1.6215f,s*.0300f},{.0060f,.0068f,.0070f},fine?8:6,Iris,Head);
   if(fine){rod({.0862f,1.6485f,s*.0170f},{.0775f,1.6462f,s*.0470f},.0044f,.0030f,6,Hair,Head);ball({.0755f,1.6300f,s*.0305f},{.0095f,.0046f,.0165f},8,Skin,Head);}
  }
  ball({.0905f,1.5530f,0},{.0070f,.0046f,.0215f},fine?10:6,Lip,Head);if(fine)ball({.0900f,1.5465f,0},{.0074f,.0046f,.0175f},8,Lip,Head);});
 const Ring leg[]={{{0,.965f,.060f},.096f,.100f,.090f,Pelvis,ThighL,.15f},{{0,.915f,.080f},.103f,.108f,.090f,Pelvis,ThighL,.55f},{{0,.85f,.090f},.094f,.099f,.084f,ThighL,ThighL,0},{{.001f,.74f,.094f},.081f,.083f,.074f,ThighL,ThighL,0},{{.003f,.62f,.096f},.069f,.069f,.064f,ThighL,ThighL,0},{{.004f,.545f,.096f},.0635f,.061f,.059f,ThighL,ShinL,.2f},{{.005f,.495f,.097f},.061f,.058f,.057f,ThighL,ShinL,.6f},{{.002f,.44f,.098f},.057f,.060f,.056f,ShinL,ShinL,0},{{-.004f,.36f,.099f},.053f,.062f,.055f,ShinL,ShinL,0},{{-.008f,.24f,.099f},.048f,.054f,.050f,ShinL,ShinL,0},{{-.008f,.13f,.100f},.050f,.054f,.050f,ShinL,ShinL,0},{{-.006f,.078f,.100f},.053f,.056f,.052f,ShinL,FootL,.3f},{{-.006f,.084f,.100f},.036f,.036f,.036f,ShinL,FootL,.3f}};
 auto seat=[&](U slot){Ring r[]={{{0,1.055f,0},.104f,.092f,.148f,Pelvis,Chest,.45f},{{0,1.00f,0},.110f,.106f,.160f,Pelvis,Chest,.12f},{{0,.93f,0},.110f,.120f,.170f,Pelvis,Pelvis,0},{{0,.87f,0},.098f,.112f,.155f,Pelvis,Pelvis,0},{{0,.825f,0},.055f,.066f,.08f,Pelvis,Pelvis,0},{{0,.815f,0},0,0,0,Pelvis,Pelvis,0}};loft(r,6,big,slot);};
 piece(Trousers,[&]{seat(Bottom);limb(leg,13,mid,Bottom);});
 auto bare=[&](int from){Ring b[13];int n=0;for(int i=from;i<11;i++){b[n]=leg[i];const float k=i<7?.86f:.80f;b[n].f*=k;b[n].b*=k;b[n].s*=k;++n;}b[n++]={{-.012f,.07f,.099f},.034f,.036f,.031f,ShinL,FootL,.4f};limb(b,n,mid,Skin);};
 piece(Shorts,[&]{seat(Bottom);Ring r[8];for(int i=0;i<5;i++)r[i]=leg[i];r[3].f*=1.05f;r[3].b*=1.05f;r[4]={{.003f,.60f,.098f},.079f,.080f,.074f,ThighL,ThighL,0};r[5]={{.003f,.575f,.098f},.080f,.081f,.075f,ThighL,ThighL,0};r[6]={{.003f,.58f,.098f},.05f,.05f,.05f,ThighL,ThighL,0};limb(r,7,mid,Bottom);bare(4);});
 auto drape=[&](U slot,float top,float low,float flare){const int cols=big+4,rows=l==2?5:9,from=nv;
  for(int j=0;j<=rows+1;j++)for(int i=0;i<=cols;i++){float t=-6.2831853f*i/cols,u=mn(1,j/float(rows)),y=top+(low-top)*u+(j>rows?.012f:0),in=j>rows?.8f:1.f,c=cosf(t),s=sinf(t);
   const float pleat=1+.05f*u*sinf(t*8),x=(c>0?.112f:.118f)*(1+flare*u*.62f)*pleat*in*power(c,.9f),z=(.158f+.02f*mn(1,u*5))*(1+flare*u*.34f)*pleat*in*power(s,.9f);
   const float w=clamp(u*1.35f-.06f,0,.82f)*clamp(ab(z)/.05f,.35f,1);put({x,y,z},slot,Pelvis,z<0?ThighL:ThighR,w);}
  skinGrid(from,rows+2,cols);};
 piece(Skirt,[&]{seat(Bottom);drape(Bottom,1.05f,.53f,1.f);bare(3);});
 piece(Tail,[&]{drape(Top,1.0f,.62f,.55f);});
 piece(Shoes,[&]{for(int s=0;s<2;s++){const float z0=s?.100f:-.100f,o=s?1.f:-1.f;const int cols=mid,from=nv;
  const float q[][5]={{-.086f,.045f,0,0,0},{-.084f,.045f,.034f,.026f,0},{-.066f,.052f,.052f,.036f,0},{-.02f,.058f,.058f,.039f,.002f},{.035f,.047f,.047f,.044f,.004f},{.09f,.037f,.037f,.047f,.004f},{.135f,.030f,.030f,.041f,.001f},{.162f,.025f,.022f,.027f,-.003f},{.170f,.022f,0,0,-.004f}};
  for(auto& r:q)for(int i=0;i<=cols;i++){float t=-6.2831853f*i/cols,c=cosf(t),n=sinf(t);float y=r[1]+power(c,.8f)*r[2];put({r[0],mx(.001f,y),z0+o*r[4]+power(n,.8f)*r[3]},Shoe,s?FootR:FootL,s?FootR:FootL,0);}
  skinGrid(from,9,cols);}});
 // Hair. Angles run from straight ahead (0) round to the back (pi).
 const int hc=l==0?28:l==1?16:9,hr=l==0?8:l==1?5:3;
 auto cropLine=[](float t){t=around(t);return 1.694f-.028f*bell(t,.95f,.35f)-.092f*clamp((t-1.05f)/.32f,0,1)-.055f*clamp((t-1.8f)/.8f,0,1);};
 piece(Crop,[&]{hair(cropLine,.0085f,hc,hr,Hair);});
 piece(Side,[&]{hair([&](float t){return cropLine(t)-.004f;},.017f,hc,hr,Hair,.0016f,1.25f);if(some)rod({.066f,1.722f,-.044f},{.060f,1.735f,.046f},.017f,.024f,small,Hair,Head);});
 piece(Fringe,[&]{hair([](float t){t=around(t);return 1.668f-.03f*bell(t,.9f,.3f)-.10f*clamp((t-1.05f)/.3f,0,1)-.075f*clamp((t-1.9f)/.6f,0,1);},.019f,hc,hr,Hair,.002f,1.1f);});
 piece(Curls,[&]{hair([](float t){t=around(t);return 1.680f-.025f*bell(t,.95f,.35f)-.085f*clamp((t-1.05f)/.3f,0,1)-.06f*clamp((t-1.9f)/.6f,0,1);},.036f,hc,hr+1,Hair,.0042f,1.05f);});
 piece(Bun,[&]{hair(cropLine,.012f,hc,hr,Hair,.0008f);ball({-.108f,1.700f,0},{.040f,.039f,.041f},small+2,Hair,Head);});
 piece(PonyTail,[&]{hair(cropLine,.0125f,hc,hr,Hair,.0008f);Ring r[]={{{-.100f,1.690f,0},.012f,.018f,.014f,Head,Head,0},{{-.124f,1.672f,0},.022f,.026f,.024f,Head,Head,0},{{-.138f,1.620f,0},.022f,.026f,.028f,Head,Head,0},{{-.136f,1.55f,0},.020f,.023f,.026f,Head,Chest,.3f},{{-.132f,1.47f,0},.014f,.016f,.019f,Head,Chest,.6f},{{-.130f,1.42f,0},0,0,0,Head,Chest,.75f}};loft(r,6,small,Hair);});
 piece(Long,[&]{hair([](float t){t=around(t);return 1.690f-.02f*bell(t,.8f,.3f)-.10f*clamp((t-.95f)/.25f,0,1)-.06f*clamp((t-1.6f)/.5f,0,1);},.018f,hc,hr,Hair,.0016f,1.1f);});
 piece(Fall,[&]{
  // A curtain round the sides and back, open at the face, down to the shoulders.
  const int cols=l==0?18:l==1?10:6,rows=l==0?7:4,from=nv;
  for(int face=0;face<2;face++)for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){
   const float t=1.16f+(6.2831853f-2.32f)*i/cols,u=j/float(rows),y=1.665f-(1.665f-1.375f)*u;V p=headAt(mx(1.60f,y),t,(face?.004f:.019f)+.022f*u);p.y=y;p.x-=.018f*u*u;p.z*=1+.10f*u;p.x+=.0022f*sinf(i*2.6f)*u;
   put(p,Hair,Head,Chest,y<1.49f?.45f*(1.49f-y)/.115f:0);}
  for(int face=0;face<2;face++){const int a0=from+face*(rows+1)*(cols+1);
   for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){int a=a0+j*(cols+1)+i,b=a+1,c=a+cols+1,d=c+1;if(face){tri(a,c,b);tri(b,c,d);}else{tri(a,b,c);tri(b,d,c);}}
   for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){float t=1.16f+(6.2831853f-2.32f)*i/cols;verts[a0+j*(cols+1)+i].n=norm(V{cosf(t),.12f,sinf(t)})*(face?-1.f:1.f);}}});
 piece(Beard,[&]{const int cols=l==0?14:8,rows=l==0?5:3,from=nv;
  for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){const float t=-1.45f+2.9f*i/cols,u=j/float(rows),y0=1.497f,y1=1.572f+.02f*ab(t)-.022f*bell(t,0,.32f);const float y=y0+(y1-y0)*u;put(headAt(y,t,u>0&&u<1&&i&&i<cols?.0095f:-.003f),Hair,Head,Head,0);}
  for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){int a=from+j*(cols+1)+i,b=a+1,c=a+cols+1,d=c+1;tri(a,c,b);tri(b,c,d);}
  for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){const float t=-1.45f+2.9f*i/cols;verts[from+j*(cols+1)+i].n=norm(V{cosf(t),(j-rows*.5f)*.25f/rows,sinf(t)});}});
 // Hats sit on the same skull.
 auto level_=[](float y){return [y](float){return y;};};
 auto brim=[&](float y,float reach,float drop,U slot,float only=9){const int cols=l==0?16:10,from=nv;for(int face=0;face<2;face++)for(int j=0;j<2;j++)for(int i=0;i<=cols;i++){const float t=only>3.1f?6.2831853f*i/cols:-only+2*only*i/cols,edge=only>3.1f?1.f:mx(0,1-powf(ab(t)/only,4));V p=headAt(y,t,j?.012f+reach*edge:.004f);p.y=y-(j?drop:0)-face*.006f;put(p,slot,Head,Head,0);}
  for(int face=0;face<2;face++)for(int i=0;i<cols;i++){int a=from+face*2*(cols+1)+i,b=a+1,c=a+cols+1,d=c+1;if(face){tri(a,c,b);tri(b,c,d);}else{tri(a,b,c);tri(b,d,c);}const int all[]={a,b,c,d};for(int q:all)verts[q].n={0,face?-1.f:1.f,0};}};
 piece(Cap,[&]{hair(level_(1.668f),.019f,hc,hr,Hat,0,1.15f);brim(1.672f,.075f,.014f,Hat,1.15f);});
 piece(Beanie,[&]{hair([](float t){return 1.652f-.02f*(around(t)>1.3f);},.021f,hc,hr,Hat,.001f,1.5f);if(some)ball({-.02f,1.795f,0},{.022f,.020f,.022f},small,Hat,Head);});
 piece(HardHat,[&]{hair(level_(1.672f),.034f,hc,hr,Hat,0,1.05f);brim(1.674f,.046f,.008f,Hat,1.5f);brim(1.673f,.024f,.004f,Hat);if(fine)for(int i=-1;i<2;i++)rod({.055f,1.775f,i*.026f},{-.075f,1.778f,i*.026f},.006f,.006f,5,Hat,Head);});
 piece(Peaked,[&]{hair(level_(1.678f),.014f,hc,hr,Prop,0,.6f);const int cols=hc,from=nv;const float q[][3]={{1.700f,.016f,0},{1.725f,.034f,.006f},{1.742f,.050f,.012f},{1.752f,.038f,.010f},{1.756f,-.05f,0}};
  for(auto& r:q)for(int i=0;i<=cols;i++){const float t=6.2831853f*i/cols;V p=headAt(1.69f,t,r[1]);p.y=r[0]+r[2]*cosf(t);put(p,Hat,Head,Head,0);}skinGrid(from,5,cols);
  if(some){Ring b[]={{{0,1.690f,0},.103f,.115f,.092f,Head,Head,0},{{0,1.705f,0},.103f,.115f,.092f,Head,Head,0}};loft(b,2,hc,Trim);}brim(1.690f,.055f,.020f,Prop,1.0f);});
 piece(Helmet,[&]{hair(level_(1.665f),.030f,hc,hr,Hat,0,2.6f);brim(1.668f,.030f,.010f,Hat);if(some)ball({.093f,1.735f,0},{.008f,.018f,.016f},small,Trim,Head);});
 piece(FireHelmet,[&]{hair(level_(1.650f),.036f,hc,hr,Hat,0,1.1f);brim(1.655f,.035f,.012f,Hat);if(some){rod({.075f,1.785f,0},{-.10f,1.775f,0},.012f,.012f,6,Trim,Head);rod({.11f,1.67f,-.075f},{.11f,1.67f,.075f},.020f,.020f,6,Prop,Head);}});
 piece(ChefHat,[&]{hair(level_(1.685f),.010f,hc,hr,White,0,.4f);const int from=nv;const float q[][2]={{1.690f,.010f},{1.76f,.012f},{1.80f,.044f},{1.85f,.052f},{1.885f,.030f},{1.892f,-.07f}};for(auto& r:q)for(int i=0;i<=hc;i++){const float t=6.2831853f*i/hc;V p=headAt(1.69f,t,r[1]*(1+.13f*sinf(t*7)));p.y=r[0];put(p,White,Head,Head,0);}skinGrid(from,6,hc);});
 piece(SunHat,[&]{hair(level_(1.684f),.018f,hc,hr,Hat,0,1.7f);brim(1.688f,.100f,.020f,Hat);});
 piece(HoodUp,[&]{hair([](float t){t=around(t);return 1.69f-.13f*clamp((t-.75f)/.35f,0,1)-.09f*clamp((t-1.5f)/.5f,0,1);},.030f,hc,hr,Top,.001f,1.1f);});
 // Things carried.
 piece(Bag,[&]{slab({-.01f,.985f,-.268f},{.135f,.095f,.045f},Trim,Pelvis);if(some){rod({.05f,1.07f,-.262f},{-.005f,1.440f,-.110f},.0085f,.0085f,5,Trim,Chest);rod({-.07f,1.07f,-.262f},{-.03f,1.440f,-.110f},.0085f,.0085f,5,Trim,Chest);}});
 piece(Rucksack,[&]{Ring r[]={{{-.150f,1.03f,0},0,0,0,Chest,Chest,0},{{-.155f,1.035f,0},.05f,.062f,.122f,Chest,Chest,0},{{-.160f,1.12f,0},.06f,.082f,.140f,Chest,Chest,0},{{-.158f,1.30f,0},.055f,.074f,.136f,Chest,Chest,0},{{-.148f,1.40f,0},.045f,.048f,.105f,Chest,Chest,0},{{-.140f,1.425f,0},0,0,0,Chest,Chest,0}};for(auto& q:r)q.power=3.2f;loft(r,6,mid,Trim);if(some)for(int s=-1;s<2;s+=2){rod({.112f,1.18f,s*.112f},{.104f,1.36f,s*.108f},.013f,.013f,5,Trim,Chest);rod({.104f,1.36f,s*.108f},{-.04f,1.452f,s*.098f},.013f,.013f,5,Trim,Chest);}});
 piece(Phone,[&]{slab({.034f,.765f,.206f},{.038f,.0055f,.074f},Prop,ForeR);if(some)slab({.034f,.7588f,.206f},{.033f,.0010f,.067f},Iris,ForeR);});
 piece(Cup,[&]{Ring r[]={{{.048f,.795f,.206f},0,0,0,ForeR,ForeR,0},{{.048f,.795f,.206f},.05f,.05f,.028f,ForeR,ForeR,0},{{.048f,.795f,.206f},.05f,.05f,.036f,ForeR,ForeR,0}};(void)r;rod({.008f,.790f,.212f},{.105f,.790f,.212f},.030f,.037f,small,White,ForeR);});
 piece(Broom,[&]{rod({.020f,.775f,.20f},{.62f,.775f,.10f},.0125f,.0125f,6,Trim,ForeR);rod({.020f,.775f,.20f},{-.66f,.775f,.30f},.0125f,.0125f,6,Trim,ForeR);slab({.66f,.775f,.094f},{.040f,.05f,.17f},Prop,ForeR);});
 piece(Clip,[&]{slab({.065f,.835f,-.150f},{.115f,.0055f,.080f},Trim,ForeL);if(some)slab({.065f,.8285f,-.150f},{.105f,.0012f,.072f},White,ForeL);});
 piece(Shopping,[&]{slab({.0f,.545f,-.232f},{.135f,.150f,.060f},Trim,ForeL);if(some)for(int s=-1;s<2;s+=2)rod({s*.05f,.69f,-.232f},{s*.012f,.79f,-.216f},.0045f,.0045f,4,Trim,ForeL);});
 piece(Specs,[&]{if(!some)return;const int c=fine?12:7;for(int s=-1;s<2;s+=2){V prev={};for(int i=0;i<=c;i++){float t=6.2831853f*i/c;V p={.0975f-.004f*ab(sinf(t)),1.6205f+.0165f*sinf(t),s*.0325f+.0205f*cosf(t)};if(i)rod(prev,p,.0021f,.0021f,4,Prop,Head);prev=p;}rod({.093f,1.624f,s*.053f},{.0f,1.622f,s*.0815f},.0022f,.0022f,4,Prop,Head);}rod({.098f,1.625f,-.012f},{.098f,1.625f,.012f},.0021f,.0021f,4,Prop,Head);});
 piece(LifeVest,[&]{for(int s=-1;s<2;s+=2){Ring r[]={{{.105f,1.06f,s*.085f},0,0,0,Chest,Chest,0},{{.110f,1.065f,s*.085f},.042f,.04f,.070f,Chest,Chest,0},{{.120f,1.20f,s*.086f},.050f,.04f,.076f,Chest,Chest,0},{{.112f,1.34f,s*.082f},.046f,.04f,.066f,Chest,Chest,0},{{.07f,1.44f,s*.080f},.038f,.04f,.046f,Chest,Chest,0},{{.05f,1.455f,s*.08f},0,0,0,Chest,Chest,0}};for(auto& q:r)q.power=3;loft(r,6,mid,Trim);}slab({-.125f,1.24f,0},{.032f,.17f,.135f},Trim,Chest);if(some)slab({-.07f,1.475f,0},{.035f,.045f,.11f},Trim,Chest);});
}
static void build(){
 if(verts)return;rooms=90000;roomi=400000;verts=make<Vert>(rooms);order=make<U>(roomi);
 for(int l=0;l<levels;l++)model(l);
 logline("FIGURES vertices=%d triangles=%d,%d near person",nv,ni/3,(parts[0][Torso].count+parts[0][LongSleeve].count+parts[0][Hands].count+parts[0][HeadShape].count+parts[0][Trousers].count+parts[0][Shoes].count+parts[0][Side].count)/3);
}
// ---- Poses -------------------------------------------------------------------
// Angles in radians. Legs and arms swing forward with plus; knees and elbows only
// bend the way they can. 0 is left, 1 right.
struct Stance {
 float sink=0,lean=0,twist=0,sway=0,yaw=0,nod=0,cock=0; // body, then head
 float thigh[2]={},knee[2]={},foot[2]={},arm[2]={},bend[2]={.12f,.12f},wide[2]={.06f,.06f},splay[2]={.02f,.02f},cross[2]={}; // cross: the forearm turns in over the chest
};
static Stance mix(const Stance& a,const Stance& b,float t){Stance r;const float *p=(const float*)&a,*q=(const float*)&b;float* o=(float*)&r;for(U i=0;i<sizeof(Stance)/4;i++)o[i]=p[i]+(q[i]-p[i])*t;return r;}
struct Look {U colour[slots];U wear;float tall=1,girth=1,belly=0,woman=0,head=1;U seed=0;uint64_t kit=0;};
static uint64_t bit(Piece k){return uint64_t(1)<<int(k);}
struct Axes {V x,y,z;V turn(V p)const{return x*p.x+y*p.y+z*p.z;}};
static Axes about(const Axes& m,int axis,float a){
 if(a==0)return m;const float c=cosf(a),s=sinf(a);
 if(axis==2)return {m.x*c+m.y*s,m.y*c-m.x*s,m.z}; // pitch in the walking plane
 if(axis==0)return {m.x,m.y*c+m.z*s,m.z*c-m.y*s}; // sideways
 return {m.x*c-m.z*s,m.y,m.z*c+m.x*s};
}
struct Entry {float joint[bones*12];U colour[slots];float shape[4];U word[4];};
static_assert(sizeof(Entry)==624+48+32);
struct Seen {V foot,f,up;Look look;Stance stance;float open,sort;bool lies;V eyeAt;};
static Seen seen[most];static int count;
static Entry* sent;static int packed;static int total;
static void add(V foot,V f,V up,const Look& l,const Stance& s,float open=1){
 if(count>=most)return;++total;seen[count++]={foot,f,up,l,s,open,0,false,{}};
}
static Seen* latest(){return count?seen+count-1:nullptr;}
static void solve(const Seen& q,Entry& e,V eye){
 const auto& s=q.stance;const float k=q.look.tall;V f=norm(q.f),up=norm(q.up),r=norm(cross(f,up));f=cross(up,r);
 const Axes root={f*k,up*k,r*k};V at[bones];Axes turn[bones];
 auto joint=[&](U b,U parent,const Axes& m){at[b]=at[parent]+turn[parent].turn(rest[b]-rest[parent]);turn[b]=m;};
 // The body leans from the hips, so the pelvis takes part of it.
 turn[Pelvis]=about(about(about(root,2,-s.lean*.35f),0,s.sway),1,s.twist*-.4f);at[Pelvis]=q.foot-eye+root.y*(rest[Pelvis].y-s.sink);
 joint(Chest,Pelvis,about(about(turn[Pelvis],2,-s.lean*.65f),1,s.twist));
 joint(Head,Chest,about(about(about(about(turn[Chest],2,s.lean*.62f),1,s.yaw),2,-s.nod),0,s.cock));
 if(q.look.head!=1){auto& h=turn[Head];h={h.x*q.look.head,h.y*q.look.head,h.z*q.look.head};}
 for(int i=0;i<2;i++){const float o=i?1.f:-1.f;
  joint(ArmL+i,Chest,about(about(turn[Chest],2,s.arm[i]),0,-o*s.wide[i]));
  joint(ForeL+i,ArmL+i,about(about(turn[ArmL+i],1,o*s.cross[i]),2,s.bend[i]));
  joint(ThighL+i,Pelvis,about(about(about(turn[Pelvis],2,s.lean*.35f+s.thigh[i]),0,-o*s.splay[i]),0,-s.sway));
  joint(ShinL+i,ThighL+i,about(turn[ThighL+i],2,-s.knee[i]));
  joint(FootL+i,ShinL+i,about(turn[ShinL+i],2,s.foot[i]));
 }
 for(U b=0;b<bones;b++){auto& m=turn[b];V o=at[b]-m.turn(rest[b]);float* p=e.joint+b*12;for(int i=0;i<3;i++){p[i*4]=(&m.x.x)[i];p[i*4+1]=(&m.y.x)[i];p[i*4+2]=(&m.z.x)[i];p[i*4+3]=(&o.x)[i];}}
 memcpy(e.colour,q.look.colour,sizeof e.colour);e.shape[0]=q.look.girth;e.shape[1]=q.look.belly;e.shape[2]=q.look.woman;e.shape[3]=q.open;e.word[0]=q.look.wear;e.word[1]=q.look.seed;e.word[2]=e.word[3]=0;
}
// Walking and running from how far they have gone. The lower foot is always on
// the ground, whatever the legs are doing.
static void ground(Stance& s){
 float low=1e9f;for(int i=0;i<2;i++){const float a=s.thigh[i],b=a-s.knee[i];low=mn(low,.925f-.425f*cosf(a)*cosf(s.splay[i])-.415f*cosf(b)-.085f-(ab(b+s.foot[i])*.03f));}
 s.sink=low;
}
static Stance walk(float phase,float pace,float style){
 Stance s;const float run=clamp((pace-2.1f)/1.9f,0,1),A=.30f+.10f*clamp(pace/1.6f,0,1)+.34f*run;
 for(int i=0;i<2;i++){const float t=phase+i*3.14159265f,c=cosf(t),n=sinf(t);
  s.thigh[i]=A*n+.03f+.20f*run;s.knee[i]=.09f+(.62f+.95f*run)*mx(0,c)*(1-.35f*mx(0,n))+.22f*run;
  s.foot[i]=-(s.thigh[i]-s.knee[i])*(c>0?.75f:.62f)-(c<=0&&n<-.2f?.35f*(-n-.2f):0);
  s.arm[i]=-(.34f+.40f*run)*n*style-.04f;s.bend[i]=.22f+.10f*mx(0,-n)+1.22f*run;s.wide[i]=.055f+.05f*run;s.cross[i]=.35f*run;}
 s.lean=.03f+.15f*run;s.twist=.09f*sinf(phase)*(1+run);s.sway=.022f*cosf(phase);ground(s);s.sink-=.03f*run;return s;
}
static Stance stand(float t,U seed){
 Stance s;const float u=t*.31f+seed%97,q=sinf(u),hip=.5f+.5f*clamp(q*3,-1,1);
 s.thigh[0]=.02f+.05f*hip;s.thigh[1]=.07f-.05f*hip;s.knee[0]=.02f+.10f*hip;s.knee[1]=.12f-.10f*hip;s.foot[0]=s.knee[0]-s.thigh[0];s.foot[1]=s.knee[1]-s.thigh[1];s.sway=.025f*(hip-.5f);
 s.arm[0]=-.03f+.02f*sinf(t*1.3f+seed);s.arm[1]=-.02f-.02f*sinf(t*1.1f+seed);s.bend[0]=s.bend[1]=.18f;s.lean=.01f+.008f*sinf(t*1.7f+seed);
 s.yaw=.42f*sinf(t*.43f+seed%31)*(.4f+.6f*mx(0,sinf(t*.17f+seed%13)));s.nod=.05f*sinf(t*.37f+seed%7);ground(s);return s;
}
static Stance sit(float t,U seed,float seat=.46f){
 Stance s;s.sink=.96f-seat-.105f;const float reach=clamp((seat-.40f)*1.4f,-.25f,.5f);
 for(int i=0;i<2;i++){s.thigh[i]=1.50f-reach;s.knee[i]=1.46f-reach+.12f*float((seed>>(i*3))&3)*.33f;s.foot[i]=s.knee[i]-s.thigh[i];s.splay[i]=.06f+.03f*((seed>>(4+i))&3);s.arm[i]=.42f;s.bend[i]=.85f;s.cross[i]=.35f;}
 s.lean=-.05f+.02f*sinf(t*.6f+seed);s.yaw=.5f*sinf(t*.31f+seed%29)*mx(0,sinf(t*.13f+seed%11));s.nod=.08f;return s;
}
// ---- What people wear ---------------------------------------------------------
enum Job:U {Civilian,Worker,Smart,Police,Fire,Medic,Trader,Barista,Chef,Farmer,Docker,Postie,Shop,Nurse,Jogger,Child,Sailor,Steward,Officer,Engineer,Guest,Singer,Railway,Santa_,Lifeguard,Guard,jobs};
static Look dress(U seed,U job){
 static const U skins[]={0xf0c3a2,0x8a5638,0xe0a783,0x5f3d2c,0xc98d63,0xdcb08e,0xeec3a9,0xa96f49,0xeab38f,0x75482f,0xf3cbae},hairs[]={0x2b211c,0x1b181a,0x46301f,0x663c25,0x3a2b22,0xb08345,0x8b4a2c,0x2c2422,0xd4b57e,0xa6a39c,0x141214,0x5a402c};
 static const U tops[]={0x385976,0x243651,0x3f6d68,0x9e5041,0x2c343d,0xb98235,0x6e5168,0x868c82,0xb7a28c,0x3b4941,0x2b6484,0x8f314a,0x6e8c97,0x262838,0x675549,0x2f443e,0x4f545e,0xaf6742,0xd8d3c6,0x7a2f35},shirts[]={0xeef0ee,0xd9e2ea,0xc9d6c6,0xe8ddc8,0x36404c,0x9fb4c8,0xd8b9b4,0x20262e,0xd9a441,0x5c7f8f},
  bottoms[]={0x242c3a,0x333a4c,0x3f5270,0x2d3338,0x4a5670,0x55555b,0x5f5344,0x8a7d70,0x23262a,0x6b7480},accents[]={0xd8b451,0x9b3446,0x14898b,0xe6d8c0,0x315887,0xcf4a3e,0x5f7d4a,0x7c5480,0x6b4a33,0x23262d},shoes[]={0x1e1c1e,0x3a2a20,0xe4e2de,0x22262c,0x5a3a26,0xc9c5bd};
 const U h=seed*2654435761u,q=h^(h>>13)*0x9e37u;auto of=[&](const U* a,int n,int k){return a[((q>>k)^(h>>(k/2+3)))%U(n)];};
 Look l;l.seed=seed;l.wear=0;const bool woman=(q>>4)&1;l.woman=woman?1.f:0.f;l.tall=(woman?.945f:1.005f)+.075f*(((q>>9)&255)/255.f-.5f);l.girth=.95f+.20f*powf(((q>>17)&255)/255.f,2.2f);l.belly=mx(0,l.girth-1.02f)*.42f;
 auto& c=l.colour;c[Skin]=of(skins,11,5);c[Hair]=of(hairs,12,8);if(c[Skin]==0x5f3d2c||c[Skin]==0x75482f||c[Skin]==0x8a5638)c[Hair]=hairs[(q>>7)%3];c[Top]=of(tops,20,11);c[Bottom]=of(bottoms,10,14);c[Shoe]=of(shoes,6,19);c[Trim]=of(accents,10,16);c[White]=0xeeece6;c[Iris]=(q>>21)%4==0?0x3f6078:(q>>21)%4==1?0x4a5d3a:0x33241a;c[Shirt]=of(shirts,10,13);c[Prop]=0x191c21;c[Lip]=woman?0xb0605a:0xa8685a;c[Hat]=of(accents,10,18);
 const int age=(q>>23)%9;if(age==0)c[Hair]=0xcfcdc8;else if(age==1)c[Hair]=0x8f8b86;
 uint64_t kit=bit(Torso)|bit(Hands)|bit(HeadShape)|bit(Shoes);
 const Piece his[]={Crop,Side,Crop,Side,Curls,Fringe,Crop,Side},hers[]={Long,Bun,PonyTail,Long,Fringe,Long,Curls,PonyTail};Piece top=woman?hers[(q>>26)&7]:his[(q>>26)&7];if(!woman&&(q>>20)%11==0)top=pieces;
 if(!woman){if((q>>12)%5==0)kit|=bit(Beard);else if((q>>12)%3==0)l.wear|=Stubble;}else l.wear|=Lipstick;
 if((q>>15)%6==0||(age<2&&(q>>15)&1)){kit|=bit(Specs);}
 bool sleeves=true;Piece legs=Trousers,hat=pieces;
 const U style=(q>>6)%8;
 switch(job){
  case Civilian:case Guest:case Jogger:case Child:{
   if(style<2){l.wear|=Jacket;if(style==0)l.wear|=Zip;}else if(style==2){l.wear|=Coat|Jacket;kit|=bit(Tail);}else if(style==3)l.wear|=Hood|((q>>3)&1?Zip:0);else if(style==4)l.wear|=Stripes;else if(style==5)l.wear|=Check;else if(style==6){sleeves=false;}
   if(woman&&(q>>10)%4==0){legs=Skirt;}else if(job==Guest&&(q>>10)%3==0)legs=Shorts;
   if(job==Guest){static const U holiday[]={0xf4f1ea,0x4fa6c4,0xe8a23a,0xd9596a,0x5f9f6a,0xf0d06a,0x7a6fc0,0xe57f4a,0x2f6f9a,0xc9b48c,0xb0487a,0x3f8f86};c[Top]=holiday[(q>>5)%12];l.wear&=~(Coat|Jacket|Zip|Hood);kit&=~bit(Tail);sleeves=(q>>2)&1;if((q>>18)%5==0){hat=SunHat;c[Hat]=0xe4d3a8;}}
   if(job==Civilian){if((q>>18)%9==0)hat=Beanie;else if((q>>18)%9==1)hat=Cap;if(woman?(q>>13)%2==0:false)kit|=bit(Bag);else if((q>>13)%5==0)kit|=bit(Rucksack);}
   if(job==Jogger){static const U neon[]={0xe8483a,0x2f9fd0,0xc8e03a,0xf08a2a,0x2b2f38};c[Top]=neon[(q>>5)%5];c[Bottom]=0x1c2027;legs=(q>>3)&1?Shorts:Trousers;sleeves=(q>>2)&1;l.wear=Zip;c[Shoe]=0xe9e9e6;l.girth=.96f;l.belly=0;}
   if(job==Child){static const U bright[]={0xe4553f,0x3f8fd0,0xf0b73a,0x5fa85a,0x8f5fb0,0xe57fa4};c[Top]=bright[(q>>5)%6];l.tall=.62f+.16f*((q>>9)&7)/7;l.head=1.24f;l.girth=.98f;l.belly=0;l.wear&=~(Coat|Stubble|Tie|Jacket);kit&=~(bit(Tail)|bit(Beard)|bit(Specs)|bit(Bag)|bit(Rucksack));if(c[Hair]==0xcfcdc8||c[Hair]==0x8f8b86)c[Hair]=0x4a3423;hat=(q>>18)%6==0?Cap:pieces;}
  }break;
  case Smart:l.wear|=Jacket;if(!woman||(q&1))l.wear|=Tie;c[Top]=(const U[]){0x232a38,0x2f3239,0x3a4252,0x1e2024,0x4a4a52}[(q>>5)%5];c[Bottom]=c[Top];c[Shirt]=(const U[]){0xf1f3f3,0xd5e2ee,0xf1f3f3,0xe9dfe0}[(q>>3)&3];c[Shoe]=0x1b191a;if(woman&&(q>>10)%2)legs=Skirt;if((q>>13)%3==0)kit|=bit(Bag);break;
  case Worker:case Docker:c[Top]=job==Docker?0x2c3a52:0x46525c;c[Bottom]=job==Docker?0x2a3448:0x3a4048;l.wear=HiVis;c[Shirt]=job==Docker?0xf0622a:(q>>3)%3?0xd4ef3a:0xf0702a;hat=HardHat;c[Hat]=(const U[]){0xf1c030,0xf4f4f0,0xe8682a,0x2f6fb8}[(q>>7)&3];c[Shoe]=0x7a5a34;break;
  case Police:c[Top]=0x141c2b;c[Bottom]=0x141a26;l.wear=Vest|Badge;c[Shirt]=(q>>3)&1?0xd4ef3a:0x141c2b;if((q>>3)&1)l.wear|=HiVis;c[Shoe]=0x141416;c[Trim]=0xf0f2f2;hat=woman?Peaked:(q>>7)%3?Peaked:Helmet;c[Hat]=0x121a2a;if(hat==Helmet)c[Trim]=0xc9ced2;break;
  case Guard:c[Top]=0x1b2740;c[Bottom]=0x1b2740;l.wear=Jacket|Tie|Badge;c[Shirt]=0xf0f2f2;hat=Peaked;c[Hat]=0x1b2740;c[Trim]=0xb8202a;break;
  case Fire:c[Top]=0x8d7448;c[Bottom]=0x8d7448;l.wear=HiVis|Tunic|Coat;c[Shirt]=0x8d7448;hat=FireHelmet;c[Hat]=0xf1d23a;c[Trim]=0xc0272d;c[Shoe]=0x18181a;kit|=bit(Tail);break;
  case Medic:c[Top]=0x1f5a43;c[Bottom]=0x1c4a39;l.wear=HiVis|Badge;c[Shirt]=0x2a7a58;kit|=bit(Rucksack);c[Trim]=0x1f8f5a;c[Shoe]=0x18181a;break;
  case Nurse:c[Top]=(q&1)?0x3f7fb4:0x4fa6a0;c[Bottom]=c[Top];sleeves=false;l.wear=Tunic|Badge;break;
  case Trader:case Shop:case Barista:sleeves=job==Trader;l.wear=Apron|(job==Trader&&(q&1)?Check:0);c[Trim]=(const U[]){0x25503f,0x2a3448,0x7a2f2c,0x3a2c24}[(q>>3)&3];if(job==Shop){l.wear=Badge;c[Top]=(const U[]){0x24508f,0xb5283a,0x2f7f5a,0x3a3f48}[(q>>3)&3];c[Bottom]=0x24272d;}if(job==Barista){c[Top]=0x23262b;c[Trim]=0x2a5a44;if((q>>7)&1){hat=Cap;c[Hat]=0x23262b;}}if(job==Trader&&(q>>7)%2){hat=Cap;c[Hat]=0x5d5348;}break;
  case Chef:c[Top]=0xf4f3ee;c[Bottom]=0x4b525c;l.wear=Tunic|Whites;hat=ChefHat;break;
  case Farmer:c[Top]=(const U[]){0x6d7247,0x8a4a3a,0x4f6a80}[(q>>3)%3];l.wear=Check;c[Bottom]=0x4d4636;c[Shoe]=0x2f4a30;hat=Cap;c[Hat]=0x6a6248;break;
  case Postie:c[Top]=0xb52028;c[Bottom]=0x232a38;legs=(q&1)?Shorts:Trousers;l.wear=Zip|Badge;kit|=bit(Bag);c[Trim]=0xb52028;c[Shoe]=0x22262c;break;
  case Railway:c[Top]=0x26324c;c[Bottom]=0x26324c;l.wear=HiVis;c[Shirt]=0xf0702a;break;
  case Lifeguard:c[Top]=0xe8c12a;c[Bottom]=0xc9252d;legs=Shorts;sleeves=false;hat=Cap;c[Hat]=0xc9252d;break;
  case Sailor:c[Top]=0x24405e;c[Bottom]=0xe9e9e6;l.wear=Stripes;hat=Cap;c[Hat]=0xf4f4f0;break;
  case Steward:c[Top]=0xf2efe8;c[Bottom]=0x20262e;l.wear=Tie|Badge;c[Trim]=0x20262e;c[Shirt]=0xf2efe8;break;
  case Officer:c[Top]=0xf6f6f2;c[Bottom]=0xe9e9e6;l.wear=Tunic|Badge|Tie;hat=Peaked;c[Hat]=0xf6f6f2;c[Trim]=0xd2a552;c[Shirt]=0xf6f6f2;break;
  case Engineer:c[Top]=0x33557a;c[Bottom]=0x33557a;l.wear=Overalls|Zip;hat=HardHat;c[Hat]=0xf1c030;break;
  case Singer:c[Top]=(q&1)?0xb02a48:0x2a2a34;l.wear=woman?0:Jacket|Tie;if(woman)legs=Skirt;c[Bottom]=c[Top];break;
 }
 kit|=bit(legs)|bit(sleeves?LongSleeve:ShortSleeve);if(top==Long)kit|=bit(Fall);if(top<pieces&&!(top==Long&&hat<pieces)&&hat!=Beanie&&hat!=ChefHat)kit|=bit(top);if(hat<pieces){kit|=bit(hat);if(kit&bit(Curls)){kit&=~bit(Curls);kit|=bit(Crop);}}
 l.kit=kit;return l;
}
// ---- Drawing -----------------------------------------------------------------
constexpr char figureVS[]=R"GLSL(
struct Person {vec4 joint[39];uint colour[12];vec4 shape;uvec4 word;};
layout(std430,binding=6) readonly buffer Crowd {Person people[];};
layout(std430,binding=7) readonly buffer Roll {uint roll[];};
layout(location=0) in vec3 xyz;layout(location=1) in vec3 normal;layout(location=2) in uint code;layout(location=3) in float weight;
layout(location=60) uniform float start;
#ifndef SUN_PASS
out vec3 pos,nrm,q;flat out uint slot,wear,grain;flat out vec3 dye,second,third;flat out float open;flat out float woman;
#endif
const vec2 axis[13]=vec2[13](vec2(0),vec2(0),vec2(0),vec2(-.01,-.2),vec2(-.01,.2),vec2(-.012,-.22),vec2(-.012,.22),vec2(0,-.092),vec2(0,.092),vec2(-.003,-.098),vec2(-.003,.098),vec2(0),vec2(0));
void main(){
 uint who=roll[uint(start)+uint(gl_InstanceID)];
 uint a=code&255u,b=(code>>8)&255u,s=(code>>16)&255u;vec3 p=xyz;
 float girth=people[who].shape.x,belly=people[who].shape.y,w=people[who].shape.z;
 if(a!=2u&&a<11u){
  vec2 c=axis[a];float g=a<2u?girth:mix(1.,girth,.75);p.xz=c+(p.xz-c)*g;
  if(a<2u||a==7u||a==8u)p.x+=belly*exp(-pow((p.y-1.06)/.13,2.))*smoothstep(-.02,.09,xyz.x)*.55;
  if(w>0.){
   // A narrower waist and shoulders, wider hips and a bust.
   if(a<2u||a==7u||a==8u){float bust=exp(-pow((xyz.y-1.285)/.062,2.))*smoothstep(.02,.10,xyz.x);p.x+=.034*w*bust*(.62+.38*smoothstep(.0,.075,abs(xyz.z))*(1.-smoothstep(.09,.15,abs(xyz.z))));
    p.z*=1.-.075*w*exp(-pow((xyz.y-1.11)/.07,2.))-.075*w*smoothstep(1.27,1.36,xyz.y)*(1.-smoothstep(1.41,1.45,xyz.y))+.05*w*exp(-pow((xyz.y-.93)/.08,2.));}
   else if(a>=3u&&a<=6u)p.z-=sign(p.z)*.014*w;
   if(a>=3u&&a<=6u){vec2 k=axis[a];p.xz=k+(p.xz-k)*(1.-.10*w);}
  }
 }
 vec4 h=vec4(p,1.);
 mat3x4 m=mat3x4(people[who].joint[a*3u],people[who].joint[a*3u+1u],people[who].joint[a*3u+2u]);
 if(weight>0.)m=m*(1.-weight)+mat3x4(people[who].joint[b*3u],people[who].joint[b*3u+1u],people[who].joint[b*3u+2u])*weight;
 vec3 at=h*m;
#ifdef SUN_PASS
 gl_Position=casterSpace(at+eye);
#else
 pos=at;q=xyz;nrm=vec4(normal,0.)*m;slot=s;wear=people[who].word.x;grain=people[who].word.y;open=people[who].shape.w;woman=w;
 dye=linearPaint(rgb(people[who].colour[s]));second=linearPaint(rgb(people[who].colour[8]));third=linearPaint(rgb(people[who].colour[5]));
 gl_Position=camera(at+eye);
#endif
}
)GLSL";
constexpr char figureFS[]=R"GLSL(
in vec3 pos,nrm,q;flat in uint slot,wear,grain;flat in vec3 dye,second,third;flat in float open;flat in float woman;
layout(location=0) out vec4 result;
float cell3(vec3 p){p=fract(p*vec3(.1031,.11369,.13787));p+=dot(p,p.yzx+19.19);return fract((p.x+p.y)*p.z);}
float n3(vec3 x){vec3 i=floor(x),f=fract(x);f=f*f*(3.-2.*f);
 return mix(mix(mix(cell3(i),cell3(i+vec3(1,0,0)),f.x),mix(cell3(i+vec3(0,1,0)),cell3(i+vec3(1,1,0)),f.x),f.y),mix(mix(cell3(i+vec3(0,0,1)),cell3(i+vec3(1,0,1)),f.x),mix(cell3(i+vec3(0,1,1)),cell3(i+vec3(1,1,1)),f.x),f.y),f.z);}
bool on(uint k){return (wear&k)!=0u;}
void main(){
 vec3 n=normalize(nrm),v=normalize(-pos);float d=length(pos);if(!gl_FrontFacing&&dot(n,v)<0.)n=-n;vec3 face=n;
 vec3 a=dye;float rough=.86,sheen=0.,shine=0.,glow=0.,through=0.;
 float side=abs(q.z),s0=float(grain%89u);bool front=q.x>.0;
 if(slot==0u){ // skin: warmer at the cheeks, nose and ears, a shadow where a beard grows
  rough=.52;through=1.;float cheek=exp(-dot(vec2(side-.048,q.y-1.585),vec2(side-.048,q.y-1.585))/.0006)*step(1.45,q.y);
  a=mix(a,a*vec3(1.12,.80,.76),.45*cheek+.35*step(.079,side)*step(1.5,q.y));
  if(on(1024u)&&q.y>1.49&&q.y<1.575&&front)a*=mix(1.,.70,smoothstep(.0,.03,1.575-q.y));
  if(q.y>1.45&&q.y<1.512)a*=.86;
 }else if(slot==1u){ // hair, combed down and round
  float strand=n3(vec3(q.x*70.,q.y*18.,q.z*70.)+s0);a*=.62+.72*strand;rough=.44;shine=.45;
 }else if(slot==2u){
  // Everything on the chest: open jackets, ties, zips, stripes, checks, vests.
  bool body=side<.18&&q.y>.6;float low=smoothstep(1.02,1.44,q.y);
  if(on(64u)&&fract(q.y*13.+.2)<.42)a=second;
  if(on(128u)){float u=step(.5,fract((q.x+q.z)*11.)),t=step(.5,fract(q.y*11.));a*=1.-.24*u-.24*t;if(fract((q.x+q.z)*11.+.25)<.07||fract(q.y*11.+.25)<.07)a=mix(a,third,.55);}
  if(on(1u)&&body&&front){
   float gap=.012+.062*smoothstep(1.06,1.42,q.y)+(on(8192u)?0.:.018*smoothstep(1.10,.94,q.y));
   if(side<gap&&q.y>1.0){a=second;if(on(2u)&&side<.012+.010*smoothstep(1.40,1.05,q.y)&&q.y<1.435)a=third*(.9+.2*step(.5,fract((q.y+q.z)*30.)));else if(side<.0035)a*=.7;}
   else if(side<gap+.028*smoothstep(1.12,1.36,q.y)+.004)a*=.74; // lapel
   else if(side>.055&&side<.115&&abs(q.y-1.02)<.006)a*=.6; // pockets
  }
  if(on(16u)&&!on(1u)&&body&&front&&side<.0055&&q.y>.94)a=vec3(.33);
  if(on(16u)&&on(1u)&&body&&front&&q.y<1.30&&side<.012)a=vec3(.13);
  if(on(32u)&&q.y>1.40&&q.x<.05)a*=.82;
  if(on(32u)&&body&&front&&q.y>.99&&q.y<1.10&&side<.105&&(abs(q.y-1.10)<.006||abs(side-(.105-.02*(q.y-.99)*9.))<.005))a*=.7;
  if(on(256u)&&body&&front&&abs(q.z-.055)<.004)a*=.62;
  if(on(256u)&&body&&front&&(abs(q.z-.045)<.008||abs(q.z+.045)<.008)&&fract(q.y*14.)<.22&&on(16384u))a=vec3(.05);
  if(on(8u)&&front&&body&&(q.y<1.17||side<.075)&&q.y<1.36)a=third;
  if(on(32768u)&&body&&q.y>1.04&&q.y<1.41){a=vec3(.018,.022,.032);if(front&&(abs(q.y-1.13)<.03||abs(q.y-1.25)<.022)&&side>.04&&side<.13)a*=1.9;if(q.x<-.03&&abs(q.y-1.29)<.028&&side<.09)a=vec3(.62,.64,.66);if(front&&abs(q.y-1.335)<.012&&abs(q.z-.075)<.034)a=vec3(.62,.64,.66);}
  if(on(4u)){
   bool cloth=q.y>.93&&q.y<1.46&&side<.185;if(cloth&&!(front&&side<.010)&&!on(256u))a=second*1.15;
   if(on(256u)){if((abs(q.y-1.06)<.024||abs(q.y-.72)<.022||abs(q.y-1.30)<.022)){a=vec3(.72,.74,.68);glow=.5;}else if(side>.2&&abs(q.y-1.02)<.02){a=vec3(.78,.76,.30);glow=.5;}}
   else if(cloth&&(abs(q.y-1.07)<.025||abs(q.y-1.20)<.0225||(side>.075&&side<.115&&q.y>1.20))){a=vec3(.62,.64,.66);glow=.9;}
  }
  if(on(512u)&&front&&length(vec2(q.z+.078,(q.y-1.315)*1.2))<.017)a=vec3(.66,.60,.42);
  if(q.y>1.448)a*=.8;
 }else if(slot==3u){if(q.y>1.0)a*=.62;else if(q.y>.985&&front&&side<.018)a=vec3(.42,.38,.26);if(abs(fract(atan(q.x,side-.095)*.31831)-.5)>.492&&q.y<.86)a*=.8;if(on(256u)&&on(4u)&&abs(q.y-.24)<.03){a=vec3(.72,.74,.68);glow=.5;}}
 else if(slot==4u){rough=.42;shine=.22;if(q.y<.017)a=a*.45+.02;}
 else if(slot==5u||slot==9u||slot==11u){rough=.5;shine=.18;}
 else if(slot==6u){rough=.35;shine=.2;}
 else if(slot==7u){rough=.08;shine=1.;if(q.y>1.5&&length(vec2(q.y-1.6215,abs(q.z)-.0300))<.0034)a=vec3(.004);else if(q.y<1.){a=vec3(.32,.55,.75);glow=1.1;}}
 else if(slot==10u){rough=.42;if(!on(4096u))a=mix(a,vec3(.36,.18,.14),.25);}
 // Folds gather at the elbows, the waist and behind the knees.
 if((slot==2u||slot==3u)&&d<26.){
  float soft=slot==3u?.75:1.;vec3 k=q*vec3(17.,8.5,17.)+s0;float f0=n3(k),fold=.55+1.1*exp(-pow((q.y-1.12)/.07,2.))+.9*exp(-pow((q.y-.5)/.07,2.))+.5*exp(-pow((q.y-.12)/.05,2.));
  vec3 g=vec3(n3(k+vec3(.35,0,0)),n3(k+vec3(0,.35,0)),n3(k+vec3(0,0,.35)))-f0;g-=n*dot(g,n);n=normalize(n-g*fold*soft*.62*(1.-smoothstep(14.,26.,d)));
  a*=1.-.20*fold*soft*smoothstep(.55,.2,f0);
  if(d<5.)a*=.93+.14*n3(q*vec3(420.));sheen=.05;
 }
 if(dot(n,v)<.04)n=normalize(n+v*(.05-dot(n,v)));
 // Darker under the chin, the arms and between the legs, where little sky gets in.
 float shut=1.;if(slot==0u&&q.y<1.50&&q.y>1.38)shut=.72;if(side<.05&&q.y<.86&&slot==3u)shut=.70;if(slot==2u&&side>.135&&side<.18&&q.y<1.34)shut=.80;shut*=mix(.80,1.,smoothstep(0.,.5,q.y));
 vec3 l=sun,key=sunlight();float lit=dot(n,l),vis=lightAt(eye+pos,face,dot(face,l)),nl=max(0.,lit);
 vec3 wrap=through>0.?vec3(max(0.,(lit+.34)/1.34),max(0.,(lit+.12)/1.12),max(0.,(lit+.06)/1.06)):vec3(nl);
 vec3 c=key*vis*a*.42*mix(vec3(nl),wrap,through);
 float up=.5+.5*n.y;vec3 ambient=mix(vec3(.20,.175,.15),vec3(.47,.55,.66),up)*skyLight()*open*shut;c+=a*ambient;
 vec3 h=normalize(l+v);float nh=max(0.,dot(n,h)),nv=max(.04,dot(n,v));
 c+=key*vis*nl*pow(nh,mix(70.,7.,rough))*mix(.30,.012,rough)*(.35+shine);
 c+=air(reflect(-v,n))*(.02+.9*fifth(1.-nv)*(1.-rough))*open*(.2+shine);
 c+=(sheen+.03*through)*pow(1.-nv,3.)*skyLight()*open;c+=a*glow*.10*skyLight()*open;
 // Rooms are lit; nobody indoors is a silhouette.
 c+=a*(1.-open)*vec3(.40,.36,.31)*(.55+.45*up)*shut;
 for(int j=0;j<32;j+=2){vec4 lamp=lamps[j];if(lamp.w==0.)break;vec3 ray=lamp.xyz-eye-pos;float d2=dot(ray,ray),reach=lamps[j+1].w>1.5?168.:lamps[j+1].w>.5?70.:36.;if(d2>=reach)continue;
  ray*=inversesqrt(max(.0001,d2));float gain=lamp.w*(1.+skyState.w*2.2)*sq(1.-d2/reach)/(.8+.47*d2);c+=lamps[j+1].rgb*lamps[j+1].rgb*gain*a*(max(0.,dot(n,ray))*.9+.06+glow*1.6*max(0.,dot(v,ray)));}
 for(int j=0;j<4;j++){vec3 ray=flashes[j].xyz-eye-pos;float d2=dot(ray,ray);ray*=inversesqrt(max(.0001,d2));c+=vec3(1.,.47,.16)*min(1.6,max(0.,flashes[j].w)/(1.4+d2))*a*(.12+.88*max(0.,dot(n,ray)));}
 result=vec4(haze(c,v,d),1.);
}
)GLSL";
static U vao,vbo,ebo,people,roll,shader,shadowShader;static U* rolls;static float reaching[levels]={13,42,1e9f};
static int drawn,triangles;
static bool prepareGpu(){
 using namespace Render::GPU;if(shader&&shadowShader)return true;
 build();shadowShader=program("People shadows",figureVS,sunFS,"#define SUN_PASS 1\n");shader=program("People",figureVS,figureFS,"","",shadowing);
 if(!shader||!shadowShader){if(isTest)fail("people program");return false;}
 GenVertexArrays(1,&vao);GenBuffers(1,&vbo);GenBuffers(1,&ebo);GenBuffers(1,&people);GenBuffers(1,&roll);
 BindVertexArray(vao);BindBuffer(ARRAY,vbo);BufferData(ARRAY,size_t(nv)*sizeof(Vert),verts,STREAM);
 EnableVertexAttribArray(0);VertexAttribPointer(0,3,FLOAT32,0,sizeof(Vert),nullptr);EnableVertexAttribArray(1);VertexAttribPointer(1,3,FLOAT32,0,sizeof(Vert),(void*)12);
 EnableVertexAttribArray(2);VertexAttribIPointer(2,1,UINT32,sizeof(Vert),(void*)24);EnableVertexAttribArray(3);VertexAttribPointer(3,1,FLOAT32,0,sizeof(Vert),(void*)32);
 BindBuffer(ELEMENTS,ebo);BufferData(ELEMENTS,size_t(ni)*4,order,STREAM);BindVertexArray(0);
 sent=make<Entry>(most);rolls=make<U>(most*pieces*2);return true;
}
struct Batch {Range part;int first,n;};static Batch batches[2][levels*pieces];static int nb[2];
static V packedEye{1e9f,0,0};static int packedCount=-1,packedTotal=-1;
// One list for the picture and one, of those near enough to cast a shadow worth
// having, for the sun. Everyone wearing the same thing is one draw.
static void pack(V eye){
 using namespace Render::GPU;
 static B lod[most];int fill=0;nb[0]=nb[1]=0;
 for(int i=0;i<count;i++){V d=seen[i].foot-eye;const float l=len(d);seen[i].sort=l;lod[i]=l<reaching[0]?0:l<reaching[1]?1:2;solve(seen[i],sent[i],eye);}
 for(int pass=0;pass<2;pass++)for(int l=0;l<levels;l++)for(int k=0;k<pieces;k++){
  if(!parts[l][k].count)continue;const int first=fill;for(int i=0;i<count;i++)if(lod[i]==l&&(seen[i].look.kit>>k&1)&&(!pass||seen[i].sort<70))rolls[fill++]=U(i);
  if(fill>first)batches[pass][nb[pass]++]={parts[l][k],first,fill-first};}
 BindBuffer(0x90d2,people);BufferData(0x90d2,size_t(count)*sizeof(Entry),sent,STREAM);BindBuffer(0x90d2,roll);BufferData(0x90d2,size_t(fill)*4,rolls,STREAM);
 packedEye=eye;packedCount=count;packedTotal=total;
}
static void flush(V eye,bool shadow){
 if(!count||!prepareGpu())return;using namespace Render::GPU;
 if(packedCount!=count||packedTotal!=total||len(packedEye-eye)>1e-4f)pack(eye);
 BindVertexArray(vao);BindBufferBase(0x90d2,6,people);BindBufferBase(0x90d2,7,roll);UseProgram(shadow?shadowShader:shader);Disable(CULL);const int p=shadow;if(!shadow){drawn=count;triangles=0;}
 for(int i=0;i<nb[p];i++){auto& b=batches[p][i];Uniform1f(60,float(b.first));DrawElementsInstanced(TRIS,b.part.count,UINT32,(const void*)(size_t(b.part.first)*4),b.n);if(!shadow)triangles+=b.part.count/3*b.n;}
 Enable(CULL);BindBufferBase(0x90d2,6,0);BindBufferBase(0x90d2,7,0);BindVertexArray(shadow?boxVao:0);
}
static void begin(){count=0;}
}
