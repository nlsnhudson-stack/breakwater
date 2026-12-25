// Inside Hull. Water aboard a ship drawn in Studio. Every room, and each of the
// three stretches below the main deck, is a vessel in one connected system.
// Water moves through each opening in turn and the two levels are updated at
// once, so places that are open to each other come to the same level and stay
// there. A place that is full passes the pressure on, up the stairs too.
namespace ShipWater {
constexpr int seaNode=-1,bays3=3,nodes=Cabin::limit*2+bays3,holdNode=Cabin::limit*2,linkLimit=3600;
struct Link {int a,b;Breach hole;short door;B flat,wide;float rate;};
struct Node {Sounding g;float cap,fill,level,area,foot;Node():g({},{},Frame(Damage{})){}};
struct Work {
 const Cabin::Water* of;int vessel;U cuts;bool split,turn;int links;float over[bays3];
 Link link[linkLimit];Node node[nodes];
};
static Work* works[24];static int nextWork;
static Work* workFor(const Cabin::Water& w,bool create){
 for(auto* k:works)if(k&&k->of==&w)return k;
 if(!create)return nullptr;
 auto*& k=works[nextWork++%24];if(!k)k=make<Work>(1);
 k->of=&w;k->vessel=-1;k->cuts=0;k->links=0;for(float& q:k->over)q=0;return k;
}
constexpr int pairs[bays3][2]={{0,2},{4,5},{1,3}};
static int bayOf(int cell){return cell==0||cell==2?0:cell>=4?1:2;}
// The openings only change when the ship is cut.
static void connect(Work& k,const Damage& d,int v,const Skin& m){
 const auto& plan=Cabin::plan(v);k.links=0;k.vessel=v;k.cuts=d.count;k.split=parted(d);
 auto node=[&](int room,float x){return room<0?seaNode:room+(Cabin::bowRoom(d,plan,room,x)?Cabin::limit:0);};
 auto add=[&](int a,int b,const Breach& hole,int door,bool flat,bool wide){
  if(a==b||k.links>=linkLimit)return;
  k.link[k.links++]={a,b,hole,short(door),B(flat),B(wide),0};
 };
 for(int i=0;i<plan.doors;i++){auto& p=plan.ports[i];float x=p.aperture.sill.x;add(node(p.room,x),node(p.other,x),p.aperture,i,false,Cabin::passage(v,i)&&p.aperture.width>1.5f);}
 static const Cabin::Water shut={};
 Cabin::openings(plan,d,v,shut,[&](const Cabin::Port& p){
  for(int i=0;i<plan.doors;i++){auto& q=plan.ports[i];if(q.room==p.room&&q.other==p.other&&!memcmp(&q.aperture.sill,&p.aperture.sill,sizeof(V)))return;}
  float x=p.aperture.sill.x;add(node(p.room,x),node(p.other,x),p.aperture,-1,false,false);
 });
 auto well=[&](V lip,float width,float length,float reach){
  int a=plan.find(lip),b=plan.find(lip-V{0,.39f,0});
  if(a<0||b<0||a==b||lip.y-reach>plan.rooms[b].hi.y)return;
  add(node(a,lip.x),node(b,lip.x),Breach{lip,length,width,0},-1,true,false);
 };
 for(int n=0;n<plan.nWells;n++){auto& w=plan.wells[n];for(int j=0;j<4;j++)well(w.lip+V{w.length*((j+.5f)*.25f-.5f),0,0},w.width,w.length*.25f,.4f);}
 for(U n=0;n<d.count;n++){
  auto& cut=d.cuts[n];V p=cut.point();float r=cut.radius();
  for(int j=1;j<plan.levels;j++){float y=plan.storeys[j].lo.y;if(p.y+r<=y||p.y-r>=y-.16f)continue;well({p.x,y,p.z},mn(1.38f*r,3.f),2*r,y-p.y+r);}
 }
 // Below the main deck.
 auto same=[&](float x,int bay){return !parted(d)||(x>=d.seam)==(.5f*(startX(MarineKit::craft(v).type,pairs[bay][0])+endX(MarineKit::craft(v).type,pairs[bay][0]))>=d.seam);};
 for(int i=0;i<m.leaks;i++)add(seaNode,holdNode+bayOf(m.leak[i].cell),m.leak[i],-1,false,false);
 for(int n=0;n<6+m.hatches;n++){
  const Breach* h=n>=6?&m.hatch[n-6]:nullptr;int cell=h?h->cell:n;V lip=h?h->sill:stairHatch(v,cell);
  if(!same(lip.x,bayOf(cell)))continue;
  add(node(plan.find(lip),lip.x),holdNode+bayOf(cell),h?*h:Breach{lip,1.6f,stairWidth(v,cell),cell},-1,true,false);
 }
 U type=MarineKit::craft(v).type;
 for(int i=0;i<m.paths;i++){int wall=m.path[i].wall;if(longitudinal(wall))continue;int a=bayOf(firstBay(wall,type)),b=bayOf(nextBay(wall,type));if(same(m.path[i].hole.sill.x-.1f,a)&&same(m.path[i].hole.sill.x+.1f,b))add(holdNode+a,holdNode+b,m.path[i].hole,-1,false,false);}
 auto& h=*MarineKit::design(v).head;float pass=h.hold[2]+(h.deck-h.hold[2])*.62f;
 for(int j=0;j<2;j++){
  float x=j?h.foreWall:h.aftWall;
  if(parted(d)&&ab(x-d.seam)<.1f){
   for(int b=j;b<=j+1;b++){auto r=G::profile(v).hold[pairs[b][0]].bounds,o=G::profile(v).hold[pairs[b][1]].bounds;
    add(seaNode,holdNode+b,Breach{{x,r.lo.y,0},r.hi.y-r.lo.y,o.hi.z-r.lo.z,pairs[b][0]},-1,false,false);}
  }else add(holdNode+j,holdNode+j+1,Breach{{x,pass,0},h.beam*.1f,h.beam*.1f,0},-1,false,false);
 }
}
static Cabin::Load flow(Damage& d,int v,Cabin::Water& w,const Skin& m,float sea,float dt){
 Work& k=*workFor(w,true);const auto& plan=Cabin::plan(v);auto& model=G::profile(v);
 if(k.vessel!=v||k.cuts!=d.count||k.split!=parted(d))connect(k,d,v,m);
 const Frame frame[]={Frame(d,-100),Frame(d,100)};const bool split=parted(d);
 auto frameAt=[&](float x)->const Frame&{return frame[split&&x>=d.seam];};
 Cabin::Load load={};
 // Volumes below a level. A bay is its port and starboard cells together.
 auto part=[&](int n,float y){
  if(n<holdNode)return k.node[n].g.fraction(y);
  auto& p=pairs[n-holdNode];auto& a=model.hold[p[0]];auto& b=model.hold[p[1]];const Frame& f=frameAt(a.centroid.x);
  return clamp((G::volume(a,f,y)+G::volume(b,f,y))/k.node[n].cap,0,1);
 };
 auto top=[&](int n){auto& q=k.node[n];return q.g.mid+q.g.span();};
 auto bottom=[&](int n){auto& q=k.node[n];return q.g.mid-q.g.span();};
 auto slot=[&](int n){return .02f*k.node[n].foot;};
 auto settle=[&](int n){
  auto& q=k.node[n];
  if(q.fill<=0){q.fill=0;q.level=bottom(n);q.area=slot(n);return;}
  if(q.fill>=1){q.area=slot(n);q.level=top(n)+(q.fill-1)*q.cap/q.area;return;}
  float lo=bottom(n),hi=top(n),y=q.level>lo&&q.level<hi?q.level:lo+(hi-lo)*q.fill;
  for(int i=0;i<24;i++){
   float off=part(n,y)-q.fill;
   if(off>0)hi=y;else lo=y;
   q.area=mx(slot(n),q.cap*(part(n,y+.02f)-part(n,y-.02f))*25);
   if(ab(off)*q.cap<q.area*.00005f||hi-lo<.00005f)break;
   y-=off*q.cap/q.area;if(!(y>lo&&y<hi))y=(lo+hi)*.5f;
  }
  q.level=y;
 };
 auto set=[&](int n,Room r,const Frame& f,float cap,float fill){
  auto& q=k.node[n];q.g=r.sounding(f);q.cap=cap;q.fill=fill;V s=r.hi-r.lo;q.foot=mx(.1f,s.x*s.z);settle(n);
 };
 for(int i=0;i<plan.count;i++){
  auto& r=plan.rooms[i];bool two=split&&r.lo.x<d.seam&&r.hi.x>d.seam;
  Room a=two?Cabin::section(d,r,r.lo.x):r;set(i,a,frameAt(a.lo.x),Cabin::size(a),w.fill[i]);
  if(two){Room b=Cabin::section(d,r,r.hi.x);set(i+Cabin::limit,b,frame[1],Cabin::size(b),w.bow[i]);}
 }
 for(int b=0;b<bays3;b++){
  auto& p=model.hold[pairs[b][0]];auto& s=model.hold[pairs[b][1]];Room r=p.bounds;r.lo=minimum(r.lo,s.bounds.lo);r.hi=maximum(r.hi,s.bounds.hi);
  float cap=p.capacity+s.capacity,q=(p.capacity*d.water[pairs[b][0]]+s.capacity*d.water[pairs[b][1]])/cap;
  if(q>.99999f)q=1+k.over[b];
  set(holdNode+b,r,frameAt(p.centroid.x),cap,q);
 }
 k.turn=!k.turn;
 for(int at=0;at<k.links;at++){
  Link& l=k.link[k.turn?at:k.links-1-at];l.rate=0;
  Node* a=l.a<0?nullptr:&k.node[l.a];Node* b=l.b<0?nullptr:&k.node[l.b];
  if((!a||a->fill<=0)&&(!b||b->fill<=0)&&a&&b)continue;
  const Frame& f=frameAt(l.hole.sill.x);Breach hole=l.hole;
  float ya=a?a->level:sea,yb=b?b->level:sea,sill=l.flat?f.at(hole.sill).y:lowerLip(hole,f);
  if((!a&&sea<=sill&&b->fill<=0)||(!b&&sea<=sill&&a->fill<=0))continue;
  if(l.door>=0&&!Cabin::passage(v,l.door)){
   B& latch=w.latch[l.door];
   // Water piled against one side bursts a door. The same depth on both
   // sides does not.
   if(!latch&&ab(mx(ya,sill)-mx(yb,sill))>(l.a<0||l.b<0?1.15f:.72f))latch=129;
   if(latch)hole.width*=Cabin::travel(latch);else if(l.a>=0&&l.b>=0)hole.height=.012f;else continue;
   if(hole.width<=0)continue;
  }
  int from=l.a,to=l.b;float high=ya,low=yb;bool down=true;
  if(low>high){from=l.b;to=l.a;float t=high;high=low;low=t;down=false;}
  if(from>=0&&k.node[from].fill<=0)continue;
  if(high<=sill||high-low<.00002f)continue;
  float rate;
  if(l.flat){
   float head=high-mx(low,sill);if(head<=0)continue;
   rate=.61f*hole.width*(down?mn(hole.height,mx(head,mn(high-sill,hole.height))):hole.height)*__builtin_sqrtf(19.62f*head);
  }else rate=ab(discharge(hole,f,high,low))*(l.wide?4.f:1.f);
  float move=rate*dt,bed=mx(low,sill);
  // Never past the level at which both would stand still.
  float give=1e9f,widthFrom=1e9f,take=1e9f,widthTo=1e9f;
  if(from>=0){auto& q=k.node[from];float above=q.fill>1?(q.fill-1)*q.cap+(1-part(from,bed))*q.cap:(q.fill-part(from,bed))*q.cap;give=mx(0,above);widthFrom=give/mx(.00001f,high-bed);}
  if(to>=0){auto& q=k.node[to];float t=top(to),room=q.fill>=1?(high-q.level)*q.area:(part(to,high)-q.fill)*q.cap+(high>t?(high-t)*slot(to):0);take=mx(0,room);widthTo=take/mx(.00001f,high-low);}
  move=mn(move,mn(give,take));
  if(from>=0&&to>=0)move=mn(move,(high-low)*widthFrom*widthTo/mx(.00001f,widthFrom+widthTo));
  if(!(move>0))continue;
  l.rate=(from==l.a?1.f:-1.f)*move/dt;
  if(from>=0){k.node[from].fill-=move/k.node[from].cap;settle(from);}
  if(to>=0){k.node[to].fill+=move/k.node[to].cap;settle(to);}
 }
 auto tally=[&](Node& q,Room r){float volume=mn(1,q.fill)*q.cap;V mid=(r.lo+r.hi)*.5f;load.volume+=volume;load.roll+=volume*mid.z;load.pitch-=volume*mid.x;};
 for(int i=0;i<plan.count;i++){
  auto& r=plan.rooms[i];auto& q=k.node[i];w.fill[i]=clamp(q.fill,0,1.9f);if(q.fill>0)tally(q,r);
  if(split&&r.lo.x<d.seam&&r.hi.x>d.seam){auto& o=k.node[i+Cabin::limit];w.bow[i]=clamp(o.fill,0,1.9f);if(o.fill>0)tally(o,r);}
 }
 for(int b=0;b<bays3;b++){
  auto& q=k.node[holdNode+b];auto& p=model.hold[pairs[b][0]];auto& s=model.hold[pairs[b][1]];
  float& x=d.water[pairs[b][0]];float& y=d.water[pairs[b][1]];k.over[b]=mx(0,q.fill-1);
  if(q.fill>=1){x=y=1;continue;}
  if(q.fill<=0){x=y=0;continue;}
  const Frame& f=frameAt(p.centroid.x);x=G::fraction(p,f,q.level);y=G::fraction(s,f,q.level);
  // Keep exactly what flowed in.
  float held=x*p.capacity+y*s.capacity,want=q.fill*q.cap;
  if(held>0){x=clamp(x*want/held,0,1);y=clamp((want-x*p.capacity)/s.capacity,0,1);}else x=y=q.fill;
 }
 return load;
}
}
