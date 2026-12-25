// Rubble as ground. What a building is made of fills a mound where it comes
// down. The mound slumps to its natural slope, flows round what still stands and
// buries what lies beneath it, so only the pieces in its skin are pieces. People
// climb it, cars drive on it and falling things land on it.
namespace Mound {
constexpr int side=32,most=768;constexpr float cellSize=.75f,sunk=.12f;
enum : B {Unseen,Open,Shut};
struct Spot {float base,h,due;B state,kind,tone[3];};
struct Tile {int x,z,next,busy,built;bool stale;float low,high;Draw* skin;int room,n[3];Spot spot[side*side];};
static Tile* all[most];static int count,made,lookup[1024];static double heaped;
static U slotOf(int x,int z){return (U(x)*73856093u^U(z)*83492791u)>>4&1023u;}
static Tile* find(int x,int z){for(int i=lookup[slotOf(x,z)];i;i=all[i-1]->next)if(all[i-1]->x==x&&all[i-1]->z==z)return all[i-1];return nullptr;}
static Tile* need(int x,int z){
 if(Tile* t=find(x,z))return t;if(count>=most)return nullptr;
 if(count==made)all[made++]=make<Tile>(1);
 Tile* t=all[count++];Draw* skin=t->skin;const int room=t->room;__builtin_memset(t,0,sizeof(Tile));t->skin=skin;t->room=room;t->x=x;t->z=z;
 int& head=lookup[slotOf(x,z)];t->next=head;head=count;return t;
}
static int buried;
static void reset(){count=0;heaped=0;buried=0;for(int& i:lookup)i=0;}
static int at(float v){return int(__builtin_floorf(v/cellSize));}
static Spot* spot(int x,int z,bool create=false,Tile** tile=nullptr){
 Tile* t=create?need(x>>5,z>>5):find(x>>5,z>>5);if(tile)*tile=t;return t?&t->spot[(z&31)*side+(x&31)]:nullptr;
}
// The street, the yard or the ground floor under one place. Nothing flows into a
// building that stands, or lies on water.
static void survey(Spot& s,int x,int z,float near){
 const V p{(x+.5f)*cellSize,near,(z+.5f)*cellSize};float best=-1000;bool wall=false;
 query(p,{.28f,3.4f,.28f},[&](int row){
  if(removed[row]==1)return;const Box& b=boxes[row];const int owner=b.group/100;const float top=mapMode&&(b.flags&4096u)?World::topAt(row,p.x,p.z):b.p.y+.5f*b.s.y;
  // Ground, not a kiosk, a hedge or a parked thing: those are buried, never stood on.
  if(!b.group){if(top<=near+.55f&&(b.flags&255)!=8&&mn(b.s.x,b.s.z)>.9f)best=mx(best,top);return;}
  if(StreetBreak::building(owner)&&!lost[owner]){if(top>near+1.1f&&b.p.y-.5f*b.s.y<near+2.2f&&b.s.y>.9f)wall=true;return;}
  if(top<=near+.35f&&mn(b.s.x,b.s.z)>.6f)best=mx(best,top);
 });
 s.state=wall||best<-900?Shut:Open;s.base=best;
}
static bool open(Spot& s,int x,int z,float near){if(s.state==Unseen)survey(s,x,z,near);return s.state==Open;}
static void wake(Tile* t){t->busy=mx(t->busy,40);t->stale=true;}
static void stir(Spot& s,U rgb,float share){for(int k=0;k<3;k++)s.tone[k]=B(clamp(s.tone[k]+(float((rgb>>(16-8*k))&255)-s.tone[k])*share,0,255));}
// Solid stuff comes down here. It lies a good deal looser than it was built.
static void pour(V p,float bulk,U rgb,int material,float ground){
 if(bulk<=0)return;
 const int cx=at(p.x),cz=at(p.z);
 for(int ring=0;ring<=9;ring++)for(int k=0;k<(ring?8:1);k++){
  const float a=k*.7853982f+ring*.4f;const int x=cx+int(sinf(a)*ring*1.4f),z=cz+int(cosf(a)*ring*1.4f);
  Tile* t;Spot* s=spot(x,z,true,&t);if(!s)return;if(!open(*s,x,z,ground))continue;
  const float up=bulk*1.55f/(cellSize*cellSize);heaped+=bulk*1.55f;
  stir(*s,rgb,s->h+s->due<.01f?1.f:clamp(up/(s->h+s->due+up)*3,.05f,1));
  if(material==3||material==6||material==4)s->kind=B(material);else if(noise(U(x)*31u+U(z)*17u+U(frame))<.6f)s->kind=0;
  s->due+=up;wake(t);return;
 }
}
static float surface(int x,int z,float otherwise){Spot* s=spot(x,z);return s&&s->state==Open?s->base+s->h:otherwise;}
// The top of the mound at one place, between the middles of its cells.
static bool top(float px,float pz,float& y,V* normal=nullptr){
 if(!count)return false;const int cx=at(px),cz=at(pz);const Spot* own=spot(cx,cz);if(!own||own->h<.03f)return false;
 const float mine=own->base+own->h,fx=px/cellSize-.5f,fz=pz/cellSize-.5f;const int x=int(__builtin_floorf(fx)),z=int(__builtin_floorf(fz));const float u=fx-x,v=fz-z;
 const float a=surface(x,z,mine),b=surface(x+1,z,mine),c=surface(x,z+1,mine),d=surface(x+1,z+1,mine);
 y=(a*(1-u)+b*u)*(1-v)+(c*(1-u)+d*u)*v;
 if(normal)*normal=norm(V{-((b-a)*(1-v)+(d-c)*v)/cellSize,1,-((c-a)*(1-u)+(d-b)*u)/cellSize});
 return true;
}
// Where somebody is brought up to when the heap has risen round them.
static float risen(V foot){
 float y;const Spot* s=count?spot(at(foot.x),at(foot.z)):nullptr;
 return s&&s->state==Open&&foot.y>s->base-.6f&&top(foot.x,foot.z,y)&&y>foot.y?y-foot.y:0;
}
static bool hits(V p,V h){float y;return top(p.x,p.z,y)&&y>p.y-h.y+.30f&&y-9<p.y+h.y;}
static bool ray(V o,V d,float& dist,V& n){
 if(!count)return false;float last=0;
 for(float t=0;t<dist&&t<260;t+=.35f){V p=o+d*t;float y;V m;if(top(p.x,p.z,y,&m)&&p.y<y&&p.y>y-3.f){float a=last,b=t;for(int k=0;k<6;k++){const float c=.5f*(a+b);p=o+d*c;if(top(p.x,p.z,y)&&p.y<y)b=c;else a=c;}dist=b;n=m;return true;}last=t;}
 return false;
}
static V lowest(const Rigid& b,const Part& a);static bool carries(const Rigid& b);static void swallow(int i,float share);static void step();static bool judge(int i);static void review();
static void slump(){
 for(int i=0,n=count;i<n;i++){
  Tile& t=*all[i];if(t.busy<=0)continue;--t.busy;float flow=0;bool moved=false;
  for(int j=0;j<side*side;j++){
   Spot& s=t.spot[j];if(s.due<=0)continue;const float rise=mn(s.due,.05f+s.due*.06f);s.h+=rise;s.due-=rise;moved=true;
  }
  for(int j=0;j<side*side;j++){
   Spot& s=t.spot[j];if(s.h<=0)continue;const int x=t.x*side+(j&31),z=t.z*side+(j>>5);
   for(int k=0;k<4;k++){
    const int nx=x+(k==0)-(k==1),nz=z+(k==2)-(k==3);const bool inside=(nx>>5)==t.x&&(nz>>5)==t.z;Tile* o=&t;
    Spot* q=inside?&t.spot[(nz&31)*side+(nx&31)]:spot(nx,nz,true,&o);if(!q)continue;
    const float limit=cellSize*(.50f+.22f*noise(U(x+nx)*271u+U(z+nz)*613u)),steep=s.base+s.h-(q->state==Open?q->base+q->h:s.base);
    if(steep<=limit||!open(*q,nx,nz,s.base))continue;
    const float gap=s.base+s.h-q->base-q->h-limit;if(gap<=.002f)continue;const float go=mn(s.h,gap*.24f);
    const U rgb=U(s.tone[0])<<16|U(s.tone[1])<<8|s.tone[2];stir(*q,rgb,q->h<.02f?1.f:clamp(go/(q->h+go)*1.6f,0,1));if(q->h<.05f||noise(U(frame)*3u+U(j))<.04f)q->kind=s.kind;
    s.h-=go;q->h+=go;flow+=go;if(go>.004f){if(!inside&&o->busy<30&&go>.012f)wake(o);}
   }
  }
  // A trickle is left to die away, or a great heap would never lie still.
  if(moved||flow>.12f)wake(&t);else if(flow>.01f)t.stale=true;
 }
}
// Its skin: a dark bed so nothing shows through, and lumps of every size on it.
static void dress(Tile& t){
 constexpr int each=9;if(!t.skin){t.room=side*side*each;t.skin=(Draw*)alloc(sizeof(Draw)*t.room);}
 t.stale=false;t.built=frame;t.low=1e9f;t.high=-1e9f;int n=0;
 auto shade=[](const Spot& s,float dust,float gain){U v=0;constexpr float grey[]={158,149,136};for(int k=0;k<3;k++)v=v<<8|U(clamp((s.tone[k]+(grey[k]-s.tone[k])*dust)*gain,0,255));return v;};
 auto put=[&](V p,V h,U rgb,U mat,float yaw,float tilt,float pitch){t.skin[n++]={p,h,(rgb&0xffffffu)|0x0d000000u,mat|U(int(pitch*8192.f)&65535)<<16,yaw,tilt};};
 for(int pass=0;pass<3;pass++){
  for(int j=0;j<side*side;j++){
   const Spot& s=t.spot[j];if(s.h<.03f)continue;const int x=t.x*side+(j&31),z=t.z*side+(j>>5);const float y=s.base+s.h;U seed=mix(U(x)*7919u+U(z)*104729u);auto r=[&]{seed=seed*1664525u+1013904223u;return (seed>>8)*(1.f/16777216.f);};
   const V mid{(x+.5f)*cellSize,y,(z+.5f)*cellSize};
   auto place=[&](float a,float b){V p{mid.x+(a-.5f)*cellSize*1.1f,y,mid.z+(b-.5f)*cellSize*1.1f};float q;if(top(p.x,p.z,q))p.y=q;return p;};
   if(pass==0){
    t.low=mn(t.low,s.base);t.high=mx(t.high,y);if(s.h<.10f)continue;const float d=mn(s.h+.2f,1.7f);
    put({mid.x,y-.5f*d-.07f,mid.z},{cellSize*.56f,.5f*d,cellSize*.56f},shade(s,.45f,.60f+.1f*r()),0,r()*.5f,(r()-.5f)*.24f,(r()-.5f)*.24f);
   }else if(pass==1){
    seed+=77u;const float big=.21f+.24f*r()*r(),flat=.35f+.55f*r();if(s.h>.16f)put(place(r(),r())+V{0,-.10f*big,0},{big,big*flat*.8f,big*(.55f+.45f*r())},shade(s,.30f+.4f*r(),.80f+.36f*r()),s.kind==3?3:0,r()*6.283f,(r()-.5f)*1.1f,(r()-.5f)*1.1f);
    if(s.h>.7f&&r()<.055f){const V at=place(r(),r());V m{0,1,0};float q;top(at.x,at.z,q,&m);const float w=r()*6.283f;const V ex{cosf(w),0,-sinf(w)},ez{sinf(w),0,cosf(w)};put(at-V{0,.02f,0},{.45f+.50f*r(),.08f+.05f*r(),.35f+.35f*r()},shade(s,.5f+.3f*r(),.95f+.2f*r()),0,w,-dot(m,ex)+(r()-.5f)*.22f,dot(m,ez)+(r()-.5f)*.22f);}
   }else{
    seed+=991u;const int k=1+int(3.4f*r()*mn(1.f,s.h/.22f)+.3f);
    for(int i=0;i<k;i++){const float g=.045f+.13f*r()*r();put(place(r(),r())+V{0,.02f,0},{g*(1+r()),g*(.4f+.5f*r()),g*(.6f+.6f*r())},shade(s,.15f+.6f*r(),.72f+.55f*r()),s.kind==3&&r()<.7f?3:0,r()*6.283f,(r()-.5f)*1.3f,(r()-.5f)*1.3f);}
    const float odd=r();
    if(odd<.05f&&s.h>.2f)put(place(r(),r())+V{0,.06f,0},{.35f+.65f*r(),.028f,.05f},0x86684au,6,r()*6.283f,(r()-.5f)*.9f,0);
    else if(odd<.085f&&s.h>.35f)put(place(r(),r())+V{0,.10f,0},{.4f+.6f*r(),.014f,.014f},0x5d4436u,4,r()*6.283f,.25f+1.0f*r(),0);
   }
  }
  t.n[pass]=n;
 }
}
static void draw(){
 int redone=0;
 for(int i=0;i<count;i++){
  Tile& t=*all[i];if(t.stale&&redone<(t.built?3:14)&&(!t.built||frame-t.built>5||t.busy<2)){dress(t);++redone;}
  if(!t.built||!t.n[0]&&!t.n[2])continue;
  const V mid{(t.x+.5f)*side*cellSize,.5f*(t.low+t.high),(t.z+.5f)*side*cellSize},d=mid-camera.eye;const float r=17.5f+.5f*(t.high-t.low),far=dot(d,d);
  if(!inView(d,r,far))continue;
  int n=far<(70+r)*(70+r)?t.n[2]:far<420.f*420.f?t.n[1]:t.n[0];if(submitted+n>MAX_DRAW){overflowCount+=n;n=MAX_DRAW-submitted;}
  if(n>0){__builtin_memcpy(visible+submitted,t.skin,n*sizeof(Draw));submitted+=n;}
 }
}
}
