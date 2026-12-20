// Holiday tandem biplane. Flight supplies the collision-frame transform
// and spin phase. Geometry is read-only for both cameras.
namespace Elves {
namespace Paint {
using namespace Sleigh::Art;
constexpr U pine=0x07734e,mint=0x009b61,holly=0x064337,berry=0xcd1531,cherry=0xf02a3a;
static void star(const Workshop& w,V p,float r,bool dorsal){
 V a=dorsal?V{r,0,0}:V{0,0,r},b=dorsal?V{0,0,-r}:V{0,r,0};
 for(int i=0;i<5;i++){
  float t=1.25663706f*i;
  V tip=p+a*sinf(t)+b*cosf(t);
  w.rod(p,tip,.194f*r,amber,metal);
  for(int j=-1;j<=1;j+=2){
   float s=t+.62831853f*j;
   w.rod(tip,p+(a*sinf(s)+b*cosf(s))*.42f,.107f*r,gold,lit);
  }
 }
 w.box(p,{.108f,.108f,.108f},cream,lit);
}
static void passenger(const Workshop& w,bool aft){
 float z=aft?1.449f:-.082f,sign=aft?1.f:-1.f;
 float bob=.026f*sinf(w.t*3.71f+sign);
 U coat=aft?mint:cherry,trim=aft?cherry:mint,skin=aft?0xc98255:0xf7b987,hair=aft?0x44222a:0xae4922;
 bool santa=merseyMode&&!aft;
 if(santa){trim=cherry;hair=white;coat=scarlet;}
 V seat{0,.55f,z},head{.109f*sign,1.42f+bob+(aft?.078f:0.f),z-.06f};
 w.box(seat,{1.062f,.11f,1.2f},gold,metal);
 w.box(seat+V{0,.058f,0},{.976f,.053f,1.1f},ink);
 w.bun(seat+V{0,.229f,.376f},{.805f,.74f,.233f},leather);
 w.bun(seat+V{.038f*sign,.344f,0},{.779f,.71f,.63f},coat);
 if(w.nearby){
  w.rod(seat+V{-.19f,.51f,-.273f},seat+V{0,.365f,-.333f},.093f,cream);
  w.rod(seat+V{.19f,.51f,-.273f},seat+V{0,.365f,-.333f},.093f,cream);
  for(int i=0;i<2;i++)w.box(seat+V{0,.143f+.117f*i,-.34f},{.067f,.07f,.038f},gold,metal);
 }
 w.bun(head,{.671f,.608f,.599f},skin);
 w.bun(head+V{0,.057f,.135f},{.786f,.598f,.487f},hair);
 w.box(head+V{0,-.153f,-.301f},{.247f,.088f,.022f},ink);
 w.box(head+V{0,-.139f,-.317f},{.158f,.038f,.017f},white);
 w.rod(head+V{.092f,-.15f,-.312f},head+V{.169f,-.089f,-.287f},.035f,ink);
 w.bun(head+V{0,-.051f,-.322f},{.14f,.113f,.112f},0xeb8060);
 for(int i=-1;i<=1;i+=2){
  float s=float(i);
  V ear=head+V{.29f*s,-.008f,.041f};
  if(!santa){
  w.rod(ear,ear+V{.153f*s,.046f,.042f},.148f,skin);
  w.rod(ear+V{.108f*s,.032f,.04f},ear+V{.239f*s,.155f,.107f},.085f,skin);
  w.rod(ear+V{.224f*s,.132f,.09f},ear+V{.301f*s,.237f,.122f},.047f,skin);
  if(w.nearby){
   w.rod(ear+V{.04f*s,.001f,-.046f},ear+V{.21f*s,.104f,.042f},.038f,0xe36b52);
   w.box(ear+V{.085f*s,-.079f,.05f},{.048f,.065f,.056f},gold,metal);
   w.bun(head+V{.22f*s,-.065f,-.252f},{.095f,.075f,.054f},0xed7863);
   w.bun(head+V{.249f*s,.195f,-.18f},{.143f,.213f,.145f},hair);
  }
  }
  if(santa){
   w.bun(head+V{.138f*s,-.203f,-.25f},{.356f,.32f,.27f},cream);
   w.bun(head+V{.122f*s,-.116f,-.368f},{.21f,.103f,.099f},white);
   w.bun(head+V{0,-.33f,-.261f},{.362f,.322f,.313f},white);
  }
  bool wink=aft&&i==1;
  w.box(head+V{.128f*s,.051f,-.306f},{wink?.116f:.076f,wink?.033f:.101f,.042f},ink);
  if(!wink)w.box(head+V{.13f*s,.077f,-.329f},{.021f,.024f,.011f},white);
  w.rod(head+V{.056f*s,.115f,-.317f},head+V{.206f*s,.166f,-.29f},.039f,hair);
  V shoulder=seat+V{.309f*s,.434f,0};
  bool raised=aft&&i==1;
  V elbow=seat+V{.545f*s,raised?.596f:.261f,-.15f};
  V hand=seat+V{raised?.718f+.139f*sinf(w.t*5):.387f*s,raised?1.045f:.278f,-.405f};
  w.rod(shoulder,elbow,.218f,coat);
  w.rod(elbow,hand,.192f,coat);
  w.bun(hand+(elbow-hand)*.244f,{.221f,.157f,.177f},cream);
  w.bun(hand,{.196f,.21f,.208f},trim);
  if(raised)w.bun(hand+V{0,.166f,-.01f},{.218f,.218f,.218f},white);
 }
 // The cap tips flop to opposite sides so the crew read as two figures.
 w.bun(head+V{0,.285f,0},{.803f,.191f,.732f},cream);
 w.bun(head+V{0,.394f,.01f},{.739f,.204f,.673f},trim);
 w.bun(head+V{sign*.048f,.514f,.029f},{.549f,.139f,.526f},coat);
 w.bun(head+V{sign*.115f,.619f,.067f},{.415f,.144f,.38f},trim);
 w.rod(head+V{sign*.157f,.672f,.084f},head+V{sign*.371f,.847f,.126f},.169f,coat);
 w.rod(head+V{sign*.361f,.839f,.126f},head+V{sign*.479f,.893f,.144f},.073f,trim);
 w.bun(head+V{sign*.521f,.912f,.151f},{.169f,.169f,.169f},santa?white:gold,lit);
}

static void wings(const Workshop& w){
 for(int i=-1;i<=1;i+=2){
  float s=float(i);
  for(int k=0;k<2;k++){
   float y=k?1.063f:-.394f;
   // The upper centre section is cut away around the open cockpits.
   w.box({s*2.651f,y,-.43f},{3.15f,.173f,1.51f},k?pine:berry,metal);
   w.box({s*2.651f,y+.035f,-.67f},{3.15f,.172f,.939f},k?pine:berry,metal);
   w.box({s*2.65f,y,-1.188f},{3.155f,.131f,.076f},gold,metal);
   w.box({s*2.65f,y,.28f},{3.155f,.097f,.16f},cream);
   if(!k)w.box({s*.54f,y,-.43f},{1.09f,.179f,1.52f},berry,metal);
   for(int j=0;j<7;j++){
    float depth=j==6?1.107f:j==5?1.343f:1.504f;
    w.box({s*(4.366f+.278f*j),y,-.43f},{.281f,.16f,depth},j%2?cream:berry,metal);
   }
   w.box({s*6.155f,y,-.42f},{.094f,.153f,.777f},berry,metal);
   w.box({s*6.215f,y,-.413f},{.077f,.097f,.252f},i<0?0xff160d:0x28ef92,lit);
   if(w.nearby&&k)star(w,{s*3.341f,y+.133f,-.412f},.566f,true);
  }
  for(int k=0;k<2;k++){
   float z=k?.116f:-.993f;
   w.rod({s*4.174f,-.34f,z},{s*4.59f,1.061f,z},.095f,brass,metal);
   w.rod({s*.441f,.127f,z},{s*1.358f,1.046f,z},.092f,brass,metal);
   if(w.nearby){
    w.rod({s*4.55f,1.05f,z},{s*.78f,-.31f,z},.023f,gold,metal);
    w.rod({s*1.34f,1.05f,z},{s*4.16f,-.31f,z},.023f,gold,metal);
   }
  }
  w.rod({s*.59f,-.509f,-1.672f},{s*1.109f,-1.168f,-1.369f},.139f,gold,metal);
  w.rod({s*.409f,-.409f,-.315f},{s*1.109f,-1.168f,-1.369f},.124f,brass,metal);
  w.bun({s*1.11f,-1.14f,-1.37f},{.263f,.717f,.717f},boot);
  w.bun({s*1.246f,-1.14f,-1.37f},{.09f,.364f,.364f},gold,metal);
  w.box({s*1.312f,-1.14f,-1.37f},{.067f,.137f,.137f},berry,metal);
 }
}
static void engine(const Workshop& w,float phase){
 w.bun({0,.017f,-2.841f},{1.57f,1.52f,1.512f},berry,metal);
 w.bun({0,.017f,-3.48f},{1.614f,1.552f,.21f},gold,metal);
 w.bun({0,.017f,-3.591f},{1.441f,1.38f,.122f},ink,metal);
 if(w.nearby)for(int j=0;j<12;j++){
  float a=j*.523599f;
  V v{cosf(a),sinf(a),0};
  w.rod(V{0,0,-3.661f}+v*.225f,V{0,0,-3.661f}+v*.574f,.123f,0x977247,metal);
 }
 for(int i=0;i<3;i++){
  float a=phase+i*2.094395f;V d{cosf(a),sinf(a),0},c{0,0,-3.837f};
  w.rod(c,c+d*1.408f,.181f,pine,metal,.09f);
  w.rod(c+d*1.168f,c+d*1.322f,.189f,cream,7,.101f);
  w.rod(c+d*1.354f,c+d*1.49f,.175f,cherry,metal,.091f);
 }
 w.bun({0,0,-3.91f},{.535f,.535f,.404f},gold,metal);
 w.bun({0,0,-4.103f},{.25f,.25f,.154f},scarlet,lit);
}
}
void model(V p,Flight::Attitude basis,float phase){
 using namespace Paint;
 V d=p-camera.eye;float sq=dot(d,d);
 if(sq>1200*1200||!inView(d,8,sq))return;
 Workshop w{p,basis,angles(basis.x,basis.y,basis.z),sq<42*42,sq<105*105,sq<280*280,true,simTick/60.f,phase};
 w.bun({0,0,-.051f},{1.395f,1.237f,5.273f},pine,metal);
 w.bun({0,.037f,-2.022f},{1.441f,1.272f,1.182f},pine,metal);
 for(int s=-1;s<=1;s+=2){
  w.box({.701f*s,-.019f,-.108f},{.039f,.212f,4.29f},berry,metal);
  w.box({.723f*s,.092f,-.108f},{.034f,.044f,4.32f},gold,metal);
  w.rod({.61f*s,.25f,1.84f},{.164f*s,.233f,4.01f},.246f,pine,metal);
  w.rod({.609f*s,.19f,-2.379f},{.609f*s,-.05f,-2.097f},.136f,brass,metal);
 }
 w.bun({0,.067f,2.742f},{.793f,.739f,1.64f},pine,metal);
 w.bun({0,.142f,3.598f},{.516f,.568f,1.011f},pine,metal);
 w.box({0,.251f,3.566f},{4.073f,.144f,.792f},berry,metal);
 w.box({0,.247f,3.932f},{3.876f,.127f,.182f},cream);
 for(int i=-1;i<=1;i+=2){
  w.box({1.766f*i,.25f,3.54f},{.175f,.154f,.829f},cream);
  w.box({2.035f*i,.25f,3.55f},{.099f,.161f,.646f},gold,metal);
 }
 w.box({0,.871f,3.542f},{.183f,1.361f,.931f},berry,metal);
 w.rod({0,.45f,2.65f},{0,1.482f,3.479f},.376f,berry,metal,.181f);
 w.box({0,.954f,3.998f},{.193f,1.201f,.17f},cream);
 w.box({0,1.527f,3.558f},{.207f,.121f,1.038f},gold,metal);
 w.bun({0,1.653f,3.882f},{.16f,.164f,.171f},cherry,lit);
 if(w.full){
  wings(w);engine(w,phase);
  passenger(w,false);passenger(w,true);
  if(w.nearby)for(int i=-1;i<=1;i+=2)star(w,{.112f*i,.995f,3.449f},.449f,false);
 }else{
  w.box({0,-.394f,-.434f},{12.4f,.17f,1.5f},berry);
  w.box({0,1.069f,-.434f},{12.4f,.176f,1.5f},pine);
  w.box({0,0,-3.045f},{1.47f,1.47f,1.683f},berry);
 }
}
}

