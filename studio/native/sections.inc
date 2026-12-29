// How a building on a map comes down. It leaves its bearings in sections, one
// storey high and a few metres across, with their real walls, floors, windows
// and furniture still together. Each keeps its shape until it hits something.
// Then it breaks into lumps, and a lump that lands hard breaks once more. So
// the crush runs up the building from the ground, and only what is breaking
// costs anything.
constexpr int sectionLane=64,lumpLane=128,scrapLane=192; // lane&7 stays 0
static bool inSections;static int sectionsX,sectionsZ;static int brokenAt,brokenN;static float brokenParts;
static float seamAt(int k,int i,int level){
 const int n=k?sectionsZ:sectionsX;const float from=axis(lo,k?2:0),size=(axis(hi,k?2:0)-from)/n;
 if(i<=0)return -1e6f;if(i>=n)return 1e6f;
 return from+size*(i+(noise(U(i)*331u+U(level)*7919u+U(k)*77u)-.5f)*.34f);
}
static int sectionOf(int k,float v,int level){
 const int n=k?sectionsZ:sectionsX;const float from=axis(lo,k?2:0),size=(axis(hi,k?2:0)-from)/n;
 int i=int(clamp(fl((v-from)/size),0,n-1));
 if(v<seamAt(k,i,level))--i;else if(v>=seamAt(k,i+1,level))++i;
 return i;
}
static void beginWave(int row,V p,int m,U seed){
 if(wave>=0)return;
 int id=boxes[row].group/100;if(!lost[id]){lost[id]=1;++towers;}
 ++Structure::waves;++current->waves;
 V lean=current->point-(lo+hi)*.5f;lean.y=0;
 // A tall building goes nearly straight down, a low one leans into the gap.
 const float tall=clamp((hi.y-lo.y)/22.f,1.f,4.f);
 wave=fronts.add({current->point,.073f/tall,.022f*(noise(seed)-.5f)/tall,norm(lean),true});
 signal(Shearing,p,m,.95f);
}
static void section(int row,V p,V h,U seed,int depth=0){
 const int level=boxes[row].group%100;
 beginWave(row,p,materialOf(row),seed);
 if(depth<10&&mx(h.x,h.z)>.3f)for(int k=0;k<2;k++){
  // Every part of a storey is cut on the same line, a brick or so out of true.
  const int a=k?2:0;const float ragged=(noise(seed*7u+k)-.5f)*.22f,from=axis(p,a)-axis(h,a),to=axis(p,a)+axis(h,a);
  const int i=sectionOf(k,from+.02f,level);const float cut=seamAt(k,i+1,level)+ragged;
  if(cut<=from+.16f||cut>=to-.16f)continue;
  V p0=p,h0=h,p1=p,h1=h;setAxis(p0,a,(from+cut)*.5f);setAxis(h0,a,(cut-from)*.5f);setAxis(p1,a,(cut+to)*.5f);setAxis(h1,a,(to-cut)*.5f);
  section(row,p0,h0,seed,depth+1);section(row,p1,h1,seed*31u+7u,depth+1);return;
 }
 const U key=1u+U(level*4096+sectionOf(1,p.z,level)*64+sectionOf(0,p.x,level));
 auto& b=heap[mix(key)&8191];
 if(b.key!=key||b.n>=300){
  b={key,body(row,false),0};bundled.add(b.id);
  // The lowest go first, and the rest come down on top of them together.
  Structure::startMotion(b.id,wave,sectionLane,mn(.32f,.05f*mx(0,level-current->first))+.03f*noise(key));bodies[b.id].freeAt=14;
  ++current->releases;
  if(level>current->highest)current->highest=level;
  if(noise(key*3u)<.3f&&Structure::jets06.n<240)Structure::jets06.add({frame+2+int(30*noise(key)),p,fronts[wave].lean*(3+6*noise(key+2)),.26f+.24f*noise(key+3)});
 }
 ++b.n;attach(b.id,p,h,row);releasedMaterial(row,h);current->volume+=8*volume(h);current->largest=mx(current->largest,2*longest(h));
}
// Divide a section where it lies, in its own rest space. Its motion, turned
// and moving as it is, passes to every lump.
struct Lump {int id,n;};
// Parts that went up in dust. Their places are used again by later breaks.
static Pool<int> spare;static int spareSeen;
static void discard(int k){parts[k]={parts[k].at,{},parts[k].src,-1,1};spare.add(k);}
static int place(){if(!spare.n)return parts.add({});const int k=spare[--spare.n];spareSeen=mn(spareSeen,spare.n);return k;}
// What a section rests and strikes with: its few largest parts, kept at the
// front of its list. The rest go along with them.
constexpr int bearers=7;
static void heaviestFirst(int id){
 int best[bearers],n=0;float size[bearers];
 for(int k=bodies[id].first;k>=0;k=parts[k].next){
  const V h=parts[k].h;const float s=h.x*h.y+h.y*h.z+h.x*h.z;int j=n<bearers?n++:s>size[bearers-1]?bearers-1:-1;if(j<0)continue;
  while(j&&size[j-1]<s){size[j]=size[j-1];best[j]=best[j-1];--j;}size[j]=s;best[j]=k;
 }
 int head=-1,tail=-1;auto link=[&](int k){if(tail<0)head=k;else parts[tail].next=k;tail=k;};
 int next=bodies[id].first;const int first=next;(void)first;
 // The chosen are unhooked by a mark in their paint, which such parts never use.
 for(int j=0;j<n;j++)parts[best[j]].paint=~0u;
 int rest=-1,end=-1;for(int k=next;k>=0;k=next){next=parts[k].next;if(parts[k].paint==~0u)continue;if(end<0)rest=k;else parts[end].next=k;end=k;}
 for(int j=0;j<n;j++){parts[best[j]].paint=0;link(best[j]);}
 parts[tail].next=rest;if(end>=0)parts[end].next=-1;
 bodies[id].first=head;
}
// What falls past a standing neighbour bruises it: a few dozen gouges in its
// face and no more, though a low roof that is landed on can still be crushed.
struct Bruise {int owner,n,at;bool tall;};static Bruise bruises[64];
static bool spared(int owner,bool face){
 auto& b=bruises[owner&63];
 if(b.owner!=owner||frame-b.at>900){
  b={owner,0,frame,false};for(int k=ownerStart[owner];k<ownerStart[owner+1]&&!b.tall;k++)b.tall=boxes[ownerRows[k]].group%100>7;
 }
 if(b.n>=(face||b.tall?26:150))return true;
 grazed=face||b.tall;++b.n;b.at=frame;return false;
}
// Lodged high up between the neighbours: it crumbles until the heap lies low.
static bool wedged(const Rigid& b){return b.group>=0&&b.group<fronts.n&&b.rest>9&&b.age>1.2f&&b.p.y-b.ext.y>fronts[b.group].pivot.y+2.6f;}
// Caught on the face of a taller neighbour, far above any heap. It slides off,
// and what will not slide goes to dust.
static bool lodged(const Rigid& b){return b.lane>=sectionLane&&!b.core&&b.group>=0&&b.group<fronts.n&&b.p.y-b.ext.y>fronts[b.group].pivot.y+14;}
static int dustedAt,dustedN;
static bool unhook(int i,const Answer& a){
 auto& b=bodies[i];if(b.pinned||b.asleep||b.rest<9||b.age<.6f||!lodged(b))return false;
 if(dustedAt!=frame){dustedAt=frame;dustedN=0;}
 const U s=mix(U(i)*409u+U(frame)*23u);
 if(b.delay<2.5f||dustedN>=5){V out{a.normal.x,0,a.normal.z};b.delay+=1;b.rest=b.quiet=0;b.v+=norm(out+V{noise(s)-.5f,0,noise(s+1)-.5f})*(1.6f+2*noise(s+2));return true;}
 ++dustedN;puff({b.p,clamp(.3f+.3f*longest(b.half),.3f,1.1f),0x94897a,PuffVisualOnly|1048576u|3u,b.v*.3f});
 changed06(i);const Rigid was=b;for(int k=was.first;k>=0;){const int next=parts[k].next;discard(k);k=next;}
 const int k=place();parts[k]={was.center,{.05f,.05f,.05f},was.base,-1};b.first=k;b.half=b.ext={.05f,.05f,.05f};b.mass=.05f;b.lane=0;b.chip=true;b.rest=b.quiet=0;b.delay=0;return true;
}
// Classify the actual collapse, not the accumulated damage to a building.
static bool majorCollapse(const Rigid& b){
 return building(b.owner)&&b.owner>=70000&&!b.vehicle&&!b.pinned&&!b.core&&
        b.collapse>0&&b.collapse<=fronts.n&&fronts[b.collapse-1].masonry>=32.f;
}

static bool landed(const Rigid& b){
 if(!majorCollapse(b)||b.first<0||b.buried)return false;
 const float foot=owners[b.owner-firstOwner].foot;
 float y=foot;
 Mound::top(b.p.x,b.p.z,y);
 if(b.p.y-b.ext.y>y+.22f||b.p.y-b.ext.y<foot-.45f)return false;
 if(b.anchor<-1&&boxes[-2-b.anchor].group)return false;
 if(b.anchor>=0&&bodies[b.anchor].pinned)return false;
 for(int k=b.first;k>=0;k=parts[k].next)if(!masonry(parts[k].src))return false;
 return true;
}
static float ground(const Rigid& b){
 if(!landed(b))return 0;
 const float small=longest(b.half)<.16f?.25f:0;
 return b.anchor>=0?.90f:(b.lane>=sectionLane?.34f:.42f)+small;
}
// A crushing impact can grind the underside of a slab into the bed.
// Retain the entire upper face. Spread the crushed layer under its own
// footprint, leaving the slab intact if a corner bridges a gap.
static void bed(const Rigid& parent,V& p,V& h,int row,const Answer& a){
 if(!a.floor||a.force<3||a.normal.y<.7f||!masonry(row))return;
 const V up=parent.r.back({0,1,0});
 const int k=majorAxis(mag(up));
 const float rise=ab(axis(up,k)),thick=axis(h,k);
 if(rise<.985f||thick<.055f)return;
 const V at=parent.p+parent.r.turn(p-parent.center);
 const V ext=parent.r.extent(h);
 const float foot=owners[parent.owner-firstOwner].foot;
 const int x0=Mound::at(at.x-ext.x),x1=Mound::at(at.x+ext.x);
 const int z0=Mound::at(at.z-ext.z),z1=Mound::at(at.z+ext.z);
 if((x1-x0+1)*(z1-z0+1)>196)return;
 const float cell=Mound::cellSize;
 const float depth=mn(.14f,thick*.85f);
 int n=0;
 auto sites=[&](bool commit){
  for(int z=z0;z<=z1;z++)for(int x=x0;x<=x1;x++){
   V q{(x+.5f)*cell,at.y,(z+.5f)*cell};
   V normal=parent.r.col(k)*(axis(up,k)>0?1.f:-1.f);
   q.y-= (thick+dot(q-at,normal))/rise;
   V d=mag(parent.r.back(q-at));
   if(axis(d,(k+1)%3)>axis(h,(k+1)%3)||axis(d,(k+2)%3)>axis(h,(k+2)%3))continue;
   if(!commit){
    auto* s=Mound::spot(x,z,true);
    if(!s||!Mound::open(*s,x,z,foot)||ab(q.y-s->base-s->h)>.14f)return false;
    ++n;
   }else Mound::pour(q,4*volume(h)*depth/(thick*n),boxes[row].rgb,materialOf(row),foot);
  }
  return true;
 };
 if(!sites(false)||!n||4*volume(h)/thick>1.25f*n*cell*cell)return;
 sites(true);
 setAxis(p,k,axis(p,k)+(axis(up,k)>0?1:-1)*depth*.5f);
 setAxis(h,k,thick-depth*.5f);
}
static bool shatter(int i,const Answer& a,bool sure=false){
 const int stage=bodies[i].lane;if(!sure&&stage!=sectionLane&&stage!=lumpLane)return false;
 if(!sure){const Rigid& b=bodies[i];
  if(b.core||b.asleep||b.pinned||parts[b.first].next<0)return stage==sectionLane;
  if(stage==sectionLane?!a.count||(a.force<2.2f&&b.rest<6):!wedged(b)&&(a.force<7.5f||b.age<.12f))return stage==sectionLane;}
 if(brokenAt!=frame){brokenAt=frame;brokenN=0;brokenParts=0;}
 if(!sure&&brokenParts>(stage==sectionLane?1500.f:700.f)||(stage==lumpLane&&(moving>2600||brokenN>(wedged(bodies[i])?2:8))))return stage==sectionLane;
 const Rigid parent=bodies[i];
 const bool large=majorCollapse(parent);
 // Keep adjacent pieces in the same falling section until they strike.
 // Their individual faces remain available for later cuts and collisions.
 if(large&&!sure&&!a.floor&&a.struck<0&&a.wake<0)return stage==sectionLane;
 const float aim=sure?.80f:stage==sectionLane?(large?2.65f:1.75f)*mn(1.6f,grainOf(parent.owner)):.95f;
 int n[3];V size;for(int k=0;k<3;k++){n[k]=int(clamp(fl(2*axis(parent.half,k)/aim+.6f),1,4));setAxis(size,k,2*axis(parent.half,k)/n[k]);}
 if(n[0]*n[1]*n[2]<2)return false;
 ++brokenN;Lump lumps[65];for(auto& l:lumps)l={-1,0};
 const V low=parent.center-parent.half;const U seed=mix(U(i)*193u+U(frame)*19u);
 auto cut=[&](int k,int j){return axis(low,k)+axis(size,k)*(j+(j?(noise(seed+U(k)*13u+U(j)*5u)-.5f)*.42f:0.f));};
 auto slot=[&](int k,float v){int j=int(clamp(fl((v-axis(low,k))/axis(size,k)),0,n[k]-1));if(j&&v<cut(k,j))--j;else if(j+1<n[k]&&v>=cut(k,j+1))++j;return j;};
 changed06(i);int next=parent.first;bool reused=false;int glass=0;
 // Keep the pieces in the falling section until they reach a real surface.
 // A part that reaches across a break is cut there. The rest keep their place.
 struct Bit {V p,h;};Bit stack[48];
 while(next>=0){
  const int k0=next;next=parts[k0].next;++brokenParts;const Part whole=parts[k0];int node=k0,top=0;const int m=materialOf(whole.src);
  stack[top++]={whole.at,whole.h};
  while(top){
   Bit q=stack[--top];
   if(large&&m==5&&noise(seed+U(k0)*7u+U(top))<.72f){if(++glass<4)puff({parent.p+parent.r.turn(q.p-parent.center),.34f,boxes[whole.src].rgb,5u|PuffVisualOnly,parent.v*.3f});continue;}
   // Crumbs go up in the dust, larger ones where there is a great deal falling.
   if(large&&longest(q.h)<(stage==sectionLane?moving>2600?.10f:.05f:.075f))continue;
   bool halved=false;
   if(top<46)for(int k=0;k<3&&!halved;k++){
    const float from=axis(q.p,k)-axis(q.h,k),to=axis(q.p,k)+axis(q.h,k);const int j=slot(k,from+.01f);if(j+1>=n[k])continue;
    const float c=cut(k,j+1)+(noise(seed+U(k0)*3u+U(k))-.5f)*.24f;if(c<=from+.11f||c>=to-.11f)continue;
    Bit u=q,v=q;setAxis(u.p,k,(from+c)*.5f);setAxis(u.h,k,(c-from)*.5f);setAxis(v.p,k,(c+to)*.5f);setAxis(v.h,k,(to-c)*.5f);
    stack[top++]=v;stack[top++]=u;halved=true;
   }
   if(halved)continue;
   int which=slot(0,q.p.x)+4*slot(1,q.p.y)+16*slot(2,q.p.z);
   if(exposedTrial&&large&&!sure){
    const V hit=parent.center+parent.r.back(a.impact-parent.p);
    const V gap=most({},mag(q.p-hit)-q.h);
    if(dot(gap,gap)>1.44f)which=64;
    bed(parent,q.p,q.h,whole.src,a);
   }
   if(!exposedTrial){
    // Only the masonry at the actual contact can become the base of
    // a major collapse. Leave the exposed fragments in their own bodies.
    if(large&&a.floor&&masonry(whole.src)&&a.support<0&&
       (a.support==-1||!boxes[-2-a.support].group)&&noise(seed+U(which)*41u)>.32f){
     const V at=parent.p+parent.r.turn(q.p-parent.center);
     const V extent=parent.r.extent(q.h);
     const float foot=owners[parent.owner-firstOwner].foot;
     V base=at-V{0,extent.y,0};
     if(base.y>=foot-.4f&&Mound::pour(base,8*volume(q.h),boxes[whole.src].rgb,m,foot))continue;
   }
   }
   auto& l=lumps[which];
   if(l.id<0){if(reused)l.id=body(whole.src,false);else{l.id=i;reused=true;const int row=whole.src;Rigid b{};b.first=-1;b.base=row;b.r=flat;b.anchor=-1;b.center={1e7f,1e7f,1e7f};b.half=-b.center;bodies[i]=b;}}
   ++l.n;auto& b=bodies[l.id];if(node<0)node=place();
   parts[node]={q.p,q.h,whole.src,b.first};b.first=node;node=-1;
   b.center=least(b.center,q.p-q.h);b.half=most(b.half,q.p+q.h);
   const float mass=Patch::massOf(whole.src,q.h);if(mass>b.mass)b.material=m;b.mass+=mass;
  }
  if(node>=0)discard(node);
 }
 for(auto& l:lumps)owners[parent.owner-firstOwner].kept+=l.id>=0;
 if(!reused){ // nothing worth keeping
  const int k=place();auto& b=bodies[i];parts[k]={parent.center,{.04f,.04f,.04f},parent.base,-1};b=parent;b.first=k;b.half=b.ext={.04f,.04f,.04f};b.mass=.035f;b.lane=scrapLane;b.chip=true;return true;
 }
 V out{parent.p.x-a.impact.x,0,parent.p.z-a.impact.z};const float hit=mn(a.force,26.f);
 for(auto& l:lumps)if(l.id>=0){
  auto& b=bodies[l.id];b.owner=parent.owner;b.story=parent.story;b.group=parent.group;
  seal(l.id);Patch::remap(l.id,parent);if(l.n>bearers)heaviestFirst(l.id);
  const U s=mix(seed+U(l.id)*31u);V arm=b.p-parent.p;arm.y=0;
  // The ground takes the fall out of what strikes it and throws some sideways.
  const V side=norm(arm+out*.3f+(parent.group>=0&&parent.group<fronts.n?fronts[parent.group].lean:V{})*.5f+V{noise(s)-.5f,0,noise(s+1)-.5f});
  const float low01=clamp((parent.p.y+parent.ext.y-b.p.y)/mx(.5f,2*parent.ext.y),0,1);
  b.v=b.v*(1-.45f*low01)+side*(hit*(.10f+.26f*noise(s+2)));if(b.v.y>-1&&low01>.6f)b.v.y+=hit*.07f*noise(s+3);
  const float tumble=clamp(1.5f/(1+b.mass*.2f),.15f,1.f);
  b.spin+=(noise(s+4)-.5f)*3.6f*tumble;b.roll+=(noise(s+5)-.5f)*5.4f*tumble;b.spinPitch+=(noise(s+6)-.5f)*5.4f*tumble;
  b.lane=!sure&&stage==sectionLane||(wedged(parent)&&l.n>1&&longest(b.half)>.45f)?lumpLane:scrapLane;b.core=false;b.age=.3f;b.freeAt=.31f;b.delay=0;
 }
 ++secondary;signal(Scattering,a.impact,parent.material,mn(.99f,.06f*a.force));
 return true;
}
