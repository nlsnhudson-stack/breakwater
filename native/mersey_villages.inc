// Country lanes wind between the higher pastures, with cuts in the two
// outer ridges. Keep the through lanes under the scheduled rural buses.
namespace Villages {
constexpr int bends=18;
static constexpr float crossfall[][bends]={
 {0,49,78,21,-46,-34,0,44,88,33,-11,-64,-32,12,59,106,88,21},
 {0,-32,-68,-53,32,68,0,-17,-47,-28,45,32,-16,-26,-14,-49,23,61},
 {0,14,74,86,28,-16,0,64,40,-24,-38,14,52,73,-11,-41,-13,18},
 {0,-26,-55,6,51,31,0,-57,-64,17,60,37,59,79,16,-38,-70,-50}};
static int variant(float x,float z){return (x<0?2:0)+(z<0?1:0);}
static float cutting(float x,float z){
 float t=clamp((ab(x)-3400)/100,0,bends-1);
 int i=fl(mn(t,bends-2));
 auto offset=crossfall[variant(x,z)];
 return ab(z-(z<0?-960:960)-offset[i]-(offset[i+1]-offset[i])*(t-i))-36;
}
static void ruralRoads(){
 for(int sign=-1;sign<=1;sign+=2){
  float s=float(sign);
  // Northern and southern continuations of the old turnpike.
  Bend north[]={{4020*s,-3840},{3982*s,-3638},{4048*s,-3446},{4073*s,-3250},
   {4022*s,-3022},{3961*s,-2746},{3994*s,-2586},{4074*s,-2310},{4063*s,-2175},
   {4020*s,-2012},{4020*s,-1920},{4037*s,-1710},{3995*s,-1553},{4100*s,-1264},{4059*s,-1073},
   {4000*s,-960},{3973*s,-814},{4048*s,-668},{4086*s,-422},{3992*s,-206},{4020*s,-76},{4020*s,0}};
  lane(north,sizeof(north)/sizeof(*north),5.92f);
  Bend south[]={{4020*s,1920},{4020*s,1991},{4062*s,2145},{4019*s,2298},{3941*s,2437},
   {3981*s,2572},{4089*s,2658},{4098*s,2761},{4020*s,2880}};
  lane(south,sizeof(south)/sizeof(*south),5.6f);
  for(int side=-1;side<=1;side+=2){
   Bend road[bends];
   auto shift=crossfall[variant(s,float(side))];
   for(int i=0;i<bends;i++)road[i]={s*(3400+100*i),side*960.f+shift[i]};
   lane(road,12,6.3f,4);
   lane(road+11,bends-11,4.31f);
  }
  for(int j=-1;j<=1;j++){
   float z=j*1920.f,u=s*(j<0?1:-1);
   if(j<0){
    Bend approach[]={{s*3400,z},{s*3486,z+21*u},{s*3572,z-19*u},{s*3668,z},{s*3760,z},{s*3860,z},{s*3960,z},{s*4020,z}};
    lane(approach,sizeof(approach)/sizeof(*approach),7.1f,4);
   }else way(site(s*3400,z,s>0?0:2),620,10,true);
   Bend outlying[]={{s*4020,z},{s*4091,z},{s*4182,z+32*u},{s*4362,z+36*u},
                    {s*4517,z-38*u},{s*4676,z-47*u},{s*4760,z+22*u},{s*4882,z+86*u},
                    {s*4992,z+71*u},{s*5100,z-4*u}};
   lane(outlying,sizeof(outlying)/sizeof(*outlying),5.21f);
  }
 }
}

// An occupied village has its own walking paths. The matching path
// surface is cut into the ground, so walkers can avoid a damaged section.
struct Path {V p[16];float end[16];int count;};
static Path paths[32];
static int footCount;
static bool pedestrian(int index,float metres,float side,V& p,V& dir){
 auto& a=paths[index];float length=a.end[a.count-1];
 float u=Lines::phase(metres,2*length),d=length-ab(length-u);
 for(int i=1;i<a.count;i++)if(d<=a.end[i]){
  V f=norm(a.p[i]-a.p[i-1]);
  p=a.p[i-1]+f*(d-a.end[i-1])+V{-f.z,0,f.x}*side;
  dir=u>=length?-f:f;
  return true;
 }
 return false;
}
struct Lot {float x,z;int face,type=0;};
struct Parish {
 float x,z;
 F at(float a,float b,int face=0,float y=0)const{return site(x+a,z+b,face,y);}
 // A turf common marks the old settlement edge. The narrow courses
 // follow the tree belt and sit below tarmac, stone and gravel.
 void common(float rx,float rz,float offset=0)const{
  const int n=84;
  F g=at(offset,0);
  for(int i=0;i<n;i++){
   float t=(i+.5f)*2/n-1;
   float w=rx*__builtin_sqrtf(1-t*t);
   float drift=.13f*rx*sinf(t*5.6f+x);
   g.b(drift,-.117f,t*rz,2*w*(1+.079f*sinf(t*8+z+x)),.097f,2*rz/n+.001f,
       tint(0x818f48,int(hash(int(x)+i)%5)-1),1);
  }
 }
 template<int N>void road(const Bend (&path)[N],float w=4.5f,int style=0)const{
  Bend q[N];
  for(int i=0;i<N;i++)q[i]={path[i].x+x,path[i].z+z};
  if(style!=3){lane(q,N,w,style);return;}
  // Keep gravel visible across both turf and the level market paving.
  for(int i=0;i<N-1;i++){
   V a=knot(q,N,i,0);
   int steps=int(len(knot(q,N,i,1)-a)/3)+1;
   for(int k=1;k<=steps;k++){
    V b=knot(q,N,i,float(k)/steps);
    ribbon(a,b,w,.13f,0,0xb9aa8b,0,.048f);a=b;
   }
  }
 }
 // Flagged streets register walkers on the actual pavement. Only paths
 // across grass need the separate gravel ribbon.
 template<int N>void walkers(const Bend (&path)[N])const{
  static_assert(N>1&&N<=16);
  if(footCount>=int(sizeof(paths)/sizeof(*paths)))fail("village walks");
  auto& a=paths[footCount++];a.count=N;
  for(int i=0;i<N;i++){
   a.p[i]=at(path[i].x,path[i].z,0,.059f).o;
   a.end[i]=i?a.end[i-1]+len(a.p[i]-a.p[i-1]):0;
  }
 }
 template<int N>void walk(const Bend (&path)[N],float w=2.38f)const{
  road(path,w,3);walkers(path);
 }
 // Leave a hammerhead clear for turning, with a hedge behind the trees.
 void close(float run,float shift,int side)const{
  float end=run*side;
  road({{0,0},{0,end*.45f},{0,end*.81f},{shift,end}},5.5f);
  road({{shift-11,end},{shift,end},{shift+11,end}},6.2f);
  trees({{shift-12,end+6*side},{shift+10,end+7*side}},1.16f);
  boundary({{shift-17,end+9*side},{shift-4,end+11*side},{shift+15,end+10*side}});
 }
 template<int N>void homes(const Lot (&lots)[N])const{
  for(const Lot& l:lots){
   F f=at(l.x,l.z,l.face,.021f);
   int id=70000+buildingN;
   auto a=MerseyKit::plot(l.type,id,true);
   float r=a.half();
   plot(f,l.type);
   if(l.type==MerseyKit::Local){
    // Pub garden, bracketed inn sign and broad stone thresholds.
    f.b(0,-.084f,.05f,2*r+.18f,.082f,3.84f,0xb9a58a);
    for(int k=-1;k<=1;k+=2){
     table(f.sub(3.73f*k,0,.126f,k==1?1:3).item(),oak,true);
     pot(f.sub(5.83f*k,0,1.147f).item(),.72f,walnut,id+k);
    }
    F sign=f.sub(-5.716f,0,.906f,1).item();
    sign.b(0,0,0,.173f,4.44f,.17f,walnut,wood);
    sign.b(.817f,4.093f,0,2.028f,.172f,.19f,walnut,wood);
    for(int j=0;j<2;j++)sign.b(.63f+.74f*j,3.54f,0,.046f,.637f,.054f,iron,metal);
    Marks::panel(sign.sub(1,2.618f,0),"THE FOX",1.51f,1.044f,teal,Marks::gold);
    sign.sub(1,2.618f,0,2).text("THE FOX",0,.376f,-.069f,.262f,Marks::gold);
   }else if(l.type>=13&&l.type<=25){
    f.b(0,-.112f,-.12f,2*r,.11f,3.62f,0xb8ac9c);
    if(id%3!=1)signboard(f.sub(-r+.874f,0,-1.137f).item(),l.type==21?"COD":l.type==14?"BAKE":"OPEN");
    else bench(f.sub(r-1.699f,0,.976f).item());
   }else if(l.type<=8){
    f.b(0,-.127f,-1.069f,2*r,.124f,2.435f,id%3?0xbcae94:0xb4a58b);
    // A timber gable projects from some cottages and older terraces.
    if(!a.works()&&(l.type==0||l.type==2)&&id%3!=1){
     F g=f.sub(-.714f,a.height()-.29f,2.21f).owner(id,a.p.floors-1);
     U beam=id%2?0x382822:0x463738;
     g.b(0,-.024f,.104f,3.33f,.257f,.926f,beam,wood);
     for(int k=0;k<12;k++){
      float half=(12-k)*.134f;
      g.b(0,.224f+.14f*k,1.187f,2*half,.141f,2.497f,0xe4dec4,brick);
      for(int s=-1;s<=1;s+=2)g.b(s*half,.224f+.14f*k,1.29f,.224f,.226f,3.058f,slate);
     }
     for(int k=-2;k<=2;k++)g.b(k*.468f,.201f,-.103f,.098f,1.69f-ab(k)*.485f,.143f,beam,wood);
     g.b(0,.255f,-.104f,3.27f,.114f,.133f,beam,wood);
     g.b(0,1.886f,1.293f,.34f,.124f,3.012f,0x9b573c,brick);
    }
   }
  }
 }
 template<int N>void trees(const Bend (&q)[N],float h=1.32f)const{
  int seed=int(ab(x-z));
  for(int j=0;j<N;j++)tree(at(q[j].x,q[j].z,0,-.045f).item(),seed+117*j,h+.036f*(hash(seed+j)%13));
 }
 template<int N>void boundary(const Bend (&q)[N],bool hedge=true)const{
  for(int k=1;k<N;k++){
   V a={x+q[k-1].x,-.065f,z+q[k-1].z},b={x+q[k].x,-.065f,z+q[k].z};
   int n=int(len(b-a)/(hedge?1.59f:1.04f))+1;
   V v=(b-a)/n;
   F p=at(0,0);
   for(int j=0;j<n;j++){
    if(!(j%9))p=at(0,0).item();
    V u=a+v*j;
    U mix=hash(717*k+109*j);
    if(hedge){
     chord(p,u,u+v,.76f,.423f,0x515633,1);
     float h=.618f+.0367f*(mix%13);
     V c=u+V{0,.395f,0};
     chord(p,c,c+v,.877f,h,tint(0x49642d,int((mix>>5)%26)-9),leaf);
     if(mix%4==1)chord(p,c+V{0,h-.017f,0},c+v*.69f+V{0,h-.017f,0},.66f,.189f,0x607c42,leaf);
    }else{
     // Limestone walls are coursed with split stones and upright copes.
     for(int i=0;i<4;i++){
      V c=u+V{0,.226f*i,0};
      float m=.24f+.068f*(hash(mix+i)%9);
      U hue=tint(0x958571,int(hash(i+j*2671)%45)-17);
      chord(p,c,c+v*m,.58f-.046f*i,.227f,hue,brick);
      chord(p,c+v*m,c+v,.558f-.042f*i,.227f,tint(hue,17),brick);
     }
     for(int i=0;i<3;i++){
      V c=u+v*(i/3.f)+V{0,.904f,0};
      chord(p,c,c+v/3,.519f,.21f+.031f*(hash(mix+i)%5),tint(0xae9c83,int(hash(mix+i)%23)-11),brick);
     }
    }
   }
  }
 }
};
static void lawn(F f,float w,float d,U c,int slices=26){
 for(int j=0;j<slices;j++){
  float v=(j+.5f)/slices*2-1;
  float z=d*.5f*v;
  f.b(0,-.115f,z,w*__builtin_sqrtf(1-v*v),.135f,d/slices,c,1);
 }
}
// Shallow village ponds use small overlapping courses, an irregular reed
// margin and separate water lilies. A gravel footway runs round the edge.
static void pond(F f,float w,float d){
 lawn(f,w+5,d+5,0xb09d76);
 for(int j=-22;j<=22;j++){
  float q=j/22.54f,half=w*.5f*__builtin_sqrtf(1-q*q);
  float mz=.122f*w*q*cosf(3*q),z=q*d*.5f;
  f.b(mz,-.037f,z,2*half,.109f,d/45,0x497979,metal);
  if(j%3==1)f.b(mz+half*.317f,.072f,z,.604f*half,.009f,.066f,0x659190,metal);
  for(int k=-1;k<=1;k+=2){
   U h=hash(661*j+k);
   F r=f.sub(mz+k*half,.023f,z).item();
   r.b(0,-.056f,0,.943f,.129f+float(h%11)*.013f,d/36,0x7d8250,1);
   if(h%3){
    for(int i=-1;i<=1;i++){
     float ht=.385f+.108f*(hash(h+i)%6);
     r.b(.184f*i,0,.072f*i,.07f,ht,.09f,0x798433,leaf);
     if(h%2)r.b(.184f*i,ht,i*.072f,.082f,.176f,.094f,0x82502c,wood);
    }
   }
   if(!(h%7)){
    F pad=r.sub(-k*1.12f,.051f,0);
    pad.b(0,0,0,.476f,.023f,.347f,0x54763b,leaf);
    pad.b(.011f,.021f,0,.161f,.096f,.14f,0xdfb5c7,leaf);
   }
  }
 }
 for(int i=0;i<4;i++){
  F duck=f.sub(i*1.23f-2.8f,.073f,(i%2)*.787f-1.16f).item();
  duck.b(0,0,0,.367f,.155f,.237f,0x705342,wood);
  duck.b(.133f,.121f,0,.122f,.201f,.123f,i==0?teal:0x827257,wood);
  duck.b(.226f,.243f,0,.101f,.056f,.079f,Marks::gold,wood);
 }
}

static void parishChurch(Parish a,float x,float z,int turn=0){
 a.homes({{x,z,turn,36}});
 F f=a.at(x,z,turn);
 // A slate lychgate on flint plinths, yews and a low wall frame the
 // church door. Cuttable individual gravestones face the nave.
 for(int j=-1;j<=1;j+=2){
  F b=f.sub(j*1.637f,0,-2.279f).item();
  b.b(0,-.08f,0,.58f,1.072f,1.567f,0x9b8a70,brick);
  b.b(0,.992f,0,.683f,.152f,1.706f,stone);
  for(int s=-1;s<=1;s+=2)b.b(0,1.144f,s*.613f,.212f,1.37f,.233f,walnut,wood);
  b.b(0,2.503f,0,.236f,.269f,1.885f,walnut,wood);
  for(int k=0;k<7;k++)b.b(-j*.283f*k,2.667f+k*.19f,0,.366f,.241f,2.387f,slate);
  f.b(j*7.794f,-.09f,-2.27f,11.91f,.925f,.42f,0x99866d,brick);
  f.b(j*7.794f,.83f,-2.27f,11.91f,.108f,.484f,stone);
  f.b(j*13.698f,-.09f,6.586f,.41f,.947f,17.855f,0x99866d,brick);
  f.b(j*13.698f,.853f,6.586f,.461f,.122f,17.91f,stone);
  for(int k=0;k<4;k++)for(int n=0;n<3;n++){
   F grave=f.sub(j*(8.21f+n*1.732f),0,k*3.412f+.67f).item();
   U c=tint(0x998e7e,19*n-14*k);
   grave.b(0,-.104f,0,1.041f,.204f,2.119f,c,brick);
   grave.b(0,.097f,.658f,.923f,.182f,.457f,stone);
   if(k==n){
    grave.b(0,.278f,.662f,.204f,1.173f,.23f,stone);
    grave.b(0,1.026f,.662f,.738f,.211f,.222f,stone);
   }else{
    grave.b(0,.277f,.668f,.691f,.872f,.148f,c,brick);
    for(int u=0;u<4;u++)grave.b(0,1.146f+.063f*u,.667f,.663f-.109f*u,.068f,.153f,c,brick);
    for(int u=0;u<3;u++)grave.b(0,.57f+.122f*u,.591f,.49f-.084f*u,.029f,.016f,0x645e53,brick);
   }
  }
  tree(f.sub(j*9,-.038f,14.44f).item(),5,1.63f);
 }
 f.b(0,-.084f,-.84f,2.57f,.14f,5.494f,0xb9a380);
 f.b(0,2.459f,-2.279f,3.49f,.269f,1.115f,walnut,wood);
 f.b(0,3.975f,-2.279f,.347f,.173f,2.434f,0x963c26,brick);
 f.b(0,-.04f,16,27.77f,.99f,.443f,0x99866d,brick);
}
static void monument(F f){
 f=f.item();
 for(int j=0;j<4;j++){
  float w=4.89f-.897f*j;
  f.b(0,.177f*j,0,w,.18f,w,stone);
 }
 slope(f,0,.709f,0,1.361f,1.97f,1.374f,1.187f,1.186f,0xbba88d,brick);
 f.b(0,2.679f,0,1.423f,.249f,1.437f,stone);
 slope(f,0,2.926f,0,.367f,2.526f,.359f,.326f,.32f,stone,brick);
 f.b(0,4.428f,0,1.568f,.353f,.334f,stone,brick);
 f.b(0,1.044f,-.679f,.961f,1.28f,.092f,0x324743,metal);
 f.text("1914",0,1.88f,-.741f,.24f,Marks::gold);
 f.text("1918",0,1.468f,-.741f,.24f,Marks::gold);
 for(int i=-2;i<=2;i++){
  f.b(.372f*i,.716f,-.873f,.341f,.289f,.216f,0x385737,leaf);
  for(int j=-1;j<=1;j++)f.b(.372f*i+.097f*j,.757f+.122f*(j==0),-.961f,.105f,.093f,.084f,red,wood);
 }
}
static void market(Parish a,float x,float z,int seed){
 F f=a.at(x,z);
 lawn(f,41,31,0xae9d89);
 F hall=f.sub(0,.017f,0).item();
 hall.b(0,-.125f,0,10.84f,.266f,7.954f,stone);
 for(int k=-1;k<=1;k+=2){
  for(int j=-2;j<=2;j++)Marks::colonnette(hall.sub(j*2.411f,.141f,k*3.578f),3.66f,.217f,walnut,wood);
  hall.b(0,3.657f,k*3.578f,10.52f,.336f,.27f,walnut,wood);
  hall.b(0,3.939f,k*3.578f,10.79f,.328f,.28f,cream,wood);
  hall.b(k*4.821f,3.81f,0,.315f,.414f,7.629f,oak,wood);
  Marks::panel(hall.sub(0,3.393f,k*3.811f,k>0?2:0),"BUTTER CROSS",4.72f,.717f,teal);
  for(int j=-1;j<=1;j+=2){
   F b=hall.sub(k*2.352f,.141f,j*1.948f);
   table(b,oak,true);
   mount(b,3.884f,brass,true);
  }
 }
 for(int j=-1;j<=1;j++)hall.b(j*2.336f,3.882f,0,.179f,.315f,7.193f,walnut,wood);
 slope(hall,0,4.22f,0,11.394f,2.869f,8.593f,3.986f,.998f,slate);
 hall.b(0,6.862f,0,1.827f,1.645f,1.817f,cream,wood);
 for(int j=0;j<4;j++){
  F clock=hall.sub(0,7.692f,0,j).sub(0,0,-.974f);
  clock.b(0,-.659f,0,1.34f,1.306f,.135f,teal,wood);
  clock.b(0,-.54f,-.069f,1.12f,1.073f,.064f,chalk,wood);
  clock.b(0,-.011f,-.104f,.043f,.422f,.052f,ink,metal);
  clock.b(.122f,-.011f,-.104f,.281f,.046f,.052f,ink,metal);
 }
 slope(hall,0,8.507f,0,2.234f,2.456f,2.242f,.139f,.139f,Marks::verdigris,metal);
 hall.b(0,10.936f,0,.091f,.936f,.093f,brass,metal);
 hall.b(.032f,11.653f,0,1.138f,.177f,.109f,Marks::gold,metal);
 for(int s=-1;s<=1;s+=2){
  for(int k=-1;k<=1;k++)Props::stall(f.sub(k*4.263f,.021f,s*9.621f,s>0?0:2).item(),seed+k+3*s);
  for(int k=-1;k<=1;k++)Props::stall(f.sub(s*12.461f,.021f,k*4.69f,s>0?1:3).item(),seed+5*k+s);
  lantern(f.sub(s*7.82f,.022f,6.23f).item());
  bench(f.sub(s*7.82f,.022f,-6.23f).item());
 }
}
static void welcome(Parish p,const char* name,int sign,float distance=116){
 F f=p.at(sign*distance,8.95f,sign>0?1:3).item();
 for(int i=-1;i<=1;i+=2){
  f.b(i*1.371f,-.08f,0,.143f,2.356f,.147f,cream,wood);
  f.b(i*1.371f,2.269f,0,.204f,.183f,.201f,Marks::gold,metal);
 }
 Marks::panel(f.sub(0,1.19f,0),name,3.48f,1.012f,teal);
 f.b(0,-.064f,0,3.242f,.596f,.82f,walnut,wood);
 for(int i=-6;i<=6;i++){
  f.b(.226f*i,.532f,0,.224f,.234f,.43f,0x537635,leaf);
  f.b(.226f*i,.763f,0,.137f,.133f,.285f,i%2?cream:ox,leaf);
 }
}

static F rise(F f,float rx,float rz,float h,int seed);
// Elmwick wraps a triangular duck pond. The old church and inn share
// a short forecourt, with a narrow lane past their rear gardens.
static void elmwick(){
 Parish p={3880,1920};
 welcome(p,"ELMWICK",-1);p.common(154,122,-7);
 p.road({{-107,0},{-101,-24},{-78,-34},{-50,-35},{-38,-52},{-5,-61},{31,-58},{60,-41},{71,-14},{66,0}},4.79f);
 p.road({{-78,0},{-68,22},{-57,42},{-26,61},{-3,69},{26,61},{48,43},{54,25},{49,0}},4.34f);
 p.road({{47,43},{67,51},{89,50},{117,32},{140,34}},4.16f);
 p.road({{-107,-1},{-132,-27},{-161,-48},{-181,-39},{-184,-21}},3.35f,1);
 p.walk({{-86,-7.4f},{-56,-8},{-18,-8.5f},{10,-8},{35,-7.3f},{59,-8.4f}},3.72f);
 p.walk({{-43,26},{-30,19},{-8,15},{13,15},{30,19},{36,32},{28,47},{8,55},{-14,51},{-28,41}});
 p.road({{-11,0},{-8,15}},2.13f,3);
 p.road({{-50,-34},{-51,-10}},1.66f,3);
 p.homes({
  {-85,-11,0},{-74,-12,0,1},{-63,-13,0},
  {2,-12,0,18},{16,-12,0,13},{29,-13,0,2},{39,-14,0},{50,-16,0,5},
  {-99,-36,0,4},{-84,-41,0,2},{-71,-41,0},{-60,-43,0},{-49,-49,0,1},
  {-24,-65,0,7},{-11,-68,0},{4,-70,0,1},{15,-69,0},{29,-66,0,4},
  {51,-56,0,5},{72,-43,1,1},{78,-29,1,6},{81,-13,1},
  {-105,13,2,1},{-94,14,2},{-82,38,3,4},{-67,54,3,7},
  {-48,58,2,5},{-32,67,2,1},{-22,71,2},{-12,76,2},
  {18,73,2,7},{32,68,2,35},{47,58,2},
  {77,61,2,6},{91,57,2,1},{100,52,2},
  {-194,-25,3,35},{-184,-54,0,7},{-158,-56,0,35}
 });
 rise(p.at(28,-154),76,51,9.79f,20);
 parishChurch(p,-23,-18);
 p.road({{-23,-9},{-23,-18}},2.69f,3);
 lawn(p.at(0,33),61,34,0x728c49);
 pond(p.at(1,34),38,21);
 monument(p.at(-39,16));
 for(int i=-1;i<=1;i+=2){
  bench(p.at(i*23,24,2).item());bench(p.at(9*i,47).item());
  lantern(p.at(15*i,12).item());
 }
 phone(p.at(-7,-11).item());postBox(p.at(23,-10).item());
 lantern(p.at(43,-10).item());bench(p.at(-43,-12).item());
 // The low yew hedge leaves breaks at the duck pond, drovers' lane and crossing.
 p.boundary({{-59,14},{-55,28},{-44,40},{-37,46}});
 p.boundary({{38,39},{43,29},{43,16}});
 p.boundary({{13,9},{30,10},{42,13}});
 p.trees({{-55,23},{-46,34},{-37,46},{-27,51},{-13,57},{21,53},{41,36},{43,26},{39,13},
          {-74,29},{-87,49},{-71,62},{-57,77},{21,93},{37,86},{61,76},{80,81},
          {-43,-30},{-57,-29},{-74,-30},{2,-39},{24,-41},{38,-39},{53,-36},{62,-23}},1.53f);
 p.boundary({{-123,9},{-111,17},{-109,33},{-104,48},{-87,68},{-61,80},{-39,91},{-22,97},{-4,97}},false);
 p.boundary({{7,103},{38,96},{55,87},{68,86},{95,87},{125,63}});
 p.boundary({{80,-58},{55,-78},{13,-95},{-26,-97},{-78,-71},{-125,-53}},false);
 p.boundary({{-136,-57},{-119,-46},{-108,-30}},true);
 p.boundary({{68,44},{84,45},{111,26},{112,11}},false);
 p.trees({{-119,-22},{-97,-56},{-64,-68},{-43,-75},{-30,-91},{-11,-93},{22,-85},{62,-76},{85,-54},{106,-16},
          {-50,27},{-37,40},{-29,29},{-16,48},{6,48},{19,23},{36,37},{41,28},{-61,17},{-69,63},{6,86},{44,87},{63,61},{94,29}});
}
// Ashbury. A sunken parish close, a country house with a carriage drive
// and an orchard sit above an unequal fork in the old drovers' road.
static void ashbury(){
 Parish p={-3880,1920};
 welcome(p,"ASHBURY",1,101);p.common(155,141);
 p.road({{-115,0},{-117,-25},{-101,-55},{-75,-80},{-51,-83},{-33,-68},{-47,-42},{-47,-14},{-52,0}},4.3f);
 p.road({{-40,-52},{-12,-51},{17,-60},{43,-51},{53,-31},{43,0}},4.72f);
 p.road({{44,-49},{66,-53},{81,-65},{75,-89},{51,-99},{38,-92}},3.95f,1);
 p.road({{-89,0},{-83,29},{-61,46},{-27,47},{2,40},{24,26},{43,0}},5.26f);
 p.road({{2,40},{21,57},{44,67},{78,62},{101,39},{91,15},{82,0}},4.2f);
 p.walk({{-93,-7.8f},{-72,-8},{-29,-7.7f},{-11,-8.3f},{11,-8.3f},{34,-7.6f}},3.98f);
 p.walk({{45,13},{32,35},{15,43},{-15,54},{-39,56},{-59,54}});
 p.homes({
  {-94,-13,0,7},{-79,-12,0},{-68,-13,0,35},{-31,-13,0,18},{-17,-12,0},
  {21,-13,0,1},{32,-12,0,13},{62,-14,0,4},{73,-13,0,2},{83,-14,0},
  {-99,-37,1,0},{-91,-49,1},{-74,-58,1,1},
  {-26,-61,0,1},{-10,-61,0},{0,-66,0},{15,-68,0,5},
  {38,-103,0,8},{58,-106,0,35},{86,-83,1,35},
  {-92,-82,0,7},{-71,-89,0,35},
  {-71,16,2,1},{-59,17,2},{-47,16,2},{-35,15,2,4},{-20,14,2,5},
  {-99,35,3,2},{-80,52,2},{-69,57,2},{-49,66,2,1},{-31,67,2,4},{-19,64,2},
  {38,77,2,7},{58,74,2,35},{92,60,2,35}
 });
 rise(p.at(-50,-165),77,42,8.34f,55);
 parishChurch(p,3,-16);
 p.road({{3,-8},{3,-16}},2.4f,3);
 lawn(p.at(65,31),45,39,0x718443);
 for(int j=-1;j<=1;j++)for(int k=-2;k<=2;k++)tree(p.at(63+6*k-1.3f*j,33+7*j).item(),k*13+j+42,.91f);
 p.trees({{-39,11},{-33,35},{-10,32},{8,26},{28,12},{30,25},{36,43},{47,49},{86,30},
          {1,-43},{-9,-38},{-34,-46},{22,-32},{65,-36},{76,-32},{107,-33}},1.56f);
 p.boundary({{-53,35},{-18,36},{-5,32},{10,24}});
 p.boundary({{-38,-34},{-29,-38},{-19,-41}});
 p.boundary({{32,39},{48,54},{75,53},{94,38},{88,21},{78,13},{47,14}},false);
 p.boundary({{-105,-6.7f},{-105,-26},{-104,-35}},true);
 p.boundary({{-68,-70},{-52,-71},{-47,-63}});
 p.boundary({{-125,-42},{-118,-98},{-89,-116},{-30,-116},{11,-102}},false);
 p.boundary({{-39,94},{4,84},{31,96},{63,98},{99,82},{145,65}});
 p.trees({{-106,14},{-102,60},{-79,77},{-42,85},{-22,89},{4,75},{13,58},{36,56},{62,57},
          {-124,-37},{-121,-55},{-99,-83},{-61,-65},{-54,-44},{-45,-84},{-31,-88},{12,-90},{45,-74},{69,-80},{99,-37},{70,-43}});
 phone(p.at(-9,-11.4f).item());bench(p.at(-7,-10.6f).item());lantern(p.at(16,-10.9f).item());
 postBox(p.at(37,-10).item());bench(p.at(32,43,1).item());
}

// Low wooded banks between fields use real rising turf courses. The
// plateau has a level crest for a folly or mill and a stepped approach.
static F rise(F f,float rx,float rz,float h,int seed){
 for(int i=-21;i<=21;i++)for(int k=-21;k<=21;k++){
  float u=i/21.f,v=k/21.f,q=__builtin_sqrtf(u*u+v*v);
  if(q>1)continue;
  float y=h*clamp((1-q)/.76f,0,1);
  if(y<.11f)continue;
  float w=rx/21,d=rz/21;
  U s=hash(seed*7+113*i+149*k);
  f.b(i*w,-.061f,k*d,w+.002f,y+.061f,d+.002f,tint(0x7b904c,int(s%8)-4),1);
  if(q>.36f&&q<.953f&&s%23==0&&ab(i)>4)tree(f.sub(i*w,y,k*d).item(),s%300,1.14f+.046f*(s%17));
 }
 return f.sub(0,h,0);
}
static void mill(F f){
 F t=f.item();
 t.b(0,-.167f,0,7.67f,.267f,7.67f,stone);
 for(int s=-1;s<=1;s+=2){
  t.b(s*3.337f,.077f,0,.39f,3.46f,7.068f,Marks::tile,brick);
  t.b(s*2.217f,.073f,-3.315f,1.913f,3.456f,.422f,Marks::tile,brick);
  t.b(s*2.356f,0,-3.599f,1.733f,2.938f,.14f,teal,wood);
  for(int i=0;i<3;i++)t.b(s*2.356f,.404f+1.077f*i,-3.683f,1.76f,.112f,.11f,oak,wood);
 }
 t.b(0,.074f,3.34f,6.356f,3.467f,.372f,Marks::tile,brick);
 t.b(0,2.88f,-3.297f,2.61f,.663f,.421f,Marks::tile,brick);
 t.b(0,3.532f,0,8.833f,.314f,8.847f,walnut,wood);
 for(int j=0;j<4;j++)Marks::rail(t.sub(0,3.846f,0,j).sub(0,0,-4.34f),8.628f,cream,9);
 for(int j=0;j<4;j++){
  float width=7.027f-j*.642f;
  slope(t,0,3.846f+j*2.619f,0,width,2.62f,width,width-.642f,width-.642f,j==0?0xe0dac8:0xe9e7d8,brick);
  for(int i=0;i<4;i++){
   F b=t.sub(0,4.483f+j*2.619f,0,i).sub(0,0,-.5f*width+.091f);
   b.b(0,0,0,.89f,1.374f,.195f,teal,wood);
   b.b(0,.081f,-.084f,.714f,1.194f,.07f,0x4e6871,metal);
   b.b(0,.561f,-.116f,.793f,.078f,.066f,cream,wood);
  }
 }
 slope(t,0,14.32f,0,5.996f,2.871f,5.984f,1.3f,1.337f,slate,wood);
 t.b(0,12.396f,-3.392f,.637f,.683f,3.337f,walnut,wood);
 t.b(0,12.178f,-5.122f,1.189f,1.175f,.657f,ox,metal);
 for(int j=0;j<4;j++){
  float theta=j*1.5707963f+.416f;
  V p={0,12.756f,-5.14f},dir={cosf(theta),sinf(theta),0},across={dir.y,-dir.x,0};
  Marks::bar(t,p,p+dir*10.583f,.218f,walnut,wood);
  Marks::bar(t,p+dir*3.118f+across*1.719f,p+dir*10.52f+across*1.719f,.084f,oak,wood);
  for(int k=0;k<16;k++){
   V cross=p+dir*(3.045f+.494f*k);
   Marks::bar(t,cross,cross+across*1.77f,.08f,cream,wood);
  }
 }
}
static void cricket(F f){
 lawn(f,84,65,0x698844);
 for(int j=-6;j<=6;j++){
  float d=50*__builtin_sqrtf(1-j*j/52.f);
  f.b(4.81f*j,.019f,0,4.811f,.015f,d,j%2?0x769445:0x6e8c43,1);
 }
 f.b(0,.023f,0,3.139f,.028f,20.16f,0xb5a968,1);
 for(int j=-1;j<=1;j+=2){
  F end=f.sub(0,.051f,j*8.987f);
  end.b(0,0,0,3.158f,.009f,.094f,chalk,2);
  end.b(0,0,-1.07f*j,3.62f,.01f,.065f,chalk,2);
  for(int n=-1;n<=1;n++)end.b(.109f*n,0,0,.049f,.713f,.051f,cream,wood);
  end.b(0,.71f,0,.299f,.047f,.056f,walnut,wood);
  for(int k=-3;k<=3;k++){
   F b=f.sub(33.79f*j,0,k*4.24f,j<0?3:1).item();
   if(k%2)bench(b);
   else Marks::rail(b,4.207f,cream,9);
  }
 }
 F pavilion=f.sub(0,.025f,-26,2).item();
 pavilion.b(0,-.114f,0,17.61f,.234f,6.7f,oak,wood);
 for(int j=-1;j<=1;j+=2){
  pavilion.b(8.23f*j,.119f,1.561f,.218f,2.836f,3.461f,teal,wood);
  for(int k=0;k<3;k++){
   F post=pavilion.sub(j*(.917f+3.63f*k),.12f,-3.186f);
   Marks::colonnette(post,2.834f,.186f,cream,wood);
  }
  bench(pavilion.sub(j*3.811f,.121f,-.733f));
  Marks::rail(pavilion.sub(j*4.516f,.122f,-3.21f),7.184f,cream,11);
 }
 pavilion.b(0,.119f,3.151f,16.362f,2.838f,.276f,teal,wood);
 Marks::curtain(pavilion.sub(0,.12f,0),16.474f,2.835f,5,1.74f,teal);
 slope(pavilion,0,2.949f,0,18.014f,2.777f,7.693f,13.225f,.427f,slate);
 Marks::panel(pavilion.sub(0,2.896f,-3.885f),"WRENFORD CC",6.932f,.82f,teal);
 Marks::flag(f.sub(12,0,-30).item(),7.29f,ox);
}
static void wrenford(){
 Parish p={3880,0};
 welcome(p,"WRENFORD",-1);p.common(161,132,-9);
 p.road({{-107,0},{-91,-31},{-75,-49},{-51,-72},{-14,-83},{21,-77},{35,-49},{42,-21},{57,0}},4.36f);
 p.road({{24,-75},{59,-89},{88,-80},{105,-57},{89,-16},{86,0}},4.713f);
 p.road({{-62,0},{-72,26},{-56,48},{-26,56},{22,48},{55,15},{60,0}},4.955f);
 p.walk({{-82,-8.8f},{-47,-8.6f},{-19,-7.7f},{23,-7.1f},{42,-8}},3.372f);
 p.walk({{-64,8},{-47,8},{-36,15},{-24,19},{-12,18},{0,12},{11,8},{31,8}});
 p.homes({
  {-114,-21,3,7},{-101,-41,3,35},
  {-80,-13,0,1},{-69,-14,0},{-59,-15,0,4},
  {-41,-88,0,2},{-30,-91,0},{-19,-94,0},{-7,-95,0,5},
  {52,-35,1,4},{50,-50,1,2},{45,-64,1,6},
  {58,-96,0,18},{79,-96,0,1},{96,-90,0,7},{113,-61,1},
  {103,-35,1,1},{110,-19,1,6},{16,-90,0,4},{5,-93,0,1},
  {-82,14,3},{-52,11,2,7},{8,12,2},{19,12,2,1},{32,11,2,2},
  {-91,30,3,4},{-74,53,2,7},{-55,61,2,35},
  {-38,65,2},{-27,66,2},{-16,64,2,1},{-6,63,2,1},
  {5,62,2,4},{17,57,2},{29,54,2,6},
  {72,14,2,13},{84,13,2,2},{95,12,2}
 });
 parishChurch(p,-26,29,2);
 cricket(p.at(-14,-40));
 p.road({{-25,12},{-25,30}},1.896f,3);
 p.road({{-68,-39},{-56,-44},{-50,-51},{-37,-62}},1.88f,3);
 p.road({{41,-22},{34,-22},{24,-17},{15,-10}},1.76f,3);
 p.road({{-70,10},{-61,17},{-61,28},{-47,42}},1.8f,3);
 p.trees({{-87,-27},{-79,-31},{-62,-35},{-52,-34},{-48,-57},{-42,-65},{-21,-74},
          {2,-72},{19,-68},{24,-60},{25,-46},{33,-29},{27,-12},{38,-9},{68,-50},
          {70,-43},{57,-21},{71,-10},{74,-72},{57,-77},{83,-60},{86,-37},
          {-86,21},{-65,26},{-57,34},{-49,41},{-39,45},{-9,37},{0,34},{12,42},{31,31},
          {55,29},{69,42},{80,34},{97,43}},1.67f);
 p.boundary({{-48,-32},{-46,-22},{-45,-16},{-30,-12}});
 p.boundary({{-51,-42},{-48,-54},{-38,-64},{-19,-74},{2,-71},{20,-63},{28,-44},{32,-28}});
 p.boundary({{7,-12},{24,-16},{31,-24}});
 p.boundary({{-61,29},{-53,38},{-42,44}});
 p.boundary({{53,36},{74,36},{104,34},{111,20},{110,8}});
 for(int j=-1;j<=1;j+=2)bench(p.at(j*35,-13,j==1?1:3).item());
 phone(p.at(66,11,2).item());lantern(p.at(-68,-11).item());
 p.trees({{-126,-50},{-111,-66},{-81,-73},{-62,-92},{-49,-98},{-18,-121},{21,-110},{72,-118},{106,-88},
          {-99,61},{-86,77},{-49,89},{-14,93},{12,87},{49,55},{66,41},{81,39},{95,34}});
 p.boundary({{-141,-32},{-139,-65},{-117,-81},{-62,-106},{-6,-123},{34,-116}},false);
 p.boundary({{-124,17},{-117,56},{-80,98},{-48,97},{-20,86},{8,98},{42,84},{61,56}});
 p.boundary({{75,-48},{71,-24},{65,-9},{80,-8}},false);
 bench(p.at(7,-11,0).item());postBox(p.at(-57,-10).item());
 rise(p.at(-89,-145),72,34,5.82f,36);
 rise(p.at(84,100),41,45,6.38f,57);
}
static void cragFell(){
 Parish p={-3880,-1920};
 welcome(p,"CRAG FELL",1);p.common(149,138);
 p.road({{-87,0},{-98,-22},{-89,-48},{-52,-69},{-14,-71},{10,-56},{31,-22},{29,0}},4.3f);
 p.road({{67,0},{79,-28},{73,-61},{47,-79},{13,-81},{-10,-69}},5.04f);
 p.road({{-67,0},{-43,24},{-19,47},{23,53},{65,40},{87,20},{88,0}},4.6f);
 p.road({{-35,27},{-56,47},{-81,52},{-104,42}},3.7f,1);
 p.walk({{-61,-9},{-27,-8.9f},{1,-8},{23,-8}},3.426f);
 p.walk({{61,18},{57,23},{33,31},{9,34},{-21,31}});
 p.homes({
  {-82,-16,0,35},{-65,-13,0,7},{-51,-15,0,1},{-37,-14,0},{-24,-13,0,18},
  {-8,-13,0,13},{4,-13,0,4},{14,-14,0},
  {-98,-56,3,5},{-72,-73,0},{-58,-79,0,1},{-39,-81,0},
  {3,-92,0,7},{20,-91,0,35},
  {42,-24,1,2},{34,-40,1,1},{28,-54,1,5},
  {88,-67,1,6},{91,-50,1},{92,-33,1,2},{85,-19,1},
  {-82,13,2,6},{-98,12,2},{-94,60,2,35},{-79,62,2,7},
  {-45,47,2,1},{-33,53,2},{-21,59,2,2},{-9,62,2},
  {50,58,2,35},{66,49,2,7},{86,40,2,4},{101,27,1}
 });
 p.trees({{-71,-33},{-38,-34},{-20,-31},{6,-43},{9,-31},{15,-33},{57,-18},{62,-38},{96,20},
          {71,22},{62,14},{38,14},{26,25},{-41,16},{-52,10},{-97,34},{-77,32},{-7,82},{32,69}});
 p.boundary({{-41,14},{-33,10},{-19,18},{0,23},{26,22}});
 p.boundary({{55,9},{67,13},{70,23},{64,31},{47,38},{27,43}});
 pond(p.at(-47,-43),41,19);
 p.boundary({{-109,-10},{-116,-35},{-122,-44},{-124,-75},{-83,-101},{-28,-114}},false);
 p.boundary({{44,-69},{63,-56},{69,-31},{63,-8},{44,-8}});
 p.boundary({{-115,65},{-106,86},{-82,92},{-54,79},{-20,83},{-8,93}},false);
 p.trees({{-119,-14},{-128,-26},{-82,-60},{-73,-39},{-49,-59},{-38,-57},{-25,-49},{-18,-42},{-28,-34},
          {-100,32},{-123,27},{-65,80},{112,53},{108,75},{87,86},{58,82}});
 F crest=rise(p.at(16,128),59,53,8.1f,83);
 mill(crest.sub(0,0,0,2));
 rise(p.at(48,-145),69,37,7.72f,31);
 p.road({{22,52},{23,67},{16,76}},2.391f,3);
 postBox(p.at(-15,-11.4f).item());phone(p.at(8,-10.177f).item());
}

// A market town grew around the Butter Cross. Two lanes flare out
// round the trading floor and reunite at a narrow northern entrance.
// Behind the shopfronts, a piecemeal crescent follows the school grounds.
static void barford(){
 Parish p={3880,-1920};
 welcome(p,"BARFORD MARKET",-1);p.common(186,169,-21);
 p.road({{-49,0},{-45,-23},{-37,-42},{-29,-63},{-11,-78},{4,-93},{-5,-115},{-41,-124},{-80,-119},{-116,-97},{-127,-60},{-104,-28},{-96,0}},6.2f,2);
 p.road({{43,0},{41,-24},{30,-49},{17,-72},{3,-90}},6.74f,2);
 p.road({{20,-68},{51,-88},{85,-82},{101,-54},{93,-27},{68,0}},4.472f);
 p.road({{-123,-74},{-154,-62},{-163,-32},{-152,1}},4.715f);
 p.road({{-83,0},{-76,22},{-61,52},{-32,74},{13,63},{40,33},{47,0}},5.823f,2);
 p.road({{-37,71},{-60,94},{-92,91},{-118,62},{-127,30},{-142,0}},4.84f);
 p.road({{20,59},{39,78},{70,83},{92,67},{90,42},{64,16},{64,0}},4.3f);
 p.walk({{-34,-9},{-19,-11},{3,-13},{26,-11},{35,-10}},4.829f);
 p.walk({{-20,-32},{-22,-37},{-21,-53},{-10,-66},{0,-71},{10,-63},{21,-52},{22,-37},{18,-32}});
 p.walk({{-56,11},{-35,10},{-13,8},{5,9},{27,10},{38,10}},4.43f);
 p.homes({
  {-83,-12,0,18},{-69,-13,0,21},{-58,-11,0},
  {-30,-17,0,13},{-17,-18,0,22},{15,-19,0,14},{28,-16,0,19},
  {56,-14,0,2},{101,-12,0},
  {-55,-33,3,3},{-50,-46,3,23},{-45,-59,3,2},{-34,-75,3,1},
  {-20,-88,3,4},{-14,-101,3,2},{-45,-104,2,7},{-59,-104,2,35},
  {-93,-43,1,2},{-104,-57,1,3},{-109,-70,1,1},{-104,-82,1,1},{-92,-96,1,7},
  {-149,-20,1,1},{-151,-35,1,4},{-147,-48,1,5},
  {-112,-115,0,7},{-94,-127,0,35},{-69,-134,0},{-58,-135,0,1},{-47,-136,0,1},
  {14,-110,1,5},{16,-124,1,35},{39,-94,0},{55,-98,0,1},{68,-97,0,4},
  {69,-44,3,2},{63,-57,3,2},{53,-69,3,3},{81,-61,3,6},
  {-102,11,2,4},{-91,12,2,1},{-62,18,2,18},{-46,15,2,20},{-31,13,2,21},
  {15,14,2,1},{26,13,2,3},
  {-86,55,3},{-95,42,3,4},{-103,33,3,1},
  {-99,93,2,1},{-87,103,2},{-75,104,2,4},{-60,106,2,7},
  {-34,88,2,4},{-19,86,2,5},{-4,81,2,2},{8,76,2,1},
  {32,86,2,7},{52,94,2,35},{81,96,2,35},{96,83,2,7},
  {60,38,2,30},{101,22,1,6},{101,39,1,5}
 });
 parishChurch(p,-9,29,2);
 p.road({{-9,11},{-9,30}},2.67f,3);
 market(p,-3,-46,552);
 F square=p.at(-3,-46);
 square.b(0,-.092f,0,38,.135f,36,0xaca392);
 p.road({{-1,0},{-1,-14},{-3,-29},{-3,-40}},6.54f,3);
 p.road({{-9,-85},{-3,-66}},3.124f,3);
 p.road({{-42,-46},{-21,-46}},2.89f,3);
 p.road({{12,-43},{31,-41}},2.91f,3);
 phone(p.at(33,-15).item());postBox(p.at(10,-16).item());
 Props::bicycle(p.at(-24,-16).item(),ox);
 for(int j=-2;j<=2;j++)if(j){
  F f=p.at(j*13,-14).item();
  if(ab(j)==1)lantern(f);else pot(f,.91f,Marks::tile,117+j);
 }
 p.boundary({{-191,-19},{-183,-60},{-147,-90},{-125,-143},{-58,-163},{16,-144},{42,-126},{98,-112}},false);
 p.boundary({{-168,29},{-144,65},{-112,118},{-58,135},{2,112},{68,120},{96,136}});
 p.boundary({{-52,43},{-39,59},{-9,57},{17,44},{24,37}},false);
 p.trees({{-120,-28},{-124,-40},{-113,-72},{-80,-79},{-68,-90},{-70,-55},{-45,-85},{-26,-116},
          {5,-118},{12,-95},{21,-84},{31,-60},{58,-34},{84,-30},{91,-12},{57,-73},
          {-110,24},{-113,59},{-90,78},{-69,75},{-53,48},{-1,58},{9,48},{52,25},{59,22},
          {78,35},{72,47},{75,66},{49,65},{44,53},{35,56}},1.49f);
 p.boundary({{-80,-110},{-69,-112},{-39,-113},{-17,-113}});
 p.boundary({{71,33},{70,62},{53,67},{44,56}});
 p.trees({{-127,-107},{-133,-122},{-146,-94},{-105,-143},{-48,-158},{-27,-141},{0,-147},{31,-132},
          {-23,109},{-122,116},{-148,41},{-131,90},{43,123},{73,118},{93,131},{76,23},{8,36}});
 rise(p.at(-172,98),37,39,5.928f,109);
}
// A weavers' town on the west bank. The old lane doubles back between
// textile works and narrow brick rows. The high street splits at a small
// memorial square, with a mill pond and school beyond the houses.
static void marlbridge(){
 Parish p={-3880,0};
 welcome(p,"MARLBRIDGE",1);p.common(181,156,33);
 p.road({{-87,0},{-86,-22},{-65,-40},{-32,-49},{-11,-71},{19,-86},{61,-91},{83,-63},{84,-28},{65,0}},6.2f,2);
 p.road({{-113,0},{-107,-32},{-90,-55},{-73,-87},{-45,-108},{-10,-117},{15,-112},{26,-87}},4.13f);
 p.road({{11,-84},{53,-57},{49,-26},{25,-10},{20,0}},4.64f);
 p.road({{77,-72},{106,-90},{136,-89},{158,-70},{164,-39},{141,-16},{129,0}},5.57f);
 p.road({{-84,0},{-79,26},{-55,46},{-29,56},{11,43},{38,43},{69,58},{94,40},{91,16},{89,0}},5.72f,2);
 p.road({{-32,0},{-29,25},{-28,54},{-36,81},{-26,100},{4,107},{29,96},{40,69},{41,44}},4.331f);
 p.road({{95,33},{123,24},{145,38},{137,76},{90,95},{60,89},{40,74}},4.6f);
 p.walk({{-77,-9},{-60,-9},{-45,-9},{-19,-9},{8,-9}},3.98f);
 p.walk({{-69,10},{-48,10},{-33,10},{-8,9},{14,10},{31,11},{73,10}},4.29f);
 p.walk({{-48,56},{-24,63},{-3,60},{21,56},{33,72},{15,94},{-9,97},{-26,87}});
 p.homes({
  {-72,-13,0,19},{-59,-13,0,22},{-47,-13,0,23},{-34,-13,0,18},{-20,-13,0,14},
  {4,-12,0,4},{104,-9,0,1},{119,-12,0},
  {-58,-54,0,2},{-48,-57,0,1},{-38,-59,0,1},{-26,-70,0,3},{-15,-81,0,3},{-4,-89,0,2},
  {-78,-101,0,2},{-67,-109,0,1},{-56,-115,0,1},{-45,-119,0,2},{-35,-123,0,1},
  {4,-125,0,5},{21,-125,0,30},
  {31,-43,3,3},{35,-55,3,1},{18,-65,3,4},{-5,-54,1,2},
  {95,-30,1,1},{95,-42,1,1},{95,-54,1,2},{96,-67,1,4},
  {119,-61,1,34},{119,-39,1,34},{142,-58,1,33},
  {100,-98,0,35},{115,-99,0,7},{137,-97,0,35},
  {-117,14,2,3},{-106,13,2,1},{-96,12,2,1},
  {-63,14,2,21},{-50,14,2,13},{-40,15,2,1},
  {-15,12,2,2},{-5,12,2},{5,12,2,1},{16,13,2,2},{27,14,2,1},
  {53,14,2,25},{66,13,2,20},{79,12,2,2},
  {-92,34,3,1},{-81,46,3,2},{-69,56,3,1},{-58,65,3,1},{-50,75,3,2},
  {53,104,2,3},{66,104,2,3},{76,105,2,1},{86,106,2,2},{96,103,2,1},
  {108,43,1,4},{111,56,1,1},{105,68,1,2}
 });
 parishChurch(p,0,137,2);
 pond(p.at(4,78),33,21);
 monument(p.at(11,-40));
 p.road({{-10,106},{1,109},{0,135}},2.17f,3);
 p.boundary({{-92,-123},{-69,-146},{-25,-153},{14,-148},{45,-146},{86,-131},{145,-120}});
 p.boundary({{-91,67},{-62,111},{-32,110},{-16,125},{-16,151},{-7,161}},false);
 p.trees({{-77,-26},{-47,-34},{-34,-32},{-14,-37},{-2,-27},{17,-24},{29,-31},
          {4,-48},{-59,-96},{-24,-97},{5,-106},{43,-78},{65,-69},{66,-41},{71,-27},
          {83,32},{70,45},{54,41},{36,34},{11,32},{-13,33},{-40,38},{-52,33},{-66,29},
          {33,57},{28,69},{14,93},{0,93},{-22,78},{69,64},{81,77},{120,83},{131,59},{133,48},
          {-110,57},{-120,64},{-58,97},{-44,98},{-31,114},{-92,-81}},1.55f);
 p.boundary({{-22,67},{-18,72},{-18,80}});
 p.boundary({{4,-34},{4,-41},{4,-47},{11,-46},{12,-35}});
 p.boundary({{-57,32},{-43,37},{-39,36}});
 p.boundary({{46,58},{66,71},{82,74},{88,76}});
 p.boundary({{-125,7},{-128,35},{-112,72},{-79,108},{-51,119}});
 p.boundary({{152,29},{163,56},{147,81},{122,98},{111,128},{41,127}});
 p.trees({{-111,-54},{-103,-71},{-11,-144},{26,-145},{89,-116},{153,-110},{174,-38},
          {-94,80},{-73,115},{-53,124},{25,130},{8,63},{19,83},{-14,86},{119,101}});
 phone(p.at(41,14,1).item());postBox(p.at(-28,-11.3f).item());
 rise(p.at(63,-159),42,31,6.881f,59);
 rise(p.at(91,170),58,34,6.74f,103);
}

static void places(){
 footCount=0;ruralRoads();elmwick();ashbury();wrenford();cragFell();barford();marlbridge();
}
}
