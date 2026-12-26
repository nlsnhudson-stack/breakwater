// Included in Terrain. What holds a bridge up. The map lists the middle line of
// every deck and each support under it. When the deck is cut through or a
// support goes, whatever is no longer held comes down, a length at a time,
// starting from the wound, with its road, kerbs and sides still on it.
namespace Bridges {
struct Point {V p;float half;U bank;};
struct Support {float at,wide,deep,low,top;U spare;}; // `wide` along the road, `deep` across it
struct Bridge {const Point* line;const Support* holds;int n,m,style,first,firstHold,due;float step;V lo,hi;V wound;};
enum Style {Plain,Beam,Stone,Viaduct,Truss,Tower,Stayed,Hung};
enum : B {Fallen=1};
struct Drop {int bridge,from,to,due;bool cables;};
static Phys::Pool<Bridge> all;static Phys::Pool<Drop> drops;
static B* fallen;static float* harm;static float* room;static bool ready;static int came,broke;
// How far a deck stands out from its last support with nothing beyond it.
static float reach(int style){static constexpr float far[]={6,6,3.5f,3,5,16,38,38};return far[style&7];}
static void clear(){
 drops.n=came=broke=0;if(!ready)return;
 int n=0,m=0;for(int i=0;i<all.n;i++){n+=all[i].n;m+=all[i].m;all[i].due=0;}
 if(n)__builtin_memset(fallen,0,n);for(int i=0;i<m;i++)harm[i]=0;
}
static void open(){
 if(ready||!mapMode)return;ready=true;
 if(World::size<12||*(const U*)(World::data+World::size-12)!=0x54534f50u)return;
 const U end=*(const U*)(World::data+World::size-4);if(end<16||end>World::size||(end&3)||*(const U*)(World::data+end-4)!=0x53445242u)return;
 const U bytes=*(const U*)(World::data+end-8);if(bytes<4||bytes>end-8||(bytes&3))return;
 const B* at=World::data+end-8-bytes;const B* stop=World::data+end-8;const U count=*(const U*)at;at+=4;if(count>4000)return;
 int n=0,m=0;
 for(U i=0;i<count;i++){
  if(at+16>stop)break;const U* h=(const U*)at;Bridge b{};b.n=int(h[0]);b.m=int(h[1]);b.style=int(h[2]&7);b.step=*(const float*)(at+12);at+=16;
  if(b.n<2||b.n>20000||b.m>4000||at+Q(b.n)*sizeof(Point)+Q(b.m)*sizeof(Support)>stop)break;
  b.line=(const Point*)at;at+=b.n*sizeof(Point);b.holds=(const Support*)at;at+=b.m*sizeof(Support);b.first=n;b.firstHold=m;n+=b.n;m+=b.m;
  b.lo={1e9f,1e9f,1e9f};b.hi=-b.lo;for(int k=0;k<b.n;k++){const V p=b.line[k].p+streetOrigin,h_{b.line[k].half+3,60,b.line[k].half+3};b.lo=Phys::least(b.lo,p-h_);b.hi=Phys::most(b.hi,p+h_);}
  all.add(b);
 }
 fallen=make<B>(n+1);harm=make<float>(m+1);room=make<float>(n+1);clear();
 // The widest gap each length of deck was built to cross.
 for(int i=0;i<all.n;i++){auto& b=all[i];for(int k=0;k<b.n;k++){float a=-1,z=1e9f;for(int j=0;j<b.n;j++)if(b.line[j].bank){if(j<=k)a=mx(a,float(j));if(j>=k)z=mn(z,float(j));}for(int j=0;j<b.m;j++){const float s=b.holds[j].at;if(s<=k)a=mx(a,s);if(s>=k)z=mn(z,s);}room[b.first+k]=(z-a)*b.step;}}
}
struct Frame {V p,x,z;float yaw,tilt;};
static Frame at(const Bridge& b,float s){
 s=clamp(s,0,float(b.n-1));const int k=mn(b.n-2,int(s));const V p=b.line[k].p,q=b.line[k+1].p,d=q-p;const float l=mx(.01f,__builtin_sqrtf(d.x*d.x+d.z*d.z));
 return {p+d*(s-k)+streetOrigin,{d.x/l,0,d.z/l},{-d.z/l,0,d.x/l},atan2f(-d.z,d.x),atan2f(d.y,l)};
}
// An unseen block of deck, or of a support, that you stand on or run into.
static bool hidden(int row){const Box& b=boxes[row];return !removed[row]&&!b.group&&b.rgb==0x808080u&&(World::pose(row)&World::Unseen);}
static bool floorBlock(int row){const Box& b=boxes[row];return hidden(row)&&!(b.flags&255u)&&ab(b.s.x-1.5f)<.01f&&ab(b.s.z-1.5f)<.01f&&(ab(b.s.y-.8f)<.01f||ab(b.s.y-1.8f)<.01f);}
static void lift(int row){edited(row);Phys::dropSupport06(-2-row);removed[row]=1;Phys::anchored[row]=0;for(int j=0;j<layers.n;j++)if(layers[j].source==row){layers[j].head=-1;indexDirty06=true;}}
// A strip you see, with whatever was left of it after a hole was cut in it.
static void strike(int row){edited(row);removed[row]=1;for(int i=0;i<sheets.n;i++)if(sheets[i].row==row)sheets[i].head=-1;}
static bool whole(const Bridge& b,int k){
 const auto& c=b.line[k];const Frame f=at(b,float(k));int gone=0;
 for(int j=-2;j<=2;j++){const V p=f.p+f.z*(j*.4f*c.half)-V{0,.35f,0};bool found=false;query(p,{.05f,.25f,.05f},[&](int row){found|=floorBlock(row);});gone+=!found;}
 return gone<3;
}
// Turns a body's own axes to those of the bridge and gives it its place.
static void settle(int id,V origin,float yaw,float tilt){
 Phys::seal(id);auto& q=Phys::bodies[id];q.yaw=q.oldYaw=yaw;q.tilt=q.oldTilt=tilt;q.r=Phys::rotation(yaw,tilt);q.p=q.prev=origin+q.r.turn(q.center);q.ext=q.r.extent(q.half);
}
static void loose(int id,U seed,float push){auto& q=Phys::bodies[id];Phys::changed06(id);q.pinned=q.asleep=false;q.anchor=-1;q.rest=q.quiet=q.friction=0;q.roll=(Phys::noise(seed)-.5f)*.5f*push;q.spin=(Phys::noise(seed+1)-.5f)*.25f*push;q.v={(Phys::noise(seed+2)-.5f)*.8f*push,-.4f,(Phys::noise(seed+3)-.5f)*.8f*push};}
// A tower leans as it goes: the higher, the faster. What stood lowest is crushed.
static V leaning;static float footing,crushed;
// One turned block on its own, broken into lengths.
static void shed(int row,float grain,int bridge){
 const Box& b=boxes[row];const U q=World::pose(row);const float yaw=World::yawOf(q),tilt=World::tiltOf(q);const V h=b.s*.5f;const Phys::Basis r=Phys::rotation(yaw,tilt);
 const int nx=mx(1,int(b.s.x/grain+.6f)),ny=mx(1,int(b.s.y/grain+.6f)),nz=mx(1,int(b.s.z/grain+.6f));
 for(int i=0;i<nx;i++)for(int j=0;j<ny;j++)for(int k=0;k<nz;k++){
  if(Phys::bodies.n>=30000)return;const V e{h.x/nx,h.y/ny,h.z/nz},c{-h.x+(2*i+1)*e.x,-h.y+(2*j+1)*e.y,-h.z+(2*k+1)*e.z};const float up=b.p.y+r.turn(c).y-footing;const U key=U(row)*37u+U(i*64+j*8+k);
  if(up<crushed&&Phys::noise(key+9)<.6f)continue;
  const int id=Phys::body(row,false);Phys::attach(id,c,e*.985f,row);settle(id,b.p,yaw,tilt);loose(id,key,1);auto& body=Phys::bodies[id];body.group=Phys::slipping+bridge;body.freeAt=.5f;body.v+=leaning*(.26f*mx(0,up));if(crushed>0)body.v+=V{Phys::noise(key+5)-.5f,0,Phys::noise(key+6)-.5f}*4.f;
 }
}
// A lamp or a sign goes over in one piece.
static void topple(int owner){
 int id=-1,n=0;V base{0,1e9f,0};
 for(int k=ownerStart[owner];k<ownerStart[owner+1]&&n<260;k++){const int row=ownerRows[k];if(removed[row])continue;if(id<0){if(Phys::bodies.n>=30000)return;id=Phys::body(row,false);}const V p=boxes[row].p,h=boxes[row].s*.5f;lift(row);Phys::attach(id,p,h,row);++n;if(p.y-h.y<base.y)base=p;}
 if(id<0)return;Phys::seal(id);auto& q=Phys::bodies[id];loose(id,U(owner)*53u,1);q.roll=(Phys::noise(U(owner))<.5f?-1.f:1.f)*(.5f+Phys::noise(U(owner)+7)*.5f);
}
static void dropLength(const Bridge& b,int bridge,int from,int to){
 const float a=mx(0,from-.5f),z=mn(float(b.n-1),to+.5f),len_=(z-a)*b.step;const Frame f=at(b,.5f*(a+z));const float half=mx(b.line[from].half,b.line[to].half);
 if(len_<.1f)return;const float hx=.5f*len_,out=half+2.2f;const bool deep=b.style==Stone||b.style==Viaduct;
 for(int k=from;k<=to;k++)fallen[b.first+k]|=Fallen;
 static int list[640];int n=0;
 const V span{ab(f.x.x)*hx+ab(f.z.x)*out,3.f,ab(f.x.z)*hx+ab(f.z.z)*out};
 auto local=[&](V p){const V d=p-f.p;const float x=dot(d,f.x);return V{x,d.y-x*sinf(f.tilt)/cosf(f.tilt),dot(d,f.z)};};
 query(f.p,span,[&](int row){if(n<640&&floorBlock(row)){const V p=local(boxes[row].p);if(ab(p.x)<=hx+.05f&&ab(p.z)<half+.3f&&ab(p.y)<1.6f)list[n++]=row;}});
 for(int i=0;i<n;i++)lift(list[i]);
 // Lamps and signs on it lose their footing.
 int posts[24],np=0;query(f.p+V{0,.6f,0},{span.x,.9f,span.z},[&](int row){const Box& q=boxes[row];const int id=int(q.group/100);if(!id||!Phys::StreetBreak::fixture(id)||q.p.y-.5f*q.s.y>f.p.y+1.6f)return;const V p=local(q.p);if(ab(p.x)>hx||ab(p.z)>half+.5f)return;for(int i=0;i<np;i++)if(posts[i]==id)return;if(np<24)posts[np++]=id;});
 for(int i=0;i<np;i++)topple(posts[i]);
 n=0;const float up=b.style==Truss?8.5f:2.4f,down=deep?16.f:2.6f;
 eachStrip(f.p,hx+out+2,[&](int row){
  if(n>=640||removed[row]||boxes[row].group||!(World::pose(row)&World::Untouched))return;const Box& q=boxes[row];const V p=local(q.p);
  if(ab(p.x)>hx+.5f*mx(q.s.x,q.s.z)||ab(p.z)>out||p.y>up||p.y<-down)return;
  // Far under the deck only what belongs to its arches.
  if(p.y<-2.6f&&(q.flags&4096u)&&(q.s.y<.42f||ab(q.s.z-.42f)>.01f))return;
  for(int j=0;j<b.m;j++)if(harm[b.firstHold+j]>=0&&p.y<-.9f&&q.s.y>1.2f&&ab(q.s.z-.42f)>.01f&&ab((b.holds[j].at-.5f*(a+z))*b.step-p.x)<.5f*b.holds[j].wide+.2f)return;
  list[n++]=row;});
 // Slabs that carry everything laid along them.
 const int across=mx(2,int(2*half/3.4f+.5f)),along=mx(1,int(len_/3.6f+.5f)),cells=mn(48,across*along);static int slab[48];for(int i=0;i<48;i++)slab[i]=-1;
 const float cx=len_/along,cz=2*half/across;
 for(int i=0;i<n;i++){
  const int row=list[i];const Box& q=boxes[row];const Sheet s=sheetOf(row);const V p=local(q.p);
  float turn=s.yaw-f.yaw;while(turn>1.5707963f)turn-=3.1415927f;while(turn<-1.5707963f)turn+=3.1415927f;
  const bool flatish=ab(turn)<.16f&&(ab(s.tilt-(cosf(s.yaw-f.yaw)<0?-f.tilt:f.tilt))<.05f||q.s.x<.5f);
  const float u0=mx(-hx,p.x-.5f*q.s.x),u1=mn(hx,p.x+.5f*q.s.x);
  if(!flatish){if(ab(p.x)>hx)continue;strike(row);if(q.s.y>.06f)shed(row,3.2f,bridge);continue;}
  if(u1-u0<.12f)continue;
  if(u1-u0>q.s.x*.9f)strike(row);
  else{const bool back=cosf(s.yaw-f.yaw)<0;if(q.s.x<1.2f){if(ab(p.x)>hx)continue;strike(row);}else if(!sever(row,back?-(u1-p.x):u0-p.x,back?-(u0-p.x):u1-p.x))continue;}
  if(trackPart(row)==1)snaps.add({f.p+f.x*(.5f*(u0+u1))+f.z*p.z,.5f*(u1-u0)+.1f});
  if(q.s.y>5.f){shed(row,3.2f,bridge);continue;}
  for(int x=0;x<along;x++){
   const float x0=mx(u0,-hx+x*cx),x1=mn(u1,-hx+(x+1)*cx);if(x1-x0<.05f)continue;
   // Whatever is narrow goes whole with the slab under its middle.
   int z0=0,z1=across-1;const bool narrow=q.s.z<cz*.6f;if(narrow)z0=z1=int(clamp((p.z+half)/cz,0,across-1.f));
   for(int c=z0;c<=z1;c++){
    const float w0=narrow?p.z-.5f*q.s.z:mx(p.z-.5f*q.s.z,-half+c*cz),w1=narrow?p.z+.5f*q.s.z:mn(p.z+.5f*q.s.z,-half+(c+1)*cz);if(w1-w0<.02f)continue;
    const int cell=x*across+c;if(cell>=cells)continue;if(slab[cell]<0){if(Phys::bodies.n>=30000)continue;slab[cell]=Phys::body(row,false);}
    Phys::attach(slab[cell],{.5f*(x0+x1),p.y*cosf(f.tilt),.5f*(w0+w1)},{mx(.02f,.5f*(x1-x0)-.03f),.5f*q.s.y,.5f*(w1-w0)},row);
   }}
 }
 for(int i=0;i<cells;i++)if(slab[i]>=0){settle(slab[i],f.p,f.yaw,f.tilt);Phys::bodies[slab[i]].group=Phys::slipping+bridge;Phys::bodies[slab[i]].freeAt=1.f;loose(slab[i],U(b.first+from)*131u+U(i)*17u,1);}
 Live::lostRoad(f.p,hx+out+6);
 Phys::updateCounts();++came;gradeHash=Phys::mix(gradeHash^U(b.first+from)*7919u^U(n)*104729u);
 doubts[doubtAt++%24]={f.p,hx+6,Live::simTick+720};
}
// The cables over a stretch come down with the tower that carried them.
static void dropCables(const Bridge& b,int bridge,int from,int to){
 const Frame f=at(b,.5f*(from+to));const float hx=.5f*(to-from+1)*b.step,out=mx(b.line[from].half,b.line[to].half)+3.4f;static int list[640];int n=0;
 eachStrip(f.p,mx(hx+out,60.f),[&](int row){if(n>=640||removed[row]||boxes[row].group||!(World::pose(row)&World::Untouched))return;const Box& q=boxes[row];const V d=q.p-f.p;const float x=dot(d,f.x);if(ab(x)>hx||ab(dot(d,f.z))>out||d.y<1.7f||(q.s.y>6&&q.s.x>1)||d.y>90)return;
  for(int j=0;j<b.m;j++)if(harm[b.firstHold+j]>=0&&ab((b.holds[j].at-.5f*(from+to))*b.step-x)<.5f*b.holds[j].wide+1.f)return;list[n++]=row;});
 for(int i=0;i<n;i++){strike(list[i]);shed(list[i],4.5f,bridge);}
 if(n)Phys::updateCounts();
}
// A support gives way: the column you see, and the unseen ones you run into.
static void breakSupport(const Bridge& b,int bridge,int j){
 const auto& h=b.holds[j];harm[b.firstHold+j]=-1;++broke;const Frame f=at(b,h.at);const float hx=.5f*h.wide+.6f,hz=.5f*h.deep+.6f,mid=.5f*(h.low+h.top)+streetOrigin.y,tall=.5f*(h.top-h.low)+1;
 leaning=f.p-b.wound;leaning.y=0;leaning=dot(leaning,leaning)>.2f?norm(leaning):f.z;footing=h.low+streetOrigin.y;crushed=b.style==Plain?.8f:mn(9.f,.55f*(f.p.y-footing));if(!(h.top+streetOrigin.y>f.p.y+5))leaning={};
 const V c{f.p.x,mid,f.p.z},span{ab(f.x.x)*hx+ab(f.z.x)*hz,tall,ab(f.x.z)*hx+ab(f.z.z)*hz};static int list[640];int n=0;
 auto inside=[&](V p){const V d=p-c;return ab(dot(d,f.x))<=hx&&ab(dot(d,f.z))<=hz&&ab(d.y)<=tall;};
 query(c,span,[&](int row){if(n>=640||boxes[row].group||removed[row]||!inside(boxes[row].p))return;const Box& q=boxes[row];if((hidden(row)&&!floorBlock(row)&&q.s.y>1.2f)||(b.style==Plain&&ab(q.s.x-.9f)<.01f&&ab(q.s.z-.9f)<.01f&&q.s.y>1))list[n++]=row;});
 for(int i=0;i<n;i++){const bool seen=!hidden(list[i]);lift(list[i]);if(seen)shed(list[i],2.f,bridge);}
 n=0;eachStrip(c,mx(hx+hz,tall),[&](int row){if(n>=640||boxes[row].group||removed[row]||!(World::pose(row)&World::Untouched))return;const Box& q=boxes[row];if(!inside(q.p)||(q.s.y<.42f&&(q.flags&4096u)))return;if(q.p.y>f.p.y-1.2f&&q.p.y<f.p.y+2.4f&&q.s.y<2)return;list[n++]=row;});
 for(int i=0;i<n;i++){const Box& q=boxes[list[i]];strike(list[i]);shed(list[i],mx(2.2f,__builtin_sqrtf(__builtin_sqrtf(q.s.x*q.s.y*q.s.z/26))*1.2f),bridge);}
 crushed=0;leaning={};
 if(h.top+streetOrigin.y>f.p.y+5){
  float a=0,z=float(b.n-1);for(int i=0;i<b.m;i++)if(i!=j&&b.holds[i].top+streetOrigin.y>at(b,b.holds[i].at).p.y+5){float s=b.holds[i].at;if(b.style==Stayed)s=.5f*(s+h.at);if(s<h.at)a=mx(a,s);else z=mn(z,s);}
  for(int k=int(a);k<z;k+=5)drops.add({bridge,k,int(mn(b.n-1,k+4)),Live::simTick+4+int(ab(k+2-h.at)*b.step*.35f),true});
 }
 Phys::updateCounts();Phys::lastDamage.work=mx(Phys::lastDamage.work,4.f);
}
// What is left standing on its supports, and what is not.
static void assess(Bridge& b,int bridge){
 static B open_[20001];for(int k=0;k<b.n;k++)open_[k]=(fallen[b.first+k]&Fallen)||(!b.line[k].bank&&!whole(b,k));
 bool towers=true;for(int j=0;j<b.m;j++)towers&=harm[b.firstHold+j]>=0||b.holds[j].top+streetOrigin.y<b.lo.y+60;
 const float out=reach(b.style)/b.step;int run=-1;
 auto fall=[&](int from,int to){
  for(int k=from;k<=to;){if(fallen[b.first+k]&Fallen){k++;continue;}bool waiting=false;for(int i=0;i<drops.n&&!waiting;i++)waiting=!drops[i].cables&&drops[i].bridge==bridge&&k>=drops[i].from&&k<=drops[i].to;if(waiting){k++;continue;}
   const int e=mn(to,k+2);const float far=len(b.line[(k+e)/2].p+streetOrigin-b.wound);drops.add({bridge,k,e,Live::simTick+2+int(far*.55f),false});k=e+1;}
 };
 auto props=[&](int from,int to){
  float last=-1;bool any=false;
  auto next=[&](float s,bool)->void{
   if(!any){if(from>0&&s-from>out)fall(from,int(s-out));}
   else if(s-last>1.01f){float most=0;for(int k=int(last)+1;k<s;k++)most=mx(most,room[b.first+k]);if((s-last)*b.step>most*1.3f+1.5f)fall(int(last+.35f*out)+1,mx(int(last+.35f*out)+1,int(s-.35f*out)));}
   last=s;any=true;
  };
  for(int k=from;k<=to;k++){
   if(b.line[k].bank)next(float(k),true);
   float best=1e9f;for(int j=0;j<b.m;j++)if(harm[b.firstHold+j]>=0&&b.holds[j].at>=k-.5f&&b.holds[j].at<k+.5f)best=mn(best,b.holds[j].at);
   if(best<1e8f&&!b.line[k].bank)next(best,false);
  }
  if(!any){if(b.style<Stayed||!towers||(to-from)*b.step<24)fall(from,to);return;}
  if(to<b.n-1&&to-last>out)fall(int(last+out)+1,to);
 };
 for(int k=0;k<=b.n;k++){const bool gone=k==b.n||open_[k];if(!gone&&run<0)run=k;if(gone&&run>=0){props(run,k-1);run=-1;}
  // The side walls and scraps left along a cut have nothing under them either.
  if(k<b.n&&open_[k])fall(k,k);}
}
// A hit on the world near a bridge.
static int hit(V p,float strength,int mode){
 if(mode==5||(mode==2&&strength<3)||strength<1.2f)return 0;open();int n=0;
 for(int i=0;i<all.n;i++){
  auto& b=all[i];if(p.x<b.lo.x-6||p.x>b.hi.x+6||p.z<b.lo.z-6||p.z>b.hi.z+6||p.y<b.lo.y-6||p.y>b.hi.y+6)continue;
  if(!b.due)b.due=Live::simTick+5;b.wound=p;
  for(int j=0;j<b.m;j++){
   auto& h=b.holds[j];float& w=harm[b.firstHold+j];if(w<0)continue;const Frame f=at(b,h.at);const V d=p-f.p;const float x=mx(0,ab(dot(d,f.x))-.5f*h.wide),z=mx(0,ab(dot(d,f.z))-.5f*h.deep),y=p.y-streetOrigin.y,v=mx(0,mx(h.low-y,y-mn(h.top,f.p.y-streetOrigin.y-.6f)));
   const float r=strength*.75f,away=__builtin_sqrtf(x*x+z*z+v*v);if(away>r)continue;
   w+=strength*strength*(1-.6f*away/r);++n;const float solid_=mn(110.f,5+1.9f*h.wide*h.deep*(b.style==Plain?.25f:1));
   if(w>solid_)breakSupport(b,i,j);
  }
 }
 return n;
}
static void step(){
 if(!mapMode||!ready)return;const int t=Live::simTick;
 for(int i=0;i<all.n;i++)if(all[i].due&&t>=all[i].due){all[i].due=0;assess(all[i],i);}
 int budget=3;for(int i=0;i<drops.n&&budget;){const Drop d=drops[i];if(d.due>t){i++;continue;}drops[i]=drops[--drops.n];--budget;auto& b=all[d.bridge];if(d.cables){dropCables(b,d.bridge,d.from,d.to);continue;}dropLength(b,d.bridge,d.from,d.to);if(!b.due)b.due=t+30;}
}
}
