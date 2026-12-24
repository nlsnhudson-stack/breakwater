// The converted terrain stores a near tree separately from its 20 world
// boxes. Keep the original owner, template, yaw and proxy indices intact.
// Offsets surveyed against the actual sheared road, collision rectangle,
// nearby trunks, frontages, pavement, pond edges and supporting turf.
namespace LondonTrees {
constexpr int first=7451288,stride=20;
struct Move{int tree;float trunkX,trunkZ;V shift;};
constexpr Move moves[]={
 // Gatwick approach and perimeter.
 {7141,402,3656,{1.5f,0,-5.5f}},
 {7200,588.54f,3852.68f,{6.5f,0,-6.5f}},
 // Move the basin tree to the east bank and clear the long garden walk.
 {9514,-3123.00f,808.00f,{12.0f,-0.013f,0.5f}},
 {9524,-3138.00f,854.00f,{0.0f,-0.003f,4.0f}},
 {9525,-3110.00f,854.00f,{0.0f,-0.003f,4.0f}},
 // Two avenues. Some templates have a slightly eccentric trunk, so
 // translate their existing transforms rather than snapping to box zero.
 {9971,-591.24f,265.95f,{5.5f,0,0}},
 {9973,-596.41f,281.62f,{10.5f,0,0}},
 {9975,-603.37f,296.94f,{17.5f,0,0}},
 {10020,-952.63f,296.94f,{-17.5f,0,0}},
 {10022,-959.40f,281.81f,{-10.5f,0,-4}},
 {10024,-964.94f,265.77f,{-5.5f,0,0}},
 {10085,-234,-166,{15,-.19f,-8}},
 // Eastern park. The grass strips are at 96 mm, clear of the water.
 {11400,1735,-2282.99f,{-8.5f,-.004f,13}},
 {11404,1743,-2290.22f,{7,-.004f,-.5f}},
 {11410,1751,-2225.36f,{-7,-.004f,8}},
 {11414,1759,-2205.50f,{-11,-.004f,0}},
 {11415,1763,-2226.60f,{13,-.004f,10}},
 {11418,1767,-2174.45f,{-5,-.004f,7.5f}},
 {11423,1779,-2170.77f,{11.5f,-.004f,0}},
 {11433,1799,-2088.38f,{16.5f,-.004f,-2.5f}},
 {11437,1807,-2083.70f,{11.5f,-.004f,-1}},
 // Park cross paths. Replant on the same 63 mm turf, beyond the
 // gravel edges, keeping existing benches and other trees clear.
 {19075,1590.15f,-2577.70f,{0.0f,-0.023f,-2.5f}},
 {19108,-2528.30f,1062.38f,{3.5f,-0.023f,0.0f}},
 {19115,-2527.94f,1085.88f,{3.0f,-0.023f,-1.0f}},
 {19153,1908.00f,-2018.31f,{0.0f,-0.023f,2.5f}},
 {19192,-2299.97f,-593.27f,{-3.0f,-0.023f,0.0f}},
 {19199,-2298.77f,-617.03f,{-4.0f,-0.023f,0.0f}},
 {19270,995.16f,-2577.02f,{2.5f,-0.023f,0.0f}},
 {19292,-2368.21f,885.22f,{0.0f,-0.023f,-3.5f}},
 {19299,-2332.10f,885.02f,{0.0f,-0.023f,-3.0f}},
 {19303,413.79f,1420.79f,{0.0f,-0.023f,-3.0f}},
 {19310,385.59f,1420.45f,{0.0f,-0.023f,-2.5f}},
 {19347,1373.27f,-993.51f,{3.0f,-0.023f,0.0f}},
 {19359,-1414.98f,-1288.10f,{-3.0f,-0.023f,0.0f}},
 {19366,-1415.64f,-1310.62f,{-2.5f,-0.023f,0.0f}},
 {19416,-2496.11f,-1296.32f,{2.5f,-0.023f,0.0f}},
 {19445,1721.29f,-939.77f,{4.0f,-0.023f,3.5f}},
 {19452,1692.61f,-939.65f,{3.5f,-0.023f,3.5f}},
 {19461,-2846.01f,-1146.16f,{0.0f,-0.023f,3.5f}},
 {19468,-2822.97f,-1146.30f,{0.0f,-0.023f,-4.0f}},
 {19486,-2211.03f,-1634.79f,{-3.0f,-0.023f,0.0f}},
 {19493,-2210.59f,-1658.48f,{-3.5f,-0.023f,0.0f}},
 {19502,-2236.05f,-1431.99f,{-3.0f,-0.023f,0.0f}},
 {19509,-2236.30f,-1395.83f,{-2.5f,-0.023f,0.0f}},
 {19563,2081.31f,-1185.99f,{-2.5f,-0.023f,0.0f}},
 {19577,-2898.23f,-913.93f,{-4.0f,-0.023f,0.0f}},
 {19590,517.26f,-1455.45f,{3.5f,-0.023f,0.0f}},
 {19678,-1284.14f,-2140.23f,{-1.0f,-0.023f,3.0f}},
 {19683,-152.74f,-2284.63f,{3.0f,-0.023f,0.0f}},
 {19712,-617.29f,-2091.61f,{-3.0f,-0.023f,0.0f}},
 {19719,-616.60f,-2120.01f,{-4.0f,-0.023f,0.0f}},
 {19751,262.39f,-1192.00f,{2.5f,-0.023f,0.0f}},
 {19781,-106.73f,-2758.14f,{0.0f,-0.023f,-3.5f}},
 {19788,-130.15f,-2758.51f,{0.0f,-0.023f,-3.0f}},
 {19811,-80.63f,-2522.21f,{0.0f,-0.023f,-3.5f}},
 {19818,-108.01f,-2521.35f,{0.0f,-0.023f,3.5f}},
 {19873,-2060.50f,-2243.97f,{-2.5f,-0.023f,0.0f}},
 {19877,551.21f,-2603.42f,{0.0f,-0.023f,3.0f}},
 {19884,528.50f,-2605.74f,{0.0f,-0.023f,-2.5f}},
 {19934,-2215.65f,-1817.86f,{0.0f,-0.023f,3.5f}},
 {19941,-2244.37f,-1819.62f,{0.0f,-0.023f,-2.5f}},
 {19948,700.22f,-1263.92f,{3.5f,-0.023f,0.0f}},
 {19969,-3220.75f,1020.19f,{4.5f,-0.023f,0.0f}},
};
constexpr int count=sizeof(moves)/sizeof(*moves);
static int current,next=-1;
static int root(int i){return first+stride*moves[i].tree;}
static void prepare(){
 current=0;next=-1;
 if(!londonBase||sourceCount!=9689587)return;
 for(int i=0;i<count;i++){
  const auto& m=moves[i];const Box& b=boxes.plain[root(i)];
  if(b.flags!=2054||ab(b.p.x-m.trunkX)>.02f||ab(b.p.z-m.trunkZ)>.02f)return;
 }
 next=root(0);
}
// Called for the affected rows only, immediately after their original
// geometry has entered the digest and before the grid and page counts.
static void publish(int r){
 boxes.plain[r].p+=moves[current].shift;
 if(++next==root(current)+stride)next=++current<count?root(current):-1;
}
// Test the entire terrain inventory, including against generated streets.
// A sheared rectangle and an AABB separate on either box's two axes.
static void audit(int trees){
 int overlaps=0,blocked=0,paths=0;
 for(int i=0;i<trees;i++){
  int row=first+i*stride;
  auto& b=boxes.plain[row];V h=b.s*.5f,p=b.p;p.y-=h.y;
  bool hit=false;
  query(p+V{0,.5f,0},{5.f,1.f,5.f},[&](int r){
   const Box& a=boxes.plain[r];
   if(hit||a.s.y<=.03f||mn(a.s.x,a.s.z)<.3f)return;
   bool park=r<sourceCount&&!a.group&&(a.rgb==0xc9b899||a.rgb==0xd1be98||a.rgb==0x427e89);
   // Airport aprons, planted parking forecourts and sports yards are
   // also material 2. Limit the survey to actual carriageways.
   if(!park&&((a.flags&255)!=2||(r<sourceCount&&a.rgb!=0x454e57&&a.rgb!=0x505860&&a.rgb!=0x525d63)))return;
   V d=p-a.p,w=a.s*.5f;
   if(d.y>w.y+.06f||d.y<w.y-.55f)return;
   float k=float(int(a.flags)>>16)/4096.f;
   float sx=k>=2?k-4:0,sz=k<2?k:0;
   bool physical=ab(d.x)<w.x+h.x&&ab(d.z)<w.z+h.z;
   bool visible=ab(d.x)<w.x+h.x+ab(sx)*w.z&&ab(d.z)<w.z+h.z+ab(sz)*w.x&&
    ab(d.x-sx*d.z)<w.x+h.x+ab(sx)*h.z&&ab(d.z-sz*d.x)<w.z+h.z+ab(sz)*h.x;
   if(!physical&&!visible)return;
   hit=true;if(park)paths++;else overlaps++;
   logline("LONDON TREES conflict tree=%d row=%d surface=%d physical=%d visible=%d",i,row,r,physical,visible);
  });
 }
 for(int j=0;j<count;j++){
  int trunk=root(j);auto& b=boxes.plain[trunk];
  V p=b.p;p.y-=b.s.y*.5f;
  bool grounded=false;
  query(p+V{0,1,0},{.63f,1.08f,.63f},[&](int r){
   if(r>=trunk&&r<trunk+stride)return;
   auto& a=boxes.plain[r];float top=a.p.y+a.s.y*.5f;
   if((a.flags&255)==1&&ab(top-p.y)<.01f)grounded=true;
   else if(top>p.y+.03f&&(a.flags&255)!=8){
    logline("LONDON TREES obstruction tree=%d row=%d",moves[j].tree,r);blocked++;
   }
  });
  if(!grounded){logline("LONDON TREES unsupported tree=%d",moves[j].tree);blocked++;}
 }
 logline("LONDON TREES surveyed=%d moved=%d proxies=%d roads=%d pathsOrPonds=%d blocked=%d",trees,current,current*stride,overlaps,paths,blocked);
}
}
