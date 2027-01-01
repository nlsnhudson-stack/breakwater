// Police cars, ambulances and fire engines on a call. Each is an ordinary
// vehicle borrowed from the far end of the map: it takes the shortest way,
// goes through red lights, pulls out round whatever moves over for it, and
// stands across the road when it gets there. Afterwards it is traffic again.
// What it is there for is in emergency.inc.
enum Stage:B {OffDuty,Driving,Turning,Standing,Homeward};
struct Unit {int flow,scene,side,lane;float stop,out,yaw,offset;B design,was,stage,big;U paint,since,still;V from,to,dirFrom,dirTo;int crew,aboard;bool loaded,back,narrow;float room;B trips;};
static Unit units[12];
struct Cordon {V p,f;float w;int scene;};static Cordon cordons[8];static int cordonN; // where the road is taped off
constexpr int callsMost=2;
static float* roadLeft[callsMost][2];static B* shutLane;static int *comesFrom,*nextFrom,*fromLane;
static Unit* unitOf(int f){for(auto& u:units)if(u.stage&&u.flow==f)return &u;return nullptr;}
static Unit* unitIn(int slot){return role[slot]<=Moving&&!Rail::mine(role[slot])?unitOf(Moving-role[slot]):nullptr;}
static bool called(const Unit* u){return u&&u->stage==Driving;}
// Metres from the end of every lane to the one it happened on.
static void measure(float* left,int goal){
 const int n=int(World::head.lanes);
 if(!comesFrom){comesFrom=make<int>(n);nextFrom=make<int>(n*3);fromLane=make<int>(n*3);for(int i=0;i<n;i++)comesFrom[i]=-1;int m=0;
  for(int i=0;i<n;i++)for(int v:World::lanes[i].next)if(v>=0&&v<n){fromLane[m]=i;nextFrom[m]=comesFrom[v];comesFrom[v]=m++;}}
 static int* line;static B* waiting;if(!line){line=make<int>(n);waiting=make<B>(n);}memset(waiting,0,n);
 for(int i=0;i<n;i++)left[i]=1e9f;left[goal]=0;int head=0,many=1;line[0]=goal;
 while(many){const int i=line[head];head=(head+1)%n;--many;waiting[i]=0;const float d=left[i]+(i==goal?0:World::lanes[i].length)+(World::lanes[i].speed<5?500:0); // turning circles are for others
  for(int k=comesFrom[i];k>=0;k=nextFrom[k]){const int j=fromLane[k];if(j==goal||d>=left[j]-.01f)continue;left[j]=d;if(!waiting[j]){waiting[j]=1;line[(head+many++)%n]=j;}}}
}
static bool shutOff(int lane),anyShut();
static bool leadsIn(int lane,U pick){const int a=follow(lane,pick);if(a<0)return false;if(shutOff(a))return true;const int b=World::lanes[a].junction>=0?follow(a,0):-1;return b>=0&&shutOff(b);}
// Which way at the end of the lane somebody has just come to.
static U turning(int f,int lane,U pick){
 if(auto* u=unitOf(f);called(u)&&roadLeft[u->scene][u->side]){
  const float* left=roadLeft[u->scene][u->side];int n=0;float best=1e9f;for(int v:World::lanes[lane].next)if(v>=0){const float d=v==u->lane?0:left[v]+World::lanes[v].length;if(d<best){best=d;pick=U(n);}++n;}return pick;}
 pick=quieter(lane,ringWay(lane,pick,HighStreet::hash(U(f)*31u+U(lane)*977u+U(simTick))));
 if((cordonN||anyShut())&&leadsIn(lane,pick))for(U k=1;k<3;k++)if(!leadsIn(lane,(pick+k)%3))return (pick+k)%3;
 return pick;
}
