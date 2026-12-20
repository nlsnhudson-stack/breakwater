// Survey offsets in Kingshaven metres. The carriageways, edge markings,
// traffic and adjoining lanes all use the same centre lines. Positive
// motorway offsets are out towards the fields on either bank.
namespace Ribbons {
// The two small market towns have their own streets. Draw the road and
// follow its centre line using the same periodic Catmull-Rom cubic.
// Each integer is a survey point. Seven returns to the first tangent.
constexpr int marketStops=7;
static V market(int town,float t,V* tangent=nullptr,V* second=nullptr){
 constexpr V pins[][marketStops]={
  // Dunley
  {{1465,0,-3590},{1660,0,-3620},{1815,0,-3540},{1890,0,-3360},
   {1750,0,-3250},{1550,0,-3245},{1440,0,-3380}},
  // Langsett
  {{-3300,0,-4110},{-3140,0,-4210},{-2950,0,-4170},{-2900,0,-4020},
   {-3010,0,-3890},{-3200,0,-3920},{-3340,0,-3990}}
 };
 t-=marketStops*fl(t/marketStops);
 int i=fl(t);t-=i;
 auto at=[&](int delta){return pins[town][(i+delta+marketStops)%marketStops];};
 V a=at(-1),b=at(0),c=at(1),d=at(2);
 V v=(c-a)*.5f,q=a-2.5f*b+2*c-.5f*d,r=1.5f*(b-c)+.5f*(d-a);
 if(tangent)*tangent=v+t*(2*q+3*t*r);
 if(second)*second=2*q+6*t*r;
 return b+t*(v+t*(q+t*r));
}
struct Peg {float at,shift;};
static float ease(float t){t=clamp(t,0.f,1.f);return t*t*(3-2*t);}
template<int N> static float sweep(float along,const Peg (&points)[N]){
 if(along<=points[0].at||along>=points[N-1].at)return 0;
 for(int i=1;i<N;i++)if(along<points[i].at){
  auto& a=points[i-1];auto& b=points[i];
  return a.shift+(b.shift-a.shift)*ease((along-a.at)/(b.at-a.at));
 }
 return 0;
}
static float motorway(bool west,float z){
 // Keep the airport entries, arterial crossings and the railway span
 // tangent. The two routings go round opposite sides of the hill belt.
 constexpr Peg airport[]={
  {-2660,0},{-2350,-96},{-1952,0},{-1888,0},{-1490,42},{-992,0},
  {-928,0},{-515,-93},{-32,0},{32,0},{382,87},{812,0},
  {991,0},{1480,-101},{1888,0},{1952,0},{2310,-80},{2780,0}};
 constexpr Peg east[]={
  {-2665,0},{-2260,-122},{-1952,0},{-1888,0},{-1370,-98},{-992,0},
  {-928,0},{-448,113},{-32,0},{32,0},{477,-104},{812,0},
  {991,0},{1400,43},{1888,0},{1952,0},{2420,-134},{2780,0}};
 return .62f*(west?sweep(z,airport):sweep(z,east));
}
static float arterial(bool west,float x,int crossing){
 // The viaduct piers at 1500 and the first 45 m either side of the
 // dual carriageway stay clear. Separate offsets make the roads follow
 // the different field boundaries instead of parallel waves.
 struct Branch {float top,inside,fork,outside,tail;};
 constexpr Branch way[][2]={
  {{1720,-46,2370,44,-32},{1830,42,2280,-23,43}},
  {{1820,52,2320,-41,48},{1760,-44,2470,38,-48}},
  {{1730,-48,2390,51,-46},{1830,44,2510,-43,48}},
  {{1810,-43,2300,34,-41},{1770,52,2410,-45,37}},
  {{1750,48,2330,-47,49},{1820,-51,2380,43,-39}},
  {{1730,43,2490,-58,35},{1800,-44,2380,51,-49}}
 };
 auto& b=way[crossing+2][west?0:1];
 if(x<2100){
  const Peg inside[]={{1528,0},{b.top,b.inside},{2055,0}};
  return sweep(x,inside);
 }
 if(crossing==2||(west&&crossing==-2)){
  // Farm shop parade at 2700 and the western airport approach at 2640.
  const Peg shops[]={{2145,0},{b.fork,b.outside},{2560,0},{2840,0},
                     {3100,b.tail},{3380,0}};
  return sweep(x,shops);
 }
 const Peg fields[]={{2145,0},{b.fork,b.outside},{2980,b.tail},{3380,0}};
 return sweep(x,fields);
}
static float estuary(bool west,float x,float z){
 // Leave both bridgeheads, the underground station, the terraces at
 // 3120 and the working quays in place. Each side has five approaches.
 constexpr float offsets[][2][3]={
  {{18,-14,22},{-17,17,-13}}, {{-42,56,9},{53,-29,41}},
  {{-26,16,-53},{34,-61,-18}}, {{49,-37,-15},{-55,9,48}},
  {{72,11,-55},{-65,51,-9}}, {{0,0,0},{0,0,0}}
 };
 int i=int(clamp((x-180)/240,0,4));
 float blend=ease((x-180-240*i-26)/188);
 auto& a=offsets[i][west?0:1];auto& b=offsets[i+1][west?0:1];
 auto shift=[&](int k){return a[k]+blend*(b[k]-a[k]);};
 const Peg coast[]={{1945,0},{west?2170.f:2230.f,shift(0)},
                    {west?2510.f:2560.f,shift(1)},{2810,shift(2)},{3040,0}};
 return sweep(z,coast)*ease((x-120)/38);
}
}
// Local coordinates in, local coordinates out. Keep a flat-width strip
// through either lane so the running line and shoulders stay together.
static V roadPoint(V local,bool followBridge=true){
 float x=ab(local.x),z=local.z;bool west=local.x<0;
 if(x<1450&&z<1750){
  V p=townPoint(local);
  // Both scheduled High Street loops traverse these graded decks.
  if(followBridge&&x<83&&(ab(z)<7||ab(z+960)<7||ab(z-960)<7))
   p.y+=Marks::bridgeGrade(p.x-riverX(960*fl(z/960+.5f)));
  return p;
 }
 float sign=west?-1.f:1.f;
 if(x<1380&&z>1945&&z<3040)local.x+=sign*Ribbons::estuary(west,x,z);
 if(x>1528&&x<3380&&z>-2760&&z<3060){
  float margin=ab(x-2100);
  if(margin<407)local.x+=sign*Ribbons::motorway(west,z)*(1-Ribbons::ease((margin-35)/372));
  int crossing=fl(z/960+.5f);
  float away=ab(z-crossing*960);
  if(crossing>=-2&&crossing<=3&&away<180)
   local.z+=Ribbons::arterial(west,x,crossing)*(1-Ribbons::ease((away-23)/157));
 }
 return local;
}
