// Longitudinal London markings. The map contains both sheared two-metre
// slices and longer axial panels. Work in each panel's native shear frame.
// The high bits are part of the shape. Bit 16384 would hide the entire
// row from page construction, so use ordinary shallow asphalt paint.
namespace Markings {
struct View {const char* name;V eye,aim;};
static View views[]={
 {"red-route",{0,15,0},{0,0,1}},{"waiting",{0,15,0},{0,0,1}},
 {"lane-lines",{0,15,0},{0,0,1}},{"bus-stop",{0,15,0},{0,0,1}},
 {"close-markings",{0,15,0},{0,0,1}}
};
static constexpr U redLine=0xd03736,yellow=0xf0c14d,white=0xf1eee0;
enum Use {Centre,Divider,Edge,Single,Double,Red,Bus,Close,Local,Types};
struct Stats {int rows[Types],start,surfaces,held,old;float metres[Types];bool seen[5];};
static Stats stats;
struct Pin {float x,z;};
// Boarding points from assets/data/services.json in native coordinates.
static constexpr Pin stops[]={
{-32.791f,139.650f},{219.383f,189.928f},{470.239f,188.983f},{701.147f,154.014f},{862.047f,170.973f},
{1541.376f,190.562f},{-128.915f,-411.563f},{1293.172f,-298.350f},{1488.096f,-321.671f},{1848.025f,-287.191f},
{1581.916f,-377.873f},{152.068f,-378.060f},{67.167f,-387.288f},{-384.250f,-482.184f},{-734.650f,749.702f},
{592.572f,216.216f},{459.350f,1192.825f},{652.571f,1625.314f},{987.093f,1592.721f},{575.575f,1576.193f},
{448.978f,1103.312f},{564.101f,676.512f},{588.955f,482.444f},{569.650f,59.309f},{1022.667f,622.087f},
{942.919f,387.727f},{207.269f,-166.522f},{-5.669f,-315.311f},{-54.107f,-605.674f},{-1047.002f,9.850f},
{-943.250f,-508.849f},{813.700f,-108.150f},{312.774f,-108.150f},{367.349f,446.305f},{492.787f,469.036f},
{1274.686f,301.773f},{1045.323f,440.024f},{744.650f,-261.222f},{386.881f,307.275f},{824.016f,334.395f},
{172.511f,324.350f},{786.850f,258.218f},{726.602f,436.983f},{1653.964f,224.532f},{1671.621f,138.252f},
{-159.127f,750.582f},{-1116.850f,184.709f},{-1116.850f,84.821f},{-505.390f,-504.580f},{-238.435f,-667.415f},
{1376.953f,-126.850f},{1771.312f,-141.317f},{1996.150f,-261.771f},{1960.792f,-375.557f},{1837.872f,-652.972f},
{1912.778f,-458.671f},{1514.750f,-107.150f},{1074.810f,-279.150f},{274.714f,-471.350f},{606.830f,-445.650f},
{1103.650f,-499.270f},{684.882f,595.706f},{214.516f,703.350f},{1142.064f,363.092f},{69.486f,380.150f},
{-588.028f,-675.006f},{75.652f,-530.150f},{88.759f,577.555f},{101.350f,987.588f},{101.350f,1332.411f},
{101.350f,1416.435f},{101.350f,1581.445f},{80.650f,1101.171f},{80.650f,903.495f},{-3200.661f,960.350f},
{-2395.369f,964.174f},{-266.454f,1021.650f},{-122.671f,1021.650f},{276.820f,1021.650f},{28.175f,1042.350f},
{-2957.549f,1090.350f},{-3123.078f,1112.801f},{-3325.588f,1030.331f},{-1447.256f,1336.494f},{-1142.115f,1490.821f},
{-951.773f,1518.650f},{20.241f,1518.650f},{472.597f,1518.650f},{1433.320f,1414.290f},{770.526f,1507.350f},
{-663.373f,1539.350f},{-1321.993f,1454.520f},
};
// The cell lists contain the original markings, crossing decks and bus
// poles. Query only neighbours of a panel instead of scanning each route.
struct Lookup {
 struct Link {int next,index;};
 static constexpr int span=272;
 int* head;Link* items;int n;
 int cell(float x)const{return int(clamp(fl(x/32)+136,0,span-1));}
 void add(float x,float z,int index){
  int& slot=head[cell(x)+span*cell(z)];
  items[++n]={slot,index};slot=n;
 }
 void survey(){
  head=make<int>(span*span);n=0;
  int capacity=128;
  for(int i=0;i<sourceCount;i++){const auto& b=boxes[i];if(!b.group&&(b.flags&255)==2&&b.s.y<=.063f)capacity++;}
  items=make<Link>(capacity);
  for(int i=0;i<sourceCount;i++){
   const auto& b=boxes[i];
   if(b.group||(b.flags&255)!=2||b.p.y<.06f||b.p.y>.42f||b.s.y>.063f)continue;
   if(b.rgb==0x454e57||b.rgb==0x444b52||b.rgb==0x3f474c)continue;
   add(b.p.x,b.p.z,i);
  }
  for(int i=0;i<int(sizeof(stops)/sizeof(*stops));i++)add(stops[i].x,stops[i].z,-1-i);


 }
 void release(){dealloc(head);dealloc(items);}
};
// Check the actual four corners as well as the sampled centreline.
// A diagonal stripe can just graze a corner of a reserved grid cell.
static bool touches(const Box& b){
 float shear=(int(b.flags)>>16)/4096.f;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
  float x=.5f*i*b.s.x,z=.5f*j*b.s.z;
  if(shear>=2)x+=z*(shear-4);else z+=x*shear;
  if(Junctions::reserved(b.p.x+x,b.p.z+z))return true;
 }
 return false;
}
struct Panel {
 const Lookup* original;
 V p;U shear;bool north;float slope,scale,run,half,top;
 bool init(const Box& b){
  if(b.group||b.rgb!=0x454e57||(b.flags&65535)!=2||ab(b.s.y-.122f)>.001f||
     b.p.z>3350||b.p.z< -3600||ab(b.p.x)>3790||ab(b.p.y-.15f)>.038f)return false;
  p=b.p;shear=b.flags&0xffff0000;
  float s=(int(b.flags)>>16)/4096.f;
  north=s>=2||(!shear&&b.s.x>b.s.z);
  slope=s>=2?s-4:s;
  scale=__builtin_sqrtf(1+slope*slope);
  run=(north?b.s.z:b.s.x)-.035f;
  half=(north?b.s.x:b.s.z)*.5f/scale;
  top=p.y+b.s.y*.5f;
  // Discard flared end fans, islands and patch panels around turns.
  return run>1.03f&&run<=10.05f&&half>=4.46f&&half<11.6f&&ab(half*2-fl(half*2+.5f))<.012f;
 }
 V point(float t,float across)const{
  float v=slope*t+across*scale;
  return {p.x+(north?v:t),top,p.z+(north?t:v)};
 }
 void view(int i,float across)const{
  if(stats.seen[i])return;
  V eye=point(-10/scale,across*.7f),aim=point(7/scale,across*.7f);
  eye.y+=i==3?9.f:6.6f;
  views[i].eye=eye;views[i].aim=aim;stats.seen[i]=true;
 }
 void line(float lo,float hi,float across,float width,U color,Use u)const{
  lo=mx(lo,-run*.5f);hi=mn(hi,run*.5f);
  if(hi-lo<.035f||length>=londonCapacity-1||length-stats.start>=259000)return;
  V q=point(.5f*(lo+hi),across);
  // Check both ends and interior against the live junction reservation.
  int count=2*(1+fl((hi-lo)*scale));
  for(int i=0;i<=count;i++){
   V at=point(lo+(hi-lo)*i/count,across);
   if(Junctions::reserved(at.x,at.z))return;
   for(int s=-1;s<=1;s+=2){
    V edge=point(lo+(hi-lo)*i/count,across+s*(width*.5f+.035f));
    if(Junctions::reserved(edge.x,edge.z))return;
   }
  }
  float w=width*scale,span=hi-lo+.002f;
  F{q,1,0,0,0}.b(0,-.002f,0,north?w:span,.009f,north?span:w,color,shear|2);
  if(touches(out[length-1])){--length;return;}
  for(int j=original->cell(q.z-16);j<=original->cell(q.z+16);j++)
   for(int i=original->cell(q.x-16);i<=original->cell(q.x+16);i++)
    for(int k=original->head[j*Lookup::span+i];k;k=original->items[k].next){
     int r=original->items[k].index;if(r<0)continue;
     const auto& old=boxes[r];V d=q-old.p;
     float s=(int(old.flags)>>16)/4096.f;
     if(s>=2)d.x-=(s-4)*d.z;else d.z-=s*d.x;
     if(ab(d.x)<=old.s.x*.5f+.02f&&ab(d.z)<=old.s.z*.5f+.02f){--length;return;}
    }
  stats.rows[u]++;stats.metres[u]+=(hi-lo)*scale;
  if(u==Red)view(0,across);
  if(u==Double)view(1,across);
  if(u==Divider&&ab(slope)>.28f&&p.z< -300)view(2,0);
  if(u==Bus&&width>.19f&&hi-lo>1)view(3,across);
 }
 void broken(float across,float width,float dash,float repeat,Use u,U colour=white)const{
  // Anchor phase to the road axis so every short diagonal slice shares
  // the cadence of its neighbours, even when the bake reverses order.
  float origin=(north?p.z:p.x)*scale;
  float from=repeat*fl((origin-run*.5f*scale)/repeat)-origin;
  for(float a=from;a<.5f*run*scale;a+=repeat)line(a/scale,(a+dash)/scale,across,width,colour,u);
 }
 void draw(const Lookup& map)const{
  if(Junctions::reserved(p.x,p.z)){stats.held++;return;}
  bool center=false,side[2]={},divider[2]={};float stop[2]={100,100};
  float extent=run*.5f;
  for(int j=map.cell(p.z-25);j<=map.cell(p.z+25);j++)
   for(int i=map.cell(p.x-25);i<=map.cell(p.x+25);i++)
    for(int k=map.head[j*Lookup::span+i];k;k=map.items[k].next){
     int r=map.items[k].index;

     V d=r<0?V{stops[-1-r].x,0,stops[-1-r].z}-p:boxes[r].p-p;
     float along=north?d.z:d.x;
     float across=((north?d.x:d.z)-along*slope)/scale;
     int s=across>0;
     if(r<0){
      if(ab(across)>half+.65f&&ab(across)<half+4.9f&&ab(along)<extent+11)stop[s]=along;
      continue;
     }
     const auto& b=boxes[r];V h=ext(b);
     float pad=north?h.z:h.x;
     if(ab(along)>extent+pad+9||ab(across)>half+5)continue;
     if((b.rgb==0x3b424a||b.rgb==0xf1efe2)&&ab(along)<extent+pad+5){stats.held++;return;}
     if(b.rgb==0xf5ebd4&&ab(across)<.6f){center=true;continue;}
     if(ab(along)>extent+pad+.4f)continue;
     // Project the full old paint footprint on the new transverse axis.
     float spread=((north?h.x:h.z)+ab(slope)*pad)/scale;
     if(ab(across)<spread+.43f)center=true;
     if(ab(ab(across)-half*.5f)<spread+.42f)divider[s]=true;
     if(ab(across)+spread>half-1.46f)side[s]=true;
    }
  for(auto& entry:Outskirts::streets)if(ab(p.x-entry.x)<18&&ab(p.z-entry.z)<18)return;
  for(auto& entry:LondonVillages::places)if(ab(p.x-entry.x)<18&&ab(p.z-entry.z)<18)return;
  stats.surfaces++;
  bool inner=ab(p.x)<1950&&ab(p.z)<1640;
  bool trunk=half>=8.96f||(half>=7.96f&&inner);
  if(!center&&half>=5.99f)broken(0,.114f,2,6,Centre);
  for(int s=0;s<2;s++){
   float sign=s?1.f:-1.f;
   if(trunk&&!divider[s])broken(sign*half*.5f,.108f,2,6,Divider);
   if(side[s]){stats.old++;continue;}
   float edge=sign*(half-.46f);
   if(stop[s]<50&&half>=6.45f&&ab(stop[s])<extent+9/scale){
    // Yellow bus-stop cage aligned to the boarding kerb. Do not
    // introduce a second restriction where the old map has one.
    float t=stop[s],lo=t-9/scale,hi=t+9/scale;
    line(lo,hi,edge,.206f,yellow,Bus);
    for(int j=-6;j<6;j++)line(t+1.5f*j/scale,t+(1.5f*j+.85f)/scale,edge-2.45f*sign,.114f,yellow,Bus);
    for(int j=-1;j<=1;j+=2)line(t+(8.89f*j-.065f)/scale,t+(8.89f*j+.065f)/scale,edge-1.225f*sign,2.45f,yellow,Bus);
    continue;
   }
   if(half<5.48f)continue;
   if(!inner&&half>=9.44f){
    line(-extent,extent,edge,.128f,white,Edge);continue;
   }
   if(!inner&&half<6.96f)continue;
   bool pair=trunk||half>=6.96f;
   U paint=trunk?redLine:yellow;
   Use u=trunk?Red:pair?Double:Single;
   line(-extent,extent,edge,.107f,paint,u);
   if(pair)line(-extent,extent,edge-sign*.208f,.107f,paint,u);
  }
 }
};
// Keep residential roads unlined down the middle. Only mark the kerb
// opposite each real parking bulb, and protect turning heads. Pedestrian
// village courts and their accesses retain their original unpainted paving.
static void local(F f,float x,float y,float from,float to,bool pair,Use type){
 if(to-from<1||length-stats.start>=258990||length>=londonCapacity-2)return;
 for(float z=from;z<to+.49f;z+=.5f){
  V p=f.at(x,y,mn(to,z));
  if(Junctions::reserved(p.x,p.z))return;
 }
 for(int j=0;j<=(pair?1:0);j++){
  f.b(x+(x>0?-1:1)*.184f*j,y-.002f,(from+to)*.5f,.094f,.009f,to-from,yellow,2);
  if(touches(out[length-1])){--length;continue;}
  stats.rows[type]++;stats.metres[type]+=to-from;
 }
 if(!stats.seen[4]&&type==Close){
  stats.seen[4]=true;
  views[4].eye=f.at(0,7.72f,from-8);views[4].aim=f.at(0,.16f,from+5);
 }
}
static void residential(){
 for(int i=0;i<Outskirts::count;i++){
  auto& s=Outskirts::streets[i];if(!Outskirts::fronts[i])continue;
  F f=Outskirts::entry(s);
  int side=i%2?-1:1;
  float last=s.throat;
  for(float z=s.throat+16.6f;z+7<s.end-14;z+=26){
   local(f,-side*2.385f,.136f,mx(12,z-6.64f),z+6.64f,false,Close);
   side=-side;last=z+7.3f;
  }
  for(int k=-1;k<=1;k+=2)local(f,k*2.385f,.136f,mx(last,s.end-17),s.end-10,true,Close);
 }
 for(auto& s:LondonVillages::places){
  if(!s.drive)continue;
  F f=LondonVillages::entry(s);bool issued=false;
  for(int j=0;j<LondonVillages::centres;j++)if(LondonVillages::views[j].name==s.name)issued=true;
  if(!issued)continue;
  if(s.approach>15)for(int k=-1;k<=1;k+=2)local(f,k*1.88f,.163f,12,s.approach,true,Local);
  float end=s.approach+s.depth-14;
  for(int k=-1;k<=1;k+=2)local(f,k*2.22f,.162f,end-7,end,true,Local);
 }
}
static void generate(int count){
 stats={};stats.start=length;
 if(count<sourceCount||length+2048>=londonCapacity)return;
 Lookup map={};map.survey();
 for(int i=0;i<sourceCount;i++){
  Panel p;p.original=&map;
  if(p.init(boxes[i]))p.draw(map);
 }
 map.release();
 residential();
 logline("LONDON MARKINGS rows=%d surveyed=%d held=%d original_edges=%d centre=%d lane=%d white_edge=%d single_yellow=%d double_yellow=%d red=%d bus=%d closes=%d village=%d",
  length-stats.start,stats.surfaces,stats.held,stats.old,stats.rows[Centre],stats.rows[Divider],stats.rows[Edge],
  stats.rows[Single],stats.rows[Double],stats.rows[Red],stats.rows[Bus],stats.rows[Close],stats.rows[Local]);
}
}
