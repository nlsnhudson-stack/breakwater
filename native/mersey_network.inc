// Surveyed public ways. Reserve swept roads and the railway before
// issuing building plots, so a curved street never cuts through a shop.
namespace Parish {
constexpr int SX=10400,SZ=8400;
static B mask[SZ][SX];
static int cell(float k){return fl(k);}
static bool area(float x,float z,float w,float d,int mark=0){
 int l=cell(x-w)+5200,r=cell(x+w)+5200,t=cell(z-d)+4720,b=cell(z+d)+4720;
 if(l<0||r>=SX||t<0||b>=SZ)return true;
 for(int i=t;i<=b;i++)for(int j=l;j<=r;j++){
  if(mark)mask[i][j]=mark;
  else if(mask[i][j])return true;
 }
 return false;
}
struct Section {V p,q;float w;int style,phase;};
static Section lots[20000];static int n;
static void clear(){
 memset(mask,0,sizeof mask);n=0;
 area(-780,-612,12,1090,2);
 area(-309,240,6,2165,2);
 area(0,-1680,1540,14,2);area(0,1680,1540,14,2);
 for(int i=-1;i<=1;i+=2){
  area(i*1500,0,16,1660,2);area(i*2320,840,818,12,2);
 }
}
static void line(V a,V b,float w,int recipe,int stage){
 if(chord(b-a)<.05f)return;
 V mid=(a+b)*.5f;
 area(mid.x,mid.z,ab(b.x-a.x)*.5f+w*.46f,ab(b.z-a.z)*.5f+w*.46f,1);
 if(!recipe)return;
 if(n==20000)fail("Street survey");
 lots[n++]={a,b,w,recipe,stage};
}
static void trace(V a,V b,float w,int style,int recipe,int serial){
 surf(a,b,w,style,serial);
 line(a,b,w,recipe,serial);
}
static void mainWay(float x,float z,float X,float Z,int recipe=0,int style=2,float width=10){
 // Keep the original plot survey. The bridge emits the raised surface
 // independently in finer courses than these six-metre sections.
 V a=roadPoint({x,0,z},false);int n=1+fl(chord({X-x,0,Z-z})/6.f);
 for(int i=1;i<=n;i++){
  float t=float(i)/n;
  V b=roadPoint({x+(X-x)*t,0,z+(Z-z)*t},false);
  trace(a,b,width,style,recipe,i);a=b;
 }
}
static bool heritage(V p){
 float x=p.x,z=p.z;
 if(ab(x)<660&&ab(x)>175&&(ab(z)<34||ab(z+240)<33))return true;
 if(ab(x-540)<118&&ab(z+480)<35)return true;
 if(ab(x+1020)<119&&ab(z-720)<35)return true;
 if(ab(x+305)<12&&z> -1920&&z<2400&&ab((z-42)-480*fl((z-42)/480+.5f))<15)return true;
 if(ab(x)<1150&&z>3085&&z<3119)return true;
 if(ab(x)<1150&&z>3325&&z<3359)return true;
 return (ab(x-300)<62&&(ab(z+182)<43||ab(z+44)<35))||
  (ab(x+780)<70&&ab(z-460)<42)||(ab(x+252)<46&&ab(z-526)<38)||
  (ab(x+540)<65&&ab(z-188)<44)||(ab(x-540)<68&&ab(z-51)<39)||
  (ab(x-1020)<85&&ab(z-880)<73);
}
// Keep steep diagonal corners in narrow strips across the slope. A
// single wide, skewed road block has an axis-aligned tyre contact that
// can reach several metres down the hillside at a change of direction.
static void hillRoad(V u,V v,float width,int recipe,int phase){
 V f=norm(V{v.x-u.x,0,v.z-u.z}),side={-f.z,0,f.x};
 constexpr int strips=5;
 float span=width/strips,overlap=width<6?.66f:.29f;
 for(int j=0;j<strips;j++){
  V t=side*(span*(j+.5f)-.5f*width);
  ribbon(u+t-f*.10f,v+t+f*.10f,span+overlap+.07f,5.96f,0,0x847457,1,-.18f);
  ribbon(u+t-f*.10f,v+t+f*.10f,span+overlap,.205f,0,0x626468);
 }
 V q=(v-u)*.22f;
 ribbon(u+q,v-q,.1f,.008f,0,0xeceadd,2,.009f);
 for(int s=-1;s<=1;s+=2){
  V t=side*(s*(width*.5f-.33f));
  ribbon(u+t,v+t,.105f,.009f,0,0xeae7d9,2,.011f);
 }
 line(u,v,width,recipe,phase);
}
static void arcway(const Bend* p,int count,int recipe,float width=6.4f,int style=2,bool grade=false){
 int k=0;
 for(int i=0;i+1<count;i++){
  V a=knot(p,count,i,0);a.y=grade?ridge(a.x,a.z):0;
  int steps=1+fl(chord(knot(p,count,i,1)-a)/(grade?2.15f:5.2f));
  for(int j=1;j<=steps;j++){
   V b=knot(p,count,i,float(j)/steps);if(grade)b.y=ridge(b.x,b.z);
   int m=1+fl(ab(b.y-a.y)/.069f);
   for(int t=0;t<m;t++){
    V u=a+(b-a)*(float(t)/m),v=a+(b-a)*(float(t+1)/m);
    if(recipe&&(heritage(u)||ab(u.x-riverX(u.z))<70))continue;
    if(grade&&(u.y>.01f||v.y>.01f)){
     if(mn(u.y,v.y)<.023f)ribbon(u,v,width,.205f,0,0x626468,2,-.006f);
     hillRoad(u,v,width,recipe,++k);
    }else trace(u,v,width,style,recipe,++k);
   }
   a=b;
  }
 }
}
template<int N> static void branch(const Bend (&b)[N],int recipe=1,float w=6.4f,int style=2){arcway(b,N,recipe,w,style);}
template<int N> static void coach(const Bend (&b)[N],float w=7.2f){
 arcway(b,N,0,w,4,true);
 // Close the outside of a level junction where two differently skewed
 // road ends meet, without raising a step along an existing hillside.
 for(int end=0;end<2;end++){
  auto& p=b[end?N-1:0];
  if(ridge(p.x,p.z)<.01f)block(p.x,-.207f,p.z,w,.205f,w,0x626468,2);
 }
}
static void green(float x,float z,float radius,int seed){
 for(int j=-int(radius);j<=int(radius);j++){
  float r=__builtin_sqrtf(mx(0,radius*radius-j*j));
  block(x,-.1f,z+j,r*2+10,.134f,1.025f,0x53565a,2);
  if(r>1.1f){
   block(x,.032f,z+j,r*2,.109f,1.02f,0xbfb5a1);
   block(x,.14f,z+j,r*2-1,.12f,1.02f,0x678143,1);
  }
 }
 area(x,z,radius+8,radius+8,1);
 tree(site(x,z,0,.26f).item(),seed,1.18f);
 for(int j=0;j<7;j++){
  F h=site(x+radius*.69f*cosf(j*.898f),z+radius*.69f*sinf(j*.898f),0,.26f).item();
  h.b(0,0,0,1.11f,.51f,.92f,tint(0x587235,3*j),leaf);
 }
}
#include "mersey_lanes.inc"
// Lanes radiating from the two parish churches and separate market greens.
static void markets(){
 for(int town=0;town<2;town++){
  V a=Ribbons::market(town,0);
  for(int i=1;i<=560;i++){
   V b=Ribbons::market(town,float(i)/80);
   trace(a,b,9.5f,2,i<178?4:i<316?2:1,i);a=b;
  }
 }
 branch({{1465,-3590},{1570,-3482},{1669,-3452},{1770,-3470},{1815,-3540}},4);
 branch({{1550,-3245},{1582,-3356},{1669,-3452},{1660,-3620},{1709,-3764},{1844,-3832}},1);
 branch({{1440,-3380},{1582,-3356},{1692,-3372},{1890,-3360},{2065,-3417},{2217,-3332}},2);
 branch({{1750,-3250},{1904,-3172},{2000,-3212},{2065,-3417},{2026,-3542},{1815,-3540}},1);
 branch({{1465,-3590},{1301,-3520},{1254,-3310},{1356,-3228},{1550,-3245}},2);
 branch({{1660,-3620},{1494,-3722},{1370,-3668},{1301,-3520}},1);
 branch({{1301,-3520},{1181,-3552},{1033,-3477},{1124,-3392},{1254,-3310}},2);
 branch({{1660,-3620},{1815,-3705},{1996,-3631},{2026,-3542}},1);
 branch({{-3300,-4110},{-3179,-4100},{-3078,-4057},{-2900,-4020}},4);
 branch({{-3200,-3920},{-3174,-4003},{-3078,-4057},{-2950,-4170}},1);
 branch({{-3340,-3990},{-3174,-4003},{-3092,-3961},{-3010,-3890},{-2886,-3794},{-2798,-3821}},2);
 branch({{-3340,-3990},{-3476,-4037},{-3511,-4158},{-3412,-4251},{-3140,-4210}},1);
 branch({{-2950,-4170},{-2776,-4135},{-2694,-4009},{-2732,-3916},{-2900,-4020}},2);
 branch({{-3200,-3920},{-3286,-3794},{-3416,-3822},{-3476,-4037}},1);
 branch({{-3140,-4210},{-3038,-4330},{-2876,-4291},{-2776,-4135}},1);
 green(1669,-3452,7,3);green(-3078,-4057,6,8);
 boards(site(1707,-3246,1),"DUNLEY",teal);boards(site(-3016,-3880),"LANGSETT",teal);
 // Moorland and the airport have separate through roads.
 coach({{-4020,-3840},{-3777,-3702},{-3506,-3820},{-3340,-3990}});
 coach({{-2900,-4020},{-2527,-3939},{-2240,-4036},{-1887,-4245},{-1486,-4170},{-1010,-3916},{-775,-3616},{-878,-3066},{-740,-2780},{-574,-2351},{-740,-1920}});
 coach({{-3200,-3920},{-3080,-3663},{-3198,-3506},{-3517,-3472},{-3835,-3269},{-4020,-3068}},5.5f);
 coach({{4020,-3840},{3748,-3992},{3311,-3942},{3086,-3682},{2570,-3639},{2376,-3471},{2065,-3417}});
 coach({{1844,-3832},{2159,-3890},{2436,-4136},{2852,-4170},{3311,-3942}},5.75f);
 coach({{1550,-3245},{1464,-2985},{1193,-2752},{1080,-2380},{810,-2212},{720,-1920}});
 coach({{1890,-3360},{2105,-3091},{2100,-2780}});
 coach({{4020,-2503},{3582,-2534},{3213,-2822},{3090,-3232},{3086,-3682}},5.4f);
 coach({{1033,-3477},{787,-3193},{811,-2825},{651,-2516},{810,-2212}},5.8f);
}
}
