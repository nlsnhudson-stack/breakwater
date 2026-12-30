// The way round. Whoever is going somewhere heads straight for it until something
// is in the way; then they ask here. The ground about them is felt out a step at a
// time, as far as is needed, and what comes back is a handful of corners to walk by:
// round the building, through the gate, along the hedge. What was felt is kept for a
// few seconds and shared, so a crowd running down one alley costs little more than
// one of them. Part of namespace Crowd (crowd.inc).
namespace Paths {
static float step_=.45f;constexpr U cells=1u<<16;constexpr int nodes=18000,corners=22,routes=220,each=300;
// ---- Vehicles that stand still: the town does not know of them ----------------
struct Still {V p,f;float l,w,h;};static Still still[160];static int stillN;static U stillAt;
static void vehicles(){
 if(U(simTick)-stillAt<8&&stillAt)return;stillAt=U(simTick)|1u;stillN=0;
 auto add=[&](V p,V f,float l,float w,float h){if(stillN<160&&away(p)<175)still[stillN++]={p,norm(V{f.x,0,f.z}),l,w,h};};
 for(int j=0;j<Actors::streetCars;j++){const int i=Actors::nRoad+j;auto& a=Actors::states[i];if(a.hidden||(a.committed&&a.speed>.5f)||(Actors::dents[i].missing&(1u<<Coach::Street::Floor)))continue;auto& s=Coach::Street::plan(Actors::seeds[i].kind);add(a.p,a.dir,s.l,s.w,s.roof);}
 for(int k=0;k<1+int(split);k++){auto& u=k?guest:user;if(u.mode==2&&ab(u.v)<1){const V h=motorHalf();add(u.eye-V{0,1.12f,0},forward(u.yaw),mx(h.x,h.z),mn(h.x,h.z),1.5f);}}
}
static int vehicle(V p,float r=.21f){
 for(int i=0;i<stillN;i++){auto& s=still[i];const V d=p-s.p;if(d.y>s.h||d.y<-1.7f)continue;const float x=ab(dot(d,s.f)),z=ab(d.x*s.f.z-d.z*s.f.x);if(x<s.l+r&&z<s.w+r)return i;}
 return -1;
}
// ---- What the ground is like ---------------------------------------------------
struct Cell {int x,z,band;U when;float y;};static Cell* cell_; // y is -1000 where nobody can stand
static int felt; // how many have been felt out this tick
static U hashOf(int x,int z,int b){U h=U(x)*73856093u^U(z)*19349663u^U(b)*83492791u;h^=h>>15;h*=0x2c1b3c6du;h^=h>>13;return h&(cells-1);}
// Only the planner can look through a door. Actual steps still collide with
// closed leaves and a blocked door still needs a detour.
static bool doors;
static float stand_(int x,int z,float from){
 const int band=fl(from/.7f+.5f)+(doors?100000:0);Cell& c=cell_[hashOf(x,z,band)];if(c.when&&c.x==x&&c.z==z&&c.band==band&&U(simTick)-c.when<U(each))return c.y;
 ++felt;c={x,z,band,U(simTick)|1u,-1000};V p={x*step_,from,z*step_};const float y=under(p,.95f);if(y<-900||ab(y-from)>(doors?.36f:.62f))return -1000;p.y=y;const float width=doors?.21f:.2f;if(vehicle(p)>=0||occupied(p+V{0,1.04f,0},{width,.66f,width},doors))return -1000;return c.y=y;
}
static void shut(V p,float from){const float step_=.45f;for(int i=-1;i<2;i++)for(int k=-1;k<2;k++){const int x=fl(p.x/step_+.5f)+i,z=fl(p.z/step_+.5f)+k,b=fl(from/.7f+.5f);cell_[hashOf(x,z,b)]={x,z,b,U(simTick)|1u,-1000};}}
// Straight across without a corner?
static bool clear(V a,V b){
 V d=b-a;d.y=0;const float l=len(d);const int n=int(l/(doors?.095f:step_*.8f))+1;float y=a.y;
 for(int i=1;i<=n;i++){const V p=a+d*(float(i)/n);const float q=stand_(fl(p.x/step_+.5f),fl(p.z/step_+.5f),y);if(q<-900||ab(q-y)>.5f)return false;
  if(doors&&occupied({p.x,q+1.04f,p.z},{.21f,.66f,.21f},true))return false;
  y=q;}
 return ab(y-b.y)<.9f;
}
// ---- Routes --------------------------------------------------------------------
struct Route_ {U key,when;V to,p[corners];B n;bool part,flight;};static Route_ route_[routes];static int routeAt;
static int held(const Soul& s){return s.trail>0&&route_[s.trail-1].key==s.key?s.trail-1:-1;}
// ---- One search at a time, a little of it each tick ------------------------------
struct Node {int x,z,from,next,slot;float y,g,f;bool done;};static Node* node;static int* heads;static int* heap;static int heapN,nodeN;
static struct {bool on,flight,duty,seat;U key;V at,to;float far,best;int bestN;U since;} job;
static int found,shortOf,asked,longest; // for the checks
static void up(int i){const int n=heap[i];while(i&&node[heap[(i-1)/2]].f>node[n].f){heap[i]=heap[(i-1)/2];node[heap[i]].slot=i;i=(i-1)/2;}heap[i]=n;node[n].slot=i;}
static int pop(){const int out=heap[0],n=heap[--heapN];int i=0;for(;;){int c=2*i+1;if(c>=heapN)break;if(c+1<heapN&&node[heap[c+1]].f<node[heap[c]].f)++c;if(node[heap[c]].f>=node[n].f)break;heap[i]=heap[c];node[heap[i]].slot=i;i=c;}if(heapN){heap[i]=n;node[n].slot=i;}return out;}
static float left(V p){V d=p-job.to;const float up_=ab(d.y);d.y=0;const float l=len(d);return job.flight?mx(0,job.far-l):l+up_*2;}
static void offer(int x,int z,float y,float g,int from){
 const U h=U(hashOf(x,z,0))&8191u;for(int i=heads[h];i>=0;i=node[i].next)if(node[i].x==x&&node[i].z==z&&ab(node[i].y-y)<1.2f){auto& n=node[i];if(g<n.g-.001f&&!n.done){n.f+=g-n.g;n.g=g;n.y=y;n.from=from;up(n.slot);}return;}
 if(nodeN>=nodes)return;const float l=left({x*step_,y,z*step_});node[nodeN]={x,z,from,heads[h],heapN,y,g,g+l*1.18f,false};heads[h]=nodeN;heap[heapN++]=nodeN;up(heapN-1);if(l<job.best){job.best=l;job.bestN=nodeN;}++nodeN;
}
static void begin(const Soul& s){
 if(!node){node=make<Node>(nodes);heads=make<int>(8192);heap=make<int>(nodes);}
 for(int i=0;i<8192;i++)heads[i]=-1;heapN=nodeN=0;const bool flight=s.state==Flee||s.state==Leave;
 job={true,flight,s.unit!=0||s.state==Attend,s.resident&&s.post>=0&&seatPose(places[s.post].pose),s.key,s.p,flight?s.threat:s.aim_,flight?len(V{s.p.x-s.threat.x,0,s.p.z-s.threat.z})+15:0,1e9f,0,U(simTick)};
 doors=job.seat&&(flat2(s.p-job.to)>100||ab(s.p.y-job.to.y)>1);step_=doors?.25f:.45f;
 // From the nearest squares that can be stood in.
 const int x=fl(s.p.x/step_+.5f),z=fl(s.p.z/step_+.5f);bool any=false;for(int r=0;r<4&&!any;r++)for(int i=-r;i<=r;i++)for(int k=-r;k<=r;k++)if(mx(i<0?-i:i,k<0?-k:k)==r){const float y=stand_(x+i,z+k,s.p.y);if(y>-900){offer(x+i,z+k,y,len(V{(x+i)*step_-s.p.x,0,(z+k)*step_-s.p.z}),-1);any=true;}}
 if(!any)job.on=false;
}
static void finish(int at,bool part){
 job.on=false;Soul* s=nullptr;for(int i=0;i<count&&!s;i++)if(souls[i].key==job.key)s=souls+i;if(!s)return;
 static V line[nodes];int n=0;for(int i=at;i>=0;i=node[i].from)line[n++]={node[i].x*step_,node[i].y,node[i].z*step_};for(int i=0;i<n/2;i++){const V t=line[i];line[i]=line[n-1-i];line[n-1-i]=t;}if(!n)return;
 auto& r=route_[routeAt];const int slot=routeAt;routeAt=(routeAt+1)%routes;r={};r.key=s->key;r.when=simTick;r.to=job.flight?s->threat:job.to;r.part=part;r.flight=job.flight;
 if(doors)line[0]=s->p;
 // Only the corners: from each, as far along as can be seen.
 int i=0;while(i<n-1&&r.n<corners){int j=mn(n-1,i+60);while(j>i+1&&!clear(line[i],line[j]))j=j-i>12?i+(j-i)*2/3:j-1;r.p[r.n++]=line[j];i=j;}
 if(!r.n)r.p[r.n++]=line[n-1];if(i<n-1)r.part=true;s->trail=short(slot+1);s->corner=0;s->stuck=false;s->astray=0;s->ask=0;s->barredFrom=part&&!job.flight&&job.best>1.6f?U(simTick)|1u:0;++found;shortOf+=part&&!job.flight;longest=mx(longest,int(simTick-job.since));
}
static void search(int budget){
 felt=0;int turns=0;while(job.on&&felt<budget&&turns++<900){
  if(!heapN||nodeN>=nodes-8){finish(job.bestN,true);return;}
  const int at=pop();Node& n=node[at];if(n.done)continue;n.done=true;const V p={n.x*step_,n.y,n.z*step_};if(left(p)<(job.flight?.01f:job.seat?.81f:.45f)){finish(at,false);return;}
  float y[8];static const int dx[]={1,0,-1,0,1,-1,-1,1},dz[]={0,1,0,-1,1,1,-1,-1};int tight=0;for(int k=0;k<4;k++){y[k]=stand_(n.x+dx[k],n.z+dz[k],n.y);if(y[k]>-900&&ab(y[k]-n.y)>.5f)y[k]=-1000;tight+=y[k]<-900;}
  for(int k=4;k<8;k++)y[k]=y[k-4]>-900&&y[(k-3)%4]>-900?stand_(n.x+dx[k],n.z+dz[k],n.y):-1000;
  const float gx=n.g,yy=n.y;const int x0=n.x,z0=n.z;for(int k=0;k<8;k++){if(y[k]<-900||ab(y[k]-yy)>.5f)continue;float cost=step_*(k<4?1.f:1.4142f)*(1+.22f*tight)+ab(y[k]-yy)*.8f;if(!job.duty){const V q={(x0+dx[k])*step_,y[k],(z0+dz[k])*step_};if(Emergency::inside(q)&&!Emergency::inside(job.at))cost+=2.2f;}offer(x0+dx[k],z0+dz[k],y[k],gx+cost,at);}
 }
 if(job.on&&simTick-job.since>150)finish(job.bestN,true);
}
// Called once a tick, after everybody has moved.
static void run(){
 if(!cell_){cell_=make<Cell>(cells);}if(!count)return;
 // Every step felt out asks whether a wreck is in the way. One with somebody still at
 // the controls has to be placed first, or all of it is worked out again for each step.
 bool any=job.on;for(int i=0;i<count&&!any;i++)any=souls[i].ask==1;if(!any)return;
 struct Placed {Placed(){Flight::placeWrecks();}~Placed(){Flight::leaveWrecks();}} placed;
 for(int k=0;k<3;k++){
  if(!job.on){Soul* s=nullptr;float best=1e9f;for(int i=0;i<count;i++){auto& o=souls[i];if(o.ask!=1)continue;const float d=away(o.p)*(o.unit?.3f:1.f)-float(simTick-o.askedAt)*.4f;if(d<best){best=d;s=&o;}}if(!s)return;s->ask=2;++asked;begin(*s);if(!job.on){s->ask=0;s->askedAt=simTick;s->barredFrom=U(simTick)|1u;continue;}}
  search(k?90:230);if(job.on)return;
 }
}
static void want(Soul& s,V to){if(s.ask||(s.askedAt&&U(simTick)-s.askedAt<70u))return;s.ask=1;s.askedAt=U(simTick)|1u;s.aim_=to;}
// The way to go just now for somebody bound for `to`.
static V along(Soul& s,V to){
 V d=to-s.p;d.y=0;const int k=held(s);
 if(k>=0){auto& r=route_[k];
  if(r.flight||flat2(r.to-to)>2.2f*2.2f||U(simTick)-r.when>60*60)s.trail=0;
  else{while(s.corner<r.n&&flat2(r.p[s.corner]-s.p)<(s.resident?.05f*.05f:s.corner+1<r.n?.55f*.55f:.35f*.35f))++s.corner;
   if(s.corner<r.n){d=r.p[s.corner]-s.p;d.y=0;return Crowd::level(d);}s.trail=0;if(r.part&&flat2(to-s.p)>2)want(s,to);}}
 return flat2(d)<.0001f?s.f:Crowd::level(d);
}
// The way out, for somebody running from something. False while they have none.
static bool escape(Soul& s,V& d){
 const int k=held(s);if(k<0)return false;auto& r=route_[k];if(!r.flight){s.trail=0;return false;}while(s.corner<r.n&&flat2(r.p[s.corner]-s.p)<.6f*.6f)++s.corner;if(s.corner>=r.n){s.trail=0;return false;}d=r.p[s.corner]-s.p;d.y=0;d=Crowd::level(d);return true;
}
// Pushed off the straight line again and again, or stuck: time to ask the way.
static void strayed(Soul& s,V to,int by){
 s.astray=B(by<0?(s.astray?s.astray-1:0):mn(200,s.astray+by));if(s.astray<5)return;
 if(s.trail){if(s.astray<14)return;if(!sharing&&!s.resident)shut(s.p+s.go*.5f,s.p.y);s.trail=0;}
 // Again and again from the same few steps of ground: there is no getting off it for now.
 if(flat2(s.p-s.askedFrom)<1.6f*1.6f){if(++s.balked>=2){s.balked=0;s.astray=0;s.waits=false;s.ask=0;s.aim_=to;s.barredFrom=U(simTick)|1u;return;}}else{s.balked=0;s.askedFrom=s.p;}
 s.askedAt=0;want(s,to);s.astray=0;s.waits=s.ask!=0;
}
static void clearAll(){memset((void*)route_,0,sizeof route_);job.on=false;stillAt=0;if(cell_)memset((void*)cell_,0,cells*sizeof(Cell));}
}
