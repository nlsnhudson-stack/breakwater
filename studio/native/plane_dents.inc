// What a machine gun does to an aircraft: it marks it. A bullet leaves a dent in the
// skin from outside and in the lining from inside, and nothing else; holes are for
// rockets, charges and flak. The dents of a fuselage are kept as a map that runs round
// it and along it, once for the skin and once for whatever is inside, each with how far
// from the middle the struck surface lies, so that a seat does not wear the wall's.
// They are only shown: nothing in the flying, a save or a replay depends on them.
namespace PlaneDents {
constexpr int wide=1024,tall=4096,kept=3,most=4096;constexpr float turn=6.2831853f,reach=5.f;
struct Dent {V p;float size;int age;B in;};
struct Skin {const State* of;int model,age,n,baked,lo,hi;U used,tex;V p;B* map;Dent* list;};
static Skin skins[kept];
struct Inside {V* p;U* ix;int* from;int bins,longs;float z0;};static Inside insides[count]; // every triangle of the lining, by where along the cabin it is
constexpr float bin=.5f;
static float stretch(int id){return length(id)*1.04f;}
static void keep(const Model& m,int id,const B* data){
 if(!mapMode||single[id])return;auto& s=m.spec;const U* ix=(const U*)(data+s.vertices*32);const U a0=s.sections[0]+s.sections[1],a1=s.indices;if(a1<=a0)return;
 auto& k=insides[id];auto at_=[&](U i){return *(const V*)(data+32*ix[i]);};k.z0=-.5f*length(id)-2;k.bins=int((length(id)+4)/bin)+1;
 k.p=make<V>(a1-a0);k.from=make<int>(k.bins+2);memset(k.from,0,sizeof(int)*(k.bins+2));
 auto which=[&](U i){const float a=at_(i).z,b=at_(i+1).z,c=at_(i+2).z,lo=mn(a,mn(b,c)),hi=mx(a,mx(b,c));return hi-lo>bin?k.bins:int(clamp((lo-k.z0)/bin,0,k.bins-1));};
 for(U i=a0;i+2<a1;i+=3)++k.from[which(i)+1];for(int b=0;b<=k.bins;b++)k.from[b+1]+=k.from[b];
 int* next=make<int>(k.bins+1);memcpy(next,k.from,sizeof(int)*(k.bins+1));for(U i=a0;i+2<a1;i+=3){const int w=which(i),o=3*next[w]++;for(int e=0;e<3;e++)k.p[o+e]=at_(i+e);}dealloc(next);
}
// The first surface inside that a line meets.
static bool meet(int id,V eye,V d,float& t,V& n){
 const auto& k=insides[id];if(!k.p)return false;bool any=false;
 auto look=[&](int b){for(int i=k.from[b];i<k.from[b+1];i++){const V a=k.p[3*i],u=k.p[3*i+1]-a,v=k.p[3*i+2]-a,h=cross(d,v);const float w=dot(u,h);if(ab(w)<1e-9f)continue;const float f=1/w;const V s=eye-a;const float x=f*dot(s,h);if(x<0||x>1)continue;const V q=cross(s,u);const float y=f*dot(d,q);if(y<0||x+y>1)continue;const float g=f*dot(v,q);if(g>.05f&&g<t){t=g;n=cross(u,v);any=true;}}};
 look(k.bins);const float end=eye.z+d.z*mn(t,length(id)+4.f);const int b0=int(clamp((mn(eye.z,end)-k.z0)/bin-1,0,k.bins-1)),b1=int(clamp((mx(eye.z,end)-k.z0)/bin,0,k.bins-1));for(int b=b0;b<=b1;b++)look(b);
 if(any){n=norm(n);if(dot(n,d)>0)n=-n;}return any;
}
static void stamp(Skin& s,const Dent& e){
 const float r=mx(.12f,__builtin_sqrtf(e.p.x*e.p.x+e.p.y*e.p.y)),mu=r*turn/wide,mv=stretch(s.model)/tall,ring=e.size*1.7f;
 const float u=(atan2f(e.p.y,e.p.x)/turn+.5f)*wide,v=(e.p.z/stretch(s.model)+.5f)*tall;const int du=int(mn(wide*.24f,ring/mu+1)),dv=int(ring/mv+1),cu=fl(u),cv=fl(v);const B far=B(clamp(r/reach*255,0,255));const float key=Phys::noise(U(e.age)*31u+U(cu)*7u+U(cv));
 for(int y=mx(0,cv-dv);y<=mn(tall-1,cv+dv);y++){for(int x=cu-du;x<=cu+du;x++){
   const float a=(x+.5f-u)*mu,b=(y+.5f-v)*mv,g=__builtin_sqrtf(a*a+b*b)/(e.size*(.95f+.05f*sinf(3*atan2f(b,a)+key*9)));if(g>1.7f)continue;B* c=s.map+4*(y*wide+(x&(wide-1)))+(e.in?2:0);
   if(ab(int(c[1])-int(far))>7&&c[1]){c[0]=0;}c[1]=far;if(g<1){const float h=(1-g*g)*(1-g*g)*(.62f+.2f*key);c[0]=B(255-(255-c[0])*(1-h));}}
 }
 s.lo=mn(s.lo,mx(0,cv-dv));s.hi=mx(s.hi,mn(tall-1,cv+dv));
}
// The marks on this one, brought up to the moment it is in now.
static Skin* of(State& a,bool fresh){
 Skin* s=nullptr;for(auto& k:skins)if(k.of==&a&&k.model==a.model&&(replay||len(k.p-a.p)<60+len(a.v)*.2f))s=&k;
 // An aircraft left where it lies is put away somewhere else, with its marks.
 if(!s)for(auto& k:skins)if(k.of&&k.model==a.model&&ab(k.age-a.age)<=3&&len(k.p-a.p)<4)s=&k;
 if(!s){if(!fresh)return nullptr;s=skins;for(auto& k:skins)if(!k.of||k.used<s->used)s=&k;if(!s->map){s->map=make<B>(wide*tall*4);s->list=make<Dent>(most);}s->model=a.model;s->n=s->baked=0;s->age=a.age;memset(s->map,0,wide*tall*4);s->lo=0;s->hi=tall-1;}
 s->of=&a;s->p=a.p;s->used=simTick;
 if(a.age<s->age){memset(s->map,0,wide*tall*4);s->baked=0;s->lo=0;s->hi=tall-1;}
 s->age=a.age;while(s->baked<s->n&&s->list[s->baked].age<=a.age)stamp(*s,s->list[s->baked++]);return s;
}
static void add(State& a,V p,float size,bool in){
 auto& s=*of(a,true);if(replay)return;while(s.n&&s.list[s.n-1].age>a.age)--s.n;s.baked=mn(s.baked,s.n); // another past
 if(s.n==most){memmove(s.list,s.list+most/2,sizeof(Dent)*(most/2));s.n=most/2;s.baked-=most/2;}
 s.list[s.n++]={p,size,a.age,B(in)};of(a,false);
}
static void clear(){for(auto& s:skins){s.of=nullptr;s.used=0;}}
// For the shader: 1 if there is anything to show.
static U show(const State& a){
 if(!mapMode)return 0;Skin* s=of(const_cast<State&>(a),false);if(!s||!s->baked)return 0;using namespace Render::GPU;
 ActiveTexture(T0+17);const bool had=s->tex;if(!had)GenTextures(1,&s->tex);BindTexture(TEX,s->tex);
 if(!had){TexImage2D(TEX,0,0x8058,wide,tall,0,0x1908,0x1401,s->map);TexParameteri(TEX,0x2801,0x2601);TexParameteri(TEX,0x2800,0x2601);TexParameteri(TEX,0x2802,0x2901);TexParameteri(TEX,0x2803,0x812f);}
 else if(s->lo<=s->hi)TexSubImage2D(TEX,0,0,s->lo,wide,s->hi-s->lo+1,0x1908,0x1401,s->map+4*wide*s->lo);
 s->lo=tall;s->hi=-1;ActiveTexture(T0);return 1;
}
}
// A bullet from outside. Where it met the skin there is a dent; a wing or an engine only rings.
static bool dentAt(V p,V dir){
 bool any=false;for(int i=0;i<totalPlanes()&&!any;i++){auto& a=at(i);if(!a.exists||awayFrom(a,p)>length(a.model))continue;
  const int parts_[3]={0,1,int(aftBay)};for(int k=0;k<3&&!any;k++){const int part=parts_[k];if(part&&(!a.snapped||!a.piece[part].away))continue;const auto& b=a.piece[part];const V in=part?b.orient().inverse(p-b.p)+b.pivot:a.orient().inverse(p-a.p);
   if(a.snapped&&shellOwner(a,in.z)!=part)continue;const float r=__builtin_sqrtf(in.x*in.x+in.y*in.y),s=CabinRush::skin(a.model,in.z,atan2f(in.y,in.x));if(s<.12f||ab(r-s)>.24f||emptySkinOf(a,in))continue;
   PlaneDents::add(a,V{in.x*s/r,in.y*s/r,in.z},.062f,false);Aboard::hit(a,in,.12f);any=true;}
 }
 (void)dir;Audio::cue(Audio::Bend,p,.13f);return any;
}
// And one from inside, seen along the line it was aimed on.
static void dentInside(State& a,V eye,V d){
 float t=length(a.model);V n;if(!PlaneDents::meet(a.model,eye,d,t,n))return;const V p=eye+d*t;const auto q=a.orient();
 if(ab(n.z)<.8f&&!emptySkin(p))PlaneDents::add(a,p,.050f,true);
 const V w=a.p+q.rotate(p);puff({w+q.rotate(n)*.03f,.07f,0xffc861u,PuffVisualOnly|PuffSpark|4u,a.v+q.rotate(n)*3.f});Audio::cue(Audio::Bend,w,.16f);Aboard::hit(a,p,.12f);
}
