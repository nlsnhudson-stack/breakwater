// Live. A hit may reach a walker before the physical wall behind them.
// Walkers are independent of solid hull sweeps and do not block vehicles.
namespace People {
namespace C=Actors::Casualties;
namespace S=Actors::Staff06;
namespace F=Actors::LondonFlee;
static bool active(){return !streetMode&&Actors::states;}
static bool visible(V from,V to){
 V d=to-from;float distance=len(d)-.26f;
 if(distance<=0)return true;
 V n;return ray(from,norm(d),distance,n)==-1;
}
static bool pick(V eye,V dir,float& limit,V& normal){
 if(!active())return false;
 bool hit=false;
 auto examine=[&](const Actors::State& a){
  if(a.hidden||C::dead(a))return;
  V mid=a.p+V{0,C::down(a)?.24f:.91f,0},rel=mid-eye;
  float t=dot(dir,rel);if(t<.16f||t>limit+.92f)return;
  V off=dir*t-rel;
  if(dot(off,off)>1.1f)return;
  float y=C::down(a)?.09f:.65f;
  for(int side=-1;side<=1;side++){
   V c=mid+V{0,y*side,0};float along=dot(c-eye,dir);
   V n=eye+dir*along-c;float h=.35f*.35f-dot(n,n);
   if(h<=0)continue;
   float q=along-__builtin_sqrtf(h);
   if(q>.15f&&q<limit){hit=true;limit=q;normal=norm(eye+dir*q-c);}
  }
 };
 for(int i=Actors::nFleet;i<Actors::nAgents;i++)examine(Actors::states[i]);
 for(auto& a:S::states)examine(a);
 return hit;
}
static int impact(const Command& cmd){
 if(!active()||cmd.strength<=0)return 0;
 bool blast=cmd.mode==2||(cmd.mode==1&&cmd.energy>=.7f);
 float radius=clamp(cmd.strength,.35f,60.f);
 float force=blast?clamp(10+radius*6,13,65):clamp(mx(2*len(cmd.d),10+radius*4),4,55);
 int hits=0;float nearest=.55f;int direct=-1;
 for(int i=Actors::nFleet;i<Actors::nAgents;i++){
  auto& a=Actors::states[i];if(a.hidden||(C::dead(a)&&(!blast||C::missing(a))))continue;
  V p=a.p+V{0,clamp(cmd.p.y-a.p.y,.15f,C::down(a)?.35f:1.65f),0};
  V d=p-cmd.p;float r2=dot(d,d);
  if(blast){
   if(r2>=radius*radius||!visible(cmd.p,p))continue;
   float s=force*(1-__builtin_sqrtf(r2)/radius);
   hits+=C::hit(i,cmd.p,norm(d+V{0,.32f,0})*s,s,C::Blast);
  }else if(r2<nearest*nearest){nearest=__builtin_sqrtf(r2);direct=i;}
 }
 if(blast)hits+=S::blast(cmd.p,radius,force,visible);
 else{
  V v=len(cmd.d)>.01f?norm(cmd.d)*force:V{0,force,0};
  if(direct>=0)hits+=C::hit(direct,cmd.p,v,force,C::Direct);
  else hits+=S::direct(cmd.p,v,force);
 }
 if(blast||hits)F::alarm(cmd.p,radius+12);
 return hits;
}
static void drive(V prior,float dt,float entry);
// Optional section before the variable-length marine data. A file without
// the marker leaves venue staff at their original positions.
static Actors::State pending[Actors::Passage::nStaff];
static Phys::Pool<C::Loose> loose;
static void copyParts(Phys::Pool<C::Loose>& dst,Phys::Pool<C::Loose>& src){
 dst.need(src.n);dst.n=src.n;
 if(src.n)memcpy(dst.v,src.v,src.n*sizeof(C::Loose));
}
static bool recorded;
constexpr U magic=0x3146504e;
static void remember(){
 recorded=active()&&S::ready;
 if(recorded){memcpy(pending,S::states,sizeof pending);copyParts(loose,C::extra);}
}
static bool write(H file){
 if(!active())return true;
 if(!S::ready)S::reset();
 U bytes=U(C::extra.n*sizeof(C::Loose));
 U header[2]={magic,U(sizeof pending)+bytes};
 return put(file,header,sizeof header)&&put(file,S::states,sizeof pending)&&
        (!bytes||put(file,C::extra.v,bytes));
}
static bool read(H file,const char* path){
 recorded=false;
 if(!active())return true;
 if(Save06::atPayloadEnd(file,path))return !C::expected;
 U pos=SetFilePointer(file,0,nullptr,1),header[2];
 if(pos==0xffffffffu||!get(file,header,sizeof header))return false;
 if(header[0]!=magic)return !C::expected&&SetFilePointer(file,long(pos),nullptr,0)==pos;
 if(header[1]<sizeof pending||!get(file,pending,sizeof pending))return false;
 for(auto& a:pending)if(!S::valid(a)||!C::claim(a))return false;
 // Old payloads end exactly at the last venue state. Never consume
 // following marine data unless the byte count and references agree.
 U bytes=header[1]-sizeof pending;
 if(bytes!=C::expected*sizeof(C::Loose))return false;
 for(int i=0;i<C::expected;i++)if(!C::slots[i])return false;
 loose.need(C::expected);loose.n=C::expected;
 if(bytes&&!get(file,loose.v,bytes))return false;
 for(int i=0;i<loose.n;i++)
  if(!(Actors::sq(loose[i].p)<1.e9f)||loose[i].speed>=(1u<<30))return false;
 recorded=true;return true;
}
static void restore(){
 if(recorded&&active()){
  memcpy(S::states,pending,sizeof pending);copyParts(C::extra,loose);S::restored();
 }else if(active()&&C::extra.n){
  // Pre-venue saves replace replayed walkers with their original transit
  // poses. Only staff still own parts created while replaying those edits.
  loose.n=0;
  for(auto& a:S::states)if(auto p=C::second(a))a.stride=float(1+loose.add(*p));
  copyParts(C::extra,loose);
 }
 recorded=false;
}
}
