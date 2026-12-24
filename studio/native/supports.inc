// Flood from supported margins on the intact side of a masonry cut.
// A cut can isolate a sliver that no longer touches the original structure.
struct WallLink {int row,head;};
struct Brick {int id,next;bool secure;};
static Pool<WallLink> walls;
static Pool<Brick> bricks;
static int buckets[2048];
static int chainWall(int row){
 int hash=mix(row)&2047;
 for(int n=buckets[hash];n;n=walls[n-1].head){
  int i=n-1;if(walls[i].row==row)return i;
 }
 return -1;
}
static void cutWall(int row){
 if((boxes[row].flags&255)!=3||chainWall(row)>=0)return;
 int hash=mix(row)&2047;buckets[hash]=1+walls.add({row,buckets[hash]});
}
static int freeMasonry(V p,V dir){
 if(!walls.n)return 0;
 static Pool<int> heads,work;
 heads.need(walls.n);heads.n=walls.n;
 for(int j=0;j<walls.n;j++)heads[j]=-1;
 bricks.n=0;
 for(int i=0;i<bodies.n;i++){
  if(noPins06(i)){i+=31;continue;}
  auto& b=bodies[i];if(!b.pinned||b.material!=3)continue;
  int j=chainWall(b.base);if(j<0)continue;
  heads[j]=bricks.add({i,heads[j],false});
 }
 int loose=0;
 for(int j=0;j<walls.n;j++){
  int row=walls[j].row;const auto& src=boxes[row];
  bool facade=src.s.y>.44f&&mn(src.s.x,src.s.z)<.78f;
  if(!facade)continue;
  int across=src.s.x>=src.s.z?0:2;
  V half=src.s*.5f;
  work.n=0;
  for(int k=heads[j];k>=0;k=bricks[k].next){
   auto& b=bodies[bricks[k].id];V d=b.p-src.p;
   bool fixed=b.half.y+ab(d.y)>.5f*src.s.y-.001f;
   // A lateral edge can bear weight only if there is actual adjoining material.
   if(!fixed&&axis(b.half,across)+ab(axis(d,across))>=axis(half,across)-.001f){
    V side=flat.col(across)*(axis(d,across)<0?-1.f:1.f);
    V q=b.p+side*(axis(b.half,across)+.002f);
    query(q,{.006f,.012f,.006f},[&](int r){if(boxes[r].group==src.group)fixed=true;});
   }
   if(fixed){bricks[k].secure=true;work.add(k);}
  }
  for(int q=0;q<work.n;q++){
   auto& a=bodies[bricks[work[q]].id];
   for(int k=heads[j];k>=0;k=bricks[k].next){
    if(bricks[k].secure)continue;
    auto& b=bodies[bricks[k].id];V overlap=a.half+b.half-mag(a.p-b.p);
    if(overlap.x<-.001f||overlap.y<-.001f||overlap.z<-.001f)continue;
    if((overlap.x>.001f)+(overlap.y>.001f)+(overlap.z>.001f)<2)continue;
    bricks[k].secure=true;work.add(k);
   }
  }
  for(int k=heads[j];k>=0;k=bricks[k].next)if(!bricks[k].secure){
   auto& b=bodies[bricks[k].id];
   float lostMass=8*volume(b.half);anchored[row]=mx(0,anchored[row]-lostMass);recordLoss(row,p,lostMass,dir);impulse(bricks[k].id,p,dir,.37f);++loose;
  }
 }
 for(int j=0;j<walls.n;j++)buckets[mix(walls[j].row)&2047]=0;
 walls.n=0;return loose;
}

// Header loads are checked once the immediate branch has settled. Coalesce
// cuts in the same 4 m bay, then examine the actual surviving wall members
// and spanning beams. No timer-based release of unsupported whole storeys.
namespace Header {
struct Job {U group;V point;float depth,r;int d,u,due;};
struct Span {V lo,hi;int row,id;float depth;int next;};
static Pool<Job> pending;
static Pool<Span> walls,beams;
static int shed;
static void schedule(const Patch::Request& w,const Patch::Impact& a){
 const auto& src=boxes[w.row];int code=materialOf(w.row);
 if(w.detached||src.flags&(512|2048|16384)||!(code==0||(code>=3&&code<=7)))return;
 int axis0=minorAxis(w.s);if(axis0==1)axis0=w.s.x<w.s.z?0:2;
 if(axis(w.s,axis0)>1.35f)return;
 auto enqueue=[&](int d){
  int u=2-d;float depth=axis(w.s,d);if(depth<=.036f)return;
  V p=a.p;setAxis(p,d,axis(w.lo+w.s*.5f,d));
  float r=a.mode==2?w.rad:a.r;
  Job fresh{src.group,p,depth,r,d,u,frame+11};
  for(int i=0;i<pending.n;i++){
   auto& j=pending[i];if(j.group!=src.group||d!=j.d)continue;
   if(gridRound(axis(j.point,d)*4)==gridRound(axis(p,d)*4)&&gridRound(axis(j.point,u)*.25f)==gridRound(axis(p,u)*.25f)){
    if(j.r<r)j=fresh;
    return;
   }
  }
  pending.add(fresh);
 };
 enqueue(axis0);
 if((code==0||code==4)&&mx(w.s.x,w.s.z)<1.35f)enqueue(2-axis0);
}
static bool settle(Job job){
 const V p=job.point;int d=job.d,u=job.u;
 float r=clamp(job.r,.9f,4.8f),pu=axis(p,u),pd=axis(p,d);
 float size=r+2;V reach{size,size,size};
 float left=pu-r-1.28f,right=pu+r+1.28f;
 bool hasLeft=false,hasRight=false,solid=false;
 walls.n=beams.n=0;
 auto examine=[&](int row,int id,V center,V h){
  const auto& src=boxes[row];
  if(src.group!=job.group||src.flags&(512|2048|4096|16384)||dist2(p,center,h)>size*size)return;
  V lo=center-h,hi=center+h;
  if(axis(lo,d)>pd+.045f||axis(hi,d)<pd-.045f)return;
  int code=materialOf(row);float depth=axis(h,d)*2;
  if(code==0||code==4||code==6){
   if(axis(h,u)>.5f&&h.y>=.0575f&&h.y<.475f&&lo.y>=p.y&&depth>.11f)
    beams.add({lo,hi,row,id,depth,0});
  }else if(code!=3)return;
  if(lo.y<p.y+.02f&&hi.y>p.y-.02f&&depth>.065f){
   if(axis(hi,u)<=pu&&axis(hi,u)>left){left=axis(hi,u);hasLeft=true;}
   else if(axis(lo,u)>=pu&&axis(lo,u)<right){right=axis(lo,u);hasRight=true;}
   else if(axis(lo,u)<pu&&axis(hi,u)>pu)solid=true;
  }
  if(code!=3||src.flags&256||hi.y<=p.y||depth>1.35f)return;
  float offset=ab(axis(center,d)-pd);
  if(offset<.09f||offset+depth*.5f<=job.depth*.5f+.01f)walls.add({lo,hi,row,id,depth,0});
 };
 query(p,reach,[&](int row){const auto& b=boxes[row];examine(row,-1,b.p,b.s*.5f);});
 for(int i=0;i<bodies.n;i++){
  if(noPins06(i)){i+=31;continue;}
  if(!(i%32)&&i+32<=links06.n&&!pages[i/32].changed){
   const auto& span=spans[i/32];if(!together(span.p-p,span.h+reach)){i+=31;continue;}
  }
  auto& b=bodies[i];if(b.pinned&&together(b.p-p,b.ext+reach))examine(b.base,i,b.p,b.half);
 }
 if(solid||right-left<1.24f||!hasLeft||!hasRight||!walls.n)return false;
 float ceiling=p.y+r+1;
 for(int j=0;j<beams.n;j++){
  auto& beam=beams[j];if(axis(beam.lo,u)<=left-.06f&&axis(beam.hi,u)>=right+.06f)ceiling=mn(ceiling,beam.lo.y);
 }
 if(ceiling<=p.y+r+.24f)return false;
 float sill=mn(ceiling,p.y+r*1.36f);int count=0;
 auto a=Patch::event(p,{0,-.67f,0},r,.24f,0);
 // world.gd visits the first overlapping 4.8 m cell in Z/Y/X order
 // before the 54-strip cap. Preserve insertion order within each cell.
 // A 6.8 m search radius spans at most four cells along any one axis.
 int heads[64]={};V from=p-reach;
 for(int j=walls.n;j-->0;){
  auto& b=walls[j];int key=0;
  for(int k=2;k>=0;k--){
   int cell=fl(mx(axis(b.lo,k),axis(from,k))/4.8f)-fl(axis(from,k)/4.8f);
   key=4*key+(cell>3?3:cell);
  }
  b.next=heads[key];heads[key]=j+1;
 }
 for(int head:heads)for(int j=head;j&&count<54;j=walls[j-1].next){
  auto& b=walls[j-1];if(b.lo.y>=sill)continue;
  float x0=mx(left,axis(b.lo,u)),x1=mn(right,axis(b.hi,u));if(x1-x0<.004f)continue;
  auto w=Patch::request(b.row,(b.hi+b.lo)*.5f,(b.hi-b.lo)*.5f,p,r,0,false,b.id,b.id>=0?bodies[b.id].first:-1);
  Patch::Leaf cuts[104];Patch::Operation op{w,cuts,0};
  auto strip=[&](double low,double high,double base,double top,bool cut=false){
   if(high-low<.0004||top-base<.0004)return;
   V l=b.lo,dim={};setAxis(l,u,float(low));l.y=float(base);
   setAxis(dim,u,float(high-low));dim.y=float(top-base);setAxis(dim,d,b.depth);
   op.leaf(l,dim,cut);
  };
  double last=axis(b.lo,u);
  for(int k=0;k<34&&count<54;k++){
   double start=x0+k*.255;if(start>=x1)break;
   double end=Patch::Operation::lower(x1,start+.255),x=.5*(end+start);
   double arm=Patch::Operation::lower(x-left,right-x);
   double arch=p.y+r*.79+.53*arm+.055*Patch::sin(x*51.71);
   double y=Patch::Operation::lower(mn(sill,b.hi.y),arch);if(y-b.lo.y<.018)continue;
   strip(last,start,b.lo.y,b.hi.y);strip(start,end,y,b.hi.y);strip(start,end,b.lo.y,y,true);
   last=end;count++;
  }
  if(!op.count)continue;
  strip(last,axis(b.hi,u),b.lo.y,b.hi.y);
  int begin=bodies.n;
  if(!Patch::commit(w,cuts,op.count,a))continue;
  auto drop=[&](int i){
   auto& item=bodies[i];if(item.pinned)return;
   float uPos=axis(item.p,u);
   item.v={0,-.67f,0};setAxis(item.v,d,sinf(uPos*24+item.p.y)*1.46f);setAxis(item.v,u,cosf(item.p.y*54+uPos)*.62f);
  };
  if(b.id>=0)drop(b.id);for(int i=begin;i<bodies.n;i++)drop(i);
 }
 shed+=count;return a.rows>0;
}
}
static void resetCuts(){
 walls.n=0;for(auto& bucket:buckets)bucket=0;
 Header::pending.n=Header::shed=0;
 lastDamage={};Patch::exitsMade=Patch::seams.n=0;
 for(auto& ex:Patch::exits)ex={};
}
static bool hasCutJobs(){return Header::pending.n!=0;}
static void assess();
static void stepCuts(){
 auto& pending=Header::pending;
 for(int i=0;i<pending.n;i++){
  auto job=pending[i];if(job.due>frame)continue;
  for(int j=i+1;j<pending.n;j++)pending[j-1]=pending[j];pending.n--;
  if(Header::settle(job)){assess();updateCounts();}
  break;
 }
}
