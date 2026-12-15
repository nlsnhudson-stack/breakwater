// Inside HighStreet, after Outskirts and LondonVillages. All extra road
// furniture is append-only. Never renumber the source map or the routes.
namespace Junctions {
struct View {const char* name;V eye,aim;};
static View views[12];static int viewCount;
constexpr int width=8000;
static B *ground,*keep;
static int key(float x,float z){
 int u=fl(x)+4000,v=fl(z)+4000;
 return unsigned(u)<width&&unsigned(v)<width?u+width*v:0;
}
static bool reserved(float x,float z){
 return keep&&keep[key(x,z)>>3]&(1<<(key(x,z)&7));
}
static void reserve(V p,int span){
 for(int z=-span;z<=span;z++)for(int x=-span;x<=span;x++){
  int i=key(p.x+x,p.z+z);keep[i>>3]|=1<<(i&7);
 }
}
enum {Road=1,Pave=2,Occupied=4,Zebra=8,Fixed=16,Axis=32,Side=64,Join=128};
static int at(V p){return ground[key(p.x,p.z)];}
static bool clear(V p,float w){
 for(int z=fl(p.z-w);z<=fl(p.z+w);z++)for(int x=fl(p.x-w);x<=fl(p.x+w);x++)
  if(ground[key(x,z)]&Occupied)return false;
 return true;
}
static void surveyMap(const Box& b,V h){
 bool streetRow=(b.flags&1024)!=0;
 bool tar=!b.group&&(b.flags&255)==2&&b.rgb==0x454e57&&b.s.y>.03f;
 bool pavement=streetRow&&(b.rgb==0xbdb7a9||b.rgb==0xd2cbbb||b.rgb==0xafa99a||b.rgb==0xbdb7aa);
 bool zebra=streetRow&&(b.rgb==0x3b424a||b.rgb==0xd6a366||b.rgb==0xffaf28);
 V p=b.p;
 int tag=p.y+h.y>.368f?Occupied:tar?Road:pavement?Pave:zebra?Zebra:0;
 if(!tag||h.x>240||h.z>240)return;
 float k=(int(b.flags)>>16)/4096.f;
 bool along=k?k<2:b.s.x<b.s.z;
 float alongW=along?b.s.x:b.s.z,across=along?b.s.z:b.s.x;
 int l=fl(p.x-h.x),r=fl(p.x+h.x),t=fl(p.z-h.z),bot=fl(p.z+h.z);
 for(int z=t;z<=bot;z++)for(int x=l;x<=r;x++){
  float u=x+.5f-p.x,v=z+.5f-p.z;
  if(k>=2)u-=(k-4)*v;else v-=k*u;
  B& c=ground[key(x,z)];
  if(tag==Road){
   if(ab(u)>b.s.x*.5f+.09f||ab(v)>b.s.z*.5f+.09f)continue;
   if(across>=5&&alongW<21&&ab(along?v:u)<1.12f)c|=along?Axis:Side;
  }
  c|=tag;
 }
}
static int nodes,protectedCrossings,repairs,minor,stops;
static void network(){
 // Only join intersecting ground-level road axes with three or more
 // continuing arms. This excludes bridges, bends and short parking bays.
 for(int z=-3570;z<3570;z++)for(int x=-3960;x<3960;x++){
  int i=key(x,z);
  if(!(ground[i]&(Axis|Side))||ground[i]&Join)continue;
  // T junctions often stop the branch at the edge of the main road.
  // Check both sides of its centreline before classifying an open end.
  if((ground[i]&(Axis|Side))!=(Axis|Side)){
   int step=ground[i]&Axis?width:1,need=ground[i]&Axis?Side:Axis;
   bool branch=false;
   for(int j=1;j<=8;j++)if((ground[i-step*j]|ground[i+step*j])&need){branch=true;break;}
   if(!branch)continue;
  }
  V p={x+.5f,0,z+.5f};
  int arms=0;V arm[4]={};
  for(int t=0;t<4;t++){
   F f=F{p,1,0,0,0}.sub(0,0,0,t);
   for(int j=0;j<=24;j++){
    V d=f.at((j&1?-1:1)*float((j+1)/2),0,13)-p;
    if(!(at(p+d)&(t&1?Axis:Side))||!(at(p+d*.62f)&Road))continue;
    arm[t]=norm(d);arms++;break;
   }
  }
  if(arms<3)continue;
  for(int a=-7;a<=7;a++)for(int b=-7;b<=7;b++)ground[i+width*a+b]|=Join;
  if(reserved(p.x,p.z))continue;
  if(length+250>=londonCapacity)return;
  nodes++;reserve(p,17);
  bool marked=false;
  for(int a=-21;a<=21;a++)for(int b=-21;b<=21;b++)if(ground[i+width*a+b]&Zebra)marked=true;
  // A live footway over asphalt must not remain a concrete bar across
  // a junction. Restore the affected central cells, leaving all adjacent
  // furniture, crossing paint and traffic islands intact.
  bool repaired=false;
  for(int a=-9;a<=9;a++)for(int b=-9;b<=9;b++){
   int k=i+width*a+b;
   if((ground[k]&(Road|Pave|Occupied|Fixed|Zebra))!=(Road|Pave))continue;
   bool across=false;
   for(int j=-3;j<=3;j++)if((ground[k+j]&Side)||(ground[k+j*width]&Axis))across=true;
   if(!across)continue;
   if(!(ground[k-1]&ground[k+1]&ground[k-width]&ground[k+width]&Road))continue;
   F tile={p,1,0,0,0};
   tile.b(b,.137f,-a,1,.202f,1,0x454e57,2);ground[k]|=Fixed;repaired=true;
  }
  repairs+=repaired;
  if(marked)protectedCrossings++;
  for(int t=0;t<4;t++){
   if(!dot(arm[t],arm[t]))continue;
   V d=arm[t],s={-d.z,0,d.x},q=p+d*13;
   if(ab(d.x*d.z)>.21f||!(at(q)&Road))continue;
   int left=0,right=0;
   while(left<12&&(at(q-s*(left+1))&Road))left++;
   while(right<12&&(at(q+s*(right+1))&Road))right++;
   if(left<2||right<2||left+right>18||ab(left-right)>5)continue;
   q+=s*((right-left)*.5f);
   F f=F{q,1,0,0,0}.sub(0,0,0,t);
   int n=left+right;
   bool safe=true;
   for(int k=2-n;k<=n-2;k++)for(int j=-1;j<=1;j++)
    if((at(f.at(.5f*k,0,j))&(Road|Occupied|Zebra|Fixed|Pave))!=Road)safe=false;
   if(!safe)continue;
   bool foot=true;
   for(int j=-1;j<=1;j+=2){
    V v=f.at((n*.5f+1.3f)*j,0,0);
    if(!(at(v)&Pave)||!clear(v,1.5f))foot=false;
   }
   if(foot&&!marked){
    for(int j=0;j<n;j++)f.b(j-(n-1)*.5f,.202f,0,.486f,.025f,2.7f,chalk,lit);
    for(int j=-1;j<=1;j+=2){
     f.b(j*(n*.5f+.74f),.18f,0,1.25f,.152f,2.73f,0xd8b780);
     for(int k=-8;k<=8;k++)f.b(j*(n*.5f+.74f),.332f,k*.155f,.92f,.008f,.044f,0xc4a470);
    }
    minor++;
    if(minor==1)views[viewCount++]={"minor",f.at(4,5,9),f.at(0,.5f,-2)};
    break;
   }
   if((arms==3&&!dot(arm[(t+2)%4],arm[(t+2)%4]))||(!marked&&!(t&1))){
    for(int j=0;j<2;j++)for(int k=0;k<n/2;k++)f.b(k+.47f,.202f,j*.31f,.614f,.025f,.119f,chalk,lit);
    stops++;
   }
  }
 }
}

// Meet the original, often sheared, carriageway. Survey its real edges
// along the entrance rather than its axis-aligned bounding rectangle.
struct Junction {
 F f;bool drive;int route;
 float edge[25],farEdge,nearEdge;
 B blocked[2][25];
 void init(F g,bool motor,int lane){
  f=g;drive=motor;route=lane;nearEdge=-100;farEdge=0;
  for(float& z:edge)z=-100;
 }
 void survey(const Box& b,V h){
  V v=b.p-f.o;
  float x=v.x*f.dx+v.z*f.dz,z=v.x*f.dz-v.z*f.dx;
  float w=f.dx?h.x:h.z,d=f.dx?h.z:h.x;
  if(ab(x)>w+6||z-d>13||z+d< -34)return;
  if(!b.group&&(b.flags&255)==2&&b.s.y>.03f&&b.p.y+h.y>.12f&&b.p.y+h.y<.29f){
   float shear=(int(b.flags)>>16)/4096.f;
   for(int j=-12;j<=12;j++){
    if(ab(x-.25f*j)>w)continue;
    for(float k=mn(5,z+d);k>=mx(-32,z-d);k-=.079f){
     V p=f.at(.25f*j,0,k)-b.p;
     if(shear>=2)p.x-=(shear-4)*p.z;else p.z-=shear*p.x;
     if(ab(p.x)>.5f*b.s.x||ab(p.z)>.5f*b.s.z)continue;
     edge[12+j]=mx(edge[12+j],k);
     if(!j){farEdge=mn(farEdge,k);nearEdge=mx(nearEdge,k);}
    }
   }
  }else if(b.p.y+h.y>.365f&&b.p.y-h.y<4.25f){
   for(int s=0;s<2;s++)if(ab(x-(s?3.16f:-3.16f))<w+.46f)
    for(int j=0;j<=24;j++)if(ab(z-j*.5f)<d+.45f)blocked[s][j]=1;
  }
 }
};
constexpr int junctionCount=LondonVillages::count+Outskirts::count;
static Junction mouths[junctionCount];
struct Light {V base;float yaw;U id,leg;};
static Light lights[24];
static int lightCount,junctions,walks;
static void postLamp(F p,int id,int leg){
 if(!clear(p.o,.32f))return;
 if(id&&lightCount>=24)fail("London light heads");
 p.b(0,-.32f,0,.232f,.32f,.232f,iron,metal);
 p.b(0,0,0,.137f,3.37f,.137f,iron,metal);
 p.b(0,0,0,.232f,.48f,.232f,iron,metal);
 if(!id){
  for(int i=0;i<8;i++)p.b(0,.48f+.325f*i,0,.146f,.325f,.146f,i&1?iron:chalk,metal);
  p.b(0,3.074f,0,.277f,.081f,.277f,iron,metal);
  p.b(0,3.155f,0,.35f,.295f,.35f,0xffae21,lamp);
  p.b(0,3.45f,0,.24f,.057f,.24f,0xffb121,lamp);
  return;
 }
 p.b(0,2.196f,.075f,.624f,1.437f,.157f,cream,metal);
 p.b(0,2.254f,.169f,.521f,1.328f,.195f,ink,metal);
 for(int j=0;j<3;j++){
  float y=3.32f-.41f*j;
  p.b(0,y-.151f,.279f,.305f,.302f,.064f,j==0?0x501f19:j==1?0x604122:0x13412f,metal);
  p.b(0,y+.148f,.363f,.335f,.042f,.237f,iron,metal);
 }
 p.b(0,.996f,0,.21f,.329f,.236f,0xe2a734,metal);
 p.b(0,1.057f,.125f,.15f,.212f,.031f,iron,metal);
 lights[lightCount++]={p.o,atan2f(float(p.dz),float(-p.dx)),U(id),U(leg)};
}
static void tactile(F a,U colour){
 a.b(0,0,0,.84f,.028f,2.62f,colour);
 for(int j=-10;j<=10;j++)for(int k=-3;k<=3;k++)
  a.b(k*.114f,.027f,j*.122f,.038f,.009f,.038f,tint(colour,15));
}
static void crossing(Junction& m,int index){
 F f=m.f.item();
 bool busy=m.route>=0;
 int signal=busy?2100+index:0;
 if(m.drive){
  // A raised asphalt table caps the old kerb without cutting the map's
  // stored pavement rows. Follow the angled road in quarter-metre strips.
  float radius=index<LondonVillages::count?2.1f:2.61f;
  float z=4.5f;
  for(int j=8;j<=16;j++){
   if(!m.blocked[0][j+3]&&!m.blocked[1][j+3]){z=.5f*j;break;}
  }
  float end=z+1.72f;
  for(int j=-10;j<=10;j++){
   float x=.25f*j,lip=clamp(m.edge[j+12],-12,3)-.38f;
   float w=.25f;
   f.b(x,.103f,(lip+end)*.5f,w,.239f,end-lip,0x474f56,2);
   for(int k=0;k<3;k++)f.b(x,.084f,lip-.162f-.324f*k,w,.222f-.038f*k,.324f,0x55595a,2);
  }
  for(int k=0;k<6;k++){
   float w=5.25f+(radius*2-5.25f)*(k+1)/6;
   f.b(0,.082f,end+.255f+k*.51f,w,.236f-.027f*k,.51f,0x55595a,2);
  }
  for(int j=-2;j<=2;j++)f.b(j*1.04f,.342f,z,.508f,.009f,2.62f,chalk,lit);
  for(int s=-1;s<=1;s+=2){
   F curb=f.sub(3.16f*s,.342f,z);
   tactile(curb,busy?0xab5347:0xe0c184);
   for(int k=0;k<3;k++)for(int a=-1;a<=1;a+=2)
    curb.b(0,-.16f,a*(1.485f+.35f*k),1.064f,.196f-.011f*k,.35f,stone);
   for(int k=0;k<5;k++)f.b(s*(.27f+k*.51f),.342f,z-1.56f,.287f,.008f,.103f,chalk,lit);
   if(!m.blocked[s>0][int(2*z)+3]){
    F p=curb.sub(0,.025f,1.5f,s==1?0:2);
    postLamp(p,signal,1);
   }
  }
  if(busy)for(int s=-1;s<=1;s+=2){
   for(int j=0;j<8;j++){
    float x=s*(4.1f+j*.48f);
    float e=m.edge[s*12+12]+(ab(x)-3)*(m.edge[s*12+12]-m.edge[s*9+12])/.75f;
    F head=f.sub(x,.28f,e+1.52f,s<0?3:1);
    if(!clear(head.o,.38f)||(at(head.o)&Road))continue;
    postLamp(head,signal,0);break;
   }
  }
  junctions++;
 }else{
  // The pedestrian courts meet the opposite footway. Carry each stripe
  // along the principal road's actual local shear, even at skew crossings.
  float slopeZ=clamp((m.edge[16]-m.edge[8])*.5f,-1.45f,1.45f);
  float a=m.nearEdge,b=m.farEdge;
  if(a-b<5||a-b>31)return;
  int n=int((a-b-.82f)/1.08f);
  float step=(a-b-.82f)/n;
  U shear=U(int((f.dx?-slopeZ:4.f-slopeZ)*4096.f))<<16;
  for(int j=0;j<n;j++)f.b(0,.212f,a-.41f-(j+.5f)*step,2.74f,.023f,step*.49f,chalk,lit|shear);
  for(int s=-1;s<=1;s+=2){
   float z=s>0?a:b;
   for(int j=-5;j<=5;j++){
    float x=.25f*j;
    f.b(x,.153f,z+s*.54f+slopeZ*x,.25f,.183f,1.08f,busy?0xb35b48:0xdac098);
    for(int k=0;k<5;k++)f.b(x,.336f,z+s*(.12f+.19f*k)+slopeZ*x,.054f,.009f,.054f,stone);
   }
   F post=f.sub(1.83f*s,.305f,z+s*.92f+slopeZ*1.83f*s,s>0?1:3);
   postLamp(post,signal,0);
  }
  walks++;
 }
}

// Same positions, phases and stop-line format as the authored junctions.
// Only the approach controls change. The cyclic route, vehicle order,
// seeds, parked IDs and per-route bus bay tails remain stable.
template<class Lane,class Line,class Signal,class Route,class Point>
static void connect(Lane* lanes,U laneCount,Line*& lines,U& lineCount,Signal*& signals,U& signalCount,
                    const Route* routes,const Point* frames,U frameCount=2000000){
 if(!lightCount)return;
 if(lightCount>24||signalCount+lightCount>50000||lineCount+24>50000)fail("London signal capacity");
 auto heads=make<Signal>(signalCount+lightCount);
 memcpy(heads,signals,sizeof(Signal)*signalCount);
 for(int j=0;j<lightCount;j++){
  auto& p=lights[j];
  heads[signalCount++]={p.base,p.yaw,p.id,p.leg,0,0};
 }
 dealloc(signals);signals=heads;
 auto next=make<Line>(lineCount+24);
 U cur=0,added=0;
 for(U r=0;r<laneCount;r++){
  auto& lane=lanes[r];U offset=lane.lines;
  if(Q(offset)+lane.nLights+lane.nBays>lineCount||Q(cur)+lane.nLights+lane.nBays>lineCount+24)fail("London stop bounds");
  lane.lines=cur;
  for(U k=0;k<lane.nLights;k++)next[cur++]=lines[offset+k];
  U bays=offset+lane.nLights;
  for(int i=0;i<junctionCount;i++)if(mouths[i].route==int(r)){
   auto& m=mouths[i];auto& route=routes[r];
   if(!route.count||route.duration<=0||Q(route.first)+route.count>frameCount)continue;
   auto points=frames+route.first;
   for(int side=-1;side<=1;side+=2){
    float nearest=18,atLine=-1;
    for(U k=0;k<route.count;k++){
     V p=points[k].pos-m.f.o,d=points[(k+1)%route.count].pos-points[k].pos;
     if((m.f.dx*d.x+m.f.dz*d.z)*side<=0||dot(d,d)<.001f)continue;
     float t=clamp(-dot(p,d)/dot(d,d),0,1);
     float dist=len(p+d*t);
     if(dist>=nearest)continue;
     nearest=dist;
     atLine=(k+t)*route.duration/route.count-(m.drive?7.2f:3.55f);
     if(atLine<0)atLine+=route.duration;
    }
    if(atLine<0||atLine>=route.duration)continue;
    bool adjacent=false;
    for(U j=lane.lines;j<cur;j++){
     float gap=ab(next[j].at-atLine);
     if(mn(gap,route.duration-gap)<22)adjacent=true;
    }
    if(adjacent)continue;
    if(cur+lane.nBays>=lineCount+24||added>=24)fail("London stop count");
    U pos=cur++;
    while(pos>lane.lines&&next[pos-1].at>atLine){next[pos]=next[pos-1];pos--;}
    next[pos]={atLine,U(2100+i),0};lane.nLights++;added++;
   }
  }
  for(U k=0;k<lane.nBays;k++)next[cur++]=lines[bays+k];
 }
 if(cur!=lineCount+added)fail("London stop layout");
 dealloc(lines);lines=next;lineCount=cur;
 logline("LONDON SIGNALS heads=%d stops=%u",lightCount,added);
}
static void generate(int n){
 int start=length;
 viewCount=lightCount=junctions=walks=nodes=protectedCrossings=repairs=minor=stops=0;
 if(length+245000>=londonCapacity||fixture+junctionCount>=169999)return;
 ground=make<B>(width*width);
 if(keep)dealloc(keep);
 keep=make<B>(width*width/8);
 memset(mouths,0,sizeof mouths);
 using namespace LondonVillages;
 for(int i=0;i<junctionCount;i++){
  bool village=i<LondonVillages::count;
  int j=i-LondonVillages::count;
  // Barnett End and Way, Elder Green, West and Winter Mews connect
  // directly to the fast 12-24 m/s authored traffic loops.
  int lane=i==3||j==9?175:i==18?111:i==19?67:j==32?114:-1;
  mouths[i].init(village?entry(places[i]):Outskirts::entry(Outskirts::streets[j]),
                 !village||places[i].drive,lane);
 }
 for(int r=0;r<n;r++){
  const Box& b=boxes[r];if(b.flags&16384)continue;
  V p=b.p,h=ext(b);
  if(p.y+h.y<.12f||p.y-h.y>4.25f)continue;
  surveyMap(b,h);
  if(ab(p.x)+h.x<1240&&ab(p.z)+h.z<2600)continue;
  if(p.y+h.y<=.365f&&(b.group||(b.flags&255)!=2))continue;
  for(auto& m:mouths)if(ab(p.x-m.f.o.x)<h.x+34&&ab(p.z-m.f.o.z)<h.z+34)m.survey(b,h);
 }
 for(int i=0;i<junctionCount;i++){
  auto& m=mouths[i];int j=i-LondonVillages::count;
  if(j<0){
   bool present=false;
   for(int k=0;k<centres;k++)if(!strcmp(LondonVillages::views[k].name,places[i].name))present=true;
   if(!present){m.route=-1;continue;}
  }
  if(m.nearEdge< -7||(j>=0&&!Outskirts::fronts[j])){m.route=-1;continue;}
  reserve(m.f.o,15);crossing(m,i);
  if(i==0||i==3||i==4||i==6||i==9||i==18||i==19||j==32||j==0){
   F g=m.f;
   views[viewCount++]={j>=0?Outskirts::streets[j].name:places[i].name,g.at(6,7,-9),g.at(0,.3f,3)};
  }
 }
 network();
 int original=0;
 for(int r=0;r<sourceCount;r++){
  const Box& b=boxes[r];
  if(b.rgb!=0x3b424a||b.flags!=1026||b.p.y>.3f)continue;
  reserve(b.p,9);original++;
 }
 logline("LONDON PROTECTED zebra bases=%d",original);
 dealloc(ground);ground=nullptr;
 if(length-start>245000)fail("London junction row budget");
 logline("LONDON JUNCTIONS nodes=%d existing=%d repaired=%d zebra=%d giveway=%d drives=%d walks=%d lights=%d rows=%d",nodes,protectedCrossings,repairs,minor,stops,junctions,walks,lightCount,length-start);
}
}
