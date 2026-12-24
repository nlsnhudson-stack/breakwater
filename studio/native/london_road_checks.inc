// Private road audit. Survey both the visible, sheared source geometry
// and the actual collision datum at identical horizontal coordinates.
namespace LondonRoadQA {
namespace J=HighStreet::Junctions;
struct Sample {
 V p;float asphalt,visual,body,paint;
 int row,wall;
};
static Sample probe(V p){
 Sample s={p,-1,-1,-1,-1,-1,-1};
 // Imported roads shear the long face, but city.query uses the unsheared
 // footprint. Include adjacent rows when looking up the visible surface.
 query({p.x,.94f,p.z},{4.2f,1.1f,4.2f},[&](int row){
  const auto& b=boxes[row];
  if((b.flags&16384)||(b.flags&255)==8||Terrain::ignore(row))return;
  float x=p.x-b.p.x,z=p.z-b.p.z,y=b.p.y+.5f*b.s.y;
  if(y<0||b.p.y-.5f*b.s.y>.66f)return;
  if(ab(x)<=b.s.x*.5f&&ab(z)<=b.s.z*.5f){
   if(y>.65f)s.wall=row;
   else if(y>s.body){s.body=y;s.row=row;}
  }
  float k=float(int(b.flags)>>16)/4096.f;
  if(k>=2)x-=(k-4)*z;else z-=k*x;
  if(ab(x)>b.s.x*.5f||ab(z)>b.s.z*.5f||y>.65f)return;
  if(row<sourceCount&&!b.group&&(b.flags&255)==2&&b.s.y>.03f)
   s.asphalt=mx(s.asphalt,y);
  if((b.flags&255)==7&&b.s.y<.06f)s.paint=mx(s.paint,y);
  s.visual=mx(s.visual,y);
 });
 return s;
}
struct Profile{
 int samples,gaps,blocked,lips,paint,buried;
 float low,high,peak,mismatch,raised;
 V worst,wall;
 int row;
 void add(const Sample& s,float previous){
  samples++;
  if(s.body<.02f)gaps++;
  if(s.wall>=0){
   if(!blocked)wall=s.p;
   blocked++;
  }
  low=mn(low,s.body);high=mx(high,s.body);
  if(s.paint>0){paint++;buried+=s.paint<s.visual-.002f;}
  if(s.asphalt>0)raised=mx(raised,s.visual-s.asphalt);
  mismatch=mx(mismatch,ab(s.visual-s.body));
  if(previous<0)return;
  float step=ab(s.body-previous);
  lips+=step>.045f;
  if(step>peak){peak=step;worst=s.p;row=s.row;}
 }
};
// A road profile can pass while a pedestrian is stranded on the tactile
// slab. Trace sideways as well as forward on the actual visible footways.
// A newly added connector cannot be its own destination.
namespace Walk {
enum {Bare,Grass,Road,Paved,Pad,Sidewalk,Threshold};
struct Tile {float top;int row,wall;B kind,clear,seen,edge;};
static bool blister(U c){
 return c==0xab5347||c==0xe0c184||c==0xb35b48||c==0xdac098||
        c==0xd8b780||c==0xc4a470||c==0xd6a366||c==0xe7b674;
}
static int kind(const Box& b,int r){
 int mat=b.flags&255;
 if(mat==1)return Grass;
 if(mat==2||mat==7)return Road;
 if(mat!=0)return Bare;
 U c=b.rgb;
 if(blister(c))return Pad;
 bool path=c==0xbdb7a9||c==0xbdb7aa||c==0xafa99a||c==0xb9b4a9||
           c==0xb9b1a6||c==0xbcb3a6||c==0xb4ab9e||c==0xb7b1a1||
           c==0xb4a48f||c==0xbdaa8b||c==0xa89479||c==0xbcae98||
           c==0xb9ab98||c==0xc1b5a2||c==0xb8b1a3;
 // Unowned estate footways use the same paving materials as the
 // neighbouring courts. A foundation under an owned house is distinct.
 bool estate=!b.group&&(c==0xb5ad9e||c==0xbab0a3||c==0xb3a596||
          c==0xb5ac9c||c==0xbcb9ae||c==0xb8b4ab||c==0xb3aea2||
          c==0xb8b5ae||c==0xb6b0a8||c==0xb0aaa0||c==0xaaa798||
          c==0xb4ae9f||c==0xb7ad9e);
 if(r<J::priorRows&&(path||estate)&&mn(b.s.x,b.s.z)>.42f)return Sidewalk;
 if(r<J::priorRows&&b.group&&!(b.flags&1024)&&mn(b.s.x,b.s.z)>1.1f&&
    b.s.y>.065f&&(c==0xb7ad9e||c==0xbab0a3||c==0xb3a596))return Threshold;
 // Blisters, local kerb returns, threshold stones and dropped concrete.
 if(path||(b.flags&1024)||c==HighStreet::stone||c==0xd2cbbb||c==0xcfc9b9||c==0xd0c8bb)return Paved;
 return Bare;
}
static bool inspect(int id,int side,V minorPad={},HighStreet::F minorFrame={}){
 bool minor=minorFrame.dx||minorFrame.dz;
 V pad=minor?minorPad:J::landing[id][side];
 auto& m=J::mouths[minor?0:id];
 constexpr float step=.125f;
 constexpr int half=192,width=2*half+1;
 // Some of the older villages have an approach up to 72 metres long.
 int forward=half;
 if(!minor&&id<HighStreet::LondonVillages::count&&m.drive)
  forward=int(mx(half,8.f*(HighStreet::LondonVillages::places[id].approach+8)));
 int depth=half+1+forward,n=width*depth,start=half*(width+1);
 Tile* map=make<Tile>(n);
 memset(map,0,sizeof(Tile)*n);
 int* queue=make<int>(n);
 auto f=minor?minorFrame:m.f;f.o={pad.x,0,pad.z};
 auto point=[&](int k){return f.at((k%width-half)*step,map[k].top,(k/width-half)*step);};
 float span=(depth-1)*step*.5f;
 query(f.at(0,1.09f,span-half*step),{(f.dx?half*step:span)+4,1.14f,(f.dx?span:half*step)+4},[&](int r){
  const Box& b=boxes[r];
  if((b.flags&16384)||(b.flags&255)==8||Terrain::ignore(r))return;
  float top=b.p.y+.5f*b.s.y,base=b.p.y-.5f*b.s.y;
  if(top<-.01f||base>2.06f)return;
  bool wall=top>.38f;
  V h=ext(b),v=b.p-f.o;
  float x=f.dx*v.x+f.dz*v.z,z=f.dz*v.x-f.dx*v.z;
  float w=(f.dx?h.x:h.z)+soleWidth,d=(f.dx?h.z:h.x)+soleWidth;
  int left=fl(mx(0,half+(x-w)*8)),right=fl(mn(width-1,half+(x+w)*8));
  int first=fl(mx(0,half+(z-d)*8)),last=fl(mn(depth-1,half+(z+d)*8));
  int type=kind(b,r);float shear=float(int(b.flags)>>16)/4096.f;
  for(int j=first;j<=last;j++)for(int i=left;i<=right;i++){
   float a=(i-half)*step-x,c=(j-half)*step-z;
   float u=f.dx*a+f.dz*c,t=f.dz*a-f.dx*c;
   Tile& tile=map[j*width+i];
   if(wall){
    // Same sole-vs-post test as the player, not the entire furniture cell.
    if(ab(u)<.5f*b.s.x+soleWidth&&ab(t)<.5f*b.s.z+soleWidth&&
       (!tile.wall||base<boxes[tile.wall-1].p.y-.5f*boxes[tile.wall-1].s.y))tile.wall=r+1;
    continue;
   }
   if(shear>=2)u-=(shear-4)*t;else t-=shear*u;
   // At the edge of London adjacent float centres rounded independently
   // can leave a fraction of a millimetre at an exact slab boundary.
   if(ab(u)>.5f*b.s.x+.0004f||ab(t)>.5f*b.s.z+.0004f||top<tile.top)continue;
   if(type==Paved&&tile.kind==Pad&&top-tile.top<.015f)continue;
   tile.top=top;tile.kind=B(type);tile.row=r;
  }
 });
 // Require the full width of the player's feet on supported ground.
 // Four-neighbour traversal cannot jump across the corner of a barrier.
 for(int j=2;j<depth-2;j++)for(int i=2;i<width-2;i++){
  int k=j*width+i;
  if(map[k].wall)continue;
  bool good=true;
  for(int z=-2;z<=2&&good;z++)for(int x=-2;x<=2;x++)
   if(map[k+z*width+x].kind<Paved){
    map[k].edge=map[k+z*width+x].kind;good=false;break;
   }
  map[k].clear=good;
 }
 int begin=0,end=0,seed=-1,reach=0,goal=-1,nearest=-1,best=10000;
 int edge[4]={-1,1,-width,width},border[4]={};
 for(int z=-5;z<=5;z++)for(int x=-5;x<=5;x++){
  int k=start+z*width+x;
  if(map[k].kind!=Pad||!map[k].clear||x*x+z*z>=best)continue;
  seed=k;best=x*x+z*z;
 }
 if(seed>=0){queue[end++]=seed;map[seed].seen=1;}
 while(begin<end){
  int k=queue[begin++],x=k%width-half,z=k/width-half,d2=x*x+z*z;
  if(d2>reach)reach=d2;
  if(goal<0&&((d2>=32*32&&map[k].kind==Sidewalk)||
              (d2>=12*12&&map[k].kind==Threshold)))goal=k;
  for(int delta:edge){
   int q=k+delta;
   if(map[q].seen)continue;
   if(!map[q].clear||ab(map[k].top-map[q].top)>.18f){
    border[map[q].wall?3:map[q].edge]++;
    continue;
   }
   map[q].seen=1;queue[end++]=q;
  }
 }
 if(goal<0){
  int blockers[16],hits=0;
  for(int i=0;i<end&&hits<16;i++)for(int delta:edge){
   int row=map[queue[i]+delta].wall-1;if(row<0||hits>=16)continue;
   bool known=false;
   for(int j=0;j<hits;j++)if(blockers[j]==row)known=true;
   if(known)continue;
   blockers[hits++]=row;
   const auto& b=boxes[row];V v=b.p-(minor?minorFrame.o:m.f.o);
   logline("LONDON WALK blocker id=%d side=%d row=%d col=%06x owner=%u at=%.3f/%.3f local=%.3f/%.3f size=%.3f/%.3f height=%.3f..%.3f",
    id,side?1:-1,row,b.rgb,b.group,b.p.x,b.p.z,v.x*f.dx+v.z*f.dz,v.x*f.dz-v.z*f.dx,
    f.dx?b.s.x:b.s.z,f.dx?b.s.z:b.s.x,b.p.y-.5f*b.s.y,b.p.y+.5f*b.s.y);
  }
  best=n;
  for(int k=0;k<n;k++)if(map[k].clear&&!map[k].seen&&map[k].kind>=Sidewalk){
   int x=k%width-half,z=k/width-half,d2=x*x+z*z;
   if(d2<best){best=d2;nearest=k;}
  }
 }
 V target=point(goal>=0?goal:nearest>=0?nearest:start);
 const char* name=minor?"minor":id<HighStreet::LondonVillages::count?HighStreet::LondonVillages::places[id].name:
                    HighStreet::Outskirts::streets[id-HighStreet::LondonVillages::count].name;
 logline("LONDON WALK %s id=%d side=%d %s pad=%.3f/%.3f seed=%d centre=%d row=%d span=%.2f cells=%d other=%d grass=%d road=%d wall=%d %s=%.3f/%.3f",
  goal>=0?"OK":"STRANDED",id,side?1:-1,name,pad.x,pad.z,seed>=0,map[start].kind,map[start].row,
  __builtin_sqrtf(float(reach))*step,end,border[0],border[1],border[2],border[3],
  goal>=0?(map[goal].kind==Threshold?"door":"path"):nearest>=0?"nearest":"none",target.x,target.z);
 dealloc(queue);dealloc(map);return goal>=0;
}
} // namespace Walk
#include "london_minor_checks.inc"
#include "london_thorn_checks.inc"
static int connectivity(){
 Minor::run();
 int linked=0;
 for(int i=0;i<J::junctionCount;i++)for(int j=0;j<2;j++)linked+=Walk::inspect(i,j);
 logline("LONDON WALK summary junctions=%d pads=%d linked=%d stranded=%d",J::junctionCount,
         2*J::junctionCount,linked,2*J::junctionCount-linked);
 return 2*J::junctionCount-linked;
}
static void run(){
 using BellQA::check;
 check(isTest,"London roads private test");
 if(streetMode)leaveStreet();
 if(split)toggleSplit();
 replay=false;numEdits=0;clearWorld();Menu::open(Menu::NONE);Menu::act(Menu::DAY);
 tick();Phys::blend=1;
 if(opt("--grid-pass")){
  // Each sector covers nine by nine 400m squares. The tiny offset keeps
  // the camera basis nonsingular over a vertical sight line.
  char label[48];
  for(int i=0;i<9;i++)for(int k=0;k<81;k++){
   V p={-5200.f+3600*(i%3)+400*(k%9),0,-5200.f+3600*(i/3)+400*(k/9)};
   sprintf(label,"london-grid-%c%d-%02d",'A'+i/3,1+i%3,1+k);
   Camera c=look(p+V{0,386,-.3f},p);c.tanHalfY=.55f;
   BellQA::frame(c,label);
  }
  logline("LONDON GRID 729 cells 400m");return;
 }
 // This is the original junction-03 camera even if view order changes.
 auto f=HighStreet::LondonVillages::entry(HighStreet::LondonVillages::places[6]);
 BellQA::frame(look(f.at(6,7,-9),f.at(0,.3f,3)),"london-kerb-after");
 BellQA::frame(look(f.at(.71f,1.18f,-5.7f),f.at(.04f,.34f,4.8f)),"london-kerb-low");
 BellQA::frame(look(f.at(-.82f,1.01f,13.55f),f.at(.26f,.28f,5.3f)),"london-kerb-reverse");
 if(opt("--all-crossings")){
  BellQA::frame(look({-1399.40f,1.80f,-597.30f},{-1399.00f,1.50f,-568.00f}),"london-fix-00");
  BellQA::frame(look({-1396.70f,2.20f,-564.30f},{-1390.60f,1.40f,-571.00f}),"london-fix-01");
  BellQA::frame(look({-1413.00f,2.20f,-693.00f},{-1413.20f,3.60f,-715.00f}),"london-fix-02");
  BellQA::frame(look({357.00f,3.40f,3651.00f},{345.00f,4.00f,3661.00f}),"london-fix-03");
  BellQA::frame(look({367.00f,4.10f,3688.00f},{353.00f,2.00f,3702.00f}),"london-fix-04");
  BellQA::frame(look({371.00f,4.30f,3706.00f},{365.00f,2.00f,3730.00f}),"london-fix-05");
  BellQA::frame(look({370.00f,3.80f,3748.00f},{364.00f,2.00f,3721.00f}),"london-fix-06");
  BellQA::frame(look({713.00f,4.70f,2244.00f},{707.00f,5.00f,2264.00f}),"london-fix-07");
  BellQA::frame(look({-60.00f,3.00f,3638.00f},{-63.00f,1.00f,3625.00f}),"london-fix-08");
  BellQA::frame(look({58.00f,3.30f,3640.00f},{67.00f,1.00f,3628.00f}),"london-fix-09");
  BellQA::frame(look({3266.00f,4.00f,-375.00f},{3278.00f,0.45f,-380.00f}),"london-fix-10");
  BellQA::frame(look({3254.00f,4.00f,-376.00f},{3262.00f,0.50f,-371.00f}),"london-fix-11");
  BellQA::frame(look({-2679.00f,5.00f,2062.00f},{-2670.50f,0.20f,2072.00f}),"london-fix-12");
  BellQA::frame(look({222.5f,4.f,-1850.f},{227.f,.55f,-1855.9f}),"london-fix-13");
  BellQA::frame(look({-2929.f,4.f,-1986.f},{-2922.f,.65f,-1991.5f}),"london-fix-14");
  BellQA::frame(look({-2940.f,4.f,-2050.5f},{-2934.f,.65f,-2054.8f}),"london-fix-15");
  BellQA::frame(look({2605,2.7f,3148},{2615,.9f,3156}),"london-fix-16");
  BellQA::frame(look({3903,3,-1891},{3912,1,-1878}),"london-fix-17");
  BellQA::frame(look({-1901,3,-5266},{-1882,.8f,-5253}),"london-fix-18");
  BellQA::frame(look({-399,12,3629},{-410,.26f,3642}),"london-fix-19");
  BellQA::frame(look({-455,10,4528},{-468,.26f,4516}),"london-fix-20");
  BellQA::frame(look({-453,2.5f,4512},{-469,.5f,4516}),"london-fix-21");
  BellQA::frame(look({-2315,3,2772},{-2344,2,2783}),"london-fix-22");
  BellQA::frame(look({2983,5,-3610},{2993,3,-3598}),"london-fix-23");
  BellQA::frame(look({-1060,4,-3386},{-1068.5f,.4f,-3396}),"london-fix-24");
  BellQA::frame(look({-1808,28,1110},{-1820,.17f,1075}),"london-fix-25");
  BellQA::frame(look({-775,7,-1270},{-786,.15f,-1282}),"london-fix-26");
  BellQA::frame(look({-3445,18,-416},{-3452.8f,11.7f,-427}),"london-fix-27");
  BellQA::frame(look({-3450.15f,12.22f,-422.5f},{-3453,11.9f,-424.2f}),"london-fix-28");
  BellQA::frame(look({2756,6.1f,1849},{2747.5f,5.05f,1838.5f}),"london-fix-29");
  BellQA::frame(look({2653,5,-2642},{2646.7f,.4f,-2647.7f}),"london-fix-30");
  BellQA::frame(look({694,15,1788},{674,.24f,1794}),"london-sweep-west");
  BellQA::frame(look({680,16,3669},{661,.24f,3651}),"london-sweep-south");
  BellQA::frame(look({-2239.50f,5.10f,-3128.00f},{-2230.80f,1.00f,-3121.80f}),"london-survey-A1");
  BellQA::frame(look({1752.00f,5.00f,-2243.00f},{1757.00f,2.00f,-2226.00f}),"london-survey-A2");
  BellQA::frame(look({3202.00f,4.90f,-2251.00f},{3217.00f,1.60f,-2269.00f}),"london-survey-A3");
  BellQA::frame(look({-3476.00f,43.00f,-493.00f},{-3415.00f,2.00f,-460.00f}),"london-survey-B1");
  BellQA::frame(look({-1414.30f,4.80f,-563.20f},{-1407.50f,1.20f,-578.60f}),"london-survey-B2");
  BellQA::frame(look({2925.00f,3.20f,-256.20f},{2931.40f,0.75f,-248.97f}),"london-survey-B3");
  BellQA::frame(look({-2672.00f,24.00f,2088.00f},{-2692.00f,0.30f,2072.00f}),"london-survey-C1");
  BellQA::frame(look({1773.00f,14.00f,3162.00f},{1789.00f,1.00f,3182.00f}),"london-survey-C2");
  BellQA::frame(look({2227.00f,7.50f,1957.50f},{2244.00f,1.40f,1957.50f}),"london-survey-C3");
 }
 if(opt("--all-crossings"))for(int i=0;i<J::junctionCount;i++){
  auto& m=J::mouths[i];auto g=m.f;
  char name[64];sprintf(name,"london-approach-%02d",i);
  Camera c=m.drive?look(g.at(7.1f,11.8f,-10.7f),g.at(0,0,6.8f)):
   look(g.at(10.f,16.f,m.nearEdge+5.f),g.at(0,0,(m.farEdge+m.nearEdge)*.5f));
  BellQA::frame(c,name);
  if(i==18||i==28||i==3||i==6){
   V p=(J::landing[i][0]+J::landing[i][1])*.5f;
   sprintf(name,"london-plan-%02d",i);
   BellQA::frame(look(p+V{0,i==18?32.f:19.f,-.2f},p),name);
  }
 }
 int drives=0,walks=0,blocked=0,steps=0,missing=0,paint=0,buried=0,checks=0;
 int severe=0;float biggest=0;
 for(int i=0;i<J::junctionCount;i++){
  auto& m=J::mouths[i];Profile p{};p.low=100;
  if(m.drive)drives++;else walks++;
  float primaryLow=1,primaryHigh=-1;
  // The centreline, both tyre tracks, outer shoulders and zebra paint.
  if(i==20&&!m.drive&&J::thornYard())Thorn::inspect(p,primaryLow,primaryHigh);
  else for(int j=-8;j<=8;j++){
   float x=j*(m.drive?.224f:.125f);
   float edge=m.edge[12+int(x*4)];
   float start=m.drive?clamp(edge-2.4f,-11.f,0):-.46f;
   float stop=m.drive?14.f:m.span()+.46f;
   float last=-1;
   for(int n=0;start+.10f*n<=stop;n++){
    float t=start+.10f*n;
    auto s=probe(m.drive?m.f.at(x,0,t):m.crossAt(x,t));
    if(s.asphalt>0){primaryLow=mn(primaryLow,s.asphalt);primaryHigh=mx(primaryHigh,s.asphalt);}
    p.add(s,last);last=s.body;
   }
  }
  if(!p.samples||primaryHigh<0)missing++;
  blocked+=p.blocked!=0;steps+=p.lips!=0;checks+=p.samples;
  paint+=p.paint;buried+=p.buried;
  biggest=mx(biggest,p.peak);
  bool outlier=p.gaps||p.blocked||p.peak>.045f||p.raised>.06f||p.mismatch>.045f||p.buried;
  logline("LONDON ROAD %s id=%d %s xz=%.2f/%.2f primary=%.3f..%.3f profile=%.3f..%.3f maxStep=%.4f at=%.3f/%.3f row=%d lifts=%.4f shearGap=%.4f wall=%d at=%.2f/%.2f missing=%d paint=%d buried=%d",
   outlier?"OUTLIER":"OK",i,m.drive?"drive":"walk",m.f.o.x,m.f.o.z,primaryLow,primaryHigh,p.low,p.high,
   p.peak,p.worst.x,p.worst.z,p.row,p.raised,p.mismatch,p.blocked,p.wall.x,p.wall.z,p.gaps,p.paint,p.buried);
  if(m.drive&&(p.peak>londonClimb||p.blocked||p.gaps))severe++;
 }
 logline("LONDON ROAD summary mouths=%d drives=%d walks=%d samples=%d blocked=%d lips=%d worst=%.4f missing=%d painted=%d buried=%d severe=%d",
  J::junctionCount,drives,walks,checks,blocked,steps,biggest,missing,paint,buried,severe);
 // Drive the exact reported seam on the production suspension. Isolate
 // static road geometry by leaving unrelated traffic outside the query.
 motorChoice=4;motorReset();
 V from=f.at(0,1.75f,13),dir=norm(f.at(0,0,0)-f.at(0,0,1));
 face(from,from+dir);Actors::nNear=0;
 check(groundUser(from,2)&&len(user.eye-from)<1,"Mill Square drive start");
 V begin=user.eye;user.v=12;
 float up=0,down=0,slowed=0,patch=0;int airborne=0,unloaded=0;
 for(int j=0;j<87;j++){
  float y=user.eye.y,v=user.v;
  travel(1.f/60,0,0,false,false);
  float grip=0,low=100,high=-100;
  for(int k=0;k<4;k++){
   auto& a=wheelState.tyres;
   low=mn(low,a.height[k]);high=mx(high,a.height[k]);grip+=a.grip[k];
  }
  patch=mx(patch,high-low);up=mx(up,user.eye.y-y);down=mx(down,y-user.eye.y);
  slowed=mx(slowed,v-user.v);airborne+=!user.grounded;unloaded+=grip<.001f;
  if(ab(user.eye.y-y)>.045f||v-user.v>.6f)
   logline("LONDON ROAD transition tick=%d xz=%.3f/%.3f dy=%.4f dv=%.4f",j,user.eye.x,user.eye.z,user.eye.y-y,v-user.v);
 }
 float travelMetres=dot(user.eye-begin,dir);
 logline("LONDON ROAD Mill Square m=%.3f up=%.4f down=%.4f axleSpread=%.4f worstDV=%.4f air=%d unloaded=%d",
  travelMetres,up,down,patch,slowed,airborne,unloaded);
 check(drives+walks==58&&checks>50000&&paint>0,"London 58 approaches and paint survey");
 check(travelMetres>14&&slowed<1&&up<.147f&&down<.147f,"Mill Square drive over crossing");
 check(!severe&&!missing&&!blocked&&!steps&&!buried,"London approach road, paint and kerb continuity");
 check(!connectivity(),"London crossings need a continuous footway on each side");
 logline("LONDON ROAD PASS");
}
} // namespace LondonRoadQA
