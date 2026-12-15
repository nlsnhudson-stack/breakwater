// A horizontal connectivity survey, independent of scripted traffic.
// Sample actual road faces at two metres. Does not test bridge clearance,
// stops or driving physics. Those have their own native tests.
namespace Access {
constexpr int W=5400,Ht=4540;
static B roads[W*Ht];
static int index(float x,float z){
 int u=fl(x*.5f+2700),v=fl(z*.5f+2480);
 if(u<=0||u>=W-1||v<=0||v>=Ht-1)fail("Road survey extent exceeded");
 return u+W*v;
}
static void face(float x,float z,float w,float d,float sx,float sz){
 int x0=fl((x-w-ab(sx)*d)*.5f),x1=fl((x+w+ab(sx)*d)*.5f);
 int z0=fl((z-d-ab(sz)*w)*.5f),z1=fl((z+d+ab(sz)*w)*.5f);
 for(int v=z0;v<=z1;v++)for(int u=x0;u<=x1;u++){
  float dx=u*2+1-x,dz=v*2+1-z;
  if(ab(dx-sx*dz)<=w+.22f&&ab(dz-sz*dx)<=d+.22f)roads[index(2*u,2*v)]=1;
 }
}
static void verify(){
 int* queue=make<int>(W*Ht);
 int count=0,largest=0;
 for(int i=0;i<W*Ht;i++)if(roads[i]==1){
  int head=0,tail=1;queue[0]=i;roads[i]=2;
  while(head<tail){
   int v=queue[head++];
   for(int dz=-1;dz<=1;dz++)for(int dx=-1;dx<=1;dx++){
    int j=v+dx+dz*W;
    if(roads[j]==1){queue[tail++]=j;roads[j]=2;}
   }
  }
  if(tail>435){
   logline("LINK component=%d m2=%d first=%d,%d last=%d,%d",++count,tail*4,i%W*2-5400,i/W*2-4960,
    queue[tail-1]%W*2-5400,queue[tail-1]/W*2-4960);
  }
  if(tail>largest){
   if(largest)for(auto& r:roads)if(r==3)r=2;
   largest=tail;
   for(int j=0;j<tail;j++)roads[queue[j]]=3;
  }
 }
 constexpr int sites[][2]={{-340,0},{-540,225},{300,-240},{-790,3390},{780,3390},{-2640,-2800},
  {1465,-3590},{-3300,-4110},{-3880,1920},{3880,1920},{-3880,-1920},{3880,-1920},{-3880,0},{3880,0},
  {3520,-2901},{-1740,1660},{1020,960},{-780,499},{420,720},{-1020,720},{-740,-1920}};
 int passed=0;
 for(auto& p:sites){
  bool ok=false;
  for(int a=-12;a<=12;a++)for(int b=-12;b<=12;b++)if(roads[index(p[0]+a*2,p[1]+b*2)]==3)ok=true;
  if(ok)passed++;else logline("LINK missing at %d,%d",p[0],p[1]);
 }
 logline("LINK anchors=%d/%d",passed,int(sizeof(sites)/sizeof(*sites)));
}
}
