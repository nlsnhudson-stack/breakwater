// Points in the frame of a fitting, never in the frame of the camera.
static Moves::Named steady{"Cabin hold"},protect{"Cabin brace"},direct{"Cabin guide"},crawl{"Cabin crawl"};
struct Aid {float height,inset;U stairs,n;V rail[8];};
static Aid aid[8];static bool loadedAid;
static void readAids(){
 if(loadedAid)return;loadedAid=true;
 for(auto& a:aid){a.height=1;a.inset=0;a.stairs=1;}
 H file=openf("cabin.bin");if(!valid(file))return;
 U magic=0;Aid data[8];
 if(get(file,&magic,4)&&magic==0x31424143&&get(file,data,sizeof data))for(int k=0;k<8;k++){
  auto& a=data[k];if(a.n<=8&&a.height>=.65f&&a.height<=1&&a.inset>=0&&a.inset<=.15f&&a.stairs<=1)aid[k]=a;
 }
 closef(file);
}
static U contact(int hand){
 const int m=steady.get();return m<0?0:Moves::row[m].spare[hand];
}
static float gripPhase(const Rider& r){return mn(1,r.hands.age/Moves::seconds(steady.get()));}
static bool touching(U word,float t){return word&&t*255>=float(word&255)&&t*255<float((word>>8)&255);}
static bool anchored(const Load& l,const Rider& r,int j){
 const int k=r.hands.seat[j];const V p=r.hands.point[j];const auto& a=*l.of;
 return (k<0||bolted(a,k))&&partOf(a,p.z)==partOf(a,r.at.z)&&!A::emptySkinOf(a,p);
}
static int attempts,caught,released;
static void release(Rider& r){
 if(r.hands.mask)++released;const float tired=r.hands.fatigue;r.hands={};r.hands.fatigue=mn(.8f,tired);r.hands.retry=U(simTick)+42;
}
static V handSpace(const Rider& r,V p){
 const V d=p-r.at;return {dot(r.f,d),d.y,dot(cross(r.f,V{0,1,0}),d)};
}
// The top of a seat back, on the side towards whoever is beside it.
static V seatTop(const Load& l,int i,U word,float dx){
 const auto& cfg=aid[l.model];SeatBox b[6];seatBoxes(l.model,i,b);const auto& back=b[1];V p=back.c;p.y+=back.h.y*(2*cfg.height-1);
 p.x+=(dx<0?1.f:-1.f)*mx(0,back.h.x*(1-float(word>>24)/255)-cfg.inset);return p;
}
// The sound skin round a hole is something to hold as well, and the last there is.
template<class T> static void rims(const Load& l,V from,T offer){
 const auto& a=*l.of;if(partOf(a,from.z))return;
 for(int i=0;i<a.tears;i++){const auto& h=a.hole[i];if(ab(h.p.z-from.z)>h.h.z+1.2f||ab(h.p.y-from.y)>h.h.y+1.2f||h.p.x*from.x<-.4f)continue;
  for(int k=0;k<12;k++){const float t=k*.5236f,z=h.p.z+sinf(t)*(h.h.z*1.06f+.07f),y=h.p.y+cosf(t)*(h.h.y*1.06f+.07f),w=atan2f(y,h.p.x),R=A::CabinRush::skin(a.model,z,w)-.07f;if(R>.4f)offer(V{cosf(w)*R,sinf(w)*R,z},-1);}}
}
static void seekGrip(const Load& l,Rider& r,V force){
 const auto& cfg=aid[l.model];++attempts;
 float best[2]={1e5f,1e5f},shortest=.87f;auto& g=r.hands;g.step=0;g.age=0;g.fatigue=0;
 for(int j=0;j<2;j++){
  U word=contact(j);if(!word)continue;
  auto offer=[&](V p,int k){
   V v=handSpace(r,p);const float side=j?1.f:-1.f;
   if(v.x<-.17f||v.z*side<-.06f||v.y<.58f||v.y>1.92f)return;
   const float reach=len(v-V{.07f,r.how==Belted?.97f:1.27f,side*.19f});
   if(reach>.58f&&reach<shortest&&l.model==7&&r.how==Standing&&ab(r.at.x)<.06f&&ab(force.y)<19&&len(force)<26){
    shortest=reach;g.step=p.x<0?-.28f:.28f;
   }
   if(reach>.58f||A::emptySkinOf(*l.of,p)||partOf(*l.of,p.z)!=partOf(*l.of,r.at.z))return;
   if(j&&g.mask&&len(p-g.point[0])<.11f)return;
   const float cost=reach+mn(.12f,mx(-.12f,dot(force,p-r.at)*.004f));
   if(cost<best[j]){best[j]=cost;g.mask|=1u<<j;g.point[j]=p;g.seat[j]=k;}
  };
  for(int i=0;i<l.n;i++){
   const V d=A::centreOfSeat[l.model][i]-r.at;
   if(ab(d.z)>1||ab(d.x)>1.12f||ab(d.y-.55f)>.5f||!l.firm[i])continue;
   offer(seatTop(l,i,word,d.x),i);
  }
  for(U i=0;i<cfg.n;i++)offer(cfg.rail[i],-1);
  rims(l,r.at+V{0,1.2f,0},offer);
 }
 if(g.mask)g.step=0;
 if(!g.mask&&!g.step)g.retry=U(simTick)+15;
}
static bool steadyFeet(const Load& l,Rider& r,V load_,bool danger,float tire=1){
 auto& g=r.hands;
 if(!danger||len(load_)>=26)g.step=0;
 if(!g.mask&&!g.step&&danger&&U(simTick)>=g.retry)seekGrip(l,r,load_);
 // A wide aisle needs a short recovery step before the hands can reach.
 if(g.step){
  const float dx=clamp(g.step-r.at.x,-.024f,.024f);
  V p=r.at+V{dx,0,0};
  if(A::emptySkinOf(*l.of,p)||!A::roomFor(*l.of,p,{0,1,0})){release(r);return false;}
  r.at=p;r.pace=0;if(ab(g.step-p.x)<.002f)seekGrip(l,r,load_);
  if(g.step)return false;
 }
 if(!g.mask)return false;
 const float was=gripPhase(r);g.age+=1/60.f;const float t=gripPhase(r);
 float power=0;
 // For as long as it is needed the hands stay closed, and only then run on to letting go.
 if(danger)for(int j=0;j<2;j++)if(g.mask>>j&1){const U w=contact(j);if(touching(w,t)&&t*255>.5f*(float(w&255)+float((w>>8)&255))){g.age-=1/60.f;break;}}
 for(int j=0;j<2;j++)if(g.mask>>j&1){
  U word=contact(j);
  if(!anchored(l,r,j)||t*255>=float((word>>8)&255)){g.mask&=~(1u<<j);continue;}
  if(touching(word,t)){power+=float((word>>16)&255)/255;if(!touching(word,was))++caught;}
 }
 const float strain=len(load_);
 if(!danger)g.age+=.05f;
 if(!g.mask||strain>48.f||(!power&&g.age>.38f)){release(r);return false;}
 if(power>0)g.fatigue+=tire*mx(0,strain-4.f)/(60*power*16.f);
 if(g.fatigue>=1){release(r);return false;}
 r.pace*=.65f;r.fear=mx(r.fear,.82f);return true;
}
static void graspPose(const Load& l,const Rider& r,int i,F::Stance& k){
 const auto& g=r.hands;if(!g.mask||r.hurt)return;
 const float t=gripPhase(r);Moves::Pins pins={};
 for(int j=0;j<2;j++)if((g.mask>>j&1)&&touching(contact(j),t)){
  pins.hand|=1u<<j;pins.h[j]=handSpace(r,g.point[j])*(1.f/mx(.8f,l.look[i].tall));
 }
 F::Stance pose;if(Moves::take(steady.get(),t,l.look[i].woman>.5f,pose,&pins))
  Moves::over(k,pose,i<l.n?Moves::Arms:Moves::All,mn(1,g.age*8));
}
// Thrown off their feet or drawn along by the air, they catch at whatever goes by.
static void snatch(const Load& l,Rider& r,const Dolls::Doll& d,const Part& s){
 auto& g=r.hands;if(g.mask||g.step||U(simTick)<g.retry||(U(simTick)+r.who)%3)return;const V air=A::airPull(*l.of,r.at+V{0,.9f,0});const float gale=len(air);if(gale<5||(gale>12&&rnd(r.who+73)<.6f))return; // not everybody is quick enough
 const float whole=Moves::seconds(steady.get());
 for(int j=0;j<2;j++){const U word=contact(j),k=F::LowerL+j;if(!word||d.detached>>k&1)continue;
  const V wrist=s.q.inverse(d.p[k]+F::turned(d.q[k],{0,-.13f*d.tall,0}));float best=.46f;
  auto offer=[&](V p,int seat){const float far=len(p-wrist);if(far>=best||A::emptySkinOf(*l.of,p)||partOf(*l.of,p.z)!=partOf(*l.of,r.at.z))return;best=far;g.mask|=1u<<j;g.point[j]=p;g.seat[j]=seat;};
  for(int i=0;i<l.n;i++){const V e=A::centreOfSeat[l.model][i]-wrist;if(ab(e.z)>1||ab(e.x)>.9f||ab(e.y)>1.1f||!l.firm[i])continue;offer(seatTop(l,i,word,e.x),i);}
  rims(l,wrist,offer);if(g.mask>>j&1){g.age=(float(word&255)+2)/255*whole;}}
}
// Limited impulse at the wrist. A dangling passenger is still a free body.
static void hangOn(const Load& l,Rider& r,Dolls::Doll& d,const Part& s){
 if(!r.hands.mask)return;
 // Streaming out towards the hole by the arms. Close to it nobody can hold that.
 if(r.hurt||l.of->crashed||!steadyFeet(l,r,s.pull*.6f+A::airPull(*l.of,r.at+V{0,.9f,0})*.60f,true,.25f)){release(r);return;}
 for(int j=0;j<2;j++)if((r.hands.mask>>j&1)&&touching(contact(j),gripPhase(r))){
  const int k=F::LowerL+j;
  const V target=s.q.rotate(r.hands.point[j]),wrist=d.p[k]+F::turned(d.q[k],{0,-.13f*d.tall,0});
  const V gap=target-wrist;if(len(gap)>.56f||(d.detached&(1u<<k))){r.hands.mask&=~(1u<<j);continue;}
  const V vel=cross(s.spin,target)-d.v[k];d.v[k]+=A::limit(gap*33.f+vel*.84f,6.f);
  Dolls::wake(r.doll);
 }
}
