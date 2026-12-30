// Doors in Studio buildings. The pack holds each door twice, shut and open,
// and only one of the two is ever present. So walking, light, shadows, fire
// and damage treat a door like any other blocks, wherever it stands.
namespace Doors {
struct Pair {int shut,open;};
struct Door {
 V hinge;float swing; // quarter turns from shut to open
 int first,count,shut,owner;
 V mid,half;          // the leaf itself, when shut
 bool now;            // shut at this moment
 int began;
};
static Door* all;static Pair* pairs;static int n,nPairs;
// Doors stand in the order of their buildings, so thirty-two in a row are
// close together and can be passed over as one.
struct Cluster {V mid;float reach;int first,end;};static Cluster* clusters;static int nClusters;
template<class F>static void near(V eye,float far,F fn){
 for(int c=0;c<nClusters;c++){const auto& g=clusters[c];V d=g.mid-eye;float r=g.reach+far;if(dot(d,d)<r*r)for(int i=g.first;i<g.end;i++)fn(i);}
}
static B* veil;static int veilFirst,veilN; // 1 still swinging, 2 part of a door
// The last few moves. Light and shadow refresh only around these.
constexpr int MOVES=16;
static V moves[MOVES];static int moveN;
static void stir(V p){moves[moveN++%MOVES]=p;}
static bool stirred(int since,V p,V reach){
 if(moveN-since>MOVES)return true;
 for(int i=since;i<moveN;i++){V v=moves[i%MOVES]-p;if(ab(v.x)<reach.x&&ab(v.y)<reach.y&&ab(v.z)<reach.z)return true;}
 return false;
}
constexpr int BUSY=32;
static int busy[BUSY],nBusy;
static int duration(const Door& d){return ab(d.swing)>1.5f?33:23;}
// Hidden while its leaf is still swinging. It is solid already.
inline bool veiled(int row){return nBusy&&row>=veilFirst&&row-veilFirst<veilN&&veil[row-veilFirst]&1;}
// Close by, doors are drawn apart from the scenery, so moving one never
// rebuilds the detail of a whole block of houses.
inline bool closedLeaf(int row){return n&&row>=veilFirst&&row-veilFirst<veilN&&(veil[row-veilFirst]&4);}
inline bool owns(int row){return n&&row>=veilFirst&&row-veilFirst<veilN&&veil[row-veilFirst]&2;}
static int row(const Door& d,int k,bool shut){const Pair& p=pairs[d.first+k];return shut?p.shut:p.open;}
static void adopt(int doors,int leaves,int first,int rows){
 n=doors;nPairs=leaves;all=make<Door>(n+1);pairs=make<Pair>(nPairs+1);
 veilFirst=first;veilN=rows;veil=make<B>(rows);
}
static void finish(){
 for(int i=0;i<n;i++){
  Door& d=all[i];if(d.first<0||d.count<1||d.first+d.count>nPairs||!(ab(d.swing)>.5f&&ab(d.swing)<2.5f))fail("Studio door entry");
  float best=0;
  for(int k=0;k<d.count;k++){
   const Box& b=boxes[row(d,k,true)];float v=b.s.x*b.s.y*b.s.z;
   if(v>best){best=v;d.mid=b.p;d.half=b.s*.5f;}
  }
 }
 if(clusters)dealloc(clusters);clusters=make<Cluster>(n/4+n/32+2);nClusters=0;
 for(int i=0;i<n;){
  V lo=all[i].mid,hi=lo;int e=i+1;
  for(;e<n&&e-i<32;e++){const V m=all[e].mid,a={mn(lo.x,m.x),mn(lo.y,m.y),mn(lo.z,m.z)},b={mx(hi.x,m.x),mx(hi.y,m.y),mx(hi.z,m.z)};if(e-i>=4&&len(b-a)>45)break;lo=a;hi=b;}
  auto& g=clusters[nClusters++];g.mid=(lo+hi)*.5f;g.reach=len(hi-lo)*.5f+3;g.first=i;g.end=e;i=e;
 }
}
static void load(H f,int first,int rows){
 U head[3];if(!get(f,head,12)||head[0]!=0x524f4f44u||head[1]>20000||head[2]>400000)fail("Studio doors");
 adopt(int(head[1]),int(head[2]),first,rows);
 for(int i=0;i<n;i++)if(!get(f,all+i,32))fail("Studio door table");
 if(!get(f,pairs,nPairs*sizeof(Pair)))fail("Studio door rows");
 for(int i=0;i<nPairs;i++){
  auto& p=pairs[i];if(U(p.shut)>=U(rows)||U(p.open)>=U(rows))fail("Studio door row");
  p.shut+=first;p.open+=first;
 }
 finish();
}
static void reset(){
 if(!n)return;
 nBusy=0;moveN+=MOVES+1;for(int i=0;i<nPairs;i++){veil[pairs[i].shut-veilFirst]=6;veil[pairs[i].open-veilFirst]=2;}
 for(int i=0;i<n;i++){
  Door& d=all[i];d.now=d.shut;d.began=-10000;
  for(int k=0;k<d.count;k++)removed[row(d,k,!d.now)]=1;
 }
}
static V turned(const Door& d,V p,float a){
 float c=cosf(a),s=sinf(a),x=p.x-d.hinge.x,z=p.z-d.hinge.z;
 return {d.hinge.x+x*c+z*s,p.y,d.hinge.z-x*s+z*c};
}
// A door with any part of its leaf missing has come off its hinges.
static bool broken(const Door& d){
 for(int k=0;k<d.count;k++)if(removed[row(d,k,d.now)])return true;
 return false;
}
static void settle(int slot){
 const Door& d=all[busy[slot]];
 for(int k=0;k<d.count;k++)veil[row(d,k,d.now)-veilFirst]&=6;
 busy[slot]=busy[--nBusy];
}
template<class F>static void draw(int tick,F detailed){
 near(camera.eye,180,[&](int i){
  const Door& d=all[i];V to=d.mid-camera.eye;if(dot(to,to)>180.f*180.f)return;
  for(int k=0;k<d.count;k++){
   int r=row(d,k,d.now);if(removed[r]||veil[r-veilFirst]&1||!detailed(r))continue;
   const Box& b=boxes[r];emit({b.p,b.s*.5f,facadeInk(b),b.flags,0,0});
  }
 });
 for(int i=0;i<nBusy;i++){
  const Door& d=all[busy[i]];
  float t=clamp(float(tick-d.began)/duration(d),0,1);t=t*t*(3-2*t);
  float a=d.swing*1.5707963f*(d.now?1-t:t);
  for(int k=0;k<d.count;k++){
   if(removed[row(d,k,d.now)])continue;
   const Box& b=boxes[row(d,k,true)];
   emit({turned(d,b.p,a),b.s*.5f,facadeInk(b),b.flags,a,0});
  }
 }
}
}
