// Breakwater 1.9.3 world.gd layout, strain.inc and bay fracture model.
// Row IDs remain the source of truth for the contacts, glass and renderer.
// No per-city graph. The first wound to an owner materialises just its
// authored supports and floors. All persistent links are pool offsets.
namespace Structure {
extern "C" double sin(double);
static constexpr U fixedFlags=4096|16384;
struct Tower {
 int floor[100],top;
};
struct Post {
 int row,zone,next;
 float strength;
};
struct Floor {
 int group,first,nposts;
 V lo,hi,center,half,push,lean,wound[9],impulse;
 float xcut[2],zcut[2],damage[9],initial,wear,shock;
 int all,shed,due,shockAt,roof,roofAt;
 bool x3,z3,checkPosts;
};
static int known[OWNER_MAX];
static Pool<Tower> buildings;
static Pool<Floor> floors;
static Pool<Post> posts;
static Pool<int> queue;
// A short-lived pressure front travels up the failed bays. Only the
// perimeter vents, with launch times derived from the same release wave.
struct Jet06 {int tick;V p,velocity;float power;};
static Pool<Jet06> jets06;
// Where something burnt in the last second or so.
struct Burn {V p;float r;int tick;};static Burn burns[12];static int burnAt;
static void scorch(V p,float r){burns[burnAt]={p,r,frame};burnAt=(burnAt+1)%12;}
static bool burnt(V p){for(auto& b:burns)if(b.r>0&&frame>=b.tick&&frame-b.tick<75&&dot(p-b.p,p-b.p)<b.r*b.r*7+b.r*(frame-b.tick)*.6f)return true;return false;}
static void exhaust06(){
 int keep=0;
 for(int i=0;i<jets06.n;i++){
  auto j=jets06[i];
  if(j.tick>frame){jets06[keep++]=j;continue;}
  puff({j.p,j.power,0xab9c89,131072u|PuffVisualOnly|(262144u),j.velocity});
 }
 jets06.n=keep;
}
static int inspections,waves,plates,teeth,lanes,shards;
static int bits(int mask){int n=0;while(mask){mask&=mask-1;++n;}return n;}
static int adjacent(const Floor& f,int z,int mask){
 // Two-span axes use lanes 0 and 2. A missing middle index is not
 // an expansion joint. Include the load path across two-span floors.
 int bit=1<<z,x=f.x3?3:6,y=f.z3?1:2;
 return bits(((bit>>x)|(bit<<x)|(z%3>=y?bit>>y:0)|(z%3+y<3?bit<<y:0))&mask);
}
static int zone(const Floor& f,V p,bool bond=false){
 int x=p.x<f.xcut[0]?0:f.x3&&p.x<f.xcut[1]?1:2;
 int z=p.z<f.zcut[0]?0:f.z3&&p.z<f.zcut[1]?1:2;
 int k=x*3+z;
 // A stairwell or open atrium travels with the nearest supported bay.
 if(bond&&!(f.all&(1<<k))){
  float best=10;
  for(int i=0;i<9;i++)if(f.all&(1<<i)){
   float d=ab(x-i/3)+ab(z-i%3);
   if(d<best){best=d;k=i;}
  }
 }
 return k;
}
static void layout(Floor& f){
 V lo{1.e8f,1.e8f,1.e8f},hi=-lo;
 for(int k=f.first;k>=0;k=posts[k].next){
  V p=boxes[posts[k].row].p;lo=least(lo,p);hi=most(hi,p);
 }
 if(!f.nposts){lo=f.lo;hi=f.hi;}
 f.center=(lo+hi)*.5f;f.half=(hi-lo)*.5f;
 for(int k=f.first;k>=0;k=posts[k].next){
  V d=mag(boxes[posts[k].row].p-f.center);
  f.x3|=d.x<f.half.x*.45f;f.z3|=d.z<f.half.z*.45f;
 }
 float phase=float(sin(f.group*2.17));
 f.xcut[0]=f.x3?f.center.x-.47f*f.half.x+phase*.73f:f.center.x;
 f.xcut[1]=f.center.x+.47f*f.half.x+phase*.67f;
 f.zcut[0]=f.z3?f.center.z-.46f*f.half.z-phase*.72f:f.center.z;
 f.zcut[1]=f.center.z+.46f*f.half.z-phase*.56f;
 for(int k=f.first;k>=0;k=posts[k].next){
  Post& post=posts[k];post.zone=zone(f,boxes[post.row].p);
  f.all|=1<<post.zone;
 }
 if(!f.all)f.all=325;
}
static Tower& indexTower(int id){
 if(known[id])return buildings[known[id]-1];
 int t=buildings.add({});known[id]=t+1;
 Tower& tower=buildings[t];
 // Iterate in reverse to preserve the source order in the support chains.
 for(int j=ownerStart[id+1];j-->ownerStart[id];){
  int row=ownerRows[j];const Box& b=boxes[row];
  if(b.flags&(fixedFlags|512))continue;
  int level=b.group%100;
  int& link=tower.floor[level];
  if(!link){
   Floor fresh{};fresh.group=b.group;fresh.first=-1;
   fresh.lo={1.e8f,1.e8f,1.e8f};fresh.hi=-fresh.lo;
   link=floors.add(fresh)+1;
   if(level>tower.top)tower.top=level;
  }
  Floor& f=floors[link-1];
  f.lo=least(f.lo,b.p-b.s*.5f);f.hi=most(f.hi,b.p+b.s*.5f);
  int mat=b.flags&255;
  f.initial+=volume(b.s)*Materials::get(mat).density;
  if(b.flags&256){f.first=posts.add({row,0,f.first,1});++f.nposts;}
 }
 for(int link:tower.floor)if(link)layout(floors[link-1]);
 return tower;
}
static Floor* find(int id,int story){
 if(id<1||id>=OWNER_MAX||story<0||story>=100||!known[id])return nullptr;
 int link=buildings[known[id]-1].floor[story];
 return link?&floors[link-1]:nullptr;
}
static void dirty(Floor& f,int at,bool roof=false){
 if(!f.due&&!f.roofAt)queue.add(int(&f-floors.v));
 int& timer=roof?f.roofAt:f.due;
 if(!timer||timer>at)timer=at;
}

// Integrate the surviving cross section of each cut shaft in the same eight
// vertical slices used by _weaken. Reading extant pinned spans avoids counting
// overlapping cuts twice or mistaking the volume of a stump for its capacity.
struct Test {int index,next;float slice[8];};
static int probes[2048];
static Pool<Test> tests;
static void inspect(Floor& f){
 if(!f.checkPosts)return;
 f.checkPosts=false;
 for(int k=f.first;k>=0;k=posts[k].next){
  Post& p=posts[k];
  // A sound post carried away by its bay is absent from the live mask.
  // Keep its last measured strength instead of recording another cut.
  if((f.shed&(1<<p.zone))||!removed[p.row])continue;
  p.strength=0;
  if(removed[p.row]==2&&anchored[p.row]>1.e-7f){
   int& slot=probes[mix(p.row)&2047];
   slot=tests.add({k,slot,{}})+1;
  }
 }
}
static void strengths(){
 if(!tests.n)return;
 for(int i=0;i<bodies.n;i++){
  if(noPins06(i)){i+=31;continue;}
  const Rigid& b=bodies[i];if(!b.pinned)continue;
  for(int h=probes[mix(b.base)&2047];h;h=tests[h-1].next){
   Test& t=tests[h-1];if(posts[t.index].row!=b.base)continue;
   const Box& src=boxes[b.base];
   float dh=src.s.y*.125f;
   float area=(4*b.half.x*b.half.z)/(src.s.x*src.s.z*dh);
   float offset=b.p.y-src.p.y+src.s.y*.5f;
   for(int k=0;k<8;k++){
    float y=k*dh;
    t.slice[k]+=area*mx(0,mn(offset+b.half.y,y+dh)-mx(offset-b.half.y,y));
   }
   break;
  }
 }
 for(int i=0;i<tests.n;i++){
  const Test& t=tests[i];Post& p=posts[t.index];
  int code=boxes[p.row].flags&255;
  float fraction=1;
  for(float v:t.slice)fraction=mn(v,fraction);
  p.strength=powf(fraction,Materials::get(code).postExponent);
  probes[mix(p.row)&2047]=0;
 }
 tests.n=0;
}
struct Strain {int index,plan;V lean;int live;};
static Pool<Strain> work;
static int compareStrain(const void* a,const void* b){
 return floors[((const Strain*)a)->index].group-floors[((const Strain*)b)->index].group;
}
static void demand(int begin,int end){
 for(int i=begin;i<end;i++){
  Strain& out=work[i];if(out.plan<0)continue;
  const Floor& f=floors[out.index];
  int live=f.all&~f.shed;out.live=live;out.plan=0;
  if(!live)continue;
  V residual{},damaged{};
  float capacity=0,original=0,carried=0;
  int n=0,weak=0;
  for(int k=f.first;k>=0;k=posts[k].next){
   const Post& p=posts[k];int bit=1<<p.zone;
   if(!(live&bit))continue;
   V arm=boxes[p.row].p-f.center;
   residual+=arm*p.strength;damaged+=arm*(1-p.strength);
   capacity+=p.strength;++n;
   if(p.strength<.44f)weak|=bit;
  }
  const Tower& t=buildings[known[f.group/100]-1];
  for(int level=f.group%100;level<=t.top;level++)if(t.floor[level]){
   const Floor& g=floors[t.floor[level]-1];
   original+=g.initial;
   carried+=mx(.01f,g.initial-g.wear)*float(bits(g.all&~g.shed))/bits(g.all);
  }
  float wear=clamp(f.wear/mx(1,f.initial),0,1);
  float remaining=capacity/mx(1,n);
  float eccentricity=len(residual)/mx(1,capacity*len(f.half));
  float impulse=f.shock?f.shock*powf(.9261986f,float(frame-f.shockAt)):0.f;
  float load=n?(.145f+.117f*clamp(carried/mx(1,original),0,1))*(1+.28f*eccentricity)/mx(.06f,remaining):wear*1.36f;
  int broken=bits(weak);
  for(int z=0;z<9;z++)if(weak&(1<<z)){
   int neighbours=adjacent(f,z,weak);
   int overhang=adjacent(f,z,f.shed);
   float redistribution=mn(.38f,.19f*overhang*(1+.4f*eccentricity));
   float ratio=.26f+.18f*broken+.27f*mn(2,neighbours)+1.94f*wear-(neighbours?0.f:.10f)+impulse+redistribution;
   if(broken<=1&&!overhang&&wear<.26f)ratio=mn(.94f,ratio);
   float breach=f.damage[z]/mx(5,f.initial/mx(1,n));
   bool bridged=broken==1&&n>=3&&remaining>.57f&&wear<.19f&&breach<.31f;
   if(breach>.115f&&!neighbours&&!bridged)ratio=mx(ratio,1.012f);
   if(ratio>=1)out.plan|=1<<z;
  }
  if(out.plan&&broken>=3)out.plan|=weak;
  if((n&&remaining<.39f&&load+impulse>=1)||wear>.73f||(!n&&load>1))out.plan=live;
  damaged.y=0;
  if(dot(damaged,damaged)<.015f)damaged=f.impulse;
  if(dot(damaged,damaged)<.015f)damaged=f.push-f.center;
  damaged.y=0;out.lean=norm(damaged);
 }
}

// Split a story first into the original support cells and then into
// disconnected facade and slab lanes. Only genuinely released cells move.
// Sources crossing the crack keep their supported side as an exact, cuttable
// static span, including any holes inherited from a previous impact.
struct Bay {
 V lo,hi;
 int n,along,lines;
 float gap,cut[3],delay;
 double seed;
};
struct Split {
 Floor* f;
 int mask,nx,nz;
 bool full;
 float xs[4],zs[4],tears[4];
 Bay bay[9];
};
struct Panel {
 V p,h;
 int row,slot,zone,face,steps,start,count;
 bool rim;
};
struct Piece {V p,h;int shard;};
static Split split[100];
static Pool<Panel> panels;
static Pool<Piece> piecesOut;
static float snap(float x){return .1f*fl(x*10+.5f);}
static void insert(float* cuts,int& n,float value){
 int i=n++;while(i&&cuts[i-1]>value){cuts[i]=cuts[i-1];--i;}cuts[i]=value;
}
static void prepare(Split& s,Floor& f,int mask){
 s.f=&f;s.mask=mask;s.full=(mask|f.shed)==f.all;
 s.nx=f.x3?2:1;s.nz=f.z3?2:1;
 for(int i=0;i<2;i++){s.xs[i]=f.xcut[i];s.zs[i]=f.zcut[i];}
 for(auto& bay:s.bay)bay.n=0;
 for(int side=0;side<4;side++){
  s.tears[side]=.94f;
  if(!s.full||f.half.x<=9||f.half.z<=8)continue;
  float phase=float(sin(3.74*f.group+1.57*side));if(phase<.08f)continue;
  float plane=.91f-.19f*phase,dir=(side&1)?-plane:plane;
  s.tears[side]=plane;
  if(side<2)insert(s.xs,s.nx,f.center.x+dir*f.half.x);
  else insert(s.zs,s.nz,f.center.z+dir*f.half.z);
 }
}
static void overwrite(int slot,V p,V h){
 changed06(slot);
 auto& b=bodies[slot];auto& part=parts[b.first];
 part.at=p;part.h=h;b.p=b.prev=b.center=p;b.ext=b.half=h;
 b.mass=mx(.035f,8*volume(h)*(b.material==4?1.55f:b.material==5?.43f:b.material>=6?.39f:1.f));
}
struct Source {
 int row,slot;
 float still,fallen;
 int retain(V p,V h){
  int id=slot;
  if(slot>=0){overwrite(slot,p,h);slot=-1;}
  else {id=body(row,true);attach(id,p,h,row);seal(id);}
  still+=volume(h)*8;
  return bodies[id].first;
 }
 void move(Split& s,V p,V h,int z,bool rim=false){
  Bay& b=s.bay[z];
  if(!b.n){b.lo=p-h;b.hi=p+h;}
  else{b.lo=least(b.lo,p-h);b.hi=most(b.hi,p+h);}
  ++b.n;
  panels.add({p,h,row,slot,z,0,0,0,0,rim});
  slot=-1;fallen+=volume(h)*8;
 }
 // Ragged teeth on the intact side of the tear (fractures.gd::rim).
 // Each strip has a matching stationary ledge. Keep exact complementary
 // faces so repeated cuts/replay cannot create or drop concrete volume.
 bool rim(Split& s,V& lo,V& hi,int z){
  const Floor& f=*s.f;
  if(s.full||(boxes[row].flags&511)||hi.y-lo.y>.85f)return false;
  bool changed=false;
  for(int j=0;j<=2;j+=2)for(int side=-1;side<=1;side+=2){
   int lane=j?z%3:z/3;
   bool three=j?f.z3:f.x3;
   int next=lane+side*(three?1:2);
   if(next<0||next>2)continue;
   int other=z+(next-lane)*(j?1:3);
   if(!(s.mask&(1<<other)))continue;
   V size=hi-lo;
   if(size.x<1.7f||size.z<1.7f)continue;
   const float* cut=j?f.zcut:f.xcut;
   float edge=axis(side>0?hi:lo,j);
   if(ab(edge-cut[three&&(lane==2||next==2)?1:0])>.06f)continue;
   float length=mn(axis(size,j)*.34f,1.48f);
   int count=int(clamp(-fl(-axis(size,2-j)/.64f),3,28));
   float step=axis(size,2-j)/count;
   double phase=f.group*.72+other*.29;
   V a=flat.col(j)*float(side),b=flat.col(2-j);
   for(int k=0;k<count;k++){
    float u=axis(lo,2-j)+k*step;
    float wave=float(.26*sin(u*.85+phase)+.18*sin(u*4.4+phase));
    float chip=clamp(snap((.5f+wave)*length),.08f,length-.07f);
    V origin=(lo+hi)*.5f;
    origin+=a*(axis(size,j)*.5f)+b*((k+.5f)*step-axis(size,2-j)*.5f);
    V h=b*(step*.5f)+V{0,size.y*.5f,0};
    move(s,origin-a*(.5f*chip),h+mag(a)*(.5f*chip),other,true);
    int ledge=retain(origin-a*(.5f*(length+chip)),h+mag(a)*(.5f*(length-chip)));
    U key=mix(U(row)*131u+k);
    if(size.y>.095f&&noise(key)>.23f){
     V root=origin-a*chip+V{0,size.y*.19f,0};
     V bend=b*((noise(key+2)-.5f)*step*.38f)-V{0,.036f+.111f*noise(key+1),0};
     Patch::lip(ledge,root,a*(.17f+noise(key+3)*.32f),bend,1);
    }
    ++teeth;
   }
   if(side>0)hi-=a*length;else lo-=a*length;
   changed=true;
  }
  return changed;
 }
};
static void partition(Split& s,int row,V p,V h,int slot=-1){
 if(!s.mask)return;
 const Floor& f=*s.f;
 Source src{row,slot,0,0};
 if((boxes[row].flags&256)||(h.x<1.1f&&h.z<1.1f)){
  int z=zone(f,p,true);
  if(!(s.mask&(1<<z)))return;
  src.move(s,p,h,z);
 }else{
  V lo=p-h,hi=p+h;
  float xs[6]={lo.x},zs[6]={lo.z};
  int nx=1,nz=1;
  for(int i=0;i<s.nx;i++)if(s.xs[i]>lo.x+.18f&&s.xs[i]<hi.x-.18f&&s.xs[i]>xs[nx-1]+.001f)xs[nx++]=s.xs[i];
  for(int i=0;i<s.nz;i++)if(s.zs[i]>lo.z+.18f&&s.zs[i]<hi.z-.18f&&s.zs[i]>zs[nz-1]+.001f)zs[nz++]=s.zs[i];
  xs[nx]=hi.x;zs[nz]=hi.z;
  struct Stay {V p,h;};Stay still[25];int n=0;
  for(int i=0;i<nx;i++)for(int j=0;j<nz;j++){
   V a{xs[i],lo.y,zs[j]},b{xs[i+1],hi.y,zs[j+1]};
   int z=zone(f,(a+b)*.5f,true);
   if(s.mask&(1<<z))src.move(s,(a+b)*.5f,(b-a)*.5f,z);
   else {src.rim(s,a,b,z);still[n++]={(a+b)*.5f,(b-a)*.5f};}
  }
  if(!src.fallen)return;
  for(int i=0;i<n;i++)src.retain(still[i].p,still[i].h);
 }
 if(slot<0){edited(row);dropSupport06(-2-row);anchored[row]=src.still;removed[row]=src.still>0?2:1;}
 else anchored[row]=mx(0,anchored[row]-src.fallen);
}
static void fracture(Bay& b,bool full,V wound,int group,int z){
 b.along=b.hi.x-b.lo.x>b.hi.z-b.lo.z?0:2;
 float first=axis(b.lo,b.along),run=axis(b.hi,b.along)-first;
 b.seed=group*.758+z*2.21;b.gap=clamp(run*.115f,.39f,1.28f);
 int n=run>(full?8.8f:6.2f)?int(clamp(-fl(-run/(full?10.8f:7.2f)),2,4)):1;
 float shift=clamp(axis(wound,b.along)-(first+.5f*run),-.16f*run,.16f*run);
 b.lines=n-1;
 for(int i=0;i<b.lines;i++)b.cut[i]=snap(first+run*(i+1)/n+shift*.75f);
 lanes+=n;
}
static float edge(const Bay& b,int k,float along){
 double v=b.seed+k*2.546;
 return snap(b.cut[k]+b.gap*float(.72*sin(v+along*.49)+.32*sin(v*1.9+along*1.52)+.22*sin(v+along*5.)));
}
static void faces(int start,int end){
 for(int i=start;i<end;i++){
  Panel& p=panels[i];const Box& src=boxes[p.row];
  const Split& s=split[src.group%100];const Floor& f=*s.f;
  const Bay& b=s.bay[p.zone];
  bool post=src.flags&256;
  V d=p.p-f.center,size=p.h*2;
  float depth=s.full?9.f:5.8f;
  bool x=ab(d.x)>=f.half.x*s.tears[d.x>0?0:1]&&size.x<depth;
  bool z=ab(d.z)>=f.half.z*s.tears[d.z>0?2:3]&&size.z<depth;
  int face=p.rim?0:x&&(!z||size.x<=size.z)?(d.x>0?1:2):z?(d.z>0?3:4):0;
  if(s.full&&face){
   float along=face<3?d.z:d.x;
   double seam=sin(f.group*1.81+p.zone*.36+face*2.27+fl(along*.25f)*1.14);
   if(seam>.31||(post&&seam>-.53))face=0;
  }
  p.face=face;
  int a=b.along;
  if(!post&&!p.rim&&axis(size,a)>1.15f)for(int k=0;k<b.lines;k++){
   if(ab(axis(p.p,a)-b.cut[k])<axis(p.h,a)+b.gap){
    p.steps=int(clamp(-fl(-axis(size,2-a)/(s.full?1.62f:.82f)),1,15));
    break;
   }
  }
 }
}
static void slicePanels(int start,int end){
 for(int i=start;i<end;i++){
  Panel& p=panels[i];
  const Split& s=split[boxes[p.row].group%100];
  const Bay& b=s.bay[p.zone];int a=b.along,t=2-a;
  Piece* out=piecesOut.v+p.start;
  if(!p.steps){
   int k=0;
   while(k<b.lines&&axis(p.p,a)>=edge(b,k,axis(p.p,t)))++k;
   out[0]={p.p,p.h,k};p.count=1;continue;
  }
  V u=flat.col(a),v=flat.col(t);
  float step=2*axis(p.h,t)/p.steps;
  float lo=axis(p.p-p.h,a),hi=axis(p.p+p.h,a);
  for(int j=0;j<p.steps;j++){
   float dv=step*(j+.5f)-axis(p.h,t),along=axis(p.p,t)+dv;
   float last=lo;
   for(int k=0;k<=b.lines;k++){
    float stop=k==b.lines?hi:clamp(edge(b,k,along),last,hi);
    if(stop>last){
     V pos=p.p+u*((last+stop)*.5f-axis(p.p,a))+v*dv;
     V h=u*(.5f*(stop-last))+v*(.5f*step)+V{0,p.h.y,0};
     out[p.count++]={pos,h,k};
    }
    last=stop;if(last>=hi)break;
   }
  }
 }
}

// Keep bonded cuts of a slab together. Small fittings can ride a nearby piece
// of the same lane, but never span a cracked seam or two different floors.
// Collision still uses every source-oriented sub-box (including a torn rim).
struct Batch {U key;int wave,level,lane,id,n;};
static Batch batches[32768];
static void startMotion(int id,int wave,int lane,float delay){
 Rigid& b=bodies[id];
 changed06(id);b.pinned=b.asleep=false;b.core=true;b.group=wave;b.collapse=wave+1;
 b.rest=b.quiet=b.friction=0;b.age=0;b.anchor=-1;
 b.lane=lane;b.delay=delay;b.freeAt=delay+.42f+.32f*noise(433u*id+19);
}
static void emit(int wave){
 int n=panels.n;
 if(!n)return;
 if(n>=144)parallel(n,48,faces);else faces(0,n);
 int count=0;
 for(int i=0;i<n;i++){
  Panel& p=panels[i];p.start=count;
  if(p.steps){count+=p.steps*(1+split[boxes[p.row].group%100].bay[p.zone].lines);++plates;}
  else ++count;
 }
 piecesOut.need(count);piecesOut.n=count;
 if(n>=144)parallel(n,48,slicePanels);else slicePanels(0,n);
 int first=bodies.n;
 parts.need(parts.n+count);
 for(int i=0;i<n;i++){
  Panel& p=panels[i];int level=boxes[p.row].group%100;
  const Bay& bay=split[level].bay[p.zone];
  int plate[4]={-1,-1,-1,-1};
  for(int j=0;j<p.count;j++){
   const Piece& part=piecesOut[p.start+j];
   int lane=p.zone*32+part.shard*8+p.face;
   if(p.slot>=0&&j==0){
    overwrite(p.slot,part.p,part.h);
    startMotion(p.slot,wave,lane,bay.delay);
    continue;
   }
   int role=-1;
   if(p.steps){
    int& id=plate[part.shard];
    if(id<0){id=body(p.row,false);startMotion(id,wave,lane,bay.delay);}
    role=id;
   }else{
    int x=fl(p.p.x/5.65f),z=fl(p.p.z/5.65f);
    U key=U(x)*7211u+U(z)*131u+((boxes[p.row].flags&255)==5);
    Batch& b=batches[mix(key+level*19u+lane*65537u)&32767];
    if(b.wave!=wave+1||b.key!=key||b.level!=level||b.lane!=lane||b.n>=16){
     b={key,wave+1,level,lane,body(p.row,false),0};
     startMotion(b.id,wave,lane,bay.delay);
    }
    ++b.n;role=b.id;
   }
   attach(role,part.p,part.h,p.row);
  }
  shards+=p.count;
 }
 for(int i=first;i<bodies.n;i++)seal(i);
}
static void release(Floor& origin,int mask,V lean,bool roof){
 mask&=origin.all&~origin.shed;
 if(!mask)return;
 int id=origin.group/100,base=origin.group%100;
 const Tower& tower=buildings[known[id]-1];
 for(auto& s:split)s.mask=0;
 bool total=base==0&&(origin.shed|mask)==origin.all;
 for(int level=base;level<=tower.top;level++){
  if(roof&&level!=base)break;
  int link=tower.floor[level];if(!link)continue;
  Floor& f=floors[link-1];
  int missing=(total?f.all:mask)&f.all&~f.shed;
  if(!missing)continue;
  if(!total&&level>base&&bits(mask)==1&&bits(f.all)>4){
   bool corner=mask&325;
   if(level-base>(corner?3:1)&&f.wear<f.initial*(corner?.015f:.04f))break;
  }
  prepare(split[level],f,missing);
 }
 invalidate();
 if(!lost[id]){lost[id]=1;++towers;}
 ++waves;
 V pivot=origin.center;pivot.y=origin.lo.y;
 bool eccentric=!total&&len(lean)>.5f;
 // In a partial failure the hinge is at the bearing edge on the standing
 // side. Move it towards the remaining section as more support is lost.
 if(eccentric)pivot-=lean*mn(3.2f,.27f*dot(mag(lean),origin.half)*bits(mask)/bits(origin.all));
 int wave=fronts.add({pivot,.044f+.037f*noise(id+34),(noise(id)-.5f)*.061f,lean,eccentric});
 panels.n=0;
 // Process extant anchored offcuts before creating more, once per wave.
 int old=bodies.n;
 for(int i=0;i<old;i++){
  if(noPins06(i)){i+=31;continue;}
  const Rigid& b=bodies[i];
  if(b.pinned&&b.owner==id)partition(split[b.story],b.base,b.p,b.half,i);
 }
 for(int k=ownerStart[id];k<ownerStart[id+1];k++){
  int row=ownerRows[k];const Box& src=boxes[row];
  if(removed[row]||(src.flags&fixedFlags))continue;
  partition(split[src.group%100],row,src.p,src.s*.5f);
 }
 for(int level=base;level<=tower.top;level++){
  Split& s=split[level];if(!s.mask)continue;
  Floor& f=*s.f;
  float delay=.082f*(level-base);
  for(int z=0;z<9;z++)if(s.mask&(1<<z)){
   Bay& b=s.bay[z];
   V side={float(z/3-1),0,float(z%3-1)};
   if(eccentric)b.delay=delay+.028f*clamp(1-dot(side,lean),0,2);
   else {b.delay=delay;delay+=.012f;}
   if(!b.n)continue;
   V wound=origin.damage[z]>0?origin.wound[z]:origin.wear?origin.push:origin.center;
   fracture(b,s.full,wound,f.group,z);
   if(b.n>=5&&len(b.hi-b.lo)>4.f&&z!=4){
    U seed=mix(f.group*461u+z);
    V dir=norm(side),p=(b.lo+b.hi)*.5f;
    if(side.x)p.x=side.x>0?b.hi.x:b.lo.x;
    if(side.z)p.z=side.z>0?b.hi.z:b.lo.z;
    float age=.18f+mn(b.delay,1.72f)+noise(seed)*.19f;
    p.y=mx(origin.lo.y+.7f,b.lo.y+1.1f-5.7f*age*age);
    jets06.add({frame+int(age*60),p+dir*.54f,dir*(16+8*noise(seed+2)),.71f+.29f*noise(seed+1)});
   }
  }
  f.shed|=s.mask;f.roof&=~s.mask;
  // Recheck surviving supports after redistribution. Nothing from this
  // storey can propagate a second time once its last bay has gone.
  if(f.shed!=f.all)dirty(f,frame+7);
 }
 emit(wave);
}
} // namespace Structure

static void resetStructure(){
 using namespace Structure;
 StreetBreak::reset();
 for(int& t:known)t=0;
 for(auto& b:batches)b.wave=0;
 buildings.n=floors.n=posts.n=queue.n=tests.n=work.n=panels.n=piecesOut.n=0;
 for(auto& b:burns)b={};
 jets06.n=0;inspections=waves=plates=teeth=lanes=shards=0;
}
int queuedStructure(){return Structure::queue.n+StreetBreak::pendingCount();}
// Diagnostic path used by the paired post/airframe traces only. The damage
// volume here excludes detail props, moving parts and ungrouped streets.
void structureTrace(const char* label){
 using namespace Structure;
 char masks[1024]={};int used=0,released=0,weak=0;double volumeLost=0;
 for(int index=0;index<floors.n;index++){
  const Floor& f=floors[index];
  for(float d:f.damage)volumeLost+=d;
  for(int k=f.first;k>=0;k=posts[k].next)if(posts[k].strength<.44f)++weak;
  if(frame<=90&&f.wear>.004f*f.initial&&f.nposts){
   char list[512]={};int pos=0;
   for(int k=f.first;k>=0&&pos<500;k=posts[k].next)pos+=sprintf(list+pos,"%s%.3f",pos?",":"",posts[k].strength);
   logline("NATIVE04 strain tick=%d floor=%d wearPct=%.3f strength=[%s] mask=%d",frame,f.group,100*f.wear/f.initial,list,f.shed);
  }
  if(!f.shed)continue;
  ++released;
  if(used<1000)used+=sprintf(masks+used,"%s%d=%d",used?",":"",f.group,f.shed);
 }
 logline("NATIVE04 %s tick=%d weak=%d released=%d queue=%d waves=%d movingBodies=%d parts=%d structuralDamage=%.5f releasedMasks=%s",
  label,frame,weak,released,queue.n,waves,moving,parts.n,volumeLost,masks);
}
static void recordLoss(int row,V hit,float removedVolume,V direction){
 using namespace Structure;
 const Box& b=boxes[row];int id=b.group/100;
 if(removedVolume<=0||!id||id>=OWNER_MAX||(b.flags&(fixedFlags|512)))return;
 if(StreetBreak::building(id)){StreetBreak::wound(row,hit,removedVolume);return;}
 if(StreetBreak::fixture(id)&&(b.flags&1024)){StreetBreak::markFixture(id);return;}
 Tower& t=indexTower(id);
 int link=t.floor[b.group%100];if(!link)return;
 Floor& f=floors[link-1];if(f.shed==f.all)return;
 int z=zone(f,hit,f.shed!=0);
 float old=f.damage[z],sum=old+removedVolume;
 f.wound[z]=old?f.wound[z]+(hit-f.wound[z])*(removedVolume/sum):hit;
 f.damage[z]=sum;
 int mat=b.flags&255;float mass=removedVolume*Materials::get(mat).density;
 f.push=f.wear?f.push+(hit-f.push)*(mass/(f.wear+mass)):hit;
 f.impulse+=norm(direction)*mass;f.wear+=mass;
 f.checkPosts|=bool(b.flags&256);
 // _check registers wounds on the following world step, then waits
 // 105 ms. At 60 Hz an edit before the next tick matures on tick eight.
 dirty(f,frame+8);
}
void structureShock(int owner,int story,float energy){
 using namespace Structure;
 Floor* f=find(owner,story);
 if(!f||energy<=0||f->shed==f->all||f->wear<=.08f*f->initial)return;
 f->shock=mn(.09f,energy*.1f);f->shockAt=frame;dirty(*f,frame+7);
}
void roofLoad(int group,V p,float weight,float incoming){
 using namespace Structure;
 if(group<=0||group%100<1||weight<1.2f)return;
 Floor* f=find(group/100,group%100);
 if(!f||f->all==f->shed||!f->nposts)return;
 Floor* above=find(group/100,group%100+1);
 if(above&&above->all!=above->shed)return;
 int z=zone(*f,p,f->shed!=0),bit=1<<z;
 int gone=f->shed|f->roof;
 if(!(f->all&bit)||(gone&bit)||f->damage[z]<1.5f)return;
 if(f->checkPosts){inspect(*f);strengths();}
 float support=0;
 for(int k=f->first;k>=0;k=posts[k].next){
  const Post& a=posts[k];if(a.zone!=z)continue;
  V d=p-boxes[a.row].p;d.y=0;
  support+=a.strength*(.38f+.90f/(1+dot(d,d)*.055f));
 }
 float mass=f->initial/bits(f->all),loss=clamp(f->damage[z]/mx(1,mass*.36f),0,.81f);
 float capacity=(17+mass*.086f+48*support)*(1-loss*.74f);
 bool neighbour=adjacent(*f,z,gone)>0;
 if(neighbour&&f->damage[z]>mx(2.8f,mass*.035f))capacity*=.36f+.27f*clamp(support-.54f,0,1);
 if(weight*(1+mn(4,incoming*incoming/29))<=capacity)return;
 f->wound[z]=p;f->roof|=bit;dirty(*f,frame+3,true);
}
// Work is batched on fixed simulation ticks. During a damage burst the first
// wound sets the deadline. Further edits never postpone an inspection.
static void assess(){
 using namespace Structure;
 for(int i=0;i<npending;i++)touched[pending[i]]=0;
 npending=0;
}
void stepStructure(){
 using namespace Structure;
 if(StreetBreak::pendingCount())StreetBreak::step();
 if(!queue.n)return;
 int keep=0,n=queue.n;
 work.n=0;
 for(int i=0;i<n;i++){
  int index=queue[i];Floor& f=floors[index];
  if(f.all==f.shed){f.due=f.roofAt=0;continue;}
  bool load=f.roofAt&&f.roofAt<=frame,check=f.due&&f.due<=frame;
  if(load)f.roofAt=0;
  if(check){f.due=0;inspect(f);}
  if(load||check)work.add({index,check?0:-1,{},0});
  if(f.due||f.roofAt)queue[keep++]=index;
 }
 queue.n=keep;
 if(!work.n)return;
 strengths();
 if(work.n>1)qsort(work.v,work.n,sizeof(Strain),compareStrain);
 if(work.n>=8)parallel(work.n,4,demand);else demand(0,work.n);
 int before=waves;
 for(int i=0;i<work.n;i++){
  auto& job=work[i];Floor& f=floors[job.index];++inspections;
  // A lower storey may already have detached these bays in the same
  // fixed tick. Recheck the surviving load path against the live mask.
  if(job.plan>=0&&job.live!=(f.all&~f.shed))demand(i,i+1);
  if(job.plan>=0)f.lean=job.lean;
  if(job.plan>0)release(f,job.plan,job.lean,false);
  if(f.roof&&!f.roofAt){
   for(int z=0;z<9;z++)if(f.roof&(1<<z)){
    V d=f.wound[z]-f.center;d.y=0;
    release(f,1<<z,norm(d),true);
   }
   f.roof=0;
  }
 }
 if(waves!=before)updateCounts();
}
// The benchmark command removes the current base posts. The same inspection
// as a local impact decides whether the building can stand afterwards.
int ownerHit(int id){
 using namespace Structure;
 if(id<1||id>=OWNER_MAX)return 0;
 if(StreetBreak::building(id)&&ownerStart[id]<ownerStart[id+1]&&StreetBreak::source(ownerRows[ownerStart[id]])){
  StreetBreak::active=true;
  return StreetBreak::takeDown(id);
 }
 Tower& t=indexTower(id);
 int count=0;
 for(int level=0;level<=t.top&&!count;level++){
  if(!t.floor[level])continue;
  Floor& f=floors[t.floor[level]-1];if(f.shed==f.all)continue;
  for(int k=f.first;k>=0;k=posts[k].next){
   int row=posts[k].row;const Box& a=boxes[row];
   if(removed[row])continue;
   edited(row);dropSupport06(-2-row);removed[row]=1;anchored[row]=0;
   V dir{.3f,.25f,-.21f};
   recordLoss(row,a.p,volume(a.s),dir);
   float cut=.27f+.46f*noise(row+3u);
   for(int j=0;j<2;j++){
    V h=a.s*.5f;h.y*=j?1-cut:cut;
    V p=a.p;p.y+=(j?1.f:-1.f)*(a.s.y*.5f-h.y);
    int i=body(row,false);attach(i,p,h,row);seal(i);impulse(i,a.p,dir,4);
   }
   if(count<12)puff({a.p,.92f,a.rgb,a.flags&255,bodies[bodies.n-1].v});++count;
  }
  if(count)f.due=-1;
 }
 if(count){
  // Triggered stress scenarios begin immediately, including on tick zero.
  stepStructure();
  invalidate();updateCounts();
 }
 return count;
}

